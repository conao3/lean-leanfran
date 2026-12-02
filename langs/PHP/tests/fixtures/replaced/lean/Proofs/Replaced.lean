import LeanPhpModel.App.Calc
import LeanPhpModel.App.Spec
import LeanPhpModel.App.Impl
import LeanPhpModel.App.Lost
import LeanPhpModel.App

namespace LeanPhpModel.App.Calc

open LeanPhpEmbed.App.Calc

theorem sum_to.proof.refines : sum_to.obligation.refines := by
  intro n
  simp only [sum_to, sumTo]
  by_cases h0 : n ≤ 0
  · simp [h0]; rfl
  · by_cases h1 : n ≤ 1000
    · have hb : n * (n + 1) ≤ 1000 * 1001 :=
        Int.mul_le_mul h1 (by omega) (by omega) (by omega)
      have hp : 0 ≤ n * (n + 1) := Int.mul_nonneg (by omega) (by omega)
      have r1 : (-9223372036854775808 ≤ n + 1 ∧ n + 1 ≤ 9223372036854775807) := by omega
      have r2 : (-9223372036854775808 ≤ n * (n + 1) ∧ n * (n + 1) ≤ 9223372036854775807) := by omega
      simp [h0, h1, Php.add, Php.mul, Php.intdiv, Php.checked, bind, Except.bind, r1, r2]
      exact Int.tdiv_eq_ediv_of_nonneg hp
    · simp [h0, h1]; rfl

theorem sumTo_bounds (n : Int) : 0 ≤ sumTo n ∧ sumTo n ≤ 500500 := by
  simp only [sumTo]
  by_cases h0 : n ≤ 0
  · simp [h0]
  · by_cases h1 : n ≤ 1000
    · have hb : n * (n + 1) ≤ 1000 * 1001 :=
        Int.mul_le_mul h1 (by omega) (by omega) (by omega)
      have hp : 0 ≤ n * (n + 1) := Int.mul_nonneg (by omega) (by omega)
      simp [h0, h1]
      omega
    · simp [h0, h1]

theorem double_sum.proof.refines : double_sum.obligation.refines := by
  intro n
  have h := sumTo_bounds n
  have r : (-9223372036854775808 ≤ sumTo n + sumTo n ∧ sumTo n + sumTo n ≤ 9223372036854775807) := by omega
  simp [double_sum, double, sum_to.proof.refines n, bind, Except.bind, h, Php.add, Php.checked, r]

theorem first_or.proof.refines : first_or.obligation.refines := by
  intro xs d
  cases xs <;> rfl

theorem swap_pt.proof.refines : swap_pt.obligation.refines := fun _ => rfl

theorem other_color.proof.refines : other_color.obligation.refines := by
  intro c
  cases c <;> rfl

theorem flip_pair.proof.refines : flip_pair.obligation.refines := fun _ => rfl

theorem greet_s.proof.refines : greet_s.obligation.refines := fun _ => rfl

theorem same_option.proof.refines : same_option.obligation.refines := fun _ => rfl

theorem size_of.proof.refines : size_of.obligation.refines := fun _ => rfl

theorem negated.proof.refines : negated.obligation.refines := fun _ => rfl

theorem the_answer.proof.refines : the_answer.obligation.refines := rfl

end LeanPhpModel.App.Calc

namespace LeanPhpModel.App.Spec

theorem cap_private.proof.refines : cap_private.obligation.refines := fun _ => rfl

theorem floor_protected.proof.refines : floor_protected.obligation.refines := fun _ => rfl

theorem same.proof.refines : same.obligation.refines := by
  intro n
  simp [same, LeanPhpEmbed.App.Spec.same]

theorem is_positive.proof.refines : is_positive.obligation.refines := by
  intro n
  simp [is_positive, LeanPhpEmbed.App.Spec.positive]

theorem first_list.proof.refines : first_list.obligation.refines := by
  intro xs
  cases xs <;> rfl

end LeanPhpModel.App.Spec

namespace LeanPhpModel.App

theorem Impl.other.proof.refines : Impl.other.obligation.refines := by
  intro n
  simp [Impl.other, LeanPhpEmbed.App.Spec.other]

theorem Impl.of_int.proof.refines : Impl.of_int.obligation.refines := fun _ => rfl

theorem Impl.some_positive.proof.refines : Impl.some_positive.obligation.refines := fun _ => rfl

theorem Impl.of_option.proof.refines : Impl.of_option.obligation.refines := by
  intro n
  cases n <;> rfl

theorem Impl.boxed.proof.refines : Impl.boxed.obligation.refines := fun _ => rfl

theorem Lost.lost.proof.refines : Lost.lost.obligation.refines := by
  intro n
  simp [Lost.lost, LeanPhpEmbed.App.Spec.lost]

theorem Lost.keep_float.proof.refines : Lost.keep_float.obligation.refines := fun _ => rfl

theorem named.proof.refines : named.obligation.refines := by
  intro n
  simp [named, LeanPhpEmbed.App.Spec.named]

end LeanPhpModel.App
