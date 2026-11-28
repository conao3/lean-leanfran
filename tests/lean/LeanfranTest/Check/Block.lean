namespace LeanfranTest.Check.Block

structure Money where
  cents : Nat

instance : Add Money := ⟨fun a b => ⟨a.cents + b.cents⟩⟩

instance : HMul UInt32 UInt32 UInt32 := ⟨fun a _ => a⟩

def double (n : Nat) : Nat := n + n

end LeanfranTest.Check.Block
