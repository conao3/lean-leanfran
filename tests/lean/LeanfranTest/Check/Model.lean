import LeanfranTest.Check.Block
import LeanfranTest.Check.Library

namespace LeanfranTest.Check.Model

open Block

def double (n : Nat) : Nat := n + n

abbrev double.obligation.refines : Prop := ∀ n, double n = Block.double n
abbrev double.obligation.even : Prop := ∀ n, double n % 2 = 0
abbrev double.obligation.even.u32 : Prop := ∀ n : UInt32, double n.toNat % 2 = 0
abbrev double.obligation.assumed : Prop := ∀ n, double n = n * 2
abbrev double.obligation.unproved : Prop := ∀ n, double n = 2 * n
abbrev double.obligation.other : Prop := ∀ n, n ≤ double n
abbrev double.obligation.unfolded : Prop := ∀ n, 2 * n = double n
abbrev double.obligation.pending : Prop := ∀ n, double n = n + n
abbrev double.obligation.unsound : Prop := ∀ n, double n = n
abbrev double.obligation.calls : Prop := ∀ n, double n = n
abbrev double.obligation.native : Prop := double 2 = 4

def times (a b : UInt32) : UInt32 := a * b

abbrev times.obligation.refines : Prop := ∀ a b, times a b = a

def minus (a b : UInt32) : UInt32 := a - b

abbrev minus.obligation.refines : Prop := ∀ a b, minus a b = a

def total (a b : Money) : Money := a + b

abbrev total.obligation.refines : Prop := ∀ a b, (total a b).cents = a.cents + b.cents

end LeanfranTest.Check.Model
