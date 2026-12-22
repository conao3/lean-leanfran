import Std.Tactic.BVDecide

namespace Alu

inductive Op where
  | add
  | sub
  | and
  | xor
  | shl
  | sra
  deriving BEq, DecidableEq

structure Flags where
  zero : Bool
  negative : Bool

structure Result where
  value : BitVec 16
  flags : Flags

def compute (op : Op) (a b : BitVec 16) : BitVec 16 :=
  match op with
  | .add => a + b
  | .sub => a - b
  | .and => a &&& b
  | .xor => a ^^^ b
  | .shl => a <<< b.setWidth 4
  | .sra => a.sshiftRight' (b.setWidth 4)

def alu (op : Op) (a b : BitVec 16) : Result :=
  let value := compute op a b
  {value, flags := {zero := value == 0, negative := value.msb}}

/-- The zero flag of a subtraction compares the operands. -/
theorem sub_zero (a b : BitVec 16) : (alu .sub a b).flags.zero = (a == b) := by
  simp only [alu, compute]
  bv_decide

theorem sub_add (a b : BitVec 16) : compute .add (compute .sub a b) b = a := by
  simp only [compute]
  bv_decide

/-- An arithmetic shift keeps the sign, so the flag is the sign of the operand. -/
theorem sra_negative (a b : BitVec 16) : (alu .sra a b).flags.negative = a.msb := by
  simp only [alu, compute]
  bv_decide

/-- The flags exclude each other for every operation. -/
theorem flags_exclusive (op : Op) (a b : BitVec 16) :
    ((alu op a b).flags.zero && (alu op a b).flags.negative) = false := by
  simp only [alu]
  generalize compute op a b = value
  bv_decide

end Alu
