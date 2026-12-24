import LeanDartTest.Vectors

/-! The native program that prints the expected texts. -/

open LeanDartTest

def main : IO Unit := do
  for i in [0:Vectors.count] do IO.print (Vectors.vector i 0)
