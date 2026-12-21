import LeanRubyModels

open LeanRubyModel.Pricing

theorem LeanRubyModel.Pricing.clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi
  simp [clamp, facts.clamp]
  rfl
