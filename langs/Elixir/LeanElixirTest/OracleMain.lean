import LeanElixirTest
open Vectors

def main : IO Unit := do
  for n in [0, 1, 17, 100] do
    IO.println [self n, mutualCount n, cps n, chain n, joined n, nested n, nestedClosure n]
    IO.println (← base n)
    match ← (effect n).toBaseIO with
    | .ok v => IO.println s!"ok {v}"
    | .error e => IO.println s!"error {e}"
  for x in [-18446744073709551619, -7, 0, 7, 18446744073709551619] do
    for y in [-3, 0, 3] do
      IO.println [trunc x y, rem x y, euclid x y, modulus x y]
    IO.println (big x.natAbs)
  IO.println (signed 9223372036854775807, unsigned 18446744073709551615)
  IO.println (rounded 16777216 1, doubles 16777216 1)
  IO.println (triple 4294967295)
  IO.println (mix 123 18446744073709551615)
  IO.println (atByte "猫🍎" ⟨3⟩)
  for s in ["", "猫🍎", "abcdefgh", literal] do IO.println (stringHash s)
  IO.println literal.toUTF8.data
  IO.println aConstant
  IO.println (grow 5 #[])
  IO.println (growBytes 5 ByteArray.empty).data
  IO.println (repeatChar 5 "a")
  IO.println (reverse (buildList 5 []) [])
  for words in [int8Words, int16Words, int32Words, int64Words, isizeWords, uint8Words, uint16Words,
      uint32Words, uint64Words, usizeWords, natBits, arrays, strings, positions,
      slices, arrayOps, floats, casts, fields, shapes, effects, names, numbers, signedNumbers,
      bounded, floatBits, singleRounding, manyCalls, applications, recent] do
    IO.println (words 0)
  IO.println ([0, 1, 2147483648, 4294967295].map double)
  for x in integers do
    IO.println (" ".intercalate (integers.map fun y => s!"{intLand x y} {intLor x y} {intXor x y}"))
    IO.println (" ".intercalate ([0, 1, 2, 3, 63, 64, 65].map fun n => toString (x ^ n)))
  IO.println [(#[4, 5, 6].size : Int), #[4, 5, 6][1]!, #[4, 5, 6][2]!, (-1 : Int64).toInt]
  IO.println (← fileRoundTrip "test-out/file.txt" "hello 🌱")
  IO.println (← refRoundTrip 41)
  IO.println (← missing "test-out/missing/file")
  hello literal
