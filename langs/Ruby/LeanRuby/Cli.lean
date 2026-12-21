import LeanRuby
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
  keys := #["dependencies", "as", "hidden_roots"]
  read := fun _ fields => do
    let hidden ← (← fields.strings "hidden_roots").mapM (Module.optionName "hidden_roots")
    return {dependencies := ← fields.strings "dependencies", alias? := ← fields.string? "as", hidden}
  parse := fun args => do
    let hidden ← (args.many "--hidden-roots").mapM (Module.optionName "--hidden-roots")
    return {alias? := args.get? "--as", hidden}
  check := fun job => do
    let some path := job.path? | throw "--ruby-module is required"
    for name in #[path] ++ job.typeModules.map (·.target) do
      unless validPath name do throw s!"invalid Ruby module: {name}"
    if job.data.alias?.isSome && job.output?.any (fun o => o matches .file _) then
      throw "'--as' cannot be used with '--output-file'"
    for file in job.data.dependencies ++ job.data.alias?.toArray do
      unless validOutput file do throw s!"invalid Ruby output name: {file}"
  emit := fun _ => return LeanRuby.generate (← IO.mkRef {}) }

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := #[Module.command moduleGenerate] }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanRuby.Cli
