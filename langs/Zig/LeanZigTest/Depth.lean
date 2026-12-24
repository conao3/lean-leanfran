import LeanZigTest.Vectors

namespace LeanZigTest.Depth

def self (n : Nat) : Nat := Vectors.self n
def mutualTail (n : Nat) : Nat := Vectors.mutualCount n
def chain (n : Nat) : Nat := Vectors.chain n
def cps (n : Nat) : Nat := Vectors.cps n

/-- Builds a list and drops it. -/
def dropList (n : Nat) : Nat :=
  match Vectors.buildList n [] with
  | [] => 0
  | x :: _ => x

/-- A long constant, whose elements are objects of their own. -/
def table : List (Nat × String) := (List.range 100000).foldl (fun acc n => (n, "item") :: acc) []

/-- The first call evaluates `table`. -/
def tableSum (k : Nat) : Nat := table.foldl (fun acc (n, s) => acc + n * k + s.length) 0

/-- Recursion that is no tail call and allocates in every frame. -/
@[noinline] def deep (n : Nat) (xs : List Nat) : Nat :=
  if n = 0 then xs.length else deep (n - 1) (n :: xs.take 2) + 1

mutual
  @[noinline] def deepEven (n : Nat) : Nat := if n = 0 then 0 else deepOdd (n - 1) + 1
  @[noinline] def deepOdd (n : Nat) : Nat := if n = 0 then 0 else deepEven (n - 1) + 1
end

/-- Recursion through closures only. -/
@[noinline] def deepClosure (n : Nat) : Nat := (List.range n).foldr (fun x k => fun acc => k (acc + x) + 1) id 0

/-- Closures of which one half has a tail call and the other half has none. They own their arguments, so that the
closures hold steps. -/
@[noinline] def mixedClosure (n : Nat) : Nat :=
  (List.range n).foldr (fun x k => fun acc => if x % 2 = 0 then k (x :: acc) else k (x :: acc) + 1) List.length []

def deepCall (n : Nat) : Nat := deep n []

end LeanZigTest.Depth
