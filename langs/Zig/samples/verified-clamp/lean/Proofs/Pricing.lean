import LeanZigModels

namespace LeanZigModel.src.main

theorem clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi
  simp only [clamp, _root_.clamp]
  grind

end LeanZigModel.src.main
