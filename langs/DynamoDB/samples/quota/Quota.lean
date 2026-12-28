/-! The conditions of the writes to a table with quotas and versioned records, with their proofs. -/

namespace Quota

/-- Whether an owner can add `delta` operations. The attribute `ops_count` does not exist before the first one. -/
def allowQuotaAdd (ops_count : Option Nat) (delta maximum : Nat) : Bool :=
  ops_count.getD 0 + delta ≤ maximum

/-- Whether a record can be written. Without an expected version the record must be new, and otherwise the stored
version must be the expected one. -/
def writeCondition (pk : Option String) (version : Option Nat) (expected : Option Nat) : Bool :=
  match expected with
  | none => pk.isNone
  | some v => version == some v

/-- The counter after `ADD ops_count :n`. DynamoDB starts a missing counter at 0. -/
def addOps (ops_count : Option Nat) (delta : Nat) : Nat := ops_count.getD 0 + delta

/-- A write that the condition allows keeps the counter within the quota. -/
theorem addOps_le {ops_count : Option Nat} {delta maximum : Nat} (h : allowQuotaAdd ops_count delta maximum) :
    addOps ops_count delta ≤ maximum := by
  simpa [allowQuotaAdd, addOps] using h

/-- The condition allows every addition that stays within the quota. -/
theorem allowQuotaAdd_iff {ops_count : Option Nat} {delta maximum : Nat} :
    allowQuotaAdd ops_count delta maximum ↔ addOps ops_count delta ≤ maximum := by
  simp [allowQuotaAdd, addOps]

/-- A write without an expected version never replaces a record. -/
theorem create_only {pk : Option String} {version : Option Nat} (h : writeCondition pk version none) : pk = none := by
  simpa [writeCondition] using h

/-- A write with an expected version replaces only that version. -/
theorem replace_expected {pk : Option String} {version : Option Nat} {v : Nat}
    (h : writeCondition pk version (some v)) : version = some v := by
  simpa [writeCondition] using h

/-- Two writes with the same expected version cannot both succeed if the first one stores another version. -/
theorem no_lost_update {pk : Option String} {v next : Nat} (h : next ≠ v) :
    writeCondition pk (some next) (some v) = false := by
  simp [writeCondition, h]

end Quota
