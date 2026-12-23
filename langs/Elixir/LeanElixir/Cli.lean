import LeanElixir
import Leanfran.Check
import Leanfran.Version

open Lean Leanfran

namespace LeanElixir.Cli

def moduleGenerate : Module.Language LeanElixir.Options := {
  lang := "elixir"
  summary := "Generate an Elixir 1.18+ module with typed public functions and JSON codecs."
  shape := {outputDir := true}
  pathOption? := some {name := "--elixir-module", metavar := "<Module.Path>"
                       description := "Fully qualified Elixir module (required)."}
  jobOptions := #[
    {name := "--as", metavar := "<snake_case>"
     description := "Override the file stem and the last Elixir module component."},
    {name := "--hidden-roots", arity := .many, metavar := "<Name>"
     description := "Additional IR roots without public functions."}]
  keys := #["as", "hidden_roots", "block_hash"]
  read := fun _ fields => do
    let hidden ← (← fields.strings "hidden_roots").mapM (Module.optionName "hidden_roots")
    return {blockHash? := ← fields.string? "block_hash", alias? := ← fields.string? "as", hidden}
  parse := fun args => do
    let hidden ← (args.many "--hidden-roots").mapM (Module.optionName "--hidden-roots")
    return {alias? := args.get? "--as", hidden}
  check := fun job => do
    let some path := job.path? | throw "--elixir-module is required"
    for name in #[path] ++ job.typeModules.map (·.target) do
      unless validPath name do throw s!"invalid Elixir module: {name}"
    if job.data.alias?.isSome && job.output?.any (fun o => o matches .file _) then
      throw "'--as' cannot be used with '--output-file'"
    if let some hash := job.data.blockHash? then
      unless hash.length == 64 && hash.all (fun c => c.isDigit || ('a' ≤ c && c ≤ 'f')) do
        throw "invalid Elixir block hash"
    if let some stem := job.data.alias? then
      unless validOutput stem do throw s!"invalid Elixir output name: {stem}"
  emit := fun _ => return LeanElixir.generate (← IO.mkRef {}) }

/-- A function of Elixir can replace a pure definition with IR whose types all have public values and no
    condition that Lean decides. -/
def policy : Check.Policy := {
  library := #[`LeanElixirLib], models := #[`LeanElixirModel], ok := #[``Except.ok]
  replaces := fun spec => do
    let env ← getEnv
    let some module := (env.getModuleIdxFor? spec).map (env.header.moduleNames[·.toNat]!) | return false
    let some (.fdecl ..) := IR.findEnvDecl env spec | return false
    let api ← collectPublic module module #[] #[spec] "App"
    return api.functions.size == 1 && api.functions.all (!·.sig.effectful) && api.state.proofBodies.isEmpty }

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := #[Module.command moduleGenerate, Check.command "elixir" policy, Check.theoremsCommand "elixir" policy] ++
    Leanfran.Embed.commands (LeanElixir.Embed.backend generatorVersion) }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanElixir.Cli
