import LeanGoModel.B666978747572652e746573742f7265706c6163652f7479706573
import LeanGoModel.B666978747572652e746573742f7265706c6163652f73616d65
import LeanGoModel.B666978747572652e746573742f7265706c6163652f686f7374
import LeanGoModel.B666978747572652e746573742f7265706c6163652f6c6f6f702f696d706c

open LeanGoEmbed.B666978747572652e746573742f7265706c6163652f73616d65
namespace LeanGoModel.B666978747572652e746573742f7265706c6163652f73616d65

theorem sum_closed (n : UInt64) :
    (if n % 2 = 0 then n / 2 * (n + 1) else n * (n / 2 + 1))
      = UInt64.ofNat (n.toNat * (n.toNat + 1) / 2) := by
  apply UInt64.toNat_inj.mp
  have hlt := n.toNat_lt
  rcases Nat.mod_two_eq_zero_or_one n.toNat with hm | hm
  · have hk : n.toNat = 2 * (n.toNat / 2) := by omega
    generalize n.toNat / 2 = k at hk
    have h0 : n % 2 = 0 := by
      apply UInt64.toNat_inj.mp; simp [UInt64.toNat_mod]; omega
    simp only [h0, ↓reduceIte]
    have e : n.toNat * (n.toNat + 1) / 2 = k * (n.toNat + 1) := by
      rw [hk, Nat.mul_assoc, Nat.mul_div_cancel_left _ (by decide)]
    simp only [UInt64.toNat_mul, UInt64.toNat_div, UInt64.toNat_add, UInt64.toNat_ofNat', e]
    simp only [UInt64.reduceToNat, Nat.mul_mod_mod]
    rw [show n.toNat / 2 = k by omega]
  · have hk : n.toNat = 2 * (n.toNat / 2) + 1 := by omega
    generalize n.toNat / 2 = k at hk
    have h1 : ¬ n % 2 = 0 := by
      intro h; have := congrArg UInt64.toNat h; simp [UInt64.toNat_mod] at this; omega
    simp only [h1, ↓reduceIte]
    have e : n.toNat * (n.toNat + 1) / 2 = n.toNat * (k + 1) := by
      rw [show n.toNat + 1 = 2 * (k + 1) by omega, Nat.mul_left_comm, Nat.mul_div_cancel_left _ (by decide)]
    simp only [UInt64.toNat_mul, UInt64.toNat_div, UInt64.toNat_add, UInt64.toNat_ofNat', e]
    simp only [UInt64.reduceToNat]
    rw [show n.toNat / 2 = k by omega, Nat.mod_eq_of_lt (show k + 1 < 2 ^ 64 by omega)]

theorem SumToHost.proof.refines : SumToHost.obligation.refines := by
  intro n
  simp only [SumToHost, sumTo, Go.mod, Go.div]
  rw [← sum_closed n]
  by_cases h : n % 2 = 0 <;> simp [h, Bind.bind, Except.bind] <;> rfl

theorem firstOrHost.proof.refines : firstOrHost.obligation.refines := by
  intro xs d
  rcases xs with ⟨_ | ⟨a, l⟩⟩ <;> rfl

theorem ManhattanHost.proof.refines : ManhattanHost.obligation.refines := by
  intro p
  rfl

theorem GreetHost.proof.refines : GreetHost.obligation.refines := by
  intro s
  rfl

theorem FlipHost.proof.refines : FlipHost.obligation.refines := fun _ => rfl

theorem PickHost.proof.refines : PickHost.obligation.refines := by
  intro c a b
  cases c <;> rfl

theorem HalvesHost.proof.refines : HalvesHost.obligation.refines := fun _ _ => rfl

theorem CheckedHost.proof.refines : CheckedHost.obligation.refines := fun _ => rfl

theorem FirstIntHost.proof.refines : FirstIntHost.obligation.refines := by
  intro xs d
  rcases xs with ⟨_ | ⟨a, l⟩⟩ <;> rfl

theorem RenameHost.proof.refines : RenameHost.obligation.refines := fun _ => rfl

theorem IsSmallHost.proof.refines : IsSmallHost.obligation.refines := fun _ => rfl

theorem LimitHost.proof.refines : LimitHost.obligation.refines := rfl

theorem MottoHost.proof.refines : MottoHost.obligation.refines := rfl

theorem SameHost.proof.refines : SameHost.obligation.refines := fun _ => rfl

theorem WideHost.proof.refines : WideHost.obligation.refines := by
  intro x
  have h1 := x.toInt_lt
  have h2 := x.le_toInt
  simp [WideHost, wide]
  omega

theorem OptionalHost.proof.refines : OptionalHost.obligation.refines := fun _ => rfl

theorem ScaledHost.proof.refines : ScaledHost.obligation.refines := fun _ => rfl

end LeanGoModel.B666978747572652e746573742f7265706c6163652f73616d65

open LeanGoEmbed.B666978747572652e746573742f7265706c6163652f73706563 in
theorem LeanGoEmbed.B666978747572652e746573742f7265706c6163652f73706563.sumTo_closed (n : UInt8) :
    (sumTo n).toNat = n.toNat * (n.toNat + 1) / 2 := by
  fun_induction sumTo n with
  | case1 => rfl
  | case2 n h ih =>
    have h0 : n.toNat ≠ 0 := fun e => h (UInt8.toNat_inj.mp e)
    have hn := n.toNat_lt
    have hs : (n - 1).toNat = n.toNat - 1 := by
      simp only [UInt8.toNat_sub, UInt8.reduceToNat]; omega
    rw [UInt64.toNat_add, ih, hs, UInt8.toNat_toUInt64]
    generalize n.toNat = k at *
    obtain ⟨m, rfl⟩ : ∃ m, k = m + 1 := ⟨k - 1, by omega⟩
    have e : (m + 1) * (m + 1 + 1) = m * (m + 1) + (m + 1) * 2 := by
      rw [← Nat.mul_comm (m + 1) m, ← Nat.mul_add]
    have hb : m * (m + 1) ≤ 255 * 256 := Nat.mul_le_mul (by omega) (by omega)
    rw [Nat.add_sub_cancel, e, Nat.add_mul_div_right _ _ (by decide)]
    omega

theorem LeanGoModel.B666978747572652e746573742f7265706c6163652f686f7374.sumTo.proof.refines : LeanGoModel.B666978747572652e746573742f7265706c6163652f686f7374.sumTo.obligation.refines := by
  intro n
  have hn := n.toNat_lt
  have hb : n.toNat * (n.toNat + 1) ≤ 255 * 256 := Nat.mul_le_mul (by omega) (by omega)
  simp only [LeanGoModel.B666978747572652e746573742f7265706c6163652f686f7374.sumTo, Go.div]
  simp
  have hc : UInt64.ofInt (n.toNat : Int) = n.toUInt64 := by
    apply UInt64.toNat_inj.mp
    rw [UInt8.toNat_toUInt64, UInt64.ofInt, UInt64.toNat_ofNat']
    omega
  rw [hc]
  apply UInt64.toNat_inj.mp
  rw [LeanGoEmbed.B666978747572652e746573742f7265706c6163652f73706563.sumTo_closed, UInt64.toNat_div, UInt64.toNat_mul, UInt64.toNat_add, UInt8.toNat_toUInt64]
  simp only [UInt64.reduceToNat]
  rw [Nat.mod_eq_of_lt (show n.toNat + 1 < 2 ^ 64 by omega), Nat.mod_eq_of_lt (show _ < 2 ^ 64 by omega)]

theorem LeanGoModel.B666978747572652e746573742f7265706c6163652f686f7374.Swap.proof.refines : LeanGoModel.B666978747572652e746573742f7265706c6163652f686f7374.Swap.obligation.refines := by
  intro p k
  simp [LeanGoModel.B666978747572652e746573742f7265706c6163652f686f7374.Swap, LeanGoEmbed.B666978747572652e746573742f7265706c6163652f73706563.swap, pure, Except.pure]

theorem LeanGoModel.B666978747572652e746573742f7265706c6163652f6c6f6f702f696d706c.Succ.proof.refines : LeanGoModel.B666978747572652e746573742f7265706c6163652f6c6f6f702f696d706c.Succ.obligation.refines := fun _ => rfl

theorem LeanGoModel.B666978747572652e746573742f7265706c6163652f7479706573.DoubleHost.proof.refines : LeanGoModel.B666978747572652e746573742f7265706c6163652f7479706573.DoubleHost.obligation.refines := fun _ => rfl

theorem LeanGoModel.B666978747572652e746573742f7265706c6163652f7479706573.NextHost.proof.refines : LeanGoModel.B666978747572652e746573742f7265706c6163652f7479706573.NextHost.obligation.refines := by
  intro c
  cases c <;> rfl

theorem LeanGoModel.B666978747572652e746573742f7265706c6163652f7479706573.HalfHost.proof.refines : LeanGoModel.B666978747572652e746573742f7265706c6163652f7479706573.HalfHost.obligation.refines := fun _ => rfl

theorem LeanGoModel.B666978747572652e746573742f7265706c6163652f7479706573.FirstTextHost.proof.refines : LeanGoModel.B666978747572652e746573742f7265706c6163652f7479706573.FirstTextHost.obligation.refines := by
  intro xs d
  rcases xs with ⟨_ | ⟨a, l⟩⟩ <;> rfl
