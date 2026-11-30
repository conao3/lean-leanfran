namespace LeanfranTest.Check.Theorems

theorem proved (n : Nat) : n + 0 = n := by simp

axiom assumption : 1 = 2

theorem standard (p : Prop) : p ∨ ¬p := Classical.em p

theorem assumed : 1 = 2 := assumption

set_option warn.sorry false in
private theorem hidden : 2 = 2 := sorry

theorem rests : 2 = 2 := hidden

def inside (xs : Array Nat) : Nat := xs[0]'(absurd assumption (by decide))

structure Pair where
  left : Nat
  right : Nat
  deriving DecidableEq

end LeanfranTest.Check.Theorems
