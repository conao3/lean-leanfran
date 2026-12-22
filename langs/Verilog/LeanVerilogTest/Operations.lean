/-! Operations on every type of a family, for the definitions of `Vectors`. -/

namespace Vectors

structure Division (α : Type) where
  quotient : α
  remainder : α

structure Alu (α : Type) where
  sum : α
  difference : α
  product : α
  conjunction : α
  disjunction : α
  parity : α
  left : α
  right : α
  complement : α
  negation : α
  least : α
  less : Bool
  atMost : Bool
  equal : Bool

macro "alu " name:ident type:ident : command => `(
  def $name (a b : $type) : Alu $type := {
    sum := a + b, difference := a - b, product := a * b, conjunction := a &&& b, disjunction := a ||| b, parity := a ^^^ b, left := a <<< b, right := a >>> b
    complement := ~~~a, negation := -a, least := min a b, less := a < b, atMost := a ≤ b, equal := a == b })

/-- Lean cannot run a left shift by an amount near `2 ^ 64`, so its amount is below 256. -/
structure VectorOps (n : Nat) where
  sum : BitVec n
  difference : BitVec n
  product : BitVec n
  negation : BitVec n
  complement : BitVec n
  mixed : BitVec n
  left : BitVec n
  right : BitVec n
  signedRight : BitVec n
  below : Bool
  atMost : Bool
  signedBelow : Bool
  signedAtMost : Bool

@[inline] def vectorOps (a b : BitVec n) : VectorOps n := {
  sum := a + b, difference := a - b, product := a * b
  negation := -a, complement := ~~~a
  mixed := (a &&& b) ^^^ (a ||| 1), left := a <<< (b &&& 255), right := a >>> b, signedRight := a.sshiftRight' b
  below := a < b, atMost := a ≤ b, signedBelow := a.slt b, signedAtMost := a.sle b }

structure VectorDivisions (n : Nat) where
  udiv : BitVec n
  umod : BitVec n
  sdiv : BitVec n
  srem : BitVec n
  smod : BitVec n

@[inline] def vectorDivisions (a b : BitVec n) : VectorDivisions n := {
  udiv := a / b, umod := a % b, sdiv := a.sdiv b, srem := a.srem b, smod := a.smod b }

end Vectors
