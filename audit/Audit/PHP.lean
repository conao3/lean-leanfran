import Leanassay
import LeanPhpLib.Php

open Php

theorem intdiv_limits :
    intdiv 1 0 = .error .divisionByZero ∧
    intdiv (-9223372036854775808) (-1) = .error .arithmeticError ∧
    intdiv (-9223372036854775807) (-1) = .ok 9223372036854775807 ∧
    intdiv (-9223372036854775808) 1 = .ok (-9223372036854775808) ∧
    intdiv (-7) 3 = .ok (-2) :=
  ⟨rfl, rfl, rfl, rfl, rfl⟩

theorem checked_limits :
    checked (-9223372036854775809) = .error .overflow ∧
    checked (-9223372036854775808) = .ok (-9223372036854775808) ∧
    checked 9223372036854775807 = .ok 9223372036854775807 ∧
    checked 9223372036854775808 = .error .overflow :=
  ⟨rfl, rfl, rfl, rfl⟩

#assay intdiv checked using intdiv_limits checked_limits
