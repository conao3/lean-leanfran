import LeanDynamoTest.Oracle
import Quota

/-! `dynamodb-samples-oracle` prints the results of the sample for small values, in the form of `dynamodb-oracle`. -/

open Lean LeanDynamoTest

def main : IO UInt32 := do
  let entries := [entry "allowQuotaAdd" Quota.allowQuotaAdd ["ops_count", "delta", "maximum"],
    entry "writeCondition" Quota.writeCondition ["pk", "version", "expected"]]
  IO.println (Json.mkObj [("module", "Quota"), ("attrs", toJson ["ops_count", "pk", "version"]),
    ("functions", .arr (entries.toArray.map fun e => (e.json 100).setObjVal! "lean" s!"Quota.{e.name}"))]).compress
  return 0
