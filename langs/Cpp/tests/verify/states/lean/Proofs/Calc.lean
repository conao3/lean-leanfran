import LeanCppModels

namespace LeanCppModel.calc

theorem shared.proof.refines : shared.obligation.refines := by intro x; rfl
theorem declared.proof.refines : declared.obligation.refines := by intro x; rfl
theorem proved.proof.refines : proved.obligation.refines := by intro x; rfl
theorem sorried.proof.refines : sorried.obligation.refines := by sorry
axiom trusted : assumed.obligation.refines
theorem assumed.proof.refines : assumed.obligation.refines := trusted
theorem missing.proof.again : missing.obligation.again := by intro x; exact beq_self_eq_true x
theorem mismatch.proof.refines : ∀ x : Int32, x = 0 → x = x := by intro x _; rfl
theorem failed.proof.refines : failed.obligation.refines := by intro x; exact nofun
theorem capped.proof.refines : capped.obligation.refines := rfl
theorem mode.proof.refines : mode.obligation.refines := by intro x; cases x <;> rfl

end LeanCppModel.calc
