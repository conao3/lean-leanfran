import Lean

/-! The macros of `Vectors.manyArgs n x0 ... x259`, which has more parameters than a function of the BEAM can
    have, and passes them to a join point. -/

open Lean

macro "define_many" : command => do
  let xs := (Array.range 260).map fun i => mkIdent (.mkSimple s!"x{i}")
  let sum ← xs.foldlM (init := ← `(j)) fun acc x => `($acc * 3 % 1000003 + $x)
  let first := xs[0]!
  let last := xs[259]!
  `(@[noinline] def $(mkIdent `manyArgs) (n : Nat) ($xs* : Nat) : Nat :=
      let j := if n == 0 then $first else if n == 1 then $last * 7 else n + 5
      $sum)

/-- `many_values n` passes every argument. -/
macro "many_values " n:term:max : term => do
  let args := (Array.range 260).map fun i => Syntax.mkNumLit (toString (i * i))
  `($(mkIdent `manyArgs) $n $args*)

/-- `many_partial n` is a closure that lacks the last argument. -/
macro "many_partial " n:term:max : term => do
  let args := (Array.range 259).map fun i => Syntax.mkNumLit (toString i)
  `($(mkIdent `manyArgs) $n $args*)
