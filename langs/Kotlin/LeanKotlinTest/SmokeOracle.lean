import LeanKotlinTest.Smoke

open LeanKotlinTest

/-- `tests/smoke/Main.kt` prints the same lines from the generated object. -/
def main : IO Unit := do
  let values : List UInt32 := [0, 1, 2, 10, 11, 0x7fffffff, 0x80000000, 0x9e3779b9, 0xfffffffe, 0xffffffff]
  IO.println s!"limit {Smoke.limit}"
  for a in values do
    IO.println s!"mix {a} {Smoke.mix a}"
    for b in values do
      IO.println s!"{a} {b} {Smoke.add a b} {Smoke.larger a b} {Smoke.clamp a b}"
