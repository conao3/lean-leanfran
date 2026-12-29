import Leanassay
import LeanDartLib.Dart

open LeanDartLib.Dart

#assay bigTdiv bigRem bigEmod

theorem nullBang_spec (x : Option Int) :
    nullBang x = x.elim (.error .nullCheck) Except.ok := by
  cases x <;> simp

#assay nullBang using nullBang_spec
