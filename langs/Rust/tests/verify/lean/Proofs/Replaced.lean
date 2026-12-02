import LeanRustGen.Obligation.leanfran_verify_test.replaced
open Aeneas Aeneas.Std Result

namespace leanfran_verify_test.replaced

theorem limit.proof.refines : limit.obligation.refines := by
  simp [limit.obligation.refines, limit, _root_.specs.limit, _root_.effects.trace]

theorem val_ofNat (n : Nat) (h : n < 2 ^ 32) : (⟨BitVec.ofNat 32 n⟩ : Std.U32).val = n := by
  show (BitVec.ofNat 32 n).toNat = n
  rw [BitVec.toNat_ofNat, Nat.mod_eq_of_lt h]

theorem bound (x : Std.U32) : x.val < 2 ^ 32 := x.hBounds

theorem halved_exactly.proof.refines : halved_exactly.obligation.refines := by
  intro x
  apply LeanRust.eq_ok_of_spec
  unfold halved_exactly _root_.specs.halved_exactly
  simp only [_root_.effects.trace]
  step*
  · have h : x.val % 2 = 0 := by simp_all
    rw [ite_eq_left h]
    congr 1
    apply UScalar.eq_of_val_eq
    rw [val_ofNat _ (by have := bound x; omega)]
    simp_all
  · have h : ¬ x.val % 2 = 0 := by simp_all
    rw [ite_eq_right h]

theorem sum_eq (k : Nat) : ∀ n : Std.U32, n.val = k → sum n = ok (_root_.specs.sum_to n) := by
  induction k with
  | zero =>
    intro n h
    rw [sum, _root_.specs.sum_to]
    have : n = 0#u32 := by apply UScalar.eq_of_val_eq; simpa using h
    simp [this]
  | succ k ih =>
    intro n h
    apply LeanRust.eq_ok_of_spec
    rw [sum, _root_.specs.sum_to]
    have : ¬ n = 0#u32 := by intro e; simp [e] at h
    rw [ite_eq_right this, ite_eq_right (by omega)]
    step as ⟨i, hi⟩
    rw [ih i (by omega)]
    have e : i = ⟨BitVec.ofNat 32 (n.val - 1)⟩ := by
      apply UScalar.eq_of_val_eq
      rw [val_ofNat _ (by have := bound n; omega)]
      simp_all
    rw [e]
    have c : (UScalar.cast .U64 n : Std.U64).bv = BitVec.ofNat 64 n.val := by
      apply BitVec.eq_of_toNat_eq
      show (n.bv.setWidth 64).toNat = (BitVec.ofNat 64 n.bv.toNat).toNat
      rw [BitVec.toNat_setWidth, BitVec.toNat_ofNat]
    simp only [bind_ok, lift, WP.spec_ok]
    rw [← c]
    rfl

theorem sum_to.proof.refines : sum_to.obligation.refines := by
  intro n
  simp [sum_to, _root_.effects.trace, sum_eq _ n rfl]

theorem is_empty.proof.refines : is_empty.obligation.refines := by
  intro v
  simp [is_empty, _root_.specs.is_empty, _root_.effects.trace]
  rw [Bool.eq_iff_iff]
  simp only [decide_eq_true_eq, List.isEmpty_iff]
  constructor
  · intro h
    have := congrArg UScalar.val h
    simpa using this
  · intro h
    apply UScalar.eq_of_val_eq
    simp [h]

theorem kept.proof.refines : kept.obligation.refines := by
  intro v
  simp [kept, _root_.specs.kept, _root_.effects.trace]

end leanfran_verify_test.replaced
