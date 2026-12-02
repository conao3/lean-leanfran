import LeanCModel.types

namespace LeanCModel.types

theorem plain.proof.refines : plain.obligation.refines := fun _ => rfl
theorem again.proof.refines : again.obligation.refines := fun _ => rfl
theorem twice.proof.refines : twice.obligation.refines := fun _ => rfl
theorem negate.proof.refines : negate.obligation.refines := fun b => by cases b <;> rfl
theorem same.proof.refines : same.obligation.refines := fun _ => rfl
theorem next.proof.refines : next.obligation.refines := fun _ => rfl
theorem wrapped.proof.refines : wrapped.obligation.refines := fun _ => rfl
theorem unwrapped.proof.refines : unwrapped.obligation.refines := fun _ => rfl
theorem nested.proof.refines : nested.obligation.refines := fun _ => rfl

private theorem cast_usize (n : USize) : (C.cast (C.cast n : UInt64) : USize) = n := by
  have small : n.toNat < 2 ^ System.Platform.numBits := n.toNat_lt_two_pow_numBits
  have : n.toNat < 2 ^ 64 := by
    rcases System.Platform.numBits_eq with h | h <;> rw [h] at small <;> omega
  have same : max ((n.toNat : Int) % 18446744073709551616) 0 % 18446744073709551616 = n.toNat := by omega
  apply USize.toNat_inj.mp
  simp [C.cast, C.IntType.ofInt, C.IntType.toInt, USize.ofInt, UInt64.ofInt]
  rw [same, Int.emod_eq_of_lt (by omega) (by exact_mod_cast small)]
  simp [Nat.mod_eq_of_lt small]

theorem count.proof.refines : count.obligation.refines := fun n => cast_usize n
theorem counted.proof.refines : counted.obligation.refines := fun n => cast_usize n

end LeanCModel.types
