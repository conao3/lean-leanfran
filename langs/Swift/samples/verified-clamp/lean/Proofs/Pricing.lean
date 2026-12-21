import LeanSwiftModels

namespace LeanSwiftModel.Pricing

theorem clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi
  simp [clamp, _root_.clamp]
  split
  · rfl
  · split <;> rfl

end LeanSwiftModel.Pricing
