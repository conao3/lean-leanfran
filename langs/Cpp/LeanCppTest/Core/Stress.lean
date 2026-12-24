/-! Functions that `tests/core/depth.cpp` runs on a small stack, and `tests/core/threads.cpp` on several
threads. -/

namespace LeanCppTest.Core.Stress

@[noinline] partial def selfTail (n acc : UInt64) : UInt64 :=
  if n == 0 then acc else selfTail (n - 1) (acc + n)

/-! The accumulators of the tail calls are machine words. Lean borrows a `Nat` that a function only
reads, and releases it after the call, which is then not in tail position. -/

mutual
@[noinline] partial def evenStep (n acc : UInt64) : UInt64 :=
  if n == 0 then acc else oddStep (n - 1) 2 (acc + 1)
@[noinline] partial def oddStep (n k acc : UInt64) : UInt64 :=
  if n == 0 then acc else evenStep (n - 1) (acc + k)
end

@[noinline] def mutualTail (n : UInt64) : UInt64 := evenStep n 0

@[noinline] def applyStep (f : UInt64 → UInt64 → Nat) (n acc : UInt64) : Nat :=
  if n == 0 then acc.toNat else f (n - 1) (acc + 1)

@[noinline] partial def closureStep (k n acc : UInt64) : Nat :=
  applyStep (closureStep (k + 1)) n (acc + k % 2)

@[noinline] def closureTail (n : UInt64) : UInt64 := (closureStep 0 n 0).toUInt64

/-- The continuations nest as deep as the list and are called in tail position. -/
@[noinline] def copyCps (xs : List Nat) (k : List Nat → List Nat) : List Nat :=
  match xs with
  | [] => k []
  | x :: xs => copyCps xs fun r => k (x :: r)

@[noinline] def buildList (n : UInt64) : List Nat :=
  go n []
where
  go (n : UInt64) (acc : List Nat) : List Nat := Id.run do
    let mut acc := acc
    for i in [0:n.toNat] do acc := i :: acc
    return acc

@[noinline] def continuations (n : UInt64) : UInt64 := ((copyCps (buildList n) id).foldl (· + ·) 0).toUInt64

inductive Tree where
  | leaf (n : Nat)
  | node (left right : Tree) (tag : UInt32)

@[noinline] def buildTree (n : Nat) : Tree := Id.run do
  let mut t := Tree.leaf 0
  for i in [0:n] do
    t := if i % 2 == 0 then .node t (.leaf i) 1 else .node (.leaf i) t 2
  return t

def Tree.tag : Tree → UInt32
  | .leaf _ => 0
  | .node _ _ t => t

@[noinline] def buildClosures (n : Nat) : Nat → Nat := Id.run do
  let mut f : Nat → Nat := id
  for i in [0:n] do
    let g := f
    f := fun x => if x == 0 then i else g (x - 1)
  return f

@[noinline] def buildArrays (n : Nat) : Array (Array Nat × List Nat) := Id.run do
  let mut a := #[]
  for i in [0:n] do a := a.push (#[i, i + 1], [i])
  return a

/-- Frees a deep list, a deep tree, deep closures and a wide array. -/
@[noinline] def freeDeep (n : UInt64) : UInt64 :=
  let k := n.toNat
  let list := (buildList n).head?.getD 0
  list.toUInt64 + (buildTree k).tag.toUInt64 + (buildClosures k 1).toUInt64 + (buildArrays k).size.toUInt64

unsafe def freeSharedImpl (n : UInt64) : BaseIO UInt64 := do
  let t ← Runtime.markMultiThreaded (buildTree n.toNat)
  let r ← IO.mkRef (Tree.leaf 1)
  let shared ← Runtime.markMultiThreaded r
  shared.set t
  let old ← shared.swap (.leaf 2)
  return old.tag.toUInt64

@[implemented_by freeSharedImpl]
private opaque freeSharedSafe (n : UInt64) : BaseIO UInt64

/-- Marks and frees a deep value that threads could share. -/
def freeShared (n : UInt64) : BaseIO UInt64 := freeSharedSafe n

@[noinline] def table : Array Nat := (Array.range 100).map (· * 3)

@[noinline] def lazy : Thunk String := Thunk.mk fun _ => String.join (table.toList.map toString)

initialize total : IO.Ref Nat ← IO.mkRef 0

/-- Reads the constants of the module and updates its reference. -/
def work (n : UInt64) (xs : List Nat) : BaseIO UInt64 := do
  let mut sum := lazy.get.length
  for i in [0:n.toNat] do
    total.modify (· + 1)
    sum := sum + table[i % 100]! + xs.length
  return (sum + (xs.map (· + 1)).foldl (· + ·) 0).toUInt64

def current : BaseIO UInt64 := return (← total.get).toUInt64

end LeanCppTest.Core.Stress
