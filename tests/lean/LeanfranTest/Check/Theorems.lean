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

set_option warn.sorry false

def value : Nat := sorry

def plain (n : Nat) : Nat := n + value
def index (xs : Array Nat) : Nat := xs[0]'sorry

def held : {n : Nat // n = 2} := ⟨1, assumption⟩

def loops (n : Nat) : Nat := if n > 9 then n else loops (n + 1)
termination_by 9 - n
decreasing_by sorry

partial def search (n : Nat) : Nat := if n = 9 then sorry else search (n + 1)

def carries : {n : Nat // n = 2} := ⟨2, by
  exact hidden.trans (by sorry)⟩

instance : Inhabited Pair := ⟨⟨sorry, 1⟩⟩

end LeanfranTest.Check.Theorems
