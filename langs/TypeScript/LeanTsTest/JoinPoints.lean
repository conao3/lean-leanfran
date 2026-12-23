/-! Functions whose IR has join points that several branches jump to, in sequence. -/

namespace LeanTsTest.JoinPoints

structure Fields where
  a : Nat
  b : Nat
  c : String
  d : Nat
  e : Nat
  f : String
  g : Nat
  h : Nat

def Fields.show (s : Fields) : String :=
  s!"{s.a} {s.b} {s.c} {s.d} {s.e} {s.f} {s.g} {s.h}"

/-- One field update after the other: each reuses the cell of `s` or allocates a new one, and
    each `if` meets at a join point. -/
@[noinline] def update (k : Nat) (s : Fields) : Fields :=
  let s := if k % 2 = 0 then { s with a := s.a + k } else { s with b := s.b + 1 }
  let s := if k % 3 = 0 then { s with c := s.c ++ "c" } else { s with d := s.d + s.a }
  let s := if k % 5 = 0 then { s with e := s.e + s.b } else { s with f := s.f.push 'f' }
  let s := if k % 7 = 0 then { s with g := s.g + s.d } else { s with h := s.h + s.e }
  if k % 4 = 1 then { s with a := s.h, c := s.f } else { s with b := s.g, f := s.c }

/-- `n` sequential `if`s on `x` whose values meet at a join point each. -/
macro "chain " n:num x:ident k:ident : term => do
  let mut body ← `($x)
  for i in (List.range n.getNat).reverse do
    let i := Lean.quote (i + 2)
    body ← `(let $x := if $k % $i = 0 then $x * 3 + $k else if $k % $i = 1 then $x + $i else $x - 1; $body)
  return body

-- `maint/TypeScript/test-diff.sh` compares the sizes of the generated `chain4` and `chain8`.
@[noinline] def chain4 (k x : Nat) : Nat := chain 4 x k
@[noinline] def chain8 (k x : Nat) : Nat := chain 8 x k

/-- Scalars bound in one block and read in the others. -/
@[noinline] def scalars (n : UInt32) (w : UInt64) (x : Float) (b : Bool) : String :=
  let m := n * 2654435761
  let v := w ^^^ 0x9e3779b97f4a7c15
  let c := if n % 3 == 0 then !b else if n % 3 == 1 then b else m > n
  let m := if c then m + 1 else if b then m - n else m ^^^ 7
  let v := if c then v * 3 else if m > 1000 then v + 1 else v >>> 3
  let y := if b then x * 2 else if c then x + 0.5 else 0.25
  let z : UInt8 := if c && b then 1 else if y > 2 then n.toNat.toUInt8 else 3
  let o := if v % 2 == 0 then Ordering.lt else if z > 2 then .gt else .eq
  let r := match o with | .lt => m + 1 | .eq => m | .gt => m - 1
  s!"{c} {m} {v} {y} {z} {r} {n} {w}"

/-- Tail calls of itself from the blocks. The params swap, so they are rebound at once. -/
@[noinline] def loop (n a b : Nat) (acc : Array Nat) : Array Nat :=
  match n with
  | 0 => acc.push a |>.push b
  | n + 1 =>
    let a := if n % 3 = 0 then a + b else if n % 3 = 1 then a * 2 else a - 1
    let acc := if a % 2 = 0 then acc.push a else if n % 5 = 0 then acc.pop else acc
    if (a + b) % 7 = 0 then loop n b (a % 1000) acc
    else if a % 11 = 0 then loop n a (b % 1000 + 1) (acc.push b)
    else loop n (b % 1000) a acc

mutual

/-- Tail calls of another function from the blocks. -/
@[noinline] def ping (n a : Nat) : Nat :=
  match n with
  | 0 => a
  | n + 1 =>
    let a := if n % 3 = 0 then a + 1 else if n % 3 = 1 then a * 2 else a - 1
    let a := if a % 5 = 0 then a + n else if a % 5 = 1 then a / 2 else a
    if a % 2 = 0 then pong n a else pong n (a + 1)

@[noinline] def pong (n a : Nat) : Nat :=
  match n with
  | 0 => a + 1
  | n + 1 =>
    let a := if n % 4 = 0 then a + 3 else if n % 4 = 1 then a % 1000 else a
    if a % 3 = 0 then ping n (a + 2) else ping n a

end

/-- A tail call of a closure from the blocks. -/
@[noinline] def cps (n a : Nat) (k : Nat → Nat) : Nat :=
  let a := if n % 3 = 0 then a + 1 else if n % 3 = 1 then a * 2 else a - 1
  let a := if a % 5 = 0 then a + n else if a % 5 = 1 then a / 2 else a
  match n with
  | 0 => k a
  | n + 1 => cps n a fun x => k (if x % 2 = 0 then x + a % 10 else x)

@[noinline] def seed (n : Nat) : Nat := n * 7919 % 1000

/-- A constant with a dispatch loop. -/
def constant : Nat :=
  let x := seed 12
  let y := seed 13
  let x := if x % 3 = 0 then x + y else if x % 3 = 1 then x * y else x - 1
  let y := if y % 3 = 0 then x + y else if y % 3 = 1 then x * y else y - 1
  let x := if y % 5 = 0 then x + y else if x % 5 = 1 then x * y else x - 1
  x * 10 + y

/-- Exceptions and early exits: each check jumps to the continuation or leaves. -/
def parse (s : String) : Except String (Int × Nat) := do
  let mut cs := s.toList
  let mut sign := 1
  if let '-' :: rest := cs then
    sign := -1
    cs := rest
  else if let '+' :: rest := cs then
    cs := rest
  if cs.isEmpty then throw "empty"
  let mut value := 0
  let mut digits := 0
  for c in cs do
    if c == '_' then continue
    if c == ';' then break
    if !c.isDigit then throw s!"bad digit {c}"
    value := value * 10 + (c.toNat - 48)
    digits := digits + 1
  if digits == 0 then throw "no digits"
  return (sign * value, digits)

def main : IO Unit := do
  let start : Fields := ⟨1, 2, "", 3, 4, "", 5, 6⟩
  let mut s := start
  for k in [0:120] do
    s := update k s
    if k % 20 = 0 then IO.println s.show
    -- `start` is shared, `s` is not
    if k % 20 = 1 then IO.println (update k start).show
  IO.println s.show
  IO.println start.show
  for k in [0:40] do
    IO.println s!"{chain4 k 100} {chain8 k 100}"
  for n in [0:24] do
    IO.println (scalars (n.toUInt32 * 97) (n.toUInt64 * 0x123456789abcdef) (n.toFloat / 4) (n % 2 == 0))
  for n in [0:30] do
    IO.println s!"{loop n 3 5 #[]} {ping n 3} {pong n 4} {cps n 5 (· + 1)}"
  IO.println s!"{(loop 100000 3 5 #[]).size} {ping 100001 3} {cps 1000 5 (· * 2)}"
  IO.println s!"{constant} {constant}"
  for input in ["", "-", "12", "-3_4", "+5;x", "1x", "_", "--1", "007"] do
    match parse input with
    | .ok (v, n) => IO.println s!"{input}: {v} {n}"
    | .error e => IO.println s!"{input}: {e}"

end LeanTsTest.JoinPoints
