/-! Functions of which `Replacement.lean` replaces one. The IR of this module does not know the replacement. -/

namespace LeanKotlinTest.Replaced

@[noinline] def total (x y : Nat) : Nat := x + y

def run (x : UInt32) : UInt32 := (total x.toNat 5).toUInt32

def other (x : UInt32) : UInt32 := x + 1

end LeanKotlinTest.Replaced
