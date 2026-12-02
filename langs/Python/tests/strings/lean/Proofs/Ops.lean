import LeanPythonModel.text.ops

namespace LeanPythonModel.«text».«ops»

theorem joined.proof.refines : joined.obligation.refines := fun _ _ => rfl
theorem length.proof.refines : length.obligation.refines := fun _ => rfl
theorem same.proof.refines : same.obligation.refines := fun _ _ => rfl
theorem differs.proof.refines : differs.obligation.refines := fun _ _ => rfl
theorem before.proof.refines : before.obligation.refines := fun _ _ => rfl
theorem at_most.proof.refines : at_most.obligation.refines := fun _ _ => rfl
theorem after.proof.refines : after.obligation.refines := fun _ _ => rfl
theorem at_least.proof.refines : at_least.obligation.refines := fun _ _ => rfl
theorem within.proof.refines : within.obligation.refines := fun _ _ => rfl
theorem outside.proof.refines : outside.obligation.refines := fun _ _ => rfl
theorem member.proof.refines : member.obligation.refines := fun _ _ => rfl
theorem literal.proof.refines : literal.obligation.refines := fun _ => rfl

end LeanPythonModel.«text».«ops»
