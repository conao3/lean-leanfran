import Leanfran.Cli.Spec
import Leanfran.Cli.Exit

namespace Leanfran.Cli

def Opt.synopsis (opt : Opt) : String :=
  let value := if opt.choices.isEmpty then opt.metavar else "|".intercalate opt.choices.toList
  match opt.arity with
  | .flag => opt.name
  | .one => s!"{opt.name} {value}"
  | .many => s!"{opt.name} {value} ..."

def Opt.usage (opt : Opt) : String :=
  let notes := (if opt.required then #["required"] else #[]) ++
    (opt.default?.map (s!"default: {·}")).toArray
  let notes := if notes.isEmpty then "" else s!" ({", ".intercalate notes.toList})"
  s!"  {opt.synopsis}{notes}\n      {opt.description}\n"

private def helpOpt : String := "  --help, -h\n      Print this help.\n"

private def titled (title body : String) : String :=
  if body.isEmpty then "" else s!"\n{title}:\n{body}"

private def paragraph (text : String) : String :=
  if text.isEmpty then "" else s!"\n{text}\n"

def commandUsage (place : String) (command : Command) : String :=
  s!"usage: {place} {command.name} [options]\n\n{command.summary}\n" ++
  titled "options" (String.join (command.options.toList.map Opt.usage) ++ helpOpt) ++
  paragraph command.details ++ s!"\n{Exit.codes}\n"

def programUsage (program : Program) : String :=
  let lines := match program.synopsis.toList with
    | [] => s!"usage: {program.name} <command> [options]\n"
    | first :: rest => s!"usage: {first}\n" ++ String.join (rest.map (s!"       {·}\n"))
  let commands := String.join (program.commands.toList.map fun c => s!"  {c.name}\n      {c.summary}\n")
  lines ++ titled "commands" commands ++ paragraph program.notes ++
  s!"\n`{program.name} <command> --help` prints the options of a command.\n\n{Exit.codes}\n"

end Leanfran.Cli
