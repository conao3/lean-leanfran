import Leanassay
import LeanJavaLib.Java

open Java

theorem div_zero (x : Int) : Java.div x 0 = .error .divisionByZero := rfl

theorem div_ok (x y : Int) (h : y ≠ 0) :
    Java.div x y = .ok (x.tdiv y) := by
  simp [Java.div, h]

#assay Java.div using div_zero div_ok

theorem rem_zero (x : Int) : Java.rem x 0 = .error .divisionByZero := rfl

theorem rem_ok (x y : Int) (h : y ≠ 0) :
    Java.rem x y = .ok (x.tmod y) := by
  simp [Java.rem, h]

#assay Java.rem using rem_zero rem_ok

theorem compare_spec (x y : Int) :
    Java.compare x y = if y < x then 1 else if x = y then 0 else -1 := by
  unfold Java.compare
  repeat' first | rfl | split | omega

#assay Java.compare using compare_spec
