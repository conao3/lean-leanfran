import LeanZigModel.Project

/-! Proofs of the obligations of `src/calc.zig` with the lemmas of `LeanZigLib`. -/

theorem clamp_refines : LeanZigModel.src.calc.clamp.obligation.refines := by
  intro x lo hi
  simp only [LeanZigModel.src.calc.clamp, clamp]
  grind

theorem half_le : LeanZigModel.src.calc.half.obligation.le := by
  intro n
  rw [LeanZigModel.src.calc.half, LeanZigLib.uDiv_ok (by simp)]
  simp [LeanZigLib.Ensures, atMost, UInt32.le_iff_toNat_le]
  omega

open LeanZigLib in
theorem sum_to_refines : LeanZigModel.src.calc.sum_to.obligation.refines := by
  intro n hn
  have hn : n.toNat ≤ 1000 := by simpa [small] using hn
  refine loop_bind (fun s => 2 * s.1.toNat + s.2.toNat = s.2.toNat * s.2.toNat ∧ 1 ≤ s.2.toNat ∧ s.2.toNat ≤ n.toNat + 1)
    (fun s => s.1 = sumTo n) (fun s => n.toNat + 1 - s.2.toNat) (by simp) (by simp [loopFuel]; omega) ?_ ?_
  · rintro ⟨s, i⟩ ⟨h1, h2, h3⟩
    simp only at h1 h2 h3
    have hsq : i.toNat * i.toNat ≤ 1001 * 1001 := Nat.mul_le_mul (by omega) (by omega)
    by_cases h : i ≤ n
    · left
      have hi : i.toNat ≤ n.toNat := UInt32.le_iff_toNat_le.mp h
      have hs := add_ok (x := s) (y := i) (by simp; omega)
      have hn' := add_ok (x := i) (y := 1) (by simp; omega)
      have es : (s + i).toNat = s.toNat + i.toNat := by rw [UInt32.toNat_add]; omega
      have ei : (i + 1).toNat = i.toNat + 1 := by rw [UInt32.toNat_add]; simp; omega
      refine ⟨(s + i, i + 1), by simp [h, hs, hn'], ?_, ?_⟩
      · simp only [es, ei]
        have : (i.toNat + 1) * (i.toNat + 1) = i.toNat * i.toNat + 2 * i.toNat + 1 := by grind
        omega
      · simp only [ei]; omega
    · right
      have hi : i.toNat = n.toNat + 1 := by
        have : ¬ i.toNat ≤ n.toNat := fun x => h (UInt32.le_iff_toNat_le.mpr x)
        omega
      refine ⟨(s, i), by simp [h], ?_⟩
      apply UInt32.toNat_inj.mp
      rw [hi] at h1 hsq
      have : (n.toNat + 1) * (n.toNat + 1) = n.toNat * (n.toNat + 1) + n.toNat + 1 := by grind
      simp only [sumTo, UInt32.toNat_ofNat']
      omega
  · rintro ⟨s, i⟩ h
    simp_all
