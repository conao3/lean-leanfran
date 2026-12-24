import LeanCppModels

namespace LeanCppModel.pricing

theorem clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi
  simp only [clamp, _root_.clamp]
  split
  · rfl
  · split <;> rfl

end LeanCppModel.pricing
