import Lean

/-! Functions beyond the limits of a JVM method: argument slots, code size and string constants. -/

namespace LeanKotlinTest.Wide

open Lean Elab Command

/-- Defines functions with 250 and with 131 parameters, a long block and deep branches. -/
elab "wide_functions" : command => do
  let vars (n : Nat) : Array Ident := (Array.range n).map fun i => mkIdent (.mkSimple s!"x{i}")
  let sum (xs : Array Ident) : CommandElabM Term := do
    xs.zipIdx.foldlM (init := ← `(1)) fun e (x, i) => `($e * 3 + $x + $(quote i))
  let words := vars 250
  let w := mkIdent `words
  elabCommand (← `(@[noinline] def $w ($words* : UInt32) : UInt32 := $(← sum words)))
  let longs := vars 130
  let turned := longs.extract 1 130 |>.push longs[0]!
  let (n, l, e, o) := (mkIdent `n, mkIdent `longs, mkIdent `evenLongs, mkIdent `oddLongs)
  let total ← sum longs
  elabCommand (← `(@[noinline] partial def $l ($n : Nat) ($longs* : UInt64) : UInt64 :=
    if $n = 0 then $total else $l ($n - 1) $turned*))
  elabCommand (← `(mutual
    @[noinline] partial def $e ($n : Nat) ($longs* : UInt64) : UInt64 := if $n = 0 then $total else $o ($n - 1) $turned*
    @[noinline] partial def $o ($n : Nat) ($longs* : UInt64) : UInt64 := if $n = 0 then 7 else $e ($n - 1) $longs*
  end))
  let numbers : Array Term := (Array.range 129).map quote
  let (wl, wc) := (mkIdent `wideCall, mkIdent `wideClosure)
  let x := mkIdent `x
  elabCommand (← `(def $wl ($n $x : UInt32) : UInt32 :=
    ($l ($n).toNat $numbers* ($x).toUInt64 + $e ($n).toNat $numbers* ($x).toUInt64).toUInt32))
  elabCommand (← `(@[noinline] def $(mkIdent `closures) ($n : Nat) : List (UInt64 → UInt64) := [$l $n $numbers*, $e $n $numbers*]))
  elabCommand (← `(def $wc ($n $x : UInt32) : UInt32 :=
    (($(mkIdent `closures) ($n).toNat).foldl (fun (k : UInt64) (f : UInt64 → UInt64) => k * 31 + f ($x).toUInt64) 0).toUInt32))
  let s := mkIdent `step
  elabCommand (← `(@[noinline] def $s ($x : Nat) : Nat := $x + 1))
  let mut chain : Term ← `($x)
  for _ in [0:650] do chain ← `($s $chain)
  elabCommand (← `(@[noinline] def $(mkIdent `chainNat) ($x : Nat) : Nat := $chain))
  let mut deep : Term ← `($s $x)
  for i in [0:120] do deep ← `(if $x == $(quote (3 * i)) then $s ($x * $(quote (i + 2))) else $deep)
  elabCommand (← `(@[noinline] def $(mkIdent `deepNat) ($x : Nat) : Nat := $deep))
  let long := String.join (List.replicate 20000 "🌱") ++ "\\u0041$x"
  elabCommand (← `(def $(mkIdent `long) : String := $(quote long)))

set_option maxRecDepth 100000 in
wide_functions

def chain (x : UInt32) : UInt32 := (chainNat x.toNat).toUInt32

def deep (x : UInt32) : UInt32 := (deepNat x.toNat).toUInt32

def literalSize : UInt32 := long.utf8ByteSize.toUInt32

def literalByte (i : UInt32) : UInt32 := (long.toUTF8.get! i.toNat).toUInt32

def literalHash : UInt32 := long.hash.toUInt32

end LeanKotlinTest.Wide
