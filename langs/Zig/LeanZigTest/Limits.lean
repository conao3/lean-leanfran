/-! Definitions that the generator rejects. -/

namespace LeanZigTest.Limits

def spawn : IO Unit := discard <| IO.Process.spawn {cmd := "true"}

def random : IO Nat := IO.rand 0 9

initialize counter : IO.Ref Nat ← IO.mkRef 0

def count : BaseIO Nat := counter.modifyGet fun n => (n, n + 1)

noncomputable def choice : Nat := Classical.choice ⟨0⟩

def accepted (n : Nat) : Nat := n + 1

/-- Names that are no plain identifiers of Zig. -/
def «fn» (n : Nat) : Nat := n + 2
def u7 (n : Nat) : Nat := n + 3
def «two words!» (n : Nat) : Nat := n + 4
def Inner.value (n : Nat) : Nat := n + 5

end LeanZigTest.Limits
