import LeanCModel.rich

namespace LeanCModel.rich

private theorem ofNat64 (n : Nat) (h : n < 2 ^ 64) : (C.IntType.ofInt (n : Int) : UInt64).toNat = n := by
  simp [C.IntType.ofInt, UInt64.ofInt, UInt64.toNat_ofNat']
  omega

private theorem div64 (a b : UInt64) (h : b ≠ 0) : C.div a b = Except.ok (a / b) := by
  have hb : ¬(Int.ofNat b.toNat = 0) := fun e => h (UInt64.toNat_inj.mp (by simpa using e))
  simp only [C.div, C.checkDivisor, C.IntType.toInt, hb, ite_false]
  show Except.ok (C.IntType.ofInt (Int.tdiv (Int.ofNat a.toNat) (Int.ofNat b.toNat)) : UInt64) = _
  congr 1
  apply UInt64.toNat_inj.mp
  rw [UInt64.toNat_div]
  show (C.IntType.ofInt (((a.toNat / b.toNat : Nat) : Int)) : UInt64).toNat = _
  exact ofNat64 _ (Nat.lt_of_le_of_lt (Nat.div_le_self _ _) a.toNat_lt)

private theorem mod64 (a b : UInt64) (h : b ≠ 0) : C.mod a b = Except.ok (a % b) := by
  have hb : ¬(Int.ofNat b.toNat = 0) := fun e => h (UInt64.toNat_inj.mp (by simpa using e))
  simp only [C.mod, C.checkDivisor, C.IntType.toInt, hb, ite_false]
  show Except.ok (C.IntType.ofInt (Int.tmod (Int.ofNat a.toNat) (Int.ofNat b.toNat)) : UInt64) = _
  congr 1
  apply UInt64.toNat_inj.mp
  rw [UInt64.toNat_mod]
  show (C.IntType.ofInt (((a.toNat % b.toNat : Nat) : Int)) : UInt64).toNat = _
  exact ofNat64 _ (Nat.lt_of_le_of_lt (Nat.mod_le _ _) a.toNat_lt)

private theorem sumTo_eq (k : Nat) (h : k < 256) : (sumTo (UInt8.ofNat k)).toNat = k * (k + 1) / 2 := by
  induction k with
  | zero => rw [sumTo]; rfl
  | succ k ih =>
    have hk : (UInt8.ofNat (k + 1)).toNat = k + 1 := by simp; omega
    have hne : UInt8.ofNat (k + 1) ≠ 0 := fun e => by
      have := congrArg UInt8.toNat e
      rw [hk] at this
      exact absurd this (by simp)
    have hs : UInt8.ofNat (k + 1) - 1 = UInt8.ofNat k := by
      apply UInt8.toNat_inj.mp
      rw [UInt8.toNat_sub_of_le _ _ (UInt8.le_iff_toNat_le.mpr (by simp; omega)), hk]
      simp
      omega
    rw [sumTo]
    simp only [hne, dite_false, hs, UInt64.toNat_add, ih (by omega), UInt8.toNat_toUInt64, hk]
    have : k * (k + 1) / 2 + (k + 1) = (k + 1) * (k + 1 + 1) / 2 := by
      rw [show (k + 1) * (k + 1 + 1) = k * (k + 1) + (k + 1) * 2 by grind, Nat.add_mul_div_right _ _ (by omega)]
    rw [this]
    apply Nat.mod_eq_of_lt
    have : (k + 1) * (k + 1 + 1) ≤ 256 * 256 := Nat.mul_le_mul (by omega) (by omega)
    omega

theorem sum_to.proof.refines : sum_to.obligation.refines := by
  intro n
  have hn := n.toNat_lt
  have hc : (C.cast n : UInt64).toNat = n.toNat := ofNat64 _ (by omega)
  simp only [sum_to, div64 _ _ (show (2 : UInt64) ≠ 0 by decide)]
  show Except.ok _ = Except.ok _
  congr 1
  apply UInt64.toNat_inj.mp
  have hs := sumTo_eq n.toNat (by omega)
  rw [UInt8.ofNat_toNat] at hs
  have : n.toNat * (n.toNat + 1) ≤ 256 * 256 := Nat.mul_le_mul (by omega) (by omega)
  rw [hs, UInt64.toNat_div, UInt64.toNat_mul, UInt64.toNat_add, hc]
  simp only [UInt64.toNat_ofNat, Nat.reducePow, Nat.reduceMod]
  rw [Nat.mod_eq_of_lt (a := n.toNat + 1) (by omega), Nat.mod_eq_of_lt (by omega)]

theorem half.proof.refines : half.obligation.refines := by
  intro x
  simp only [half, _root_.half, div64 x 2 (by decide), mod64 x 7 (by decide)]
  split <;> rfl

theorem first_or.proof.refines : first_or.obligation.refines := by
  intro xs d h
  by_cases hn : xs.size = 0
  · have : xs = #[] := Array.eq_empty_of_size_eq_zero hn
    subst this
    rfl
  · have hz : ¬(C.IntType.ofInt (xs.size : Int) : UInt64) = 0 := fun e => by
      have := congrArg UInt64.toNat e
      rw [ofNat64 _ h] at this
      exact hn this
    have hp : 0 < xs.size := by omega
    simp [first_or, firstOr, hz, C.index, C.IntType.toInt, Array.getD, hp]

theorem first_or8.proof.refines : first_or8.obligation.refines := by
  intro xs d h
  by_cases hn : xs.size = 0
  · have : xs = #[] := Array.eq_empty_of_size_eq_zero hn
    subst this
    rfl
  · have hz : ¬(C.cast (C.IntType.ofInt (xs.size : Int) : Int8) : Int32) = 0 := fun e => by
      have := congrArg Int32.toInt e
      simp only [C.cast, C.IntType.ofInt, C.IntType.toInt, Int32.toInt_ofInt, Int8.toInt_ofInt] at this
      rw [Int.bmod_eq_of_le (n := (xs.size : Int)) (by simp only [Int8.size]; omega) (by simp only [Int8.size]; omega),
        Int.bmod_eq_of_le (by simp only [Int32.size]; omega) (by simp only [Int32.size]; omega)] at this
      exact hn (Int.ofNat.inj this)
    have hp : 0 < xs.size := by omega
    simp [first_or8, firstOr8, hz, C.index, C.IntType.toInt, Array.getD, hp]

theorem length_of.proof.refines : length_of.obligation.refines := by
  intro xs h
  apply UInt64.toNat_inj.mp
  simp only [length_of, lengthOf, Id.run]
  show (C.IntType.ofInt (xs.size : Int) : UInt64).toNat = _
  rw [ofNat64 _ h]
  simp [UInt64.toNat_ofNat']
  omega

private theorem bmod64 (n : Int) (h1 : -2 ^ 63 ≤ n) (h2 : n < 2 ^ 63) : n.bmod Int64.size = n :=
  Int.bmod_eq_of_le (by simp [Int64.size]; omega) (by simp [Int64.size]; omega)

theorem point_sum.proof.refines : point_sum.obligation.refines := by
  intro p
  have hx1 := Int32.le_toInt p.x
  have hx2 := Int32.toInt_lt p.x
  have hy1 := Int32.le_toInt p.y
  have hy2 := Int32.toInt_lt p.y
  simp only [point_sum, pointSum, C.addS, C.checked, C.bounds, C.cast, C.IntType.toInt,
    C.IntType.signed, C.IntType.width, C.IntType.ofInt, ite_true, Int64.toInt_ofInt]
  rw [bmod64 _ (by omega) (by omega), bmod64 _ (by omega) (by omega)]
  rw [ite_eq_left_of_eq_true _ _ (eq_true (by omega))]
  congr 1
  apply Int64.toInt_inj.mp
  rw [Int64.toInt_ofInt, Int64.toInt_add, Int32.toInt_toInt64, Int32.toInt_toInt64]

theorem pick.proof.refines : pick.obligation.refines := fun first _ _ => by cases first <;> rfl

theorem pick_shape.proof.refines : pick_shape.obligation.refines := fun c _ _ => by cases c <;> rfl

theorem same.proof.refines : same.obligation.refines := fun _ => rfl

theorem level_of.proof.refines : level_of.obligation.refines := by
  intro x
  simp only [level_of, levelOf, Id.run]
  split <;> (try split) <;> rfl

theorem weight.proof.refines : weight.obligation.refines := by
  intro l
  cases l <;> rfl

theorem wide.proof.refines : wide.obligation.refines := by
  intro s
  cases s <;> rfl

private theorem cast16 (x : Int16) : (C.cast x : Int32) < 0 ↔ x < 0 := by
  have h1 := Int16.le_toInt x
  have h2 := Int16.toInt_lt x
  simp only [Int32.lt_iff_toInt_lt, Int16.lt_iff_toInt_lt, C.cast, C.IntType.ofInt, C.IntType.toInt, Int32.toInt_ofInt]
  rw [Int.bmod_eq_of_le (by simp [Int32.size]; omega) (by simp [Int32.size]; omega)]
  rfl

theorem decay.proof.refines : decay.obligation.refines := by
  intro x
  simp only [decay, _root_.decay, Id.run, cast16]
  split <;> rfl

theorem negative.proof.refines : negative.obligation.refines := by
  intro x
  have h1 := Int8.le_toInt x
  have h2 := Int8.toInt_lt x
  simp only [negative, _root_.negative, Id.run]
  show decide _ = decide _
  congr 1
  simp only [Int32.lt_iff_toInt_lt, Int8.lt_iff_toInt_lt, C.cast, C.IntType.ofInt, C.IntType.toInt, Int32.toInt_ofInt]
  rw [Int.bmod_eq_of_le (by simp [Int32.size]; omega) (by simp [Int32.size]; omega)]
  rfl

theorem mid.proof.refines : mid.obligation.refines := by
  intro _ _
  rfl

theorem wrap_same.proof.refines : wrap_same.obligation.refines := fun _ => rfl

theorem order_price.proof.refines : order_price.obligation.refines := fun _ => rfl

theorem status_of.proof.refines : status_of.obligation.refines := fun _ => rfl

theorem hidden.proof.refines : hidden.obligation.refines := fun _ => rfl

theorem plus_three.proof.refines : plus_three.obligation.refines := fun _ => rfl

theorem plus_five.proof.refines : plus_five.obligation.refines := fun _ => rfl

theorem ignores.proof.refines : ignores.obligation.refines := fun _ _ => rfl

theorem ten.proof.refines : ten.obligation.refines := rfl

theorem low_bits.proof.refines : low_bits.obligation.refines := by
  intro n
  apply UInt32.toNat_inj.mp
  show n.toNat = (lowBits n.toNat).toNat
  simp [lowBits]

theorem opt_or.proof.refines : opt_or.obligation.refines := fun _ => rfl

theorem wrap_of.proof.refines : wrap_of.obligation.refines := fun _ => rfl

theorem small.proof.refines : small.obligation.refines := fun _ => rfl

theorem spot_x.proof.refines : spot_x.obligation.refines := fun _ => rfl

theorem size_up.proof.refines : size_up.obligation.refines := by
  intro n
  have small : n.toNat < 2 ^ System.Platform.numBits := n.toNat_lt_two_pow_numBits
  have : n.toNat < 2 ^ 64 := by
    rcases System.Platform.numBits_eq with h | h <;> rw [h] at small <;> omega
  have same : max ((n.toNat : Int) % 18446744073709551616) 0 % 18446744073709551616 = n.toNat := by omega
  apply USize.toNat_inj.mp
  simp [size_up, sizeUp, C.cast, C.IntType.ofInt, C.IntType.toInt, USize.ofInt, UInt64.ofInt]
  rw [same, Int.emod_eq_of_lt (by omega) (by exact_mod_cast small)]
  simp [Nat.mod_eq_of_lt small]

theorem hidden_up.proof.refines : hidden_up.obligation.refines := fun _ => rfl

theorem own_x.proof.refines : own_x.obligation.refines := fun _ => rfl

end LeanCModel.rich
