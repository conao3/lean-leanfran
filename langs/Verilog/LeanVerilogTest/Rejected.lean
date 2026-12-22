/-! Definitions outside the synthesizable subset, with the reason that the generator prints. -/

namespace Rejected

def natural (n : Nat) : Nat := n + 1
def integer (n : Int) : Bool := n < 0
def text (s : String) : UInt8 := s.length.toUInt8
def letter (c : Char) : UInt32 := c.val
def list (xs : List UInt8) : UInt8 := xs.head?.getD 0
def array (xs : Array UInt8) : UInt8 := xs.size.toUInt8
def bytes (x : UInt8) : ByteArray := ⟨#[x]⟩
def float (x : Float) : Bool := x < 1
def word (x : USize) : USize := x + 1
def closure (f : UInt8 → UInt8) : UInt8 := f 0
def effect (x : UInt8) : IO UInt8 := return x
def polymorphic (α : Type) (x : α) : α := x
def bounded (x : Fin 5) : Fin 5 := x
def dynamicWidth (n : Nat) (x : BitVec n) : BitVec n := x

inductive Tree where
  | leaf
  | node (left right : Tree)

inductive Packet where
  | byte (x : UInt8)
  | word (x : UInt16)

def tree (t : Tree) : Bool := t matches .leaf
def packet (p : Packet) : UInt8 := match p with | .byte x => x | .word x => x.toUInt8

partial def countdown (n total : UInt32) : UInt32 := if n == 0 then total else countdown (n - 1) (total + n)
partial def depth (n : UInt32) : UInt32 := if n == 0 then 0 else depth (n - 1) + 1
partial def fibonacci (n : UInt32) : UInt32 := if n < 2 then n else fibonacci (n - 1) + fibonacci (n - 2)

mutual
  partial def even (n : UInt32) : Bool := if n == 0 then true else odd (n - 1)
  partial def odd (n : UInt32) : Bool := if n == 0 then false else even (n - 1)
end

def dynamicLoop (n : UInt64) : UInt64 := Id.run do
  let mut total := 0
  for i in [0:n.toNat] do total := total ^^^ i.toUInt64
  return total

def innerArray (x : UInt8) : UInt8 := (Array.replicate 4 x).foldl (· + ·) 0
def innerText (x : UInt8) : UInt8 := (toString x).length.toUInt8
def innerFloat (x : UInt8) : Bool := x.toFloat < 1
def innerInteger (x : Int8) : Bool := x.toInt * 3 < 5
@[noinline] def twice (f : UInt8 → UInt8) (x : UInt8) : UInt8 := f (f x)
def innerClosure (x y : UInt8) : UInt8 := twice (· + y) x
def panics (x : UInt8) : UInt8 := if x == 0 then panic! "zero" else x

@[extern "host_function"] opaque host (x : UInt8) : UInt8
def callsHost (x : UInt8) : UInt8 := host x

noncomputable def noCode (x : UInt8) : UInt8 := Classical.choice ⟨x⟩

initialize seed : UInt8 ← pure 7
def initialized (x : UInt8) : UInt8 := x + seed

def notStep (s : UInt8) (i : UInt8) : UInt8 := s + i
def otherState (s : UInt8) (_ : UInt8) : UInt16 × UInt8 := (s.toUInt16, s)

def accepted (x : UInt8) : UInt8 := x

end Rejected
