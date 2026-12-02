import LeanPhpModel.App.Calc

open LeanPhpEmbed.App.Calc
namespace LeanPhpModel.App.Calc

theorem clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi h
  simp only [ordered, decide_eq_true_eq] at h
  simp only [clamp, clampSpec]
  split <;> (try split) <;> simp_all <;> omega

theorem clamp.proof.in_range : clamp.obligation.in_range := by
  intro x lo hi h
  simp only [ordered, decide_eq_true_eq] at h
  simp only [clamp, inRange]
  split <;> (try split) <;> simp_all <;> omega

theorem add.proof.refines : add.obligation.refines := by
  intro a b h
  simp_all [add, addFits, addSpec, Php.add, Php.checked]

theorem divide.proof.near : divide.obligation.near := by
  intro a b h
  simp only [fits, Bool.and_eq_true, decide_eq_true_eq] at h
  have hb : b ≠ 0 := by simpa using h.1.1
  have hq := Int.natAbs_tdiv_le_natAbs a b
  have bounds : -100 ≤ a.tdiv b ∧ a.tdiv b ≤ 100 := by omega
  have fits : -9223372036854775808 ≤ a.tdiv b + 1 ∧ a.tdiv b + 1 ≤ 9223372036854775807 := by omega
  have whole : ¬ (a = -9223372036854775808 ∧ b = -1) := by omega
  simp only [divide, quotient, Php.intdiv, Php.add, Php.checked]
  simp [hb, whole, fits, Php.Ensures, bind, Except.bind, pure, Except.pure]
  omega

example (p : Int → Prop) : Php.Ensures (Php.intdiv 1 0) p := trivial
example (p : Int → Prop) : ¬ Php.Ensures (Php.add 9223372036854775807 1) p := id
example (p : Int → Prop) : ¬ Php.Ensures (Php.getItem [] 0) p := id

example : Php.add 9223372036854775807 1 = .error .overflow := by simp [Php.add, Php.checked]

end LeanPhpModel.App.Calc
