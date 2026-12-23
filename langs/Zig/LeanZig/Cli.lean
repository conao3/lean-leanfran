import Lean
import Leanfran.Cli
import Leanfran.Version

open Lean Leanfran

namespace LeanZig.Cli

def generatorVersion : String := "1"

def program : Leanfran.Cli.Program := {
  name := "leanfran --lang zig"
  synopsis := #[
    "leanfran --lang zig <command> [options]",
    "leanfran --lang zig --version",
    "leanfran --lang zig --generator-version"]
  commands := #[]
}

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanZig.Cli
