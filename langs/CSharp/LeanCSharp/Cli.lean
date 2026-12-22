import LeanCSharp
import Leanfran.Version

open Lean Leanfran

namespace LeanCSharp.Cli

def moduleGenerate : Module.Language Unit := {
  lang := "csharp"
  summary := "Generate C# functions from Lean IR."
  shape := {outputDir := true, path := false, namespaces := false, typeModules := false}
  read := fun _ _ => pure ()
  parse := fun _ => pure ()
  emit := fun _ => pure LeanCSharp.generate }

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
