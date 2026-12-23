/-! Functions at the limits of the emitter: more arguments than the buffer of the trampoline, a literal
that is too long for one C++ string, and nested conditions. -/

namespace LeanCppTest.Core.Limits

/-- A function type with 70 arguments. -/
abbrev Wide := Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat →
  Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat →
  Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat →
  Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat →
  Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat

@[noinline] def sumWide (
    a0 a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 a13 a14 a15 a16 a17 a18 a19 a20 a21 a22 a23 a24
    a25 a26 a27 a28 a29 a30 a31 a32 a33 a34 a35 a36 a37 a38 a39 a40 a41 a42 a43 a44 a45 a46 a47
    a48 a49 a50 a51 a52 a53 a54 a55 a56 a57 a58 a59 a60 a61 a62 a63 a64 a65 a66 a67 a68 a69 : Nat) : Nat :=
  [
    a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19,
    a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
    a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54, a55,
    a56, a57, a58, a59, a60, a61, a62, a63, a64, a65, a66, a67, a68, a69
  ].foldl (fun acc a => (acc * 3 + a) % 1000003) 0

/-- Calls a closure of 70 arguments in tail position. -/
@[noinline] def applyWide (f : Wide) (x : Nat) : Nat :=
  f
    0 x x 3 x x 6 x x 9 x x 12 x x 15 x x 18 x x 21 x x 24 x x 27 x x 30 x x 33 x x 36 x x 39 x
    x 42 x x 45 x x 48 x x 51 x x 54 x x 57 x x 60 x x 63 x x 66 x x 69

/-- A tail call to itself that swaps two of 70 arguments. -/
@[noinline] def loopWide (fuel : Nat)
    (
    a0 a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 a13 a14 a15 a16 a17 a18 a19 a20 a21 a22 a23 a24
    a25 a26 a27 a28 a29 a30 a31 a32 a33 a34 a35 a36 a37 a38 a39 a40 a41 a42 a43 a44 a45 a46 a47
    a48 a49 a50 a51 a52 a53 a54 a55 a56 a57 a58 a59 a60 a61 a62 a63 a64 a65 a66 a67 a68 a69 : Nat) : Nat :=
  match fuel with
  | 0 => a0 * 2 + a1 + a69
  | fuel + 1 => loopWide fuel
    a1 a0 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 a13 a14 a15 a16 a17 a18 a19 a20 a21 a22 a23 a24
    a25 a26 a27 a28 a29 a30 a31 a32 a33 a34 a35 a36 a37 a38 a39 a40 a41 a42 a43 a44 a45 a46 a47
    a48 a49 a50 a51 a52 a53 a54 a55 a56 a57 a58 a59 a60 a61 a62 a63 a64 a65 a66 a67 a68
    (a69 + 1)

/-- A tail call from a function of 70 arguments to a closure of 70 arguments. -/
@[noinline] def forwardWide (f : Wide)
    (
    a0 a1 a2 a3 a4 a5 a6 a7 a8 a9 a10 a11 a12 a13 a14 a15 a16 a17 a18 a19 a20 a21 a22 a23 a24
    a25 a26 a27 a28 a29 a30 a31 a32 a33 a34 a35 a36 a37 a38 a39 a40 a41 a42 a43 a44 a45 a46 a47
    a48 a49 a50 a51 a52 a53 a54 a55 a56 a57 a58 a59 a60 a61 a62 a63 a64 a65 a66 a67 a68 a69 : Nat) : Nat :=
  f
    a69 a68 a67 a66 a65 a64 a63 a62 a61 a60 a59 a58 a57 a56 a55 a54 a53 a52 a51 a50 a49 a48 a47
    a46 a45 a44 a43 a42 a41 a40 a39 a38 a37 a36 a35 a34 a33 a32 a31 a30 a29 a28 a27 a26 a25 a24
    a23 a22 a21 a20 a19 a18 a17 a16 a15 a14 a13 a12 a11 a10 a9 a8 a7 a6 a5 a4 a3 a2 a1 a0

/-- `if n == 0 then … else if n == 1 then … else …` with 400 conditions. -/
macro "conditions%" n:ident : term => do
  let mut t ← `(0)
  for i in [0:400] do
    t ← `(if $n == $(Lean.quote (400 - i)) then $(Lean.quote (i * 7 % 13)) + $n else $t)
  return t

set_option maxRecDepth 20000 in
@[noinline] def conditions (n : Nat) : Nat := conditions% n

/-- A literal of 70000 characters. -/
macro "long%" : term =>
  return Lean.quote (String.join (List.replicate 10000 "a?\"\\é\x00\n"))

@[noinline] def long : String := long%

def run : IO Unit := do
  IO.println (applyWide sumWide 5, applyWide (forwardWide sumWide) 7)
  IO.println (applyWide (loopWide 10) 3, applyWide (fun a => sumWide (a + 1)) 2)
  IO.println ([0, 1, 2, 200, 399, 400, 401].map conditions)
  IO.println (long.length, long.utf8ByteSize, hash long)

end LeanCppTest.Core.Limits
