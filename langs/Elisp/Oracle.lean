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
