import LeanCpp
import Leanfran.Check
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
  keys := #["as", "block", "block_hash", "block_source"]
  read := fun _ fields => do
    let source? ← fields.string? "block_source"
    let block? ← match ← fields.string? "block", ← fields.string? "block_hash" with
      | some name, some hash => pure (some {name, hash, source?})
      | none, none =>
        if source?.isSome then throw "'block_source' needs 'block' and 'block_hash'"
        pure none
      | _, _ => throw "'block' and 'block_hash' must be supplied together"
    return {stem := (← fields.string? "as").getD "", block?}
  parse := fun parsed => pure {stem := parsed.getD "--as" ""}
  check := checkJob
  emit := fun _ => return generate }

def policy : Check.Policy := {
  library := #[`LeanCppLib]
  models := #[`LeanCppModel]
  ok := #[``Except.ok]
  replaces := fun _ => return false }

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
