import Example

open Example

def main : IO Unit := do
  let n := 1234567890123456789012345678901234567890
  IO.println (square n)
  IO.println (sub 2 n)
  for x in [-(n : Int), -7, 0, 7] do
    for y in [-3, 0, 3] do
      IO.println (Example.div x y)
      IO.println (rem x y)
  IO.println (length "λ🙂")
  IO.println (quote "雪")
  IO.println (bigger n 7)
  IO.println (bigger 7 n)
  IO.println (total [])
  IO.println (total (offsets [1, 2, 3] n))
  IO.println (total (List.range 5000))
  let p := move ⟨-5, false, "猫"⟩ (-n)
  IO.println p.x
  IO.println p.visible
  IO.println p.label
  IO.println (score (.fork (choose true n) (.fork (choose false 3) (.leaf 7))))
  IO.println (count [false, true, false])
  for s in Example.reverse ["λ", "", "a"] do IO.println s
  IO.println (power 200)
  for d in [0, 17] do
    IO.println (quotient n d)
    IO.println (residue n d)
  IO.println (magnitude (signed literal))
  IO.println (toggle ⟨true⟩).enabled
  IO.println (match Example.flip .red with | .red => "red" | .blue => "blue")
  IO.println (readToken (token n))
  IO.println (advance n 17)
  for k in [0, 1, 3, 50] do IO.println (composed k 5)
  for x in [0, 9, 10, 127, 128, n] do IO.println (describe x (-(x : Int)) (x > 10))
  for (a, b) in [(0, 0), (0, 6), (12, 18), (n, n * 7), (n + 1, 12)] do IO.println (Example.gcd a b)
  for x in [0, 1, 2, 2 ^ 61 - 1, 2 ^ 61, 2 ^ 100 - 1] do IO.println (Example.log2 x)
  for x in [-(n : Int), -7, 0, 7] do
    for y in [-3, 0, 3] do
      for f in [Example.tdiv, Example.tmod, Example.fdiv, Example.fmod] do IO.println (f x y)
    IO.println (split x)
  for b in [0, 3, 100] do
    for x in bits n b do IO.println x
  for (a, b) in [("", "a"), ("b", "a"), ("λ", "🙂"), ("a", "a")] do IO.println (before a b)
  IO.println (bytes "aλ雪🙂")
  IO.println (Example.join [])
  IO.println (Example.join ["a", "λ", "b"])
  IO.println symbols
  IO.println (sumUntil [1, 5, 2, 9, 4])
  for m in [Mix.none, .mixed true n false, .text "é"] do
    match mix m with
    | .none => IO.println "none"
    | .mixed a k b => IO.println s!"mixed {a} {k} {b}"
    | .text s => IO.println s!"text {s}"
  for limits in [none, some (1, n)] do
    let c := update ⟨"host", [3, 1, 2], limits, true, true⟩
    IO.println s!"{c.name} {c.ports[0]!} {c.active} {c.hidden}"
    if let some (a, b) := c.limits then IO.println s!"{a} {b}"

  IO.println (nextByte 255)
  IO.println (subWord 0)
  IO.println (shiftWord 0x80000001)
  IO.println (mulWord 0xffffffffffffffff)
  IO.println (flipWord 1)
  IO.println (addSigned 127)
  IO.println (negSigned (-32768))
  IO.println (shiftSigned (-9))
  for y in [-1, 0, 3] do IO.println (divSigned (-9223372036854775808) y)
  IO.println (widenSigned (-1))
  IO.println (code '🙂')
  IO.println (doubleFloat 1.25 == 2.5)
  IO.println (keepUnit ())
  IO.println (index 4)
  for x in [none, some false, some true] do
    match maybeFlag x with
    | none => IO.println "none"
    | some b => IO.println b
  for x in [Except.error "failed", .ok (3, false)] do
    match outcome x with
    | .error msg => IO.println msg
    | .ok (n, b) => IO.println s!"{n} {b}"
  for x in appendIndex #[-128, 127] do IO.println x
  for x in (appendByte ⟨#[0, 255]⟩).data do IO.println x
  IO.println (span ⟨2, 5, by decide⟩)
  IO.println (positive ⟨7, by decide⟩).val
  IO.println (ping 50001 0)
