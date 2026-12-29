import Leanassay
import LeanTsLib.Ts

theorem abs_magnitude (a : Int) : Ts.abs a = (a.natAbs : Int) := by
  unfold Ts.abs
  split <;> omega

#assay Ts.abs using Ts.abs_nonneg abs_magnitude
#assay Ts.range Ts.mem
