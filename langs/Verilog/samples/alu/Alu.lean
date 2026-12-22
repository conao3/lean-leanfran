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

theorem alu_sub_zero (a b : BitVec 16) : (alu .sub a b).flags.zero = true ↔ a = b := by
  simp only [alu, compute, beq_iff_eq]
  constructor <;> intro h <;> bv_omega

end Alu
