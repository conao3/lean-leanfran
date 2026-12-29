/-! Definitions outside the synthesizable subset, with the reason that the generator prints. -/

namespace Rejected

def natural (n : Nat) : Nat := n + 1
def integer (n : Int) : Bool := n < 0
def text (s : String) : UInt8 := s.length.toUInt8
def letter (c : Char) : UInt32 := c.val
def list (xs : List UInt8) : UInt8 := xs.head?.getD 0
def array (xs : Array UInt8) : UInt8 := xs.size.toUInt8
def largeVector (_ : Vector (Vector UInt8 500) 500) : Bool := true
def emptyFin (_ : Fin 0) : Bool := true
def largeFin (_ : Fin (2 ^ 64 + 1)) : Bool := true
def bytes (x : UInt8) : ByteArray := ⟨#[x]⟩
def float (x : Float) : Bool := x < 1
def word (x : USize) : USize := x + 1
def closure (f : UInt8 → UInt8) : UInt8 := f 0
def effect (x : UInt8) : IO UInt8 := return x
structure Small where
  value : UInt8
  small : value < 5
def bounded (x : Small) : UInt8 := x.value
def polymorphic (α : Type) (x : α) : α := x
def wide (x : BitVec 65) : Bool := x == 0
def dynamicWidth (n : Nat) (x : BitVec n) : BitVec n := x

inductive Tree where
  | leaf
  | node (left right : Tree)

def tree (t : Tree) : Bool := t matches .leaf
def empty (x : Empty) : UInt8 := nomatch x

partial def countdown (n total : UInt32) : UInt32 := if n == 0 then total else countdown (n - 1) (total + n)
partial def depth (n : UInt32) : UInt32 := if n == 0 then 0 else depth (n - 1) + 1
partial def fibonacci (n : UInt32) : UInt32 := if n < 2 then n else fibonacci (n - 1) + fibonacci (n - 2)

/-- Recursion that ends for every input, but not after a constant number of calls. -/
def countUp (n : UInt32) (k : UInt8) : UInt8 := if h : n = 0 then k else countUp (n - 1) (k * 3 + 1)
termination_by n.toNat
decreasing_by
  have : n.toNat ≠ 0 := fun e => h (UInt32.toNat_inj.mp e)
  have := UInt32.toNat_sub_of_le n 1 (by rw [UInt32.le_iff_toNat_le]; simp; omega)
  simp_all; omega

def structural (x : UInt8) : UInt8 := go x.toNat 0
where go : Nat → UInt8 → UInt8
  | 0, k => k
  | n + 1, k => go n (k * 3 + 1)

mutual
  partial def even (n : UInt32) : Bool := if n == 0 then true else odd (n - 1)
  partial def odd (n : UInt32) : Bool := if n == 0 then false else even (n - 1)
end

def dynamicLoop (n : UInt64) : UInt64 := Id.run do
  let mut total := 0
  for i in [0:n.toNat] do total := total ^^^ i.toUInt64
  return total

def longLoop (x : UInt32) : UInt32 := Id.run do
  let mut total := x
  for i in [0:5000] do total := total * 3 + i.toUInt32
  return total

/-- Each call has two others, so constant bounds are not enough. -/
def doubling (x : UInt64) : Nat → UInt64
  | 0 => x
  | n + 1 => doubling (x * 3 + n.toUInt64) n + doubling (x ^^^ n.toUInt64) n
def exponential (x : UInt64) : UInt64 := doubling x 40

def innerArray (x : UInt8) : UInt8 := (Array.replicate 4 x).foldl (· + ·) 0
def innerText (x : UInt8) : UInt8 := (toString x).length.toUInt8
def innerFloat (x : UInt8) : Bool := x.toFloat < 1
def innerNatural (x y : UInt64) : Bool := x.toNat * y.toNat > 100
def innerInteger (x y : Int64) : Bool := x.toInt * y.toInt < 100
def innerPower (x : UInt8) : Bool := 2 ^ x.toNat > 100
def variableWidth (x : UInt8) : UInt8 := (BitVec.ofNat x.toNat 5).toNat.toUInt8
def innerList (x : UInt8) : UInt8 := (List.replicate x.toNat x).foldl (fun a b => a ^^^ b) 0
def panics (x : UInt8) : UInt8 := if x == 0 then panic! "zero" else x

@[extern "host_function"] opaque host (x : UInt8) : UInt8
def callsHost (x : UInt8) : UInt8 := host x

noncomputable def noCode (x : UInt8) : UInt8 := Classical.choice ⟨x⟩

initialize seed : UInt8 ← pure 7
def initialized (x : UInt8) : UInt8 := x + seed

theorem admitted : ∀ x : UInt8, x = x + 0 := sorry
def hole (x : UInt8) : UInt8 := if x == 0 then sorry else x
def proofHole (x : UInt8) : UInt8 := (⟨x, admitted x⟩ : {y : UInt8 // y = y + 0}).val

/-! Ports with one name, and reserved words. -/

structure Deep where
  b : UInt8
structure Clash where
  a_b : UInt8
  a : Deep
def fieldClash (x : Clash) : UInt8 := x.a_b + x.a.b
def paramClash (x : Deep) (x_b : UInt8) : UInt8 := x.b + x_b
def outputClash (out : UInt8) : UInt8 := out
def reserved (reg : UInt8) : UInt8 := reg
def «module» (x : UInt8) : UInt8 := x
def controlClash (s : UInt8) (en : Bool) : UInt8 × UInt8 := (if en then s + 1 else s, s)

def divide32 (a b : UInt32) : UInt32 := a / b
def remainder64 (a b : Int64) : Int64 := a % b
def divideVector (a b : BitVec 17) : BitVec 17 := a.umod b
def divideNatural (a b : UInt32) : UInt32 := (a.toNat / b.toNat).toUInt32

def start : UInt8 := 0
def wideStart : UInt16 := 0
def variableStart : UInt8 := match (host 3) with | x => x
def step (s : UInt8) (i : UInt8) : UInt8 × UInt8 := (s + i, s)
def stepHost (s : UInt8) (i : UInt8) : UInt8 × UInt8 := step s i
def stepMissing (s : UInt8) (i : UInt8) : UInt8 × UInt8 := step s i

def notStep (s : UInt8) (i : UInt8) : UInt8 := s + i
def otherState (s : UInt8) (_ : UInt8) : UInt16 × UInt8 := (s.toUInt16, s)

def firstLane (xs : Vector UInt8 4) : UInt8 := xs[0]
def emptyFold (xs : Vector UInt8 0) : UInt8 := xs.foldl (fun a b => a + b) 7

def accepted (x : UInt8) : UInt8 := x

/-! Compiler substitutions and proof erasure, including arguments that the evaluator never forces. -/

private def ignoreArg (_ : UInt8) : UInt8 := 3
private def alternate (x : UInt8) : UInt8 := x + 1
@[implemented_by alternate] def implemented (x : UInt8) : UInt8 := x
@[extern "leanfran_external"] def external (x : UInt8) : UInt8 := x
def unused (x : UInt8) : UInt8 := ignoreArg (external x)

def simplified (x : UInt8) : UInt8 := x
private def replacement (x : UInt8) : UInt8 := x
@[csimp] theorem simplified_eq : @simplified = @replacement := rfl

def scopedSource (x : UInt8) : UInt8 := x
@[scoped csimp] theorem scoped_eq : @scopedSource = @replacement := rfl

def localSource (x : UInt8) : UInt8 := x
@[local csimp] private theorem local_eq : @localSource = @implemented := rfl
def localCall (x : UInt8) : UInt8 := ignoreArg (localSource x)

@[noinline] private def fastPlain (x : UInt8) : UInt8 := x + 4
def plain (x : UInt8) : UInt8 := x + 4
@[local csimp] private theorem plain_eq : @plain = @fastPlain := rfl
def compiledCall (x : UInt8) : UInt8 := plain x

def twin (x : UInt8) : UInt8 := x
partial def twin._unsafe_rec (x : UInt8) : UInt8 := twin._unsafe_rec x

set_option inductive.autoPromoteIndices false in
inductive Witness : UInt8 → Prop where
  | mk (n : UInt8) : Witness n
noncomputable def proofData (x : UInt8) : UInt8 :=
  Witness.casesOn (motive := fun _ _ => UInt8) (Witness.mk x) fun n => n
noncomputable def unusedProof (x : UInt8) : UInt8 := ignoreArg (proofData x)

@[extern "leanfran_initial"] def externalInit : UInt8 := 1
def stepInit (s i : UInt8) : UInt8 × UInt8 := step s i
@[implemented_by step] def replacedStep (s i : UInt8) : UInt8 × UInt8 := (s, i)

def unusedInit : UInt8 := ignoreArg (external 0)
def stepUnusedInit (s i : UInt8) : UInt8 × UInt8 := step s i
def stepUnused (s i : UInt8) : UInt8 × UInt8 := (s, ignoreArg (implemented i))

inductive Switch where
  | off | on
private def repeatToggle : Nat → Bool → Bool
  | 0, b => b
  | n + 1, b => repeatToggle n (!b)
def recursiveTag (s : Switch) : Bool := repeatToggle 3 (s.ctorIdx == 1)

end Rejected
