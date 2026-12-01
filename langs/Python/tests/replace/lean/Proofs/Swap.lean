import LeanPythonModel.swap.impl
import LeanPythonModel.swap.same

open LeanPythonEmbed.swap.spec.spec

namespace LeanPythonModel.swap.impl

theorem succ.proof.refines : succ.obligation.refines := fun _ => rfl

theorem ten.proof.refines : ten.obligation.refines := rfl

theorem keep.proof.refines : keep.obligation.refines := fun _ => rfl

theorem pair.proof.refines : pair.obligation.refines := fun _ _ => rfl

theorem same.proof.refines : same.obligation.refines := fun _ => rfl

theorem small.proof.refines : small.obligation.refines := fun _ => rfl

theorem of_unit.proof.refines : of_unit.obligation.refines := fun _ => rfl

theorem of_option.proof.refines : of_option.obligation.refines := fun _ => rfl

theorem of_nat.proof.refines : of_nat.obligation.refines := fun _ => rfl

theorem of_tuple.proof.refines : of_tuple.obligation.refines := fun _ => rfl

theorem of_deep.proof.refines : of_deep.obligation.refines := fun _ => rfl

theorem wrapped.proof.refines : wrapped.obligation.refines := fun _ => rfl

theorem keyword.proof.refines : keyword.obligation.refines := fun _ => rfl

theorem failing.proof.refines : failing.obligation.refines := fun _ => rfl

theorem length.proof.refines : length.obligation.refines := fun _ => rfl

theorem limited.proof.refines : limited.obligation.refines := fun _ _ => rfl

end LeanPythonModel.swap.impl

theorem LeanPythonModel.swap.same.inc.proof.refines : LeanPythonModel.swap.same.inc.obligation.refines :=
  fun _ => rfl
