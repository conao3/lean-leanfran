import LeanCljModel.Verified.Sum

open LeanCljEmbed.Verified.Sum.Spec

namespace LeanCljModel.Verified.Sum

theorem two_sumTo (n : Nat) : 2 * sumTo n = n * (n + 1) := by
  induction n with
  | zero => rfl
  | succ n ih => simp only [sumTo, Nat.mul_add, Nat.add_mul] at *; omega

theorem sumToFast.proof.refines : sumToFast.obligation.refines := by
  intro n
  simp only [sumToFast, Clj.quot_nat, Clj.mul_nat, Clj.inc_nat]
  have := two_sumTo n
  omega

end LeanCljModel.Verified.Sum
