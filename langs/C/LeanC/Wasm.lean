import LeanC.Build
import Leanfran.Cli
import Leanfran.Module
import Leanfran.Version

open Lean System
open Leanfran.Cli

namespace LeanC.Wasm

private def version : String := "4.35.0"
private def wasmPrefix : String := "wasm_export"

private def support : Array (String × String) := #[
  ("lean_c.py", include_str "../support/wasm/lean_c.py"),
  ("runtime.py", include_str "../support/wasm/runtime.py"),
  ("link.py", include_str "../support/wasm/link.py"),
  ("bridge.c", include_str "../support/wasm/bridge.c"),
  ("engine.mjs", include_str "../support/wasm/engine.mjs"),
  ("leanfran.c", include_str "../support/leanfran.c"),
  ("leanfran.h", include_str "../support/leanfran.h")]

private def stdlibDecl (ws : Lake.Workspace) (env : Environment) (name : Name) : Bool :=
  (env.getModuleIdxFor? name).any fun idx =>
    let mod := env.allImportedModuleNames[idx.toNat]!
    (ws.findModule? mod).isNone && [`Init, `Std, `Lean].any (·.isPrefixOf mod)

private def checkRoot (env : Environment) (root : Name) : Except String Unit := do
  let badType := s!"'{root}' must be a safe definition of type String → String"
  let some info := env.find? root | throw s!"unknown declaration '{root}'"
  let .defnInfo info := info | throw badType
  let .safe := info.safety | throw badType
  let .forallE _ arg result .default := info.type.consumeMData | throw badType
  unless arg.consumeMData.isConstOf ``String && result.consumeMData.isConstOf ``String do
    throw badType

/-- Both the dispatch table and the JS names use the order of --roots.
    Private ABI names also allow functions with the same last component. -/
private def select (ws : Lake.Workspace) (env : Environment) (mod : Name)
    (roots : Array Name) (checks : Checks) : ExceptT String IO (Array Export) := do
  let mut renames : Renames := {}
  for root in roots, i in [:roots.size] do
    if let .error e := checkRoot env root then throw e
    renames := renames.insert root s!"entry_{i}"
  let (exports, _, _) ← selectExports env mod wasmPrefix roots checks renames {}
  checkSorry env checks roots (suggestFlag := false)
  if let .error e := foreignCalls env roots (stdlibDecl ws env) then throw e
  let byName := Std.HashMap.ofList (exports.toList.map fun e => (e.name, e))
  roots.mapM fun name => do
    let some entry := byName[name]? | throw s!"missing C export for '{name}'"
    return entry

private def writeBridge (tmp : FilePath) (exports : Array Export) (sources : Array FilePath) : IO Unit := do
  for (file, code) in support do IO.FS.writeFile (tmp / file) code
  let wrappers := String.join (exports.toList.map emitScalarWrapper)
  let table := String.intercalate ", " (exports.toList.map (·.symbol))
  IO.FS.writeFile (tmp / "exports.inc") (wrappers ++ "static const lfw_entry entries[] = {" ++ table ++ "};\n")
  let plan := Json.mkObj [
    ("sources", toJson (sources.map FilePath.toString)),
    ("exports", toJson (exports.map fun e => (e.name.toString, e.symbol)))]
  IO.FS.writeFile (tmp / "inputs.json") plan.compress

private unsafe def build (moduleName : String) (roots : Array Name) (out : FilePath) (checks : Checks) :
    ExceptT String IO Unit := do
  unless Lean.versionString == version do
    throw s!"Wasm requires Lean {version}; this compiler uses {Lean.versionString}"
  if ← out.pathExists then throw s!"output directory already exists: {out}"
  let ws ← loadWorkspace (← IO.currentDir)
  let target := {moduleName, cPrefix := wasmPrefix : Target}
  let mod ← findModule ws target
  let sources ← moduleCInputs ws mod
  Lean.initSearchPath ws.lakeEnv.lean.sysroot ws.leanPath
  Lean.enableInitializersExecution
  let env ← Lean.importModules #[{module := mod.name}] {} (loadExts := true)
  let exports ← select ws env mod.name roots checks
  let tmp ← IO.FS.createTempDir
  try
    let file := exportPath target tmp
    IO.FS.createDirAll file.parent.get!
    IO.FS.writeFile file (emitExportModule mod.name wasmPrefix exports #[] #[])
    let exportC := tmp / "export.c"
    discard <| LeanC.run {
      cmd := ws.lakeEnv.lean.lean.toString, env := ws.augmentedEnvVars
      args := #["-R", tmp.toString, "-c", exportC.toString, file.toString]}
    writeBridge tmp exports (sources.push exportC)
    let child ← IO.Process.spawn {
      cmd := "python3"
      args := #["-B", (tmp / "link.py").toString, out.toString, ws.lakeEnv.lean.includeDir.toString]}
    unless (← child.wait) == 0 do throw "Wasm build failed"
  finally
    IO.FS.removeDirAll tmp

private def parseRoots (values : Array String) : Except String (Array Name) := do
  let mut roots := #[]
  for value in values do
    if value.toList.any fun c => c == ',' || c.isWhitespace then
      throw "--roots expects space-separated Lean names"
    let some root := Leanfran.Module.leanName value | throw s!"invalid Lean name '{value}'"
    if roots.contains root then throw s!"duplicate root '{value}'"
    roots := roots.push root
  return roots

private unsafe def buildCommand : Leanfran.Cli.Command := {
  name := "build"
  summary := "Build a Wasm module from pure Lean String → String functions."
  options := #[
    {name := "--module-name", required := true, metavar := "<module>", description := "Lake module to build."},
    {name := "--roots", arity := .many, required := true, metavar := "<name> ...",
      description := "Public Lean definitions. The first is the default run function."},
    {name := "--output-dir", required := true, metavar := "<dir>", description := "New directory for engine.mjs and Wasm."},
    {name := "--allow-lean-import", arity := .flag, description := "Allow importing Lean; only pure code can run."}]
  run := fun parsed => do
    let moduleName := parsed.getD "--module-name" ""
    unless validModule moduleName do
      return ← Exit.usageError "leanfran --lang wasm build" s!"invalid module name '{moduleName}'"
    let roots ← match parseRoots (parsed.many "--roots") with
      | .ok roots => pure roots
      | .error message => return ← Exit.usageError "leanfran --lang wasm build" message
    match ← (build moduleName roots ⟨parsed.getD "--output-dir" ""⟩
        {allowLeanImport := parsed.flag "--allow-lean-import"}).run with
    | .ok () => return Exit.ok
    | .error error => Exit.fail Exit.content error }

unsafe def main (args : List String) : IO UInt32 := Exit.guard do
  if args == ["--version"] then
    IO.println Leanfran.versionLine
    return Exit.ok
  dispatch {
    name := "leanfran --lang wasm"
    synopsis := #["leanfran --lang wasm <command> [options]", "leanfran --lang wasm --version"]
    commands := #[buildCommand]
    notes := "Experimental Wasm build target of LeanC for Node and browser Workers."
  } args

end LeanC.Wasm
