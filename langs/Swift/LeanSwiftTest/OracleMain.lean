import LeanSwiftTest
open Vectors

def main : IO Unit := do
  for n in [0, 1, 17, 100] do
    IO.println (self n, mutualCount n, cps n, chain n, joined n)
    IO.println (← base n)
    match ← (effect n).toBaseIO with
    | .ok v => IO.println s!"ok {v}"
    | .error e => IO.println s!"error {e}"
  for x in [-18446744073709551619, -7, 0, 7, 18446744073709551619] do
    for y in [-3, 0, 3] do
      IO.println (trunc x y, rem x y, euclid x y, modulus x y)
    IO.println (big x.natAbs)
  IO.println (signed 9223372036854775807, unsigned 18446744073709551615)
  IO.println (rounded 16777216 1, doubles 16777216 1)
  IO.println (triple 4294967295)
  IO.println (mix 123 18446744073709551615)
  IO.println (atByte "猫🍎" ⟨3⟩)
  for s in ["", "猫🍎", "abcdefgh", literal] do IO.println (stringHash s)
  IO.println literal.toUTF8.data
  IO.println (grow 5 #[])
  IO.println (growBytes 5 ByteArray.empty).data
  IO.println (repeatChar 5 "a")
  IO.println (reverse (buildList 5 []) [])
