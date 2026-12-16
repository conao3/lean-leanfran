import LeanJavaModels

open LeanJavaModel.app.ModelCheck

private def showResult [ToString α] : Java.M α → IO Unit
  | .ok x => IO.println x
  | .error .divisionByZero => IO.println "divisionByZero"
  | .error .indexOutOfBounds => IO.println "indexOutOfBounds"
  | .error .empty => IO.println "empty"
  | .error _ => throw <| IO.userError "unexpected exception"

def main : IO Unit := do
  for x in ([0, -3, 7, Int32.minValue, Int32.maxValue] : List Int32) do
    for y in ([0, 1, -1, -2, 3, 33, 65] : List Int32) do
      IO.println (mix x y)
      showResult (divide x y)
      showResult (compute x.toInt y.toInt)
  for x in ([0, -3, 7, Int64.minValue, Int64.maxValue] : List Int64) do
    for y in ([0, 1, -1, -2, 3, 33, 65] : List Int64) do
      IO.println (mix64 x y)
      showResult (remain x y)
  let s := "a😀b"
  IO.println (LeanJavaModel.app.ModelCheck.length s)
  showResult (LeanJavaModel.app.ModelCheck.slice s 1 3)
  showResult (LeanJavaModel.app.ModelCheck.slice s (-1) 3)
  showResult (LeanJavaModel.app.ModelCheck.lookup [12, 42] 1)
  showResult (LeanJavaModel.app.ModelCheck.lookup [] (-1))
  showResult (LeanJavaModel.app.ModelCheck.opt (some 19))
  showResult (LeanJavaModel.app.ModelCheck.opt none)
  showResult (sum 10)
  showResult (LeanJavaModel.app.ModelCheck.rec 10)
  IO.println (LeanJavaModel.app.ModelCheck.fst (42, false))
  IO.println (LeanJavaModel.app.ModelCheck.smaller (-127) 321)
  IO.println (LeanJavaModel.app.ModelCheck.color .red)
  IO.println (LeanJavaModel.app.ModelCheck.point 18).x
  IO.println (LeanJavaModel.app.ModelCheck.shape (.line 11))
  IO.println (LeanJavaModel.app.ModelCheck.checked (.ok 22))
  IO.println (LeanJavaModel.app.ModelCheck.checked (.error "failed"))
