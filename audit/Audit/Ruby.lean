import Leanassay
import LeanRubyLib.Ruby

open Ruby

theorem div_zero (x : Int) : Ruby.div x 0 = .error .divisionByZero := rfl

theorem div_ok (x y : Int) (h : y ≠ 0) :
    Ruby.div x y = .ok (x.fdiv y) := by
  simp [Ruby.div, h]

#assay Ruby.div using div_zero div_ok

theorem rem_zero (x : Int) : Ruby.rem x 0 = .error .divisionByZero := rfl

theorem rem_ok (x y : Int) (h : y ≠ 0) :
    Ruby.rem x y = .ok (x.fmod y) := by
  simp [Ruby.rem, h]

#assay Ruby.rem using rem_zero rem_ok

theorem nat_ok (x : Int) (h : 0 ≤ x) : Ruby.nat x = .ok x.toNat := by
  simp [Ruby.nat, Int.not_lt.mpr h]

theorem nat_negative (x : Int) (h : x < 0) : Ruby.nat x = .error .range := by
  simp [Ruby.nat, h]

#assay Ruby.nat using nat_ok nat_negative
