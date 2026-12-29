import Leanassay
import LeanGoLib.Go

open Go

theorem div_zero (x : UInt32) : Go.div x 0 = .error .failed := rfl

theorem div_ok (x y : UInt32) (h : y ≠ 0) :
    Go.div x y = .ok (x / y) := by
  simp [Go.div, h]

#assay Go.div using div_zero div_ok

theorem mod_zero (x : UInt32) : Go.mod x 0 = .error .failed := rfl

theorem mod_ok (x y : UInt32) (h : y ≠ 0) :
    Go.mod x y = .ok (x % y) := by
  simp [Go.mod, h]

#assay Go.mod using mod_zero mod_ok
