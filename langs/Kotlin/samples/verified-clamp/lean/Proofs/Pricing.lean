import LeanKotlinModels

namespace LeanKotlinModel.shop

theorem clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi
  simp only [clamp, _root_.clamp, decide_eq_true_eq]

theorem limit.proof.inside : limit.obligation.inside := by
  intro x lo hi range
  simp only [_root_.ordered, _root_.inside, limit, Kotlin.minOf, Kotlin.maxOf, Bool.and_eq_true,
    decide_eq_true_eq, Int32.le_iff_toInt_le, Int32.lt_iff_toInt_lt] at range ⊢
  repeat' split
  all_goals omega

theorem sumTo.proof.refines : sumTo.obligation.refines := by
  intro n
  simp only [sumTo, _root_.sumTo, Kotlin.bigDiv]
  rfl

end LeanKotlinModel.shop
