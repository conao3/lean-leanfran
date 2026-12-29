import Leanfran.Cli

open Leanfran.Cli

def sync : Command := {
  name := "sync", summary := "Sync.", run := fun _ => pure 0
  options := #[
    {name := "--dir", metavar := "<dir>", required := true, description := "The directory."},
    {name := "--verbose", arity := .flag, description := "Verbose."},
    {name := "--roots", arity := .many, metavar := "<Name>", description := "The roots."},
    {name := "--output", choices := #["json", "text"], default? := some "json", description := "The format."}]}

def failure (args : List String) : String :=
  match parse sync args with
  | .error message => message
  | .ok _ => ""

def parsed (args : List String) : Parsed :=
  match parse sync args with
  | .ok parsed => parsed
  | .error _ => {}

#guard failure ["--bogus"] == "unknown option '--bogus' for sync"
#guard failure ["--dir"] == "missing value for '--dir'"
#guard failure ["--dir", "--verbose"] == "missing value for '--dir'"
#guard failure ["--dir", ""] == "missing value for '--dir'"
#guard failure ["--dir", "a", "--dir", "b"] == "duplicate option '--dir'"
#guard failure ["--verbose", "--verbose", "--dir", "a"] == "duplicate option '--verbose'"
#guard failure ["--verbose"] == "--dir is required"
#guard failure ["--dir", "a", "--output", "xml"] == "expected '--output json|text', got '--output xml'"
#guard failure ["--dir", "a", "--roots"] == "missing value for '--roots'"
#guard failure ["--dir", "a", "extra"] == "unknown option 'extra' for sync"

#guard (parsed ["--verbose", "--dir", "a"]).flag "--verbose"
#guard !(parsed ["--dir", "a"]).flag "--verbose"
#guard (parsed ["--dir", "a"]).get? "--dir" == some "a"
#guard (parsed ["--dir", "a"]).get? "--output" == some "json"
#guard (parsed ["--output", "text", "--dir", "a"]).get? "--output" == some "text"
#guard (parsed ["--roots", "A", "B", "--dir", "a"]).many "--roots" == #["A", "B"]
#guard (parsed ["--dir", "a"]).many "--roots" == #[]

def named (name : String) : Command := {name, summary := "", run := fun _ => pure 0}

def commands : Array Command := #[named "status", named "module generate", named "module"]

def found (args : List String) : Option (String × List String) :=
  (find? commands args).map fun (command, rest) => (command.name, rest)

#guard found ["module", "generate", "--batch", "b"] == some ("module generate", ["--batch", "b"])
#guard found ["module", "--x"] == some ("module", ["--x"])
#guard found ["status"] == some ("status", [])
#guard found ["obligations", "check"] == none
#guard found [] == none

#guard (commandUsage "leanfran --lang go" sync).startsWith "usage: leanfran --lang go sync [options]\n\nSync.\n"
#guard ((commandUsage "leanfran --lang go" sync).splitOn "  --dir <dir> (required)\n").length == 2
#guard ((commandUsage "leanfran --lang go" sync).splitOn "  --output json|text (default: json)\n").length == 2
#guard ((commandUsage "leanfran --lang go" sync).splitOn "  --roots <Name> ...\n").length == 2
#guard (commandUsage "leanfran --lang go" sync).endsWith s!"\n{Exit.codes}\n"
#guard (programUsage {name := "leanfran", synopsis := #["leanfran <command>"], commands}).startsWith
  "usage: leanfran <command>\n\ncommands:\n  status\n"

#guard failure ["--dri"] == "unknown option '--dri' for sync; did you mean '--dir'?"
#guard failure ["--outptu"] == "unknown option '--outptu' for sync; did you mean '--output'?"
#guard failure ["--outpt"] == "unknown option '--outpt' for sync; did you mean '--output'?"
#guard failure ["--root"] == "unknown option '--root' for sync"
#guard Id.run do
  let cmd := { sync with options := sync.options.push {name := "--dig", description := ""} }
  let .error msg := parse cmd ["--dit"] | return false
  return msg == "unknown option '--dit' for sync"
