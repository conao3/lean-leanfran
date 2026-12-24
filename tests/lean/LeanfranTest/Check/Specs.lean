namespace LeanfranTest.Check.Specs

def sumTo : Nat → Nat
  | 0 => 0
  | n + 1 => sumTo n + (n + 1)

def twice (n : Nat) : Nat := sumTo n + sumTo n

def free (n : Nat) : Nat := n + 1

theorem sumTo_zero : sumTo 0 = 0 := rfl

partial def loop (n : Nat) : Nat := if n = 0 then sumTo n else loop (n - 1)

@[implemented_by twice] def slow (n : Nat) : Nat := n

def viaCsimp : Nat -> Nat
  | 0 => 0
  | n + 1 => viaCsimp n + (n + 1)

theorem viaCsimp_eq_sumTo : (n : Nat) -> viaCsimp n = sumTo n
  | 0 => rfl
  | n + 1 => by simp [viaCsimp, sumTo, viaCsimp_eq_sumTo n]

@[csimp] theorem viaCsimp_csimp : @viaCsimp = @sumTo := funext viaCsimp_eq_sumTo

opaque hidden (n : Nat) : Nat := free n

end LeanfranTest.Check.Specs
