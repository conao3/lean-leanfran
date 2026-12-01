import LeanPythonModel.ops.proved

open LeanPythonEmbed.ops.spec.spec

namespace LeanPythonModel.ops.proved

theorem starts_with_one.proof.refines : starts_with_one.obligation.refines := by
  intro xs
  cases xs with
  | nil => rfl
  | cons x xs =>
    simp [starts_with_one, Py.getItem, Py.len, startsWithOne, pure, Except.pure, bind, Except.bind]

theorem half_rounds (n k : Nat) (i : Int) (h : i + k = (n : Int) / 2) :
    (forIn Py.loop i fun _ (i : Int) =>
      if (n : Int) < 2 * (i + 1) then pure (ForInStep.done i) else pure (ForInStep.yield (i + 1)) : Py.M Int) =
      Except.ok ((n : Int) / 2) := by
  induction k generalizing i with
  | zero =>
    rw [Py.Loop.forIn_eq, ite_eq_left (by omega)]
    show Except.ok i = _
    congr 1
    omega
  | succ k ih =>
    rw [Py.Loop.forIn_eq, ite_eq_right (by omega)]
    exact ih (i + 1) (by omega)

/-- A proof of a `while` loop takes its rounds one by one (`Py.Loop.forIn_eq`). -/
theorem half.proof.refines : half.obligation.refines := by
  intro n
  simpa [half, LeanPythonEmbed.ops.spec.spec.half] using half_rounds n (n / 2) 0 (by omega)

theorem half.proof.returns_nat : half.obligation.returns_nat := by
  intro n r h
  rw [half.proof.refines n] at h
  cases h
  omega

theorem above.proof.positive : above.obligation.positive := by
  intro r x y h
  by_cases h0 : r = 0
  · subst h0; cases h
  · simp [above, Py.floordiv, h0, bind, Except.bind, pure, Except.pure] at h
    subst h
    have := Int.fdiv_self h0
    simp only [LeanPythonEmbed.ops.spec.spec.positive, decide_eq_true_eq]
    omega

theorem smaller.proof.refines : smaller.obligation.refines := fun _ _ => rfl

end LeanPythonModel.ops.proved
