namespace LeanZigLib

inductive Trap where
  | panic (msg : String)
  | overflow
  | divisionByZero
  | shiftOverflow
  | fuelExhausted
  deriving BEq, Repr

end LeanZigLib
