import LeanDynamoTest.Oracle

/-! `dynamodb-oracle [rows]` prints the vectors of the definitions in `Operations.lean` as JSON. -/

open Lean LeanDynamoTest

def main (args : List String) : IO UInt32 := do
  let rows := (args.head?.bind String.toNat?).getD 100
  IO.println (Json.mkObj [("module", "LeanDynamoTest.Operations"), ("attrs", toJson attributes),
    ("functions", .arr (entries.toArray.map fun e => e.json rows))]).compress
  return 0
