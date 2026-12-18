import Fixture.Bridge
import Fixture.Other

open Lean

def main (args : List String) : IO Unit := do
  let [kind, inputs] := args | throw (IO.userError "expected MODE INPUTS")
  let .ok (texts : Array String) := Json.parse inputs >>= fromJson?
    | throw (IO.userError "expected an array of strings")
  let f := if kind == "other" then checkDocument else Fixture.Entry.listRoundtrip
  IO.println (toJson (texts.map f)).compress
