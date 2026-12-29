import Leanassay
import LeanPythonLib.Py

open Py

theorem floordiv_zero (x : Int) : Py.floordiv x 0 = .error .zeroDivisionError := rfl

theorem floordiv_ok (x y : Int) (h : y ≠ 0) :
    Py.floordiv x y = .ok (x.fdiv y) := by
  simp [Py.floordiv, h]
  rfl

#assay Py.floordiv using floordiv_zero floordiv_ok

theorem mod_zero (x : Int) : Py.mod x 0 = .error .zeroDivisionError := rfl

theorem mod_ok (x y : Int) (h : y ≠ 0) :
    Py.mod x y = .ok (x.fmod y) := by
  simp [Py.mod, h]
  rfl

#assay Py.mod using mod_zero mod_ok

theorem abs_magnitude (x : Int) : Py.abs x = (x.natAbs : Int) := by
  unfold Py.abs
  split <;> omega

#assay Py.abs using abs_magnitude
#assay Py.range using Py.range_mem
