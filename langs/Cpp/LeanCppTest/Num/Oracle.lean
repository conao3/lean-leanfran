/-! Prints the results of compiled Lean for the arbitrary-precision runtime of C++.

A line is `operation argument... = result...`. Integers are in hexadecimal, so that the
comparison does not depend on the decimal conversion under test. -/

namespace LeanCppTest.Num

def hexNat (n : Nat) : String := String.ofList (Nat.toDigits 16 n)

def hexInt : Int → String
  | .ofNat n => hexNat n
  | .negSucc n => "-" ++ hexNat (n + 1)

/-- Values around the word sizes, with more than 30 digits and with extreme limbs. -/
def edges : Array Nat := Id.run do
  let mut out := #[0, 1, 2, 3, 7, 10, 999999999, 1000000000, 1000000001]
  for e in [31, 32, 53, 63, 64, 96, 128] do
    out := out ++ #[2 ^ e - 1, 2 ^ e, 2 ^ e + 1]
  return out ++ #[
    123456789012345678901234567890, 987654321098765432109876543210987654321,
    10 ^ 30, 10 ^ 45 - 1, 2 ^ 200 - 2 ^ 100, 3 ^ 150]

/-- A deterministic sequence of 64-bit words. -/
def next (s : UInt64) : UInt64 :=
  let s := s ^^^ (s <<< 13)
  let s := s ^^^ (s >>> 7)
  s ^^^ (s <<< 17)

/-- A number of up to `limbs` limbs. Half of the limbs have extreme values, which reach the rare
branches of the division. -/
def randomNat (limbs : Nat) (s : UInt64) : Nat × UInt64 := Id.run do
  let mut s := next s
  let mut n := 0
  for _ in [0:(s >>> 20).toNat % limbs + 1] do
    s := next s
    let word := (s >>> 32).toNat
    let limb := match (s >>> 8).toNat % 12 with
      | 0 => 0 | 1 => 1 | 2 => 0xFFFFFFFF | 3 => 0xFFFFFFFE | 4 => 0x80000000 | 5 => 0x7FFFFFFF
      | _ => word
    n := n * 2 ^ 32 + limb
  return (n, s)

def natOps (a b : Nat) : IO Unit := do
  let x := hexNat a
  let y := hexNat b
  let row (op : String) (r : String) := IO.println s!"{op} {x} {y} = {r}"
  row "nadd" (hexNat (a + b))
  row "nsub" (hexNat (a - b))
  row "nmul" (hexNat (a * b))
  row "ndivmod" s!"{hexNat (a / b)} {hexNat (a % b)}"
  row "ngcd" (hexNat (Nat.gcd a b))
  row "nand" (hexNat (a &&& b))
  row "nor" (hexNat (a ||| b))
  row "nxor" (hexNat (a ^^^ b))
  row "ncmp" (if a < b then "-1" else if a = b then "0" else "1")

def intOps (a b : Int) : IO Unit := do
  let x := hexInt a
  let y := hexInt b
  let row (op : String) (r : String) := IO.println s!"{op} {x} {y} = {r}"
  row "iadd" (hexInt (a + b))
  row "isub" (hexInt (a - b))
  row "imul" (hexInt (a * b))
  row "itdiv" (hexInt (a.tdiv b))
  row "itmod" (hexInt (a.tmod b))
  row "iediv" (hexInt (a.ediv b))
  row "iemod" (hexInt (a.emod b))
  row "ifdiv" (hexInt (a.fdiv b))
  row "ifmod" (hexInt (a.fmod b))
  row "icmp" (if a < b then "-1" else if a = b then "0" else "1")

def bits64 (x : Float) : String := hexNat x.toBits.toNat
def bits32 (x : Float32) : String := hexNat x.toBits.toNat

def unary (n : Nat) : IO Unit := do
  let x := hexNat n
  IO.println s!"nlog2 {x} = {hexNat (Nat.log2 n)}"
  for i in [Int.ofNat n, -Int.ofNat n] do
    let x := hexInt i
    IO.println s!"idec {x} = {i}"
    IO.println s!"ineg {x} = {hexInt (-i)}"
    IO.println s!"ifloat {x} = {bits64 (Float.ofInt i)} {bits32 (Float32.ofInt i)}"
  IO.println s!"ndec {x} = {n}"
  IO.println s!"nfloat {x} = {bits64 (Float.ofNat n)} {bits32 (Float32.ofNat n)}"

def shifts (n : Nat) : IO Unit := do
  for s in [0, 1, 31, 32, 33, 63, 64, 65, 127, 128, 129, 500] do
    IO.println s!"nshl {hexNat n} {hexNat s} = {hexNat (n <<< s)}"
    IO.println s!"nshr {hexNat n} {hexNat s} = {hexNat (n >>> s)}"

/-- The decimal number `m * 10 ^ e` in some of its spellings, with both signs. -/
def decimal (m : Nat) (e : Int) : IO Unit := do
  let x := match e with
    | .ofNat e => Float.ofScientific m false e
    | .negSucc e => Float.ofScientific m true (e + 1)
  let digits := (toString m).toList
  let first := String.ofList (digits.take 1)
  let rest := String.ofList (digits.drop 1)
  let mut texts := [s!"{m}e{e}", s!"{m}.000e{e}"]
  -- JSON has no number with a leading zero, such as `00`.
  if m ≠ 0 then texts := s!"{m}0E{e - 1}" :: texts
  if e ≥ 0 then texts := s!"{m}e+{e}" :: texts
  if e = 0 then texts := toString m :: texts
  if rest ≠ "" then
    texts := s!"{first}.{rest}e{e + rest.length}" :: texts
  if e < 0 ∧ e > -1200 then
    let k := e.natAbs
    let padded := List.replicate (k + 1 - digits.length) '0' ++ digits
    let cut := padded.length - k
    texts := s!"{String.ofList (padded.take cut)}.{String.ofList (padded.drop cut)}" :: texts
  for text in texts do
    IO.println s!"dec64 {text} = {bits64 x}"
    IO.println s!"dec64 -{text} = {bits64 (Float.neg x)}"

/-- `num * 2 ^ e` written exactly in decimal, and its neighbours in the last digit and far below. -/
def around (num : Nat) (e : Int) : IO Unit := do
  let (m, p) : Nat × Int := match e with
    | .ofNat e => (num * 2 ^ e, 0)
    | .negSucc k => (num * 5 ^ (k + 1), -(Int.ofNat (k + 1)))
  decimal m p
  decimal (m + 1) p
  decimal (m - 1) p
  decimal (m * 10 ^ 60 + 1) (p - 60)
  decimal (m * 10 ^ 60 - 1) (p - 60)

def main : IO Unit := do
  for a in edges do
    unary a
    shifts a
    for e in [0, 1, 2, 3, 5, 8, 17, 64] do
      IO.println s!"npow {hexNat a} {hexNat e} = {hexNat (a ^ e)}"
    for b in edges do
      natOps a b
      for x in [Int.ofNat a, -Int.ofNat a] do
        for y in [Int.ofNat b, -Int.ofNat b] do
          intOps x y
  let mut s : UInt64 := 0x9E3779B97F4A7C15
  for i in [0:3000] do
    let (a, s1) := randomNat 9 s
    let (b, s2) := randomNat 5 s1
    s := s2
    natOps a b
    intOps (if i % 2 = 0 then a else -a) (if i % 4 < 2 then b else -b)
    -- Near a multiple of the divisor.
    natOps (a * b - 1) b
    unary a
    if i % 20 = 0 then shifts a
  -- Ties of the conversions to binary64 and binary32, and double rounding through binary64.
  for digits in [24, 53] do
    for low in [0, 1, 2, 3] do
      for e in [1, 2, 11, 12, 40, 41, 75, 103, 104, 105, 200, 970, 971] do
        let n := (2 ^ (digits - 1) + low) * 2 ^ e
        let half := 2 ^ (e - 1)
        for m in [n, n + half, n + half - 1, n + half + 1] do unary m
        let top := (2 ^ digits - 1 - low) * 2 ^ e
        for m in [top, top + half, top + half - 1, top + half + 1] do unary m
  unary (2 ^ 60 + 2 ^ 36 + 1)
  unary (2 ^ 1024)
  unary (2 ^ 1200)
  -- Decimal numbers with the usual spellings.
  for m in [0, 1, 2, 5, 9, 17, 123456789, 9007199254740993, 9007199254740992, 17976931348623157,
      17976931348623158, 17976931348623159, 22250738585072014, 22250738585072011, 49406564584124654,
      24703282292062327, 24703282292062328, 123456789012345678901234567890] do
    for e in [-400, -345, -340, -339, -324, -323, -308, -300, -40, -23, -22, -3, -1, 0, 1, 10, 22, 23,
        40, 100, 280, 292, 293, 300, 308, 309, 330] do
      decimal m e
  -- Exact midpoints around zero, the subnormal numbers, the least normal number and the greatest.
  for k in [1, 2, 3, 4, 5, 2 ^ 52 - 1, 2 ^ 52, 2 ^ 53 - 3, 2 ^ 53 - 2, 2 ^ 53 - 1, 2 ^ 53,
      2 ^ 53 + 1, 2 ^ 53 + 2, 2 ^ 53 + 3] do
    around k (-1075)
  for k in [2 ^ 53 + 1, 2 ^ 53 + 3, 2 ^ 54 - 1, 2 ^ 54 - 2, 2 ^ 54 - 3] do
    for e in [-1074, -600, -54, -53, -1, 0, 1, 60, 500, 969, 970] do
      around k e
  for _ in [0:1500] do
    let (m, s1) := randomNat 3 s
    s := next s1
    decimal m (Int.ofNat ((s >>> 16).toNat % 660) - 350)

end LeanCppTest.Num

def main : IO Unit := LeanCppTest.Num.main
