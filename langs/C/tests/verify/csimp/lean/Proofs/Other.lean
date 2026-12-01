import LeanCModel.other

namespace LeanCModel.other

theorem scale.proof.refines : scale.obligation.refines := by
  intro x
  simp only [scale, _root_.scale, Id.run]
  split <;> rfl

end LeanCModel.other
