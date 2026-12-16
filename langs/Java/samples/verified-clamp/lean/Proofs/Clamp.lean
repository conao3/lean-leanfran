import LeanJavaModels

open LeanJavaModel.app.Calc

theorem LeanJavaModel.app.Calc.clamp.proof.refines : clamp.obligation.refines := by
  intro x
  by_cases h : x < 0 <;> simp [clamp, floor, facts.clamp, h]
