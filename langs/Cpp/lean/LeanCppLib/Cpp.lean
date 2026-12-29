module

import Init

@[expose] public section

/-! The operations of C++20 that the translation of `LEANFRAN_MODEL` functions uses. -/

namespace Cpp

inductive Exc where
  | signedOverflow
  | divisionByZero
  | invalidShift
  | emptyOptional
  | missingReturn
  | fuelExhausted
  deriving BEq, DecidableEq, Repr, Inhabited

abbrev M (α : Type) := Except Exc α

def unwrap : Option α → M α
  | some x => .ok x
  | none => .error .emptyOptional

class IntType (α : Type) where
  width : Nat
  signed : Bool
  toInt : α → Int
  ofInt : Int → α

instance : IntType Int8 := ⟨8, true, Int8.toInt, Int8.ofInt⟩
instance : IntType Int16 := ⟨16, true, Int16.toInt, Int16.ofInt⟩
instance : IntType Int32 := ⟨32, true, Int32.toInt, Int32.ofInt⟩
instance : IntType Int64 := ⟨64, true, Int64.toInt, Int64.ofInt⟩
instance : IntType ISize := ⟨System.Platform.numBits, true, ISize.toInt, ISize.ofInt⟩
instance : IntType UInt8 := ⟨8, false, fun a => Int.ofNat a.toNat, UInt8.ofInt⟩
instance : IntType UInt16 := ⟨16, false, fun a => Int.ofNat a.toNat, UInt16.ofInt⟩
instance : IntType UInt32 := ⟨32, false, fun a => Int.ofNat a.toNat, UInt32.ofInt⟩
instance : IntType UInt64 := ⟨64, false, fun a => Int.ofNat a.toNat, UInt64.ofInt⟩
instance : IntType USize := ⟨System.Platform.numBits, false, fun a => Int.ofNat a.toNat, USize.ofInt⟩

/-- The smallest value of `α` and the first value above the largest. -/
def bounds (α : Type) [IntType α] : Int × Int :=
  if IntType.signed α then
    let limit : Int := 2 ^ (IntType.width α - 1)
    (-limit, limit)
  else (0, 2 ^ IntType.width α)

def checked (α : Type) [IntType α] (value : Int) : M α :=
  let (lower, upper) := bounds α
  if lower ≤ value ∧ value < upper then .ok (IntType.ofInt value)
  else .error .signedOverflow

def addS [IntType α] (a b : α) : M α :=
  checked α (IntType.toInt a + IntType.toInt b)

def subS [IntType α] (a b : α) : M α :=
  checked α (IntType.toInt a - IntType.toInt b)

def mulS [IntType α] (a b : α) : M α :=
  checked α (IntType.toInt a * IntType.toInt b)

def negS [IntType α] (a : α) : M α :=
  checked α (-IntType.toInt a)

def checkDivisor (α : Type) [IntType α] (a b : Int) : M Unit :=
  if b = 0 then .error .divisionByZero
  else if b = -1 ∧ a = (bounds α).1 then .error .signedOverflow
  else .ok ()

/-- Division, which truncates toward zero. -/
def div [IntType α] (a b : α) : M α := do
  let a := IntType.toInt a
  let b := IntType.toInt b
  checkDivisor α a b
  return IntType.ofInt (a.tdiv b)

/-- The remainder, which has the sign of the dividend. -/
def mod [IntType α] (a b : α) : M α := do
  let a := IntType.toInt a
  let b := IntType.toInt b
  checkDivisor α a b
  return IntType.ofInt (a.tmod b)

/-- The number of bits that a shift of a value of `width` bits moves. -/
def shiftCount (width : Nat) (count : Int) : M Nat :=
  if 0 ≤ count ∧ count < Int.ofNat width then .ok count.toNat
  else .error .invalidShift

/-- The left shift of C++20 (P1236R1): `a * 2 ^ count` modulo `2 ^ width`, also for a negative `a`. -/
def shl [IntType α] (a : α) (count : Int) : M α := do
  let n ← shiftCount (IntType.width α) count
  return IntType.ofInt (IntType.toInt a * 2 ^ n)

/-- The right shift of C++20 (P1236R1): `a / 2 ^ count` rounded toward negative infinity. -/
def shr [IntType α] (a : α) (count : Int) : M α := do
  let n ← shiftCount (IntType.width α) count
  return IntType.ofInt (IntType.toInt a >>> n)

class Cast (α β : Type) where
  cast : α → β

export Cast (cast)

/-- An integer conversion, which C++20 defines modulo `2 ^ width`. -/
instance castInt [IntType α] [IntType β] : Cast α β :=
  ⟨fun a => IntType.ofInt (IntType.toInt a)⟩

instance castIntToBool [IntType α] : Cast α Bool :=
  ⟨fun a => IntType.toInt a != 0⟩

instance castBoolToInt [IntType α] : Cast Bool α :=
  ⟨fun a => IntType.ofInt (if a then 1 else 0)⟩

instance : Cast Bool Bool := ⟨id⟩

def andThen (a : Bool) (b : Unit → M Bool) : M Bool :=
  if a then b () else .ok false

def orElse (a : Bool) (b : Unit → M Bool) : M Bool :=
  if a then .ok true else b ()

/-- A loop that ends in `Exc.fuelExhausted` when it starts more than `fuel` iterations. -/
structure Loop where
  fuel : Nat

def loop (fuel : Nat) : Loop := ⟨fuel⟩

def Loop.run (step : σ → M (ForInStep σ)) : Nat → σ → M σ
  | 0, _ => .error .fuelExhausted
  | fuel + 1, state =>
    match step state with
    | .error e => .error e
    | .ok (.done result) => .ok result
    | .ok (.yield next) => Loop.run step fuel next

instance : ForIn (Except Exc) Loop Unit where
  forIn loop state step := Loop.run (step ()) loop.fuel state

end Cpp
