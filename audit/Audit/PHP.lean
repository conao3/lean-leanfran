import Leanassay
import LeanPhpLib.Php

open Php

theorem intdiv_zero (x : Int) : Php.intdiv x 0 = .error .divisionByZero := rfl

theorem intdiv_overflow : Php.intdiv (-9223372036854775808) (-1) = .error .arithmeticError := rfl

theorem intdiv_ok (x y : Int) (h : y ≠ 0) (safe : ¬(x = -9223372036854775808 ∧ y = -1)) :
    Php.intdiv x y = .ok (x.tdiv y) := by
  simp [Php.intdiv, h, safe]

#assay Php.intdiv using intdiv_zero intdiv_ok intdiv_overflow

theorem mod_zero (x : Int) : Php.mod x 0 = .error .divisionByZero := rfl

theorem mod_ok (x y : Int) (h : y ≠ 0) :
    Php.mod x y = .ok (x.tmod y) := by
  simp [Php.mod, h]

#assay Php.mod using mod_zero mod_ok

theorem checked_limits :
    Php.checked (-9223372036854775809) = .error .overflow ∧
    Php.checked (-9223372036854775808) = .ok (-9223372036854775808) ∧
    Php.checked 9223372036854775807 = .ok 9223372036854775807 ∧
    Php.checked 9223372036854775808 = .error .overflow :=
  ⟨rfl, rfl, rfl, rfl⟩

#assay Php.checked using checked_limits
