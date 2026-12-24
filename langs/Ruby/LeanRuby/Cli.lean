import LeanRuby
import LeanRuby.Embed
import Leanfran.Check
import Leanfran.Generate.Backend
import Leanfran.Version

open Lean Leanfran

namespace LeanRuby.Cli

def moduleGenerate : Module.Language LeanRuby.Options := {
  lang := "ruby"
  summary := "Generate a Ruby 3.4+ module with typed public functions and JSON codecs."
  shape := {outputDir := true}
  pathOption? := some {name := "--ruby-module", metavar := "<Module::Path>"
                       description := "Fully qualified Ruby module (required)."}
  jobOptions := #[
    {name := "--as", metavar := "<snake_case>"
     description := "Override the file stem and the last Ruby module component."},
    {name := "--hidden-roots", arity := .many, metavar := "<Name>"
     description := "Additional IR roots without public wrappers."}]
  keys := #["dependencies", "as", "hidden_roots", "block_hash", "block_requires"]
  read := fun _ fields => do
    let hidden ← (← fields.strings "hidden_roots").mapM (Module.optionName "hidden_roots")
    return {blockHash? := ← fields.string? "block_hash", blockRequires := ← fields.strings "block_requires"
            dependencies := ← fields.strings "dependencies", alias? := ← fields.string? "as", hidden}
  parse := fun args => do
    let hidden ← (args.many "--hidden-roots").mapM (Module.optionName "--hidden-roots")
    return {alias? := args.get? "--as", hidden}
  check := fun job => do
    let some path := job.path? | throw "--ruby-module is required"
    for name in #[path] ++ job.typeModules.map (·.target) do
      unless validPath name do throw s!"invalid Ruby module: {name}"
    if job.data.alias?.isSome && job.output?.any (fun o => o matches .file _) then
      throw "'--as' cannot be used with '--output-file'"
    if let some hash := job.data.blockHash? then
      unless hash.length == 64 && hash.all (fun c => c.isDigit || ('a' ≤ c && c ≤ 'f')) do
        throw "invalid Ruby block hash"
    for file in job.data.dependencies ++ job.data.alias?.toArray do
      unless validOutput file do throw s!"invalid Ruby output name: {file}"
  emit := fun _ => return LeanRuby.generate (← IO.mkRef {}) }

def policy : Check.Policy := {
  library := #[`LeanRubyLib], models := #[`LeanRubyModel], ok := #[``Except.ok]
  replaces := fun spec => do
    let env ← getEnv
    let some idx := env.getModuleIdxFor? spec | return false
    let mod := env.header.moduleNames[idx.toNat]!
    let api ← collectPublic mod mod #[] #[spec] "App"
    return api.functions.size == 1 && api.functions.all (!·.sig.effectful) && api.state.proofBodies.isEmpty }

/-- The constant of a module of a table. -/
private def target (e : Leanfran.Generate.Entry) (m : Leanfran.Generate.Module) : String :=
  s!"{e.path}::{capitalizeIdent m.output}"

def generateBackend : Leanfran.Generate.Backend := {
  lang := "ruby"
  pathPolicy := .required
  bindPolicy := .allowed
  allowTagKey := false
  caseInsensitiveOutput := true
  constant? := some { kind := "Ruby module", name := target }
  validateEntry := fun e => do
    unless validPath e.path do Leanfran.Config.failAt e.ref s!"invalid Ruby module: {e.path}"
    e.checkNames validOutput (s!"invalid Ruby output name: {·}")
    e.checkBindings validPath (s!"invalid Ruby module in 'bind': {·}")
  defaultOutput := fun module => snakeCase (componentString module)
  validateOutput := fun m => unless validOutput m.output do
    throw s!"invalid Ruby output name: {m.output}; supply a snake_case name with 'as'"
  outputOf := fun e m => .file (e.outDir / s!"{m.output}.rb")
  jobPath? := fun e m => some (target e m)
  jobFields := fun _ modules _ => [("dependencies", toJson (modules.map (·.output)))] }

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := #[Module.command moduleGenerate, Check.command "ruby" policy, Check.theoremsCommand "ruby" policy] ++
    Leanfran.Embed.commands (LeanRuby.Embed.backend generatorVersion) }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanRuby.Cli
