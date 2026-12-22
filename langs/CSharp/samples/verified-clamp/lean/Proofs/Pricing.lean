import LeanCSharpModels

namespace LeanCSharpModel.Shop.Pricing

theorem Clamp.proof.refines : Clamp.obligation.refines := by
  intro x lo hi
  simp only [Clamp, clamp, decide_eq_true_eq]
  split
  · rfl
  · split <;> rfl

theorem SumTo.proof.refines : SumTo.obligation.refines := by
  intro n
  simp only [SumTo, sumTo, CSharp.bigDiv]
  rfl

end LeanCSharpModel.Shop.Pricing
