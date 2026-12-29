import LeanRubyTest

open Vectors

def main : IO Unit := do
  for x in [-17, 17, -18446744073709551617, 18446744073709551617] do
    for y in [-5, 0, 5] do
      IO.println s!"{trunc x y} {rem x y} {euclid x y} {modulus x y}"
    IO.println (signed x)
    IO.println (unsigned x.natAbs)
  IO.println (rounded 16777216 1)
  IO.println literal
  for i in [1, 8, 2 ^ 100] do IO.println (advance "a雪🍎" i)
  for s in ["", "12345678", "雪🍎", "a long string 日本"] do IO.println (hashText s)
  IO.println (← base 9)
  for x in [0, 1] do
    match ← (effect x).toBaseIO with
    | .ok n => IO.println s!"0 {n}"
    | .error n => IO.println s!"1 {n}"
  IO.println (grow 5 #[])
  IO.println (repeatChar 5 "")
  IO.println (buildList 5 [])
  IO.println (joined 0)
  IO.println (recent 0)
  IO.println (casts 0)
  IO.println (joined 10)
  IO.println (reverse (buildList 5 []) [])
  hello (← fileRoundTrip "test-out/native.txt" "hello 🌱")
  IO.println (← refRoundTrip 41)
  let dir := "test-out/io-diff"
  let ro ← IO.Process.output {
    cmd := "/bin/sh"
    args := #["-c", "chmod -R u+w \"$1\" 2>/dev/null || true; rm -rf \"$1\" && mkdir -p \"$1\" && printf ro >\"$1/ro.txt\" && chmod 0444 \"$1/ro.txt\" && [ \"$(id -u)\" != 0 ]", "sh", dir] }
  IO.println (← ioVectors dir (ro.exitCode == 0))
  discard <| IO.Process.output {
    cmd := "/bin/sh"
    args := #["-c", "chmod -R u+w \"$1\" 2>/dev/null || true; rm -rf \"$1\"", "sh", dir] }
