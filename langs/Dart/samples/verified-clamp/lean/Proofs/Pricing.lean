import LeanDartModels

namespace LeanDartModel.lib.pricing

theorem clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi
  simp only [clamp, _root_.clamp, decide_eq_true_eq, LeanDartLib.Dart.lt, LeanDartLib.Dart.gt]

theorem limit.proof.inside : limit.obligation.inside := by
  intro x lo hi range
  simp only [_root_.ordered, _root_.inside, limit, LeanDartLib.Dart.lt, LeanDartLib.Dart.gt, Bool.and_eq_true,
    decide_eq_true_eq, Int64.le_iff_toInt_le, Int64.lt_iff_toInt_lt] at range ⊢
  repeat' split
  all_goals omega

theorem sumTo.proof.refines : sumTo.obligation.refines := by
  intro n
  simp only [sumTo, _root_.sumTo]
  rfl

end LeanDartModel.lib.pricing
