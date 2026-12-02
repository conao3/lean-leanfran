import LeanPythonModel.verified_python.invert

namespace LeanPythonModel.verified_python.invert

theorem invert.proof.refines : invert.obligation.refines := by
  intro x
  cases x <;> rfl

end LeanPythonModel.verified_python.invert
