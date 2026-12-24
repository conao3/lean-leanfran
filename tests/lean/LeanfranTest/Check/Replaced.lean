import LeanfranTest.Check.Specs

namespace LeanfranTest.Check.Replaced

open LeanfranTest.Check.Specs

def own : Nat → Nat
  | 0 => 0
  | n + 1 => own n + (n + 1)

def calls (n : Nat) : Nat := sumTo n

def helper (n : Nat) : Nat := twice n

def through (n : Nat) : Nat := helper (n + 1)

def loops (n : Nat) : Nat := loop n

def implemented (n : Nat) : Nat := slow n

def csimped (n : Nat) : Nat := viaCsimp n

def opaqued (n : Nat) : Nat := hidden n

def proves (n : Nat) (_ : sumTo 0 = 0) : Nat := n

def proof (n : Nat) : Fin (n + 1) := ⟨0, (fun (_ : 0 = 0) => Nat.succ_pos n) sumTo_zero⟩

def recursive (n : Nat) : Nat := if n = 0 then 0 else own n

end LeanfranTest.Check.Replaced
