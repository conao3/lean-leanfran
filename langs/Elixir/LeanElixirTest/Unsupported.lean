namespace Unsupported

/-- `Thunk` has no implementation in the runtime. -/
def lazy (n : Nat) : Nat := (Thunk.mk fun _ => n + 1).get

def plain (n : Nat) : Nat := n + 1

end Unsupported
