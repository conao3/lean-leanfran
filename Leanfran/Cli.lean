import Leanfran.Cli.Spec
import Leanfran.Cli.Parse
import Leanfran.Cli.Usage
import Leanfran.Cli.Exit

namespace Leanfran.Cli

def runCommand (place : String) (command : Command) (args : List String) : IO UInt32 := do
  if args.any isHelp then
    IO.print (commandUsage place command)
    return Exit.ok
  match parse command args with
  | .error message => Exit.usageError s!"{place} {command.name}" message
  | .ok parsed => Exit.guard (command.run parsed)

def dispatch (program : Program) (args : List String) : IO UInt32 := do
  let first :: _ := args
    | IO.eprint (programUsage program); return Exit.usage
  if isHelp first then
    IO.print (programUsage program)
    return Exit.ok
  match find? program.commands args with
  | some (command, rest) => runCommand program.name command rest
  | none =>
    let group := program.commands.any fun c => (c.name.splitOn " ").head? == some first
    let shown := if group then " ".intercalate (args.take 2) else first
    Exit.usageError program.name s!"unknown command '{shown}'"

end Leanfran.Cli
