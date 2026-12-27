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
  for words in [int8Words, int16Words, int32Words, int64Words, isizeWords, uint8Words, uint16Words,
      uint32Words, uint64Words, usizeWords, natBits, floatBits, arrays,
      strings, recent, casts] do
    IO.println (words 0)
  IO.println ([0, 1, 2147483648, 4294967295].map double)
  for x in integers do
    IO.println (" ".intercalate (integers.map fun y => s!"{intLand x y} {intLor x y} {intXor x y}"))
    IO.println (" ".intercalate ([0, 1, 2, 3, 63, 64, 65].map fun n => toString (x ^ n)))
  IO.println (#[4, 5, 6].size, #[4, 5, 6][1]!, #[4, 5, 6][2]!, (-1 : Int64).toInt)
  let dir := "test-out/io-diff"
  let ro ← IO.Process.output {
    cmd := "/bin/sh"
    args := #["-c", "chmod -R u+w \"$1\" 2>/dev/null || true; rm -rf \"$1\" && mkdir -p \"$1\" && printf ro >\"$1/ro.txt\" && chmod 0444 \"$1/ro.txt\" && [ \"$(id -u)\" != 0 ]", "sh", dir] }
  IO.println (← ioVectors dir (ro.exitCode == 0))
  discard <| IO.Process.output {
    cmd := "/bin/sh"
    args := #["-c", "chmod -R u+w \"$1\" 2>/dev/null || true; rm -rf \"$1\"", "sh", dir] }
