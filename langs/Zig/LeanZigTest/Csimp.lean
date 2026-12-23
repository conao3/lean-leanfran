/-! A function of the host that runs in place of a Lean function. The host triples as well, and adds 1000 to show
that it ran, so the equation is an axiom of this test alone. -/

namespace LeanZigTest.Csimp

@[noinline] def triple (n : UInt64) : UInt64 := n * 3

@[noinline] def caller (n : UInt64) : UInt64 := triple n + 1

def twice (n : UInt64) : UInt64 := caller n + caller (n + 1)

def alone (n : UInt64) : UInt64 := n + 7

@[extern "zig:hosts.zig#fn"] opaque hostTriple (n : UInt64) : UInt64

axiom triple_eq : @triple = @hostTriple

@[csimp] theorem triple_eq_host : @triple = @hostTriple := triple_eq

/-- The compiler replaces this call itself. -/
def direct (n : UInt64) : UInt64 := triple n

end LeanZigTest.Csimp
