import LeanCSharp
import Leanfran.Version

open Lean Leanfran

namespace LeanCSharp.Cli

def moduleGenerate : Module.Language LeanCSharp.Options := {
  lang := "csharp"
  summary := "Generate a C# class with typed public functions and JSON codecs."
  shape := {outputDir := true}
  pathOption? := some {name := "--csharp-namespace", metavar := "<Namespace>"
                       description := "C# namespace of the class (default: the global namespace)."}
  jobOptions := #[
    {name := "--as", metavar := "<Class>"
     description := "Name of the class and its file (default: last component of the module in PascalCase)."},
    {name := "--hidden-roots", arity := .many, metavar := "<Name>"
     description := "Additional IR roots without public functions."}]
  keys := #["as", "hidden_roots"]
  read := fun _ fields => do
    let hidden ← (← fields.strings "hidden_roots").mapM (Module.optionName "hidden_roots")
    return {alias? := ← fields.string? "as", hidden}
  parse := fun args => do
    let hidden ← (args.many "--hidden-roots").mapM (Module.optionName "--hidden-roots")
    return {alias? := args.get? "--as", hidden}
  check := fun job => do
    discard <| className job.path? (job.data.alias?.getD (outputName job.module))
    for t in job.typeModules do
      unless validBinding t.target do throw s!"invalid C# binding: {t.target}"
  emit := fun _ => return LeanCSharp.generate (← IO.mkRef {}) }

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

end LeanCSharp.Cli
