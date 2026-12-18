import Lake
import Lake.Load.Workspace
import LeanC.Header
import LeanC.Check
import LeanC.Link
import LeanC.Schema
import Leanfran.Module.Summary

open Lean Lake System

namespace LeanC

structure Target where
  moduleName : String
  cPrefix : String
  jsonSupport : Bool := false
  deriving FromJson, ToJson

def validModule (name : String) : Bool :=
  (name.splitOn ".").all fun part =>
    part.toList.head?.any (fun c => c.isAlpha || c == '_') &&
      part.toList.all (fun c => c.isAlphanum || c == '_' || c == '\'')

def run (args : IO.Process.SpawnArgs) : IO String := do
  let output ← IO.Process.output args
  unless output.exitCode == 0 do
    IO.eprint (output.stdout ++ output.stderr)
    throw <| IO.userError s!"{args.cmd} exited with {output.exitCode}"
  unless output.stderr.isEmpty do IO.eprint output.stderr
  return output.stdout

private def environmentError (message : String) : IO α :=
  throw (IO.userError message)

private def runContent (args : IO.Process.SpawnArgs) : ExceptT String IO Unit := do
  let output ← IO.Process.output args
  unless output.exitCode == 0 do
    IO.eprint (output.stdout ++ output.stderr)
    throw s!"{args.cmd} exited with {output.exitCode}"
  unless output.stderr.isEmpty do IO.eprint output.stderr

private def runLake (ws : Workspace) (build : FetchM (Lake.Job α)) (target : String)
    (quiet : Bool := false) : ExceptT String IO α := do
  let config : BuildConfig := if quiet then {outLv := .error} else {}
  let .ok value ← (ws.runBuild build config).toBaseIO | throw s!"Lake could not build {target}"
  return value

def findSysroot (dir : FilePath) : IO FilePath := do
  if let some root ← IO.getEnv "LEAN_SYSROOT" then return ⟨root⟩
  return ⟨(← run {cmd := "lean", cwd := some dir, args := #["--print-prefix"]}).trimAscii.toString⟩

def loadWorkspace (dir : FilePath) : ExceptT String IO Workspace := do
  let sysroot ← findSysroot dir
  let lean ← Lake.LeanInstall.get sysroot
  let version ← run {cmd := lean.lean.toString, cwd := some dir, args := #["--version"]}
  let some actual := (version.splitOn "version ")[1]?.map (fun s => (s.splitOn ",").head!)
    | environmentError s!"could not read Lean version: {version.trimAscii}"
  unless actual == Lean.versionString do
    environmentError s!"the compiler was built with Lean {Lean.versionString}, found Lean {actual}"
  let lakeEnv ← ((Lake.Env.compute (Lake.LakeInstall.ofLean lean) lean (← Lake.findElanInstall?)).adapt IO.userError : IO _)
  let some ws ← (Lake.loadWorkspace {lakeEnv, wsDir := dir}).toBaseIO
    | throw s!"could not load the Lake workspace in {dir}"
  return ws

def findModule (ws : Workspace) (target : Target) : ExceptT String IO Lake.Module := do
  let some mod := ws.findModule? target.moduleName.toName
    | throw s!"Lake cannot find module '{target.moduleName}'"
  return mod

def exportPath (target : Target) (dir : FilePath) : FilePath :=
  Lean.modToFilePath dir (exportModule target.moduleName.toName) "lean"

structure Checks where
  allowSorry : Bool := false
  allowLeanImport : Bool := false

structure Generated where
  files : Array FilePath
  names : Array String
  exports : Array Export
  descs : Array Desc
  externs : Array String
  skipped : Array Leanfran.Module.Skipped

private def missingExterns (lean : LeanInstall) (externs : Std.HashSet String) :
    IO (Array String) := do
  if externs.isEmpty then return #[]
  let libs : Array FilePath := #["libleanrt.a", "libInit.a", "libStd.a"]
  let symbols ← run {cmd := "nm", args := #["-P", "-g"] ++ libs.map (lean.leanLibDir / · |>.toString)}
  let mut missing := externs
  for line in symbols.splitOn "\n" do
    match (line.split Char.isWhitespace |>.toStringList).filter (!·.isEmpty) with
    | symbol :: kind :: _ =>
      if kind.length == 1 && kind != "U" && kind != "w" && kind != "v" then
        let name := if Platform.isOSX then (symbol.drop 1).toString else symbol
        missing := missing.erase name
    | _ => pure ()
  let header ← IO.FS.readFile (lean.includeDir / "lean" / "lean.h")
  for line in header.splitOn "\n" do
    if line.startsWith "static inline " then
      let declaration := (line.splitOn "(").head!.trimAscii.toString
      if let some name := (declaration.splitOn " ").getLast? then
        missing := missing.erase ((name.dropWhile (· == '*')).toString)
  return missing.toArray.qsort (· < ·)

def selectExports (env : Environment) (moduleName : Name) (cPrefix : String)
    (roots : Array Name) (checks : Checks) (renames : Renames) (externalTypes : ExternalTypes) :
    ExceptT String IO (Array Export × Array Desc × Array Leanfran.Module.Skipped) := do
  if let some chain := leanImportChain env moduleName then
    let message := s!"Lean compiler import: {" -> ".intercalate (chain.map Name.toString)}"
    unless checks.allowLeanImport do throw s!"{message} (use --allow-lean-import to allow)"
  let names := if roots.isEmpty then defaultRoots env moduleName else roots
  let mut exports := #[]
  let mut descs := #[]
  let mut skipped := #[]
  for name in names.qsort Name.lt do
    let read : MetaM (Except String (Export × Array Desc)) := do
      try
        return .ok (← (readExport cPrefix renames name externalTypes).run descs)
      catch error =>
        return .error (← error.toMessageData.toString)
    let described ← ExceptT.lift <| read.run'.toIO' {fileName := "<C exports>", fileMap := default} {env}
    match described with
    | .error message =>
      if !roots.isEmpty || message.startsWith "C name collision:" || message.startsWith "C invariant:" then throw message
      let quoted := s!"'{name}' "
      let reason := if message.startsWith quoted then (message.drop quoted.length).toString else message
      skipped := skipped.push {name := name.toString, reason}
    | .ok (entry, types) =>
      exports := exports.push entry
      descs := types
  let mut claimed : Std.HashSet String := {}
  let reserved := [s!"{cPrefix}_init", s!"lf_{cPrefix}_initialize", s!"lf_{cPrefix}_nat_decimal",
    s!"lf_{cPrefix}_int_decimal", "init_error", "initialize_once"]
  let supportNames := ["LF_INLINE", "lf_error_clear", "lf_set_error", "lf_copy_string", "lf_copy_io_error",
    "lf_str_free", "lf_byte_array_free", "lf_byte_array_to_lean", "lf_byte_array_from_lean",
    "lf_float_array_free", "lf_float_array_to_lean", "lf_float_array_from_lean"]
  let integerNames := ["lf_nat_from_u64", "lf_nat_to_u64", "lf_nat_from_lean_u64",
    "lf_int_from_i64", "lf_int_to_i64", "lf_int_from_lean_i64"] ++
    ["lf_nat", "lf_int"].flatMap fun name =>
      ["free", "from_dec", "to_dec", "from_lean", "to_lean"].map fun suffix => s!"{name}_{suffix}"
  let typeNames := (descs.toList.flatMap fun d => d.names ++ d.deciderNames) ++
    (exportJsonApis cPrefix exports descs).toList.flatMap JsonApi.names ++
    (refTypes exports descs).flatMap (refNames cPrefix)
  let functionNames := exports.toList.flatMap fun e => [e.symbol, s!"lf_{e.symbol}", e.refSymbol false, e.refSymbol true]
  for name in reserved ++ supportNames ++ integerNames ++ typeNames ++ functionNames do
    if claimed.contains name then throw s!"C name collision: {name}"
    claimed := claimed.insert name
  return (exports, descs, skipped)

private def reachableRoots (exports : Array Export) (descs : Array Desc) : Array Name :=
  let deciders := descs.flatMap (fun d => d.ctors.flatMap (·.invariants.flatMap (·.dependencies)))
  (deciders.foldl (init := ({} : Std.HashSet Name)) (·.insert ·)).toArray.qsort Name.lt ++
    exports.map (·.name)

def checkSorry (env : Environment) (checks : Checks) (roots : Array Name) (suggestFlag : Bool := true) :
    ExceptT String IO Unit := do
  let sorryRoots ← roots.filterM (fun name => ExceptT.lift (usesSorry env name))
  if !sorryRoots.isEmpty then
    let names := ", ".intercalate (sorryRoots.toList.map fun name => s!"'{name}'")
    let message := s!"{names} depends on sorryAx"
    if checks.allowSorry then Leanfran.Cli.Exit.message s!"warning: {message}"
    else if suggestFlag then throw s!"{message} (use --allow-sorry to allow)"
    else throw message

def jsonSupportSource : String := include_str "../lean/LeanfranC/Json.lean"

def generateFiles (generatorVersion : String) (env : Environment) (lean : LeanInstall) (target : Target)
    (out : FilePath) (roots : Array Name) (checks : Checks := {}) (renames : Renames := {})
    (projectInit : Bool := false) (externalTypes : ExternalTypes := {}) : ExceptT String IO Generated := do
  let (exports, descs, skipped) ← selectExports env target.moduleName.toName target.cPrefix roots checks renames externalTypes
  let reachable := reachableRoots exports descs
  unless projectInit do checkSorry env checks reachable
  let calls ← foreignCalls env reachable
  let externs ← if projectInit then pure #[] else missingExterns lean calls.externs
  let implementations := calls.implementations.map fun pair => s!"{pair.1} -> {pair.2}"
  let apis := exportJsonApis target.cPrefix exports descs
  let mod := target.moduleName.toName
  let file := exportPath target out
  IO.FS.createDirAll file.parent.get!
  let mut files := #[file]
  IO.FS.writeFile file (generatedLean generatorVersion mod ++ emitExportModule mod target.cPrefix exports descs apis)
  let jsonSupport := !apis.isEmpty
  let report := fun (lines : Array String) => String.join (lines.toList.map (· ++ "\n"))
  let sources : Array (String × String) := #[
    (s!"{target.cPrefix}.h", emitHeader generatorVersion mod target.cPrefix exports descs apis),
    (s!"{target.cPrefix}.c", emitSource generatorVersion mod target.cPrefix exports descs apis projectInit),
    (s!"{target.cPrefix}.schema.json", emitSchema mod target.cPrefix descs exports),
    ("leanfran.h", generatedC generatorVersion ++ include_str "../support/leanfran.h"),
    ("leanfran.c", generatedC generatorVersion ++ include_str "../support/leanfran.c"),
    (s!"{target.cPrefix}.externs.txt", report externs),
    (s!"{target.cPrefix}.implemented-by.txt", report (implementations.qsort (· < ·)))] ++
    (if jsonSupport then #[("LeanfranC/Json.lean", generatedLean generatorVersion ++ jsonSupportSource)] else #[]) ++
    #[("leanfran.json", (toJson {target with jsonSupport}).compress ++ "\n")]
  if jsonSupport then IO.FS.createDirAll (out / "LeanfranC")
  for (path, text) in sources do
    IO.FS.writeFile (out / path) text
    files := files.push (out / path)
  let names := #[s!"{target.cPrefix}_init", s!"lf_{target.cPrefix}_nat_decimal",
    s!"lf_{target.cPrefix}_int_decimal"] ++ (descs.toList.flatMap fun d => d.names ++ d.deciderNames).toArray ++
    (apis.toList.flatMap JsonApi.names).toArray ++
    ((refTypes exports descs).flatMap (refNames target.cPrefix)).toArray ++
    exports.flatMap (fun entry => #[entry.symbol, s!"lf_{entry.symbol}", entry.refSymbol false, entry.refSymbol true])
  return {files, names, exports, descs, externs := calls.externs.toArray.qsort (· < ·), skipped}

unsafe def generate (generatorVersion : String) (ws : Workspace) (target : Target) (out : FilePath) (roots : Array Name)
    (projectInit : Bool) (externalTypes : ExternalTypes) : ExceptT String IO Generated := do
  let mod ← findModule ws target
  unless projectInit do discard <| runLake ws mod.olean.fetch target.moduleName false
  Lean.initSearchPath ws.lakeEnv.lean.sysroot ws.leanPath
  Lean.enableInitializersExecution
  let env ← Lean.importModules #[{module := mod.name}] {} (loadExts := true)
  generateFiles generatorVersion env ws.lakeEnv.lean target out roots (projectInit := projectInit) (externalTypes := externalTypes)

def moduleObjects (ws : Workspace) (mod : Lake.Module) (quiet : Bool := false) :
    ExceptT String IO (Array (Lake.Module × FilePath)) := do
  let imports ← runLake ws mod.transImports.fetch mod.name.toString quiet
  let modules := imports.push mod
  return modules.zip (← runLake ws (Lake.Job.collectArray <$> modules.mapM (·.oExport.fetch)) mod.name.toString quiet)

/-- The C files of Lean that the objects of `mods` are compiled from. -/
def moduleSources (ws : Workspace) (mods : Array Lake.Module) : ExceptT String IO (Array FilePath) :=
  runLake ws (Lake.Job.collectArray <$> mods.mapM (·.c.fetch)) "module sources" (quiet := true)

/-- Fresh Lake C facets for the module and its source dependencies, not a scan of the build tree. -/
def moduleCInputs (ws : Workspace) (mod : Lake.Module) : ExceptT String IO (Array FilePath) := do
  let imports ← runLake ws mod.transImports.fetch mod.name.toString (quiet := true)
  moduleSources ws (imports.push mod)

/-- The C file of Lean that the object of a module is compiled from. -/
def moduleSource (ws : Workspace) (mod : Lake.Module) : ExceptT String IO FilePath :=
  runLake ws mod.c.fetch mod.name.toString (quiet := true)

/-- Compiles `source` as Lake compiles the C file of `mod`. -/
def compileModule (ws : Workspace) (mod : Lake.Module) (source object : FilePath) : ExceptT String IO FilePath := do
  let lean := ws.lakeEnv.lean
  let args := #["-I", lean.includeDir.toString] ++ lean.ccFlags ++ mod.weakLeancArgs ++ mod.leancArgs ++ #["-DLEAN_EXPORTING"]
  let some () ← (Lake.compileO object source args lean.cc).toBaseIO | throw s!"could not compile {source}"
  return object

def moduleLinkFlags (ws : Workspace) (mod : Lake.Module) : IO LinkFlags := do
  let lean := ws.lakeEnv.lean
  Lean.initSearchPath lean.sysroot ws.leanPath
  let env ← Lean.importModules #[{module := mod.name}] {}
  let leanPrefix ← run {cmd := lean.lean.toString, args := #["--print-prefix"]}
  let ldflags ← run {cmd := lean.leanc.toString, args := #["--print-ldflags"]}
  IO.ofExcept <| linkFlags ⟨leanPrefix.trimAscii.toString⟩ ldflags
    (leanImportChain env mod.name).isSome (importsStd env mod.name)

private def cCompiler (lean : LeanInstall) : FilePath :=
  if lean.customCc then lean.cc else "cc"

def compileCObjects (lean : LeanInstall) (tmp : FilePath)
    (sources : Array (FilePath × String × Bool)) (extra : Array String := #[]) : IO (Array FilePath) := do
  let cFlags := #["-I", lean.includeDir.toString] ++ lean.cFlags ++ #["-fPIC"] ++ extra
  let tasks ← sources.mapM fun (source, name, publicSymbols) => do
    let obj := tmp / s!"{name}.o"
    let args := if publicSymbols then cFlags.push "-fvisibility=default" else cFlags
    IO.asTask (prio := .dedicated) do
      let some () ← (Lake.compileO obj source args (cCompiler lean)).toBaseIO
        | throw <| IO.userError s!"could not compile {source}"
      return obj
  tasks.mapM fun task => match task.get with
    | .ok obj => return obj
    | .error err => throw err

def build (generatorVersion : String) (dir out : FilePath) (shared : Bool := false) : ExceptT String IO Unit := do
  unless ← out.isDir do throw s!"not a directory: {out}"
  let out ← IO.FS.realPath out
  let path := out / "leanfran.json"
  unless ← path.pathExists do throw s!"{path} not found"
  let .ok (target : Target) := Json.parse (← IO.FS.readFile path) >>= fromJson?
    | throw s!"{path}: expected the moduleName, cPrefix, and jsonSupport that module generate writes"
  unless validPrefix target.cPrefix && validModule target.moduleName do
    throw s!"{path}: invalid prefix or module"
  let ws ← loadWorkspace dir
  let mod ← findModule ws target
  let objects := (← moduleObjects ws mod).map (·.2)
  let lean := ws.lakeEnv.lean
  let flags ← moduleLinkFlags ws mod
  let tmp ← IO.FS.createTempDir
  try
    let generated := tmp / "export.c"
    let mut envVars := ws.augmentedEnvVars
    let mut runtimeSources := #[]
    if target.jsonSupport then
      let dir := tmp / "LeanfranC"
      IO.FS.createDirAll dir
      let jsonC := tmp / "json.c"
      runContent {
        cmd := lean.lean.toString
        env := envVars
        args := #["-R", out.toString, "-o", (dir / "Json.olean").toString,
          "-c", jsonC.toString, (out / "LeanfranC" / "Json.lean").toString]}
      envVars := envVars.filter (·.1 != "LEAN_PATH") |>.push
        ("LEAN_PATH", some (SearchPath.toString (tmp :: ws.augmentedLeanPath)))
      runtimeSources := #[(jsonC, s!"leanfran_{target.cPrefix}_json", false)]
    runContent {
      cmd := lean.lean.toString
      env := envVars
      args := #["-R", out.toString, "-c", generated.toString, (exportPath target out).toString]}
    let native ← compileCObjects lean tmp (runtimeSources ++ #[
      (generated, s!"leanfran_{target.cPrefix}_export", false),
      (out / s!"{target.cPrefix}.c", s!"leanfran_{target.cPrefix}_wrapper", true),
      (out / "leanfran.c", s!"leanfran_{target.cPrefix}_support", true)])
    let file := if shared then sharedLibrary target.cPrefix else s!"lib{target.cPrefix}.a"
    let library := tmp / file
    if shared then
      let mode := if Platform.isOSX then
          #["-dynamiclib", s!"-Wl,-install_name,@rpath/{file}", "-Wl,-undefined,dynamic_lookup"]
        else #["-shared", s!"-Wl,-soname,{file}"]
      discard <| run {
        cmd := (cCompiler lean).toString
        args := mode ++ #["-o", library.toString] ++ (native ++ objects).map FilePath.toString ++
          flags.sharedFlags}
    else
      let some () ← (Lake.compileStaticLib library (native ++ objects) lean.ar).toBaseIO
        | environmentError s!"could not create {file}"
    let staging := out / s!".{file}.{← IO.Process.getPID}"
    try
      IO.FS.writeBinFile staging (← IO.FS.readBinFile library)
      IO.FS.rename staging (out / file)
      let dependencies := if shared then
          #[s!"-Wl,-rpath,{out}"] ++ flags.sharedFlags
        else flags.staticFlags
      writeLinkFiles generatorVersion out target.cPrefix file (toString mod.pkg.version) dependencies
    finally
      if ← staging.pathExists then IO.FS.removeFile staging
  finally
    IO.FS.removeDirAll tmp

end LeanC
