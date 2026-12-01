import Lean

/-! The Go functions that generated code calls instead of specs, as the externs of the csimp modules name them. -/

open Lean

namespace LeanGo

/-- A Go type of a function: `go` is the type that the generated code has for the Lean type, with `@<Lean name>` for
    a type with a name, and `host` the one that the function has instead of it. -/
inductive HostType where
  | slice (item : HostType)
  | leaf (go : String) (host : Option String)
  deriving Inhabited

structure Host where
  path : String
  name : String
  params : Array HostType
  results : Array HostType
  fails : Bool
  deriving Inhabited

def Host.id (h : Host) : String := s!"{h.path}#{h.name}"

partial def HostType.parse (text : String) : HostType :=
  match text.dropPrefix? "[]" with
  | some item => .slice (parse item.toString)
  | none => match text.splitOn "=" with
    | [go, host] => .leaf go (some host)
    | _ => .leaf text none

partial def HostType.text : HostType → String
  | .slice item => "[]" ++ item.text
  | .leaf go _ => go

/-- The types that the generated code has for the Lean types of a function. -/
def signatureText (params results : Array String) : String :=
  s!"({",".intercalate params.toList}){",".intercalate results.toList}"

def Host.signature (h : Host) : String := signatureText (h.params.map (·.text)) (h.results.map (·.text))

/-- `go:<import path>#<name>(<type>,…)<type>,…`, with `error` after the results of a function that returns one. -/
def Host.parse? (text : String) : Option Host := do
  let text ← (text.dropPrefix? "go:").map (·.toString)
  let [path, rest] := text.splitOn "#" | none
  let [name, rest] := rest.splitOn "(" | none
  let [params, results] := rest.splitOn ")" | none
  let types (text : String) := (text.splitOn ",").toArray.filter (!·.isEmpty)
  let results := types results
  let fails := results.back? == some "error"
  return {
    path, name, params := (types params).map HostType.parse
    results := (if fails then results.pop else results).map HostType.parse, fails }

def HostType.converts : HostType → Bool
  | .slice item => item.converts
  | .leaf _ host => host.isSome

/-- The package of a type `<import path>.<Name>`. -/
def typePath? (type : String) : Option (String × String) :=
  match (((type.splitOn "@").headD "").splitOn ".").reverse with
  | name :: path@(_ :: _) => some (".".intercalate path.reverse, name)
  | _ => none

/-- The names of packages in a generated file. -/
structure Aliases where
  current : String
  aliases : Array (String × String)

def Aliases.type (a : Aliases) (type : String) : String :=
  match typePath? type with
  | none => type
  | some (path, name) =>
    if path == a.current then name
    else match a.aliases.find? (·.1 == path) with
      | some (_, alias) => s!"{alias}.{name}"
      | none => name

partial def HostType.packages : HostType → Array String
  | .slice item => item.packages
  | .leaf go host => ((#[go] ++ host.toArray).filterMap typePath?).map (·.1)

partial def HostType.go (a : Aliases) : HostType → String
  | .slice item => "[]" ++ item.go a
  | .leaf go _ => a.type go

partial def HostType.host (a : Aliases) : HostType → String
  | .slice item => "[]" ++ item.host a
  | .leaf go host => a.type (host.getD go)

partial def HostType.toHost (a : Aliases) (t : HostType) (x : String) : String :=
  if !t.converts then x else match t with
    | .slice item => s!"leanfran.MapSlice({x}, func(_lfV {item.go a}) {item.host a} \{ return {item.toHost a "_lfV"} })"
    | .leaf _ _ => s!"{t.host a}({x})"

partial def HostType.ofHost (a : Aliases) (t : HostType) (x : String) : String :=
  if !t.converts then x else match t with
    | .slice item => s!"leanfran.MapSlice({x}, func(_lfV {item.host a}) {item.go a} \{ return {item.ofHost a "_lfV"} })"
    | .leaf _ _ => s!"{t.go a}({x})"

def Host.packages (h : Host) : Array String :=
  (h.params ++ h.results).flatMap (·.packages)

/-- The statements that call the function with values `args` of the types of the generated code, and the values
    of those types that it returns. `fn` is the function in the file. -/
def Host.call (h : Host) (a : Aliases) (fn : String) (args : Array String) : String × Array String :=
  let args := (h.params.zip args).map fun (t, x) => t.toHost a x
  let call := s!"{fn}({", ".intercalate args.toList})"
  let names := h.results.mapIdx fun i _ => s!"_lfR{i}"
  let targets := if h.fails then names.push "_lfErr" else names
  let run := if targets.isEmpty then s!"\t{call}\n" else s!"\t{", ".intercalate targets.toList} := {call}\n"
  let check := if h.fails then "\tif _lfErr != nil {\n\t\tpanic(_lfErr)\n\t}\n" else ""
  (run ++ check, (h.results.zip names).map fun (t, x) => t.ofHost a x)

/-- A function of the types of the generated code that calls the function. -/
def Host.literal (h : Host) (a : Aliases) (fn : String) : String :=
  if !h.fails && (h.params ++ h.results).all (!·.converts) then fn else
    let params := h.params.mapIdx fun i t => s!"_lfA{i} {t.go a}"
    let results := match h.results.map (·.go a) with
      | #[] => ""
      | #[r] => r ++ " "
      | rs => s!"({", ".intercalate rs.toList}) "
    let (run, values) := h.call a fn (h.params.mapIdx fun i _ => s!"_lfA{i}")
    let ret := if values.isEmpty then "" else s!"\treturn {", ".intercalate values.toList}\n"
    s!"func({", ".intercalate params.toList}) {results}\{\n{run}{ret}}"

end LeanGo
