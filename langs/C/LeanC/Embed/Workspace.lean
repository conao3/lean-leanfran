import LeanC.Build
import LeanC.Embed.Models
import LeanC.Embed.ModelTest
import LeanC.Embed.Csimp
import LeanC.Embed.Fresh
import Leanfran.Embed.Batch
import Leanfran.Embed.Diagnostics
import Leanfran.Version

open Lean Lake System

namespace LeanC.Embed

private def supportHeader := include_str "../../support/leanfran.h"
private def supportSource := include_str "../../support/leanfran.c"

def imports (modules : Array String) : String :=
  String.join (modules.toList.map (fun name => s!"import {name}\n"))

private def content (action : ExceptT String IO α) : ExceptT Leanfran.Embed.Failure IO α :=
  action.adapt (Leanfran.Embed.Diagnostics.failure 254)

/-- The replacements of the modules `LeanCCsimp` in the workspace, which `sync` builds before it generates code. -/
private unsafe def readReplacements (ws : Workspace) (dir : FilePath) : IO (Array Csimp.Replacement) := do
  unless (← IO.FS.readFile (dir / s!"{Csimp.library}.lean")).startsWith "import " do return #[]
  Lean.initSearchPath ws.lakeEnv.lean.sysroot ws.leanPath
  Lean.enableInitializersExecution
  Csimp.replacements (← Lean.importModules #[{module := Csimp.library.toName}] {} (loadExts := true))

/-- The objects of the modules, in which the calls of the replaced specs run the C functions. -/
private def replacedObjects (ws : Workspace) (modules : Array (Lake.Module × FilePath)) (scratch : FilePath)
    (replacements : Array Csimp.Replacement) : ExceptT String IO (Array FilePath) := do
  if replacements.isEmpty then return modules.map (·.2)
  let sources ← moduleSources ws (modules.map (·.1))
  let mut tasks : Array (Task (Except IO.Error (Except String FilePath))) := #[]
  for (((mod, object), source), i) in (modules.zip sources).zipIdx do
    let text? ← Csimp.rewrite replacements (← IO.FS.readFile source) |>.mapError (s!"{mod.name}: {·}")
    match text? with
    | none =>
      tasks := tasks.push (Task.pure (.ok (.ok object)))
    | some text =>
      let rewritten := scratch / s!"replaced_{i}.c"
      IO.FS.writeFile rewritten text
      let obj := scratch / s!"replaced_{i}.o"
      let task ← IO.asTask (prio := .dedicated) do
        (compileModule ws mod rewritten obj).run
      tasks := tasks.push task
  tasks.mapM fun task => do
    match task.get with
    | .ok (.ok obj) => return obj
    | .ok (.error err) => throw err
    | .error err => throw (toString err)

/-- The objects of the generated C files, in `.leanfran/c/obj-cache/<sha256>.o`. -/
structure ObjectCache where
  dir : FilePath
  /-- The compiler and the variables that change its result. -/
  compiler : String

/-- The keys that this process read or wrote. -/
private initialize usedObjects : IO.Ref (Std.HashSet String) ← IO.mkRef {}

private def compilerVariables : List String :=
  ["CPATH", "C_INCLUDE_PATH", "COMPILER_PATH", "GCC_EXEC_PREFIX", "SOURCE_DATE_EPOCH", "CCC_OVERRIDE_OPTIONS",
   "SDKROOT", "DEVELOPER_DIR", "MACOSX_DEPLOYMENT_TARGET"]

private def changesCompiler (assignment : String) : Bool :=
  let name := (assignment.splitOn "=").head!
  compilerVariables.contains name || (name.startsWith "NIX_" && name != "NIX_BUILD_TOP")

/-- `none` when `LEANFRAN_NO_CACHE` is `1` or the compiler cannot be identified. -/
private def objectCache? (dir cc : FilePath) : IO (Option ObjectCache) := do
  if (← IO.getEnv "LEANFRAN_NO_CACHE") == some "1" then return none
  let read : IO ObjectCache := do
    let path ← IO.Process.run {cmd := "sh", args := #["-c", "command -v \"$1\"", "sh", cc.toString]}
    let path ← IO.FS.realPath path.trimAscii.toString
    let sum ← IO.Process.run {
      cmd := Leanfran.Embed.sha256Tool, args := Leanfran.Embed.sha256Args.push path.toString}
    let version ← IO.Process.run {cmd := cc.toString, args := #["--version"]}
    let variables := ((← IO.Process.run {cmd := "env", args := #["-0"]}).splitOn "\x00").filter changesCompiler
    return {dir, compiler := (toJson (sum :: version :: variables.mergeSort)).compress}
  return (← read.toBaseIO).toOption

/-- The sha256 of the compiler, the flags, the source, and the files and the text that the preprocessor reads.
    The key does not depend on the name of the directory `scratch` of the process. -/
private def ObjectCache.key (cache : ObjectCache) (cc scratch source : FilePath) (args : Array String) : IO String := do
  let text ← IO.Process.run {cmd := cc.toString, args := #["-E", source.toString] ++ args}
  let relocate := fun (s : String) => s.replace scratch.toString "<scratch>"
  let mut lines := #[]
  let mut files := #[source.toString]
  let mut seen : Std.HashSet String := .ofList [source.toString]
  for line in text.splitOn "\n" do
    unless line.startsWith "# " do
      lines := lines.push line
      continue
    lines := lines.push (relocate line)
    let some file := (line.splitOn "\"")[1]? | continue
    if file.startsWith "<" || seen.contains file then continue
    seen := seen.insert file
    files := files.push file
  let contents ← files.mapM fun file => return #[relocate file, ← IO.FS.readFile (FilePath.mk file)]
  Leanfran.Embed.sha256 (toJson (#[#[cache.compiler], args.map relocate, lines] ++ contents)).compress

/-- Compiles `source`, or copies the object of an earlier compilation with the same inputs. An object whose
    compilation printed messages is not kept, so that they appear again. -/
private def compileObject (cache? : Option ObjectCache) (cc scratch source object : FilePath) (args : Array String) :
    IO Unit := do
  let find : IO (Option FilePath) := do
    let some cache := cache? | return none
    let some key := (← (cache.key cc scratch source args).toBaseIO).toOption | return none
    return some (cache.dir / s!"{key}.o")
  let entry? ← find
  if let some entry := entry? then
    usedObjects.modify (·.insert (entry.fileName.getD ""))
    if let .ok bytes ← (IO.FS.readBinFile entry).toBaseIO then
      IO.FS.writeBinFile object bytes
      return
  let quiet ← IO.mkRef true
  let compile : LogIO Unit := do
    Lake.compileO object source args cc
    quiet.set ((← getLog).entries.all (·.level < .info))
  let some () ← compile.toBaseIO | throw <| IO.userError s!"could not compile {source}"
  let some entry := entry? | return
  -- A header that changes while the compiler runs changes the key.
  unless (← quiet.get) && (← find) == entry? do return
  -- A project in which the cache cannot be written still gets its library.
  discard <| (do
    let some dir := entry.parent | return
    IO.FS.createDirAll dir
    let part := entry.addExtension s!"{← IO.Process.getPID}.tmp"
    IO.FS.writeBinFile part (← IO.FS.readBinFile object)
    IO.FS.rename part entry : IO Unit).toBaseIO

/-- Whether the name is `<sha256>.o` or that of a part of it. -/
private def isObject (name : String) : Bool :=
  let hash := (name.take 64).toString
  hash.length == 64 && hash.all (fun c => c.isDigit || ('a' ≤ c && c ≤ 'f')) && (name.drop 64).startsWith ".o"

/-- Removes the objects that this process did not use. -/
private def ObjectCache.prune (cache : ObjectCache) : IO Unit := do
  unless ← cache.dir.isDir do return
  let used ← usedObjects.get
  for entry in ← cache.dir.readDir do
    if isObject entry.fileName && !used.contains entry.fileName then IO.FS.removeFile entry.path

/-- Compiles the sources with the flags of `compileCObjects`. -/
private def compileObjects (cache? : Option ObjectCache) (lean : LeanInstall) (cc scratch : FilePath)
    (sources : Array (FilePath × String × Bool)) (extra : Array String := #[]) : IO (Array FilePath) := do
  let flags := #["-I", lean.includeDir.toString] ++ lean.cFlags ++ #["-fPIC"] ++ extra
  let tasks ← sources.mapM fun (source, name, publicSymbols) => do
    let object := scratch / s!"{name}.o"
    let args := if publicSymbols then flags.push "-fvisibility=default" else flags
    IO.asTask (prio := .dedicated) do
      compileObject cache? cc scratch source object args
      return object
  tasks.mapM fun task => IO.ofExcept task.get

/-- Writes the libraries of the project to `stage`. With `verified`, the library `libleanfran_spec.a` has the Lean
    code of the specs that the functions of `functions` replace in `libleanfran.a`. -/
unsafe def buildProject (generatorVersion : String) (root dir : FilePath) (blocks : Array Block) (models : Models)
    (functions : Array ModelFunction) (verified : Bool) (scratch stage out : FilePath)
    (lake : Array String → ExceptT Leanfran.Embed.Failure IO Unit) :
    ExceptT Leanfran.Embed.Failure IO (Std.HashMap String (Array Export) × Array Desc) := do
  let ws ← content (loadWorkspace dir)
  let replacements ← readReplacements ws dir
  let mut exports : Std.HashMap String (Array Export) := {}
  let mut types : Array Desc := #[]
  let mut symbols : Std.HashSet String := .ofList ["leanfran_init", "lf_project_initialized"]
  let mut modules := #[]
  let mut sources := #[]
  let mut bridged := #[]
  IO.FS.createDirAll scratch
  IO.FS.createDirAll stage
  for block in blocks do
    let file ← Leanfran.Embed.display root block.file.toString
    let target := {moduleName := Block.moduleName block.name, cPrefix := block.name : Target}
    let generated ← content <| (generate generatorVersion ws target scratch #[] true models.types).adapt
      (s!"{file}:{block.line}:1: error: {·}")
    for skipped in generated.skipped do Leanfran.Cli.Exit.message skipped.text
    exports := exports.insert block.name generated.exports
    types := types ++ generated.descs
    for name in generated.names do
      if symbols.contains name then
        throw (Leanfran.Embed.Diagnostics.failure 254 s!"{file}:{block.line}:1: error: C name collision: {name}")
      symbols := symbols.insert name
    let header := s!"{block.name}.h"
    let text ← IO.FS.readFile (scratch / header)
    IO.FS.writeFile (stage / header) text
    let scratchHeader := models.headers.foldl (init := text) fun text (header, file) =>
      text.replace s!"#include \"{header}\"" s!"#include \"{file}\""
    IO.FS.writeFile (scratch / header) scratchHeader
    let exportFile := exportPath target dir
    IO.FS.createDirAll exportFile.parent.get!
    discard <| Leanfran.Embed.writeChanged exportFile (← IO.FS.readFile (exportPath target scratch))
    modules := modules.push (exportModule target.moduleName.toName).toString
    let source := scratch / s!"{block.name}.c"
    sources := sources.push (source, s!"block_{block.name}", true)
    let bridges ← content (ExceptT.mk (pure (Csimp.bridges replacements generated.exports generated.descs functions (← IO.FS.readFile source))))
    if let some code := bridges then
      IO.FS.writeFile (scratch / s!"{block.name}_bridges.c") code
      bridged := bridged.push (scratch / s!"{block.name}_bridges.c", s!"block_{block.name}_bridges", true)
  let projectModule := "LeanfranProject"
  discard <| Leanfran.Embed.writeChanged (dir / s!"{projectModule}.lean") (imports modules)
  lake #["build", "--log-level=error", s!"+{projectModule}:olean"]
  -- The environment of the first load has the version and the prefix of Lean.
  let some ws ← (Lake.loadWorkspace {lakeEnv := ws.lakeEnv, wsDir := dir}).toBaseIO
    | throw (Leanfran.Embed.Diagnostics.failure 254 s!"could not load the Lake workspace in {dir}")
  let mod ← content (findModule ws {moduleName := projectModule, cPrefix := "leanfran"})
  let built ← content (moduleObjects ws mod (quiet := true))
  let objects ← content (replacedObjects ws built scratch replacements)
  let flags ← moduleLinkFlags ws mod
  let support := scratch / "leanfran.c"
  let init := scratch / "leanfran-init.c"
  let header := generatedC generatorVersion ++ supportHeader.replace "void lf_error_clear("
    "lf_status leanfran_init(lf_error *err);\nvoid lf_error_clear("
  IO.FS.writeFile (stage / "leanfran.h") header
  IO.FS.writeFile (scratch / "leanfran.h") header
  IO.FS.writeFile support supportSource
  IO.FS.writeFile init (emitProjectInitializer (Lean.mkModuleInitializationFunctionName mod.name mod.pkg.id?))
  let lean := ws.lakeEnv.lean
  let cc : FilePath := if lean.customCc then lean.cc else "cc"
  let cache? ← objectCache? (dir.parent.getD dir / "obj-cache") cc
  let compile := fun (sources : Array (FilePath × String × Bool)) => do
    match ← (compileObjects cache? lean cc scratch sources (#["-iquote", scratch.toString] ++ models.flags)).toBaseIO with
    | .ok wrappers => pure wrappers
    | .error error => throw (Leanfran.Embed.Failure.content (toString error))
  let replacing := sources.map fun source => (bridged.find? (·.2.1 == s!"{source.2.1}_bridges")).getD source
  let toCompile := if verified then sources ++ bridged else replacing
  let nativeTask ← IO.asTask (prio := .dedicated) do
    compileObjects cache? lean cc scratch #[(support, "support", true), (init, "init", true)]
  let compiled ← compile toCompile
  let native ← match nativeTask.get with
    | .ok objs => pure objs
    | .error error => throw (Leanfran.Embed.Failure.environment (toString error))
  let compiledByName : Std.HashMap String FilePath :=
    .ofList ((toCompile.zip compiled).toList.map fun ((_, name, _), obj) => (name, obj))
  let objectsFor := fun (entries : Array (FilePath × String × Bool)) =>
    entries.map fun (_, name, _) => compiledByName[name]!
  if let some cache := cache? then discard <| cache.prune.toBaseIO
  let archive := fun (name : String) (wrappers : Array FilePath) (objects : Array FilePath) => do
    let some () ← (Lake.compileStaticLib (scratch / name) (wrappers ++ native ++ objects) lean.ar).toBaseIO
      | throw (Leanfran.Embed.Failure.environment s!"could not create {name}")
    IO.FS.rename (scratch / name) (stage / name)
  archive "libleanfran.a" (objectsFor replacing) objects
  if verified then archive specLibrary (objectsFor sources) (built.map (·.2))
  writeLinkFiles generatorVersion stage "leanfran" "libleanfran.a" Leanfran.version flags.staticFlags out
  if verified then writeSpecLinkFiles generatorVersion stage Leanfran.version flags.staticFlags out
  return (exports, types)

def writeModelTest (generatorVersion : String) (root scratch stage out : FilePath) (config : Config) (blocks : Array Block)
    (models : Models) (verified : Array FilePath) (exports : Std.HashMap String (Array Export))
    (types : Array Desc) : IO Unit := do
  let functions ← discoverModels root config blocks verified models.source models.blocks scratch
  if functions.isEmpty then return
  let (source, files) := modelTest functions blocks exports types
  IO.FS.writeFile (stage / modelTestSource) (generatedC generatorVersion ++ source)
  IO.FS.writeFile (stage / "leanfran_model_test.h") (generatedC generatorVersion ++ modelTestSupport)
  let mk := stage / "leanfran.mk"
  IO.FS.writeFile mk ((← IO.FS.readFile mk) ++ modelTestMake out config (files.map (root / ·)))

/-- Makes the builds that include `leanfran.mk` or find the CMake package compare the Lean blocks with the generated files. -/
def writeCheck (generatorVersion : String) (root stage out : FilePath) (config : Config) (models : Models) (clang : Bool) :
    IO Unit := do
  let script := (out / Fresh.script).toString
  let files ← Leanfran.Embed.Batch.filesUnder stage
  IO.FS.writeFile (stage / Fresh.script) <|
    Fresh.checkScript generatorVersion root (← Fresh.sources root config models) clang (files.push Fresh.script)
  let make := fun (args : Array String) => (shellFlags args).replace "$" "$$" |>.replace "#" "\\#"
  let mk := stage / "leanfran.mk"
  let header :: lines := (← IO.FS.readFile mk).splitOn "\n" | return
  IO.FS.writeFile mk <| header ++ "\n" ++
    "ifndef LEANFRAN_CHECKED\nLEANFRAN_CHECKED := 1\n" ++
    "leanfran_goals := $(or $(MAKECMDGOALS),$(.DEFAULT_GOAL),all)\n" ++
    "ifneq ($(filter-out clean distclean mostlyclean maintainer-clean,$(leanfran_goals)),)\n" ++
    "leanfran_quote = '$(subst ','\\'',$(1))'\n" ++
    "ifneq ($(shell LEANFRAN_CLI=$(call leanfran_quote,$(LEANFRAN_CLI)) " ++
    s!"LEANFRAN_AUTO_SYNC=$(call leanfran_quote,$(LEANFRAN_AUTO_SYNC)) sh {make #[script]} && echo fresh),fresh)\n" ++
    "$(error the Lean blocks need sync)\nendif\nendif\n" ++
    s!"include {((((out / "leanfran.mk").toString.replace "\\" "\\\\").replace " " "\\ ").replace "$" "$$").replace "#" "\\#"}\n" ++
    "else\n" ++ "\n".intercalate lines ++ "endif\n"
  let cmake := stage / "leanfran-config.cmake"
  IO.FS.writeFile cmake <| (← IO.FS.readFile cmake) ++
    "if(NOT TARGET leanfran-check)\n" ++
    s!"  add_custom_target(leanfran-check COMMAND sh {cmakeQuote script} VERBATIM)\n" ++
    "  add_dependencies(leanfran::leanfran leanfran-check)\n" ++
    "  if(TARGET leanfran::spec)\n    add_dependencies(leanfran::spec leanfran-check)\n  endif()\nendif()\n"

end LeanC.Embed
