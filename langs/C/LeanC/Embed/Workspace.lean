import LeanC.Build
import LeanC.Embed.Models
import LeanC.Embed.ModelTest
import Leanfran.Embed.Diagnostics
import Leanfran.Version

open Lean Lake System

namespace LeanC.Embed

private def supportHeader := include_str "../../support/leanfran.h"
private def supportSource := include_str "../../support/leanfran.c"

def outputFiles : Array String :=
  #["leanfran.h", "leanfran.pc", "leanfran.mk", "leanfran-config.cmake", "libleanfran.a"]

def imports (modules : Array String) : String :=
  String.join (modules.toList.map (fun name => s!"import {name}\n"))

private def content (action : ExceptT String IO α) : ExceptT Leanfran.Embed.Failure IO α :=
  action.adapt (Leanfran.Embed.Diagnostics.failure 254)

unsafe def buildProject (generatorVersion : String) (root dir : FilePath) (blocks : Array Block) (models : Models)
    (scratch stage out : FilePath) (lake : Array String → ExceptT Leanfran.Embed.Failure IO Unit) :
    ExceptT Leanfran.Embed.Failure IO (Std.HashMap String (Array Export) × Array Desc) := do
  let ws ← content (loadWorkspace dir)
  let mut exports : Std.HashMap String (Array Export) := {}
  let mut types : Array Desc := #[]
  let mut symbols : Std.HashSet String := .ofList ["leanfran_init", "lf_project_initialized"]
  let mut modules := #[]
  let mut sources := #[]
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
    sources := sources.push (scratch / s!"{block.name}.c", s!"block_{block.name}", true)
  let projectModule := "LeanfranProject"
  discard <| Leanfran.Embed.writeChanged (dir / s!"{projectModule}.lean") (imports modules)
  lake #["build", "--log-level=error", s!"+{projectModule}:olean"]
  let ws ← content (loadWorkspace dir)
  let mod ← content (findModule ws {moduleName := projectModule, cPrefix := "leanfran"})
  let objects ← content (moduleObjects ws mod (quiet := true))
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
  let wrappers ← match ← (compileCObjects lean scratch sources (#["-iquote", scratch.toString] ++ models.flags)).toBaseIO with
    | .ok wrappers => pure wrappers
    | .error error => throw (.content (toString error))
  let native ← compileCObjects lean scratch #[(support, "support", true), (init, "init", true)]
  let native := wrappers ++ native
  let archive := "libleanfran.a"
  let library := scratch / archive
  let some () ← (Lake.compileStaticLib library (native ++ objects) lean.ar).toBaseIO
    | throw (.environment s!"could not create {archive}")
  IO.FS.rename library (stage / archive)
  writeLinkFiles generatorVersion stage "leanfran" archive Leanfran.version flags.staticFlags out
  return (exports, types)

def writeModelTest (generatorVersion : String) (root scratch stage out : FilePath) (config : Config) (blocks : Array Block)
    (models : Models) (verified : Array FilePath) (exports : Std.HashMap String (Array Export))
    (types : Array Desc) : IO Unit := do
  let functions ← discoverModels root config blocks verified models.source scratch
  if functions.isEmpty then return
  let (source, files) := modelTest functions blocks exports types
  IO.FS.writeFile (stage / modelTestSource) (generatedC generatorVersion ++ source)
  IO.FS.writeFile (stage / "leanfran_model_test.h") (generatedC generatorVersion ++ modelTestSupport)
  let mk := stage / "leanfran.mk"
  IO.FS.writeFile mk ((← IO.FS.readFile mk) ++ modelTestMake out config (files.map (root / ·)))

end LeanC.Embed
