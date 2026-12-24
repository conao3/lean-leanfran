import LeanSql.Emit
import LeanSqlTest.Vectors

/-! The document of `sql-oracle`: the vectors of every definition in `Operations.lean` with the values that Lean's C
backend computes. A script compares them with the generated SQL in a database.

A value has the form that `L3Gen.lean` describes, with integers as decimal strings and strings as UTF-8 in hexadecimal
digits. The rows of `outside` have an input that the domain of a parameter does not contain, so their result is NULL.
SQLite reads and returns a Boolean as the integers 1 and 0. -/

namespace LeanSqlTest

open LeanSql Lean

def resultJson : Option Val → Json
  | none => Input.null.json
  | some v => (Val.input v).json

/-- The known results that the compiled function does not have. -/
def Entry.wrongKnown (e : Entry) : List String :=
  (known.filter (·.1 == e.name)).filterMap fun (_, inputs, expected) =>
    let native := e.expected inputs.toArray
    if native == some expected then none else some s!"{e.name} {repr inputs}: {repr native} instead of {repr expected}"

private def typeJson (type : BoundaryType) : Json :=
  .mkObj [("postgresql", Emit.sqlType .postgresql type.scalar), ("sqlite", Emit.sqlType .sqlite type.scalar),
    ("nullable", type.nullable)]

/-- The vectors of a definition in the namespace `ns`. -/
def Entry.json (e : Entry) (ns : String) (rows : Array (Array Input)) : Except String Json := do
  let row (inputs : Array Input) (expected : Option Val) : Json :=
    .mkObj [("inputs", .arr (inputs.map Input.json)), ("expected", resultJson expected)]
  let vectors ← rows.mapM fun inputs => do
    let some expected := e.expected inputs | throw s!"{e.name}: no value for {repr inputs}"
    return row inputs expected
  let dialects := [Dialect.postgresql] ++ if e.isWide then [] else [.sqlite]
  let outside := dialects.map fun d => (d.name, Json.arr ((e.outside d).map fun inputs => row inputs none))
  let name ← (Ident.fromLean e.name).map (·.raw)
  return .mkObj [("lean", s!"{ns}.{e.name}"), ("name", name),
    ("dialects", .arr (dialects.map fun d => Json.str d.name).toArray), ("params", .arr (e.params.map typeJson)),
    ("result", typeJson e.result), ("vectors", .arr vectors), ("outside", .mkObj outside)]

def oracle : Except String Json := do
  let wrong := entries.flatMap Entry.wrongKnown
  unless wrong.isEmpty do throw ("\n".intercalate wrong)
  let knownJson ← known.toArray.mapM fun (name, inputs, expected) => do
    unless entries.any (·.name == name) do throw s!"the known result of {name} has no entry"
    return Json.mkObj [("lean", s!"Operations.{name}"), ("name", (← (Ident.fromLean name).map (·.raw))),
      ("inputs", .arr (inputs.toArray.map Input.json)), ("expected", resultJson expected)]
  return .mkObj [("module", "LeanSqlTest.Operations"), ("namespace", "Operations"),
    ("functions", .arr (← entries.toArray.mapM fun e => e.json "Operations" e.rows)), ("known", .arr knownJson)]

end LeanSqlTest
