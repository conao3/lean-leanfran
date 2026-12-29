import Leanassay
import LeanGoLib.Go

local instance : Plausible.Arbitrary Int32 where
  arbitrary := Int32.ofInt <$> Plausible.Arbitrary.arbitrary

theorem div_zero (x : Int32) : Go.div x 0 = .error .failed := rfl

theorem div_ok (x y : Int32) (h : y ≠ 0) :
    Go.div x y = .ok (x / y) := by
  simp [Go.div, h]

theorem mod_zero (x : Int32) : Go.mod x 0 = .error .failed := rfl

theorem mod_ok (x y : Int32) (h : y ≠ 0) :
    Go.mod x y = .ok (x % y) := by
  simp [Go.mod, h]

#assay Go.div Go.mod using div_zero div_ok mod_zero mod_ok
