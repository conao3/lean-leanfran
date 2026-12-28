import LeanCljModel.Demo.Portable

namespace LeanCljModel.Demo.Portable

theorem doubleN.proof.refines : doubleN.obligation.refines := by
  intro n
  rfl

end LeanCljModel.Demo.Portable
