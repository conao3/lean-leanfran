import LeanCpp
import Leanfran.Check
import Leanfran.Generate.Backend
import Leanfran.Version

open Lean Leanfran
open Leanfran.Module (Job Language)

namespace LeanCpp.Cli

def checkJob (job : Job LeanCpp.Options) : Except String Unit := do
  let some ns := job.path? | throw "--cpp-namespace is required"
  unless validNamespace ns do throw s!"invalid C++ namespace: {ns}"
  if !job.data.stem.isEmpty && !validIdentifier job.data.stem then
    throw s!"invalid C++ module name: {job.data.stem}"
  if let some block := job.data.block? then
    if block.source?.isSome && !validIdentifier block.name then throw s!"invalid Lean block name: {block.name}"
  for t in job.typeModules do
    unless validBinding t.target do
      throw s!"invalid C++ binding: {t.target}; expected <header>#<namespace>"

def moduleGenerate : Language LeanCpp.Options := {
  lang := "cpp"
  summary := "Generate C++20 header and source files for functions of a Lean module."
  shape := {outputDir := true, outputFile := false}
  target := "<namespace>"
  pathOption? := some {
    name := "--cpp-namespace", metavar := "<namespace>"
    description := "Fully qualified C++ namespace (required)." }
  jobOptions := #[
    {name := "--as", metavar := "<name>"
     description := "Output stem for <name>.hpp and <name>.cpp (default: last component in snake_case)."}]
  details := "--output-dir receives <name>.hpp and <name>.cpp.\n\n" ++
    "A --batch job has module, output_dir and path (the C++ namespace), and optionally roots, namespace,\n" ++
    "as, type_modules ({\"namespace\", \"target\"}) and type_group (jobs that share types)."
  keys := #["as", "block", "block_hash", "block_source", "specs", "hosts"]
  read := fun _ fields => do
    let source? ← fields.string? "block_source"
    let block? ← match ← fields.string? "block", ← fields.string? "block_hash" with
      | some name, some hash => pure (some {name, hash, source?})
      | none, none =>
        if source?.isSome then throw "'block_source' needs 'block' and 'block_hash'"
        pure none
      | _, _ => throw "'block' and 'block_hash' must be supplied together"
    let hosts ← ((← fields.object? "hosts").map (·.entries)).getD #[] |>.mapM fun (name, value) => do
      match fromJson? value with
      | .ok (host : LeanCpp.HostFunction) => pure (name, host)
      | .error message => throw s!"'hosts': '{name}': {message}"
    return {stem := (← fields.string? "as").getD "", block?, specs := ← fields.strings "specs", hosts}
  parse := fun parsed => pure {stem := parsed.getD "--as" ""}
  check := checkJob
  emit := fun _ => return generate }

/-- The Lean types that a C++ function has as `bool`, the types of `<cstdint>`, `std::size_t` and `std::ptrdiff_t`. -/
private def hostTypes : Array Name :=
  #[``Bool, ``Int8, ``Int16, ``Int32, ``Int64, ``ISize, ``UInt8, ``UInt16, ``UInt32, ``UInt64, ``USize]

/-- Whether a bridge can call a C++ function in place of `spec`. `Check.sameValues` compares the types. The compiled
    code of `spec` must take each parameter as a number: it can return a closure for the last ones. -/
private def replaces (spec : Name) : MetaM Bool := do
  let some decl := IR.findEnvDecl (← getEnv) spec | return false
  let live := decl.params.filter Emit.liveParam
  unless decl.resultType.isScalar && live.all (·.ty.isScalar) do return false
  Meta.forallTelescope (← getConstInfo spec).type fun params result => do
    let isHost := fun (type : Expr) => return (← Meta.whnfR type).constName?.any hostTypes.contains
    return !params.isEmpty && live.size == params.size && (← isHost result) && (← params.allM fun p => do isHost (← Meta.inferType p))

def policy : Check.Policy := {
  library := #[`LeanCppLib]
  models := #[`LeanCppModel]
  ok := #[``Except.ok]
  replaces }

/-- The namespace of a module of a table. -/
private def target (e : Leanfran.Generate.Entry) (m : Leanfran.Generate.Module) : String :=
  s!"{e.path}::{m.output}"

def generateBackend : Leanfran.Generate.Backend := {
  lang := "cpp"
  pathPolicy := .required
  bindPolicy := .allowed
  allowTagKey := false
  caseInsensitiveOutput := true
  constant? := some { kind := "C++ namespace", name := target }
  validateEntry := fun e => do
    unless validNamespace e.path do Leanfran.Config.failAt e.pathRef s!"invalid C++ namespace: {e.path}"
    e.checkNames validIdentifier (s!"invalid C++ module name: {·}")
    e.checkBindings validBinding (s!"invalid C++ binding: {·}")
  defaultOutput := outputName
  validateOutput := fun m => unless validIdentifier m.output do throw s!"invalid C++ module name: {m.output}"
  outputOf := fun e _ => .dir e.outDir
  ownedPaths := fun e modules =>
    modules.map (e.outDir / s!"{·.output}.hpp") ++ modules.map (e.outDir / s!"{·.output}.cpp")
  jobPath? := fun e m => some (target e m)
  jobFields := fun _ _ m => [("as", toJson m.output)] }

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := #[Module.command moduleGenerate, Check.command "cpp" policy, Check.theoremsCommand "cpp" policy] ++
    Leanfran.Embed.commands (LeanCpp.Embed.backend generatorVersion) }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanCpp.Cli
