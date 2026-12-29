import Leanassay
import LeanZigLib.Zig

open LeanZigLib

theorem byte_ok (n : Int) (h : 0 ≤ n ∧ n ≤ 255) :
    checked (α := UInt8) n = .ok (UInt8.ofInt n) :=
  checked_ok h

theorem byte_limits :
    checked (α := UInt8) (-1) = .error .overflow ∧
    checked (α := UInt8) 0 = .ok 0 ∧
    checked (α := UInt8) 255 = .ok 255 ∧
    checked (α := UInt8) 256 = .error .overflow :=
  ⟨rfl, rfl, rfl, rfl⟩

#assay checked using byte_ok byte_limits

theorem byte_div_ok (x y : UInt8) (h : Fixed.toInt y ≠ 0) : uDiv x y = .ok (x / y) :=
  uDiv_ok h

theorem byte_mod_ok (x y : UInt8) (h : Fixed.toInt y ≠ 0) : uMod x y = .ok (x % y) :=
  uMod_ok h

theorem div_zero (x : UInt8) : uDiv x 0 = .error .divisionByZero := rfl

theorem mod_zero (x : UInt8) : uMod x 0 = .error .divisionByZero := rfl

#assay uDiv uMod using byte_div_ok byte_mod_ok div_zero mod_zero
