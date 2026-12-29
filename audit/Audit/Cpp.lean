import Leanassay
import LeanCppLib.Cpp

open Cpp

theorem shift_limits :
    shiftCount 32 (-1) = .error .invalidShift ∧
    shiftCount 32 0 = .ok 0 ∧
    shiftCount 32 31 = .ok 31 ∧
    shiftCount 32 32 = .error .invalidShift :=
  ⟨rfl, rfl, rfl, rfl⟩

theorem divisor_limits :
    checkDivisor Int32 1 0 = .error .divisionByZero ∧
    checkDivisor Int32 (-2147483648) (-1) = .error .signedOverflow ∧
    checkDivisor Int32 (-2147483647) (-1) = .ok () ∧
    checkDivisor Int32 (-2147483648) 1 = .ok () :=
  ⟨rfl, rfl, rfl, rfl⟩

#assay shiftCount checkDivisor using shift_limits divisor_limits
