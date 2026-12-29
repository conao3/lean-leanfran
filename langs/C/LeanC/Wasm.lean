import LeanC.Build
import Leanfran.Cli
import Leanfran.Module
import Leanfran.Version

open Lean System
open Leanfran.Cli

namespace LeanC.Wasm

-- Wasm bindings have their own format. The native C API is unchanged.
private def generatorVersion : String := "3"
private def version : String := "4.37.1"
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

-- Wasm has a closed set of primitive types and allows pure Unit results,
-- which the native C export selector rejects. Keep the shared wrapper ABI.
private def primitive (root : Name) (type : Expr) : MetaM CType := do
  let reduced ← Meta.whnf type
  let some ty := reduced.constName?.bind CType.ofName
    | throwError "'{root}' has an unsupported Wasm type: {type}"
  return ty

private def readRoot (env : Environment) (root : Name) (index : Nat) : MetaM Export := do
  let some info := env.find? root | throwError "unknown declaration '{root}'"
  if root.isInternalDetail || isPrivateName root then throwError "'{root}' is not public"
  let .defnInfo info := info | throwError "'{root}' must be a safe definition"
  let .safe := info.safety | throwError "'{root}' must be a safe definition"
  let mut type := info.type.consumeMData
  let mut args := #[]
  while let .forallE _ domain body binder := type do
    unless binder == .default do throwError "'{root}' requires explicit parameters"
    if body.hasLooseBVars then throwError "'{root}' has a dependent Wasm signature"
    let ty ← primitive root domain
    if ty == .unit then throwError "'{root}' has an unsupported Wasm type: Unit parameter"
    args := args.push ty
    type := body.consumeMData
  let io := type.isAppOfArity `IO 1
  let result ← primitive root (if io then type.appArg! else type)
  if io && result != .unit then
    throwError "'{root}' must return a pure Wasm value or IO Unit"
  return {
    name := root, symbol := s!"{wasmPrefix}_entry_{index}", args, result, io,
    argTypes := args.map CType.leanName, resultType := result.leanName}

/-- Both the dispatch table and the JS names use the order of --roots.
    Private ABI names also allow functions with the same last component. -/
private def select (ws : Lake.Workspace) (env : Environment) (mod : Name)
    (roots : Array Name) (checks : Checks) : ExceptT String IO (Array Export) := do
  if let some chain := leanImportChain env mod then
    unless checks.allowLeanImport do
      throw s!"Lean compiler import: {" -> ".intercalate (chain.map Name.toString)} (use --allow-lean-import to allow)"
  let mut exports := #[]
  for root in roots, i in [:roots.size] do
    let read : MetaM (Except String Export) := do
      try
        return .ok (← readRoot env root i)
      catch error =>
        return .error (← error.toMessageData.toString)
    let entry ← ExceptT.lift <| read.run'.toIO'
      {fileName := "<Wasm exports>", fileMap := default} {env}
    match entry with
    | .ok entry => exports := exports.push entry
    | .error e => throw e
  checkSorry env checks roots (suggestFlag := false)
  if let .error e := foreignCalls env roots (stdlibDecl ws env) then throw e
  return exports

/-- Pass the same validated C values as a native client of the generated API.
    Each call owns one result slot followed by its input slots. -/
private def emitDispatch (exports : Array Export) : String := Id.run do
  let mut calls := ""
  let mut drops := ""
  for entry in exports, i in [:exports.size] do
    let args := entry.args.toList.zipIdx.map fun (ty, j) =>
      let addr := if ty.byPointer then "&" else ""
      s!"{addr}v[{j+1}].v{ty.leanName}"
    let out := s!"&v[0].v{entry.result.leanName}"
    let outputs := if entry.result == .unit then ["err"] else [out, "err"]
    let params := String.intercalate ", " (args ++ outputs)
    calls := calls ++ s!"case {i}: return {entry.symbol}({params});\n"
    if entry.result.ownsMemory then
      drops := drops ++ s!"case {i}: {entry.result.free out}break;\n"
  let fields := (apiTypes exports).toList.map fun ty => s!"    {ty.cName} v{ty.leanName};\n"
  return "typedef union {\n    uint64_t reserved[2];\n" ++ String.join fields ++
    "} lfw_value;\n" ++
    "static lf_status dispatch(size_t index, lfw_value *v, lf_error *err) {\nswitch (index) {\n" ++
    calls ++ "default: return lf_set_error(err, LF_INVALID, \"Unknown Lean export\");\n}\n}\n" ++
    "static void drop_output(size_t index, lfw_value *v) {\nswitch (index) {\n" ++
    drops ++ "default: break;\n}\n}\n"

private def writeBridge (mod : Name) (tmp : FilePath) (exports : Array Export) (sources : Array FilePath) : IO Unit := do
  for (file, code) in support do IO.FS.writeFile (tmp / file) code
  let wrappers := String.join (exports.toList.map (emitWrapper wasmPrefix))
  IO.FS.writeFile (tmp / "exports.inc") (emitMarshalSupport wasmPrefix ++ wrappers ++ emitDispatch exports)
  let header : Leanfran.Header := {lang := "wasm", generator := generatorVersion, module? := some mod.toString}
  let plan := Json.mkObj [
    ("header", toJson header.text),
    ("sources", toJson (sources.map FilePath.toString)),
    ("exports", toJson (exports.map fun e =>
      Json.arr #[toJson e.name.toString, toJson e.symbol, toJson (e.args.map CType.leanName), toJson e.result.leanName]))]
  IO.FS.writeFile (tmp / "inputs.json") plan.compress

private partial def trimTrailingSlash (raw : String) : String :=
  if raw.length > 1 && raw.endsWith "/" then trimTrailingSlash (raw.dropEnd 1).toString else raw

private unsafe def build (moduleName : String) (roots : Array Name) (out : FilePath) (checks : Checks) :
    ExceptT String IO Unit := do
  unless Lean.versionString == version do
    throw s!"Wasm requires Lean {version}; this compiler uses {Lean.versionString}"
  let out : FilePath := ⟨trimTrailingSlash out.toString⟩
  if out.toString.isEmpty then throw "output directory is empty"
  let ws ← loadWorkspace (← IO.currentDir)
  let target := {moduleName, cPrefix := wasmPrefix : Target}
  let mod ← findModule ws target
  let sources ← moduleCInputs ws mod
  Lean.initSearchPath ws.lakeEnv.lean.sysroot ws.leanPath
  Lean.enableInitializersExecution
  let env ← Lean.importModules #[{module := mod.name}] {} (loadExts := true)
  let exports ← select ws env mod.name roots checks
  -- Use the destination filesystem even when a build sandbox hides the host TMPDIR.
  let parent := out.parent.getD "."
  unless ← parent.isDir do throw s!"output parent is not a directory: {parent}"
  let parent ← IO.FS.realPath parent
  let tmp := parent / s!".leanfran-export-{← IO.rand 0 (2^64 - 1)}"
  IO.FS.createDir tmp
  try
    let file := exportPath target tmp
    IO.FS.createDirAll file.parent.get!
    IO.FS.writeFile file (emitExportModule mod.name wasmPrefix exports #[] #[])
    let exportC := tmp / "export.c"
    discard <| LeanC.run {
      cmd := ws.lakeEnv.lean.lean.toString, env := ws.augmentedEnvVars
      args := #["-R", tmp.toString, "-c", exportC.toString, file.toString]}
    writeBridge mod.name tmp exports (sources.push exportC)
    let child ← IO.Process.spawn {
      env := #[("TMPDIR", some tmp.toString)]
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
  summary := "Build a Wasm module from Lean definitions with supported Wasm signatures."
  options := #[
    {name := "--module-name", required := true, metavar := "<module>", description := "Lake module to build."},
    {name := "--roots", arity := .many, required := true, metavar := "<name>",
      description := "Public Lean definitions returning pure values or IO Unit. The first is engine.run."},
    {name := "--output-dir", required := true, metavar := "<dir>", description := "New or generated Wasm output directory."},
    {name := "--allow-lean-import", arity := .flag, description := "Allow importing Lean at build time."}]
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
  if args == ["--generator-version"] then
    IO.println generatorVersion
    return Exit.ok
  if args == ["--version"] then
    IO.println Leanfran.versionLine
    return Exit.ok
  dispatch {
    name := "leanfran --lang wasm"
    synopsis := #["leanfran --lang wasm <command> [options]", "leanfran --lang wasm --version", "leanfran --lang wasm --generator-version"]
    commands := #[buildCommand]
    notes := "Build Wasm for Node, browsers and module Workers. See docs/wasm-guide.md for supported types."
  } args

end LeanC.Wasm
