import LeanCSharp
import LeanCSharp.Embed
import Leanfran.Check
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
  keys := #["as", "hidden_roots", "block", "block_hash", "block_output"]
  read := fun _ fields => do
    let hidden ← (← fields.strings "hidden_roots").mapM (Module.optionName "hidden_roots")
    let embed? ← match ← fields.string? "block" with
      | none => pure none
      | some block => pure (some {block, hash := ← fields.string "block_hash", output := ← fields.string "block_output"})
    return {alias? := ← fields.string? "as", hidden, embed?}
  parse := fun args => do
    let hidden ← (args.many "--hidden-roots").mapM (Module.optionName "--hidden-roots")
    return {alias? := args.get? "--as", hidden}
  check := fun job => do
    discard <| className job.path? (job.data.alias?.getD (outputName job.module))
    for t in job.typeModules do
      unless validBinding t.target do throw s!"invalid C# binding: {t.target}"
  emit := fun _ => return LeanCSharp.generate (← IO.mkRef {}) }

/-- `translate` has no functions yet, so no generated code calls one. -/
def policy : Check.Policy := {
  library := #[`LeanCSharpLib], models := #[`LeanCSharpModel], ok := #[``Except.ok]
  replaces := fun _ => pure false }

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := #[Module.command moduleGenerate,
    Check.command "csharp" policy, Check.theoremsCommand "csharp" policy] ++
    Leanfran.Embed.commands (LeanCSharp.Embed.backend generatorVersion) }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanCSharp.Cli
