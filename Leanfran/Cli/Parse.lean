import Leanfran.Cli.Spec

namespace Leanfran.Cli

private def isValue (arg : String) : Bool :=
  !arg.isEmpty && !arg.startsWith "--"

def isHelp (arg : String) : Bool :=
  arg == "--help" || arg == "-h"

/-- A single insertion, deletion, substitution or adjacent transposition.
    Singular and plural options can have distinct meanings. -/
private def nearOption (key option : String) : Bool :=
  key.startsWith "--" && key.length ≥ 4 && option.startsWith "--" &&
    key != option ++ "s" && option != key ++ "s" && go key.toList option.toList
where
  go : List Char → List Char → Bool
    | a :: xs, b :: ys =>
      if a == b then go xs ys
      else xs == ys || xs == b :: ys || a :: xs == ys ||
        (xs.head? == some b && ys.head? == some a && xs.tail == ys.tail)
    | [], [_] | [_], [] => true
    | _, _ => false

private def suggestion (command : Command) (key : String) : String :=
  match command.options.filter (fun opt => nearOption key opt.name) with
  | #[opt] => s!"; did you mean '{opt.name}'?"
  | _ => ""

def parse (command : Command) (args : List String) : Except String Parsed := do
  let mut values : Array (String × Array String) := #[]
  let mut rest := args
  while let key :: tail := rest do
    let some opt := command.options.find? (·.name == key)
      | throw s!"unknown option '{key}' for {command.name}{suggestion command key}"
    if values.any (·.1 == key) then throw s!"duplicate option '{key}'"
    match opt.arity with
    | .flag =>
      values := values.push (key, #[])
      rest := tail
    | .one =>
      let value :: tail := tail | throw s!"missing value for '{key}'"
      unless isValue value do throw s!"missing value for '{key}'"
      unless opt.choices.isEmpty || opt.choices.contains value do
        throw s!"expected '{key} {"|".intercalate opt.choices.toList}', got '{key} {value}'"
      values := values.push (key, #[value])
      rest := tail
    | .many =>
      let items := tail.takeWhile isValue
      if items.isEmpty then throw s!"missing value for '{key}'"
      values := values.push (key, items.toArray)
      rest := tail.drop items.length
  for opt in command.options do
    unless values.any (·.1 == opt.name) do
      if opt.required then throw s!"{opt.name} is required"
      if let some value := opt.default? then values := values.push (opt.name, #[value])
  return {values}

def find? (commands : Array Command) (args : List String) : Option (Command × List String) :=
  let found := commands.filterMap fun command =>
    let words := command.name.splitOn " "
    if args.take words.length == words then some (command, args.drop words.length) else none
  found.foldl (init := none) fun best (command, rest) =>
    match best with
    | some (b, _) => if (b.name.splitOn " ").length ≥ (command.name.splitOn " ").length then best else some (command, rest)
    | none => some (command, rest)

end Leanfran.Cli
