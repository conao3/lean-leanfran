import Leanassay
import LeanSwiftLib.Swift

open Swift

theorem byte_limits :
    checked (α := UInt8) (-1) = .error .overflow ∧
    checked (α := UInt8) 0 = .ok 0 ∧
    checked (α := UInt8) 255 = .ok 255 ∧
    checked (α := UInt8) 256 = .error .overflow :=
  ⟨rfl, rfl, rfl, rfl⟩

#assay checked using checked_ok byte_limits

theorem int_add (x y : Int) (h : -(2 ^ 63) ≤ x + y ∧ x + y < 2 ^ 63) :
    Swift.add x y = .ok (x + y) :=
  plus_ok (x := x) (y := y) h

theorem int_sub (x y : Int) (h : -(2 ^ 63) ≤ x - y ∧ x - y < 2 ^ 63) :
    Swift.sub x y = .ok (x - y) :=
  minus_ok (x := x) (y := y) h

theorem int_mul (x y : Int) (h : -(2 ^ 63) ≤ x * y ∧ x * y < 2 ^ 63) :
    Swift.mul x y = .ok (x * y) :=
  times_ok (x := x) (y := y) h

#assay Swift.add Swift.sub Swift.mul using int_add int_sub int_mul
