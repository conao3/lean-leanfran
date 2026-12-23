import LeanElixirModels

namespace LeanElixirModel.Pricing

theorem clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi
  simp only [clamp, facts.clamp]

theorem sum_to_eq (n : Nat) : sum_to n = Except.ok (facts.sumTo n) := by
  induction n with
  | zero => unfold sum_to; simp [facts.sumTo]
  | succ n ih =>
    have pos : (n + 1 : Int) > 0 := by omega
    have ne : (n + 1 : Int) ≠ 0 := by omega
    have pred : (n + 1 : Int) - 1 = n := by omega
    have sum : (n + 1 : Int) + facts.sumTo n = (facts.sumTo (n + 1) : Nat) := by
      simp only [facts.sumTo]; omega
    unfold sum_to
    simp [pos, ne, pred, ih, sum]

theorem sum_to.proof.refines : sum_to.obligation.refines := fun n _ => sum_to_eq n

end LeanElixirModel.Pricing
