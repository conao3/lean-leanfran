import Leanassay
import LeanJavaLib.Java

theorem div_zero (x : Int) : Java.div x 0 = .error .divisionByZero := rfl

theorem div_ok (x y : Int) (h : y ≠ 0) :
    Java.div x y = .ok (x.tdiv y) := by
  simp [Java.div, h]

theorem rem_zero (x : Int) : Java.rem x 0 = .error .divisionByZero := rfl

theorem rem_ok (x y : Int) (h : y ≠ 0) :
    Java.rem x y = .ok (x.tmod y) := by
  simp [Java.rem, h]

#assay Java.div Java.rem using div_zero div_ok rem_zero rem_ok
