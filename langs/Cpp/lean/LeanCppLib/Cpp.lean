namespace Cpp

inductive Exc where
  | signedOverflow
  | divisionByZero
  | invalidShift
  | missingReturn
  | fuelExhausted
  deriving BEq, DecidableEq, Repr

abbrev M (α : Type) := Except Exc α

end Cpp
