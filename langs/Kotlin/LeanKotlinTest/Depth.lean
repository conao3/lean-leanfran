namespace LeanKotlinTest.Depth

@[noinline] def selfCount (n acc : Nat) : Nat :=
  if n = 0 then acc else selfCount (n - 1) (acc + 1)

mutual
  @[noinline] partial def evenStep (n acc : UInt64) : Nat :=
    if n = 0 then acc.toNat else oddStep (n - 1) (acc + 2)

  @[noinline] partial def oddStep (n acc : UInt64) : Nat :=
    if n = 0 then acc.toNat else evenStep (n - 1) (acc + 3)
end

mutual
  @[noinline] partial def chainStart (n acc : UInt64) : UInt64 :=
    if n = 0 then acc else chainMiddle (n - 1) (acc + 1)

  @[noinline] partial def chainMiddle (n acc : UInt64) : UInt64 :=
    chainEnd n (acc + 1)

  @[noinline] partial def chainEnd (n acc : UInt64) : UInt64 :=
    chainStart n (acc + 1)
end

@[noinline] def applyStep (f : UInt64 → UInt64 → Nat) (n acc : UInt64) : Nat :=
  if n = 0 then acc.toNat else f (n - 1) acc

@[noinline] partial def cpsStep (n acc : UInt64) : Nat :=
  applyStep (fun k value => cpsStep k (value + 1)) n acc

/-- A tail call through a list of closures, each with one argument too many for the function that it calls. -/
@[noinline] partial def excess (n : UInt64) : Nat → Nat → Nat :=
  if n = 0 then fun a b => a + b else fun a => excess (n - 1) (a + 1)

/-- A join point that the loop enters again. -/
@[noinline] def search (n : Nat) : Nat := Id.run do
  let mut total := 0
  for i in [0:n] do
    let mut step := 1
    if i % 3 == 0 then step := 2
    if i % 5 == 0 then continue
    total := total + step
  return total

def self (n : UInt32) : UInt32 := (selfCount n.toNat 0).toUInt32
def mutualCount (n : UInt32) : UInt32 := (evenStep n.toUInt64 0).toUInt32
def cps (n : UInt32) : UInt32 := (cpsStep n.toUInt64 0).toUInt32
def chain (n : UInt32) : UInt32 := (chainStart n.toUInt64 0).toUInt32
def excessive (n : UInt32) : UInt32 := (excess n.toUInt64 0 5).toUInt32
def loop (n : UInt32) : UInt32 := (search n.toNat).toUInt32

/-- Dropping a long list must not recurse. -/
def release (n : UInt32) : UInt32 := (List.range n.toNat).foldl (fun k i => k + i.toUInt32) 0

end LeanKotlinTest.Depth
