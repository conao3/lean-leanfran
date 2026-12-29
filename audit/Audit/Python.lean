import Leanassay
import LeanPythonLib.Py

theorem floordiv_zero (x : Int) : Py.floordiv x 0 = .error .zeroDivisionError := rfl

theorem floordiv_ok (x y : Int) (h : y ≠ 0) :
    Py.floordiv x y = .ok (x.fdiv y) :=
  ite_eq_right h

theorem mod_zero (x : Int) : Py.mod x 0 = .error .zeroDivisionError := rfl

theorem mod_ok (x y : Int) (h : y ≠ 0) :
    Py.mod x y = .ok (x.fmod y) :=
  ite_eq_right h

#assay Py.floordiv Py.mod using floordiv_zero floordiv_ok mod_zero mod_ok
#assay Py.range
