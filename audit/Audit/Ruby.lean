import Leanassay
import LeanRubyLib.Ruby

theorem div_zero (x : Int) : Ruby.div x 0 = .error .divisionByZero := rfl

theorem div_ok (x y : Int) (h : y ≠ 0) :
    Ruby.div x y = .ok (x.fdiv y) := by
  simp [Ruby.div, h]

theorem rem_zero (x : Int) : Ruby.rem x 0 = .error .divisionByZero := rfl

theorem rem_ok (x y : Int) (h : y ≠ 0) :
    Ruby.rem x y = .ok (x.fmod y) := by
  simp [Ruby.rem, h]

#assay Ruby.div Ruby.rem using div_zero div_ok rem_zero rem_ok
