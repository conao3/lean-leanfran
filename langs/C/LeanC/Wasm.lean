import LeanC.Cli

open Lean System
open Leanfran.Cli

namespace LeanC.Wasm

private def linker : String := include_str "../support/wasm/link.py"
private def bridge : String := include_str "../support/wasm/bridge.c"
private def engine : String := include_str "../support/wasm/engine.mjs"
private def version : String := "4.35.0"
private def wasmPrefix : String := "wasm_export"

private def stdlibDecl (ws : Lake.Workspace) (env : Environment) (name : Name) : Bool :=
  (env.getModuleIdxFor? name).any fun idx =>
    let mod := env.allImportedModuleNames[idx.toNat]!
    (ws.findModule? mod).isNone && [`Init, `Std, `Lean].any (·.isPrefixOf mod)

private def compileLean (ws : Lake.Workspace) (src out file : FilePath) (obj : Option FilePath := none)
    (search : Option FilePath := none) : IO Unit := do
  let mut env := ws.augmentedEnvVars
  if let some path := search then
    env := env.filter (·.1 != "LEAN_PATH") |>.push
      ("LEAN_PATH", some (SearchPath.toString (path :: ws.augmentedLeanPath)))
  let args := #["-R", src.toString, "-c", out.toString, file.toString]
  let args := match obj with
    | none => args
    | some path => #["-o", path.toString] ++ args
  discard <| LeanC.run {cmd := ws.lakeEnv.lean.lean.toString, env, args}

private unsafe def build (target : Target) (root : Name) (out : FilePath) (checks : Checks) :
    ExceptT String IO Unit := do
  unless Lean.versionString == version do
    throw s!"Wasm requires Lean {version}; this compiler uses {Lean.versionString}"
  let cwd ← IO.currentDir
  let ws ← loadWorkspace cwd
  let mod ← findModule ws target
  let sources ← moduleCInputs ws mod
  Lean.initSearchPath ws.lakeEnv.lean.sysroot ws.leanPath
  Lean.enableInitializersExecution
  let env ← Lean.importModules #[{module := mod.name}] {} (loadExts := true)
  let badType := s!"'{root}' must be a safe definition of type String → String"
  let some (.defnInfo info) := env.find? root | throw badType
  let .forallE _ arg result .default := info.type.consumeMData | throw badType
  let .safe := info.safety | throw badType
  unless arg.consumeMData.isConstOf ``String &&
      result.consumeMData.isConstOf ``String do
    throw badType
  match foreignCalls env #[root] (stdlibDecl ws env) with
  | .ok _ => pure ()
  | .error message => throw message
  let tmp ← IO.FS.createTempDir
  try
    let src := tmp / "api"
    let generated ← generateFiles Cli.generatorVersion env ws.lakeEnv.lean target src #[root] checks
    let #[entry] := generated.exports | throw "Wasm expected one C export"
    let json := src / "LeanfranC" / "Json.lean"
    let mut sources := sources
    if ← json.pathExists then
      let obj := tmp / "LeanfranC" / "Json.olean"
      IO.FS.createDirAll obj.parent.get!
      let c := tmp / "json.c"
      compileLean ws src c json (some obj)
      sources := sources.push c
    let exportC := tmp / "export.c"
    compileLean ws src exportC (exportPath target src) (search := some tmp)
    sources := sources.push exportC
    IO.FS.writeFile (tmp / "link.py") linker
    IO.FS.writeFile (tmp / "bridge.c") bridge
    IO.FS.writeFile (tmp / "engine.mjs") engine
    IO.FS.writeFile (tmp / "inputs.json") (Lean.toJson (sources.map FilePath.toString)).compress
    let init := Lean.mkModuleInitializationFunctionName (exportModule mod.name)
    let output ← IO.Process.output {
      cmd := "python3"
      args := #[(tmp / "link.py").toString, out.toString, src.toString, ws.lakeEnv.lean.includeDir.toString,
        entry.symbol, init] }
    unless output.stdout.isEmpty do IO.print output.stdout
    unless output.stderr.isEmpty do IO.eprint output.stderr
    unless output.exitCode == 0 do throw "Wasm build failed"
  finally
    IO.FS.removeDirAll tmp

private unsafe def buildCommand : Leanfran.Cli.Command := {
  name := "build"
  summary := "Build an experimental Wasm module from a pure Lean String → String definition."
  options := #[
    {name := "--module-name", required := true, metavar := "<module>", description := "Lake module to build."},
    {name := "--roots", required := true, metavar := "<name>", description := "Exactly one public Lean definition."},
    {name := "--output-dir", required := true, metavar := "<dir>", description := "New directory for engine.mjs and Wasm."},
    {name := "--allow-lean-import", arity := .flag, description := "Allow importing Lean; only pure code can run."}]
  run := fun parsed => do
    let moduleName := parsed.getD "--module-name" ""
    unless validModule moduleName do
      return ← Exit.usageError "leanfran --lang wasm build" s!"invalid module name '{moduleName}'"
    let rootText := parsed.getD "--roots" ""
    if rootText.isEmpty || (rootText.toList.any fun c => c == ',' || c.isWhitespace) then
      return ← Exit.usageError "leanfran --lang wasm build" "--roots requires exactly one Lean name"
    let some root := Leanfran.Module.leanName rootText
      | Exit.usageError "leanfran --lang wasm build" "--roots requires exactly one Lean name"
    let out := parsed.getD "--output-dir" ""
    if out.isEmpty then
      return ← Exit.usageError "leanfran --lang wasm build" "--output-dir must not be empty"
    match ← (build {moduleName, cPrefix := wasmPrefix} root ⟨out⟩
        {allowLeanImport := parsed.flag "--allow-lean-import"}).run with
    | .ok () => return Exit.ok
    | .error error => Exit.fail Exit.content error }

unsafe def main (args : List String) : IO UInt32 := do
  if args == ["--version"] then
    IO.println Leanfran.versionLine
    return Exit.ok
  dispatch {
    name := "leanfran --lang wasm"
    synopsis := #["leanfran --lang wasm <command> [options]", "leanfran --lang wasm --version"]
    commands := #[buildCommand]
    notes := "Wasm is an experimental build target of LeanC, not an embedding backend."
  } args

end LeanC.Wasm
