import Lean.Compiler.CSimpAttr

namespace Boundaries

inductive Expr where
  | lit (n : Int)
  | neg (e : Expr)
  | add (l r : Expr)
  | call (name : String) (args : List Expr)
  | opt (e : Option Expr) (p : Expr × Nat) (r : Except String Expr)

mutual
inductive Forest where
  | empty
  | more (grove : Grove)
inductive Grove where
  | mk (trees : Nat) (next : Forest)
end

inductive Tree where
  | leaf (data : ByteArray)
  | branch (children : Array Tree)

structure Chain where
  next : Option Chain
  color : Nat

inductive Color where
  | red
  | darkGreen

inductive Single where
  | only

abbrev Small := { n : Nat // n < 3 }

structure Mixed where
  obj : Nat
  size : USize
  idx : ISize
  wide : UInt64
  f : Float
  f32 : Float32
  flag : Bool
  cp : Char
  signed : Int16
  color : Color
  single : Single

/-- Propositions about fields that Lean does not box, one of which has no bound in Zig. -/
structure Limits where
  size : UInt64
  sizeOk : 2 < size ∧ size < 300
  low : UInt8
  lowOk : 2 < low
  under : low < 200
  far : low < 250
  ratio : Float
  ratioOk : ratio < 2
  xs : List Bool
  someItems : 1 ≤ xs.length
  same : size.toNat = xs.length + 2
  big : Nat
  bigOk : big ≤ 18446744073709551616
  inline : Option { n : Nat // n < 4 }

structure Keywords where
  fn : Nat
  «type» : Nat
  «const» : Nat
  «two words» : Nat
  prime' : Nat
  leanfranDesc : Nat
  leanfran_desc_ : Nat
  camelCase : Nat

inductive Word where
  | «return»
  | «error»
  | camelCase

structure Ticket where
  count : Nat
  positive : 0 < count
  limited : count ≤ 7
  allowed : count ≠ 4
  label : String
  short : label.length < 4

structure Pair (α β : Type) where
  fst : α
  snd : β

def expr (x : Expr) := x
def forest (x : Forest) := x
def grove (x : Grove) := x
def tree (x : Tree) := x
def chain (x : Chain) := x
def color (x : Color) := x
def single (x : Single) := x
def small (x : Small) := x
def mixed (x : Mixed) := x
def limits (x : Limits) := x
def keywords (x : Keywords) := x
def word (x : Word) := x
def ticket (x : Ticket) := x
def fin (x : Fin 256) := x
def pairs (x : Pair (List Nat) (Pair Bool Color)) := x
def floats (x : Float) (y : Float32) := (y.toFloat, x)
def char (x : Char) := x
def text (x : String) := x
def sizes (x : USize) (y : ISize) := (x, y)
def constant : List String := ["a", "b"]
def number : UInt64 := 18446744073709551615

/-! Names of the generated code. -/

def h (h : Nat) := h + 1
def f1 (x : Nat) (r : Nat) := x + r
def step (args : Nat) (step : Nat) := args + step
def std (cx : Nat) := cx
def fn («return» : Nat) («type» : Nat) := «return» + «type»
def Inner.value (value : Nat) (value' : Nat) := value + value'
def String (x : Nat) := x

def ignored (_ : Nat) (_ : Nat) (used : List Nat) := used.length

/-! Effects -/

def fails (n : Nat) : IO Nat := if n == 0 then throw (IO.userError "zero is no argument") else pure (n + 1)
def missing (path : _root_.String) : IO _root_.String := IO.FS.readFile path
def total (x : Expr) : EIO Empty Expr := pure x
def base (x : Expr) : BaseIO Expr := pure x
def otherError (n : Nat) : EIO Nat Nat := throw n
def panics (xs : Array Nat) := xs[7]!

/-! Skipped definitions -/

def wide (x : Fin 18446744073709551616) := x
def polymorphic (α : Type) (x : α) := x
private def hidden (x : Nat) := x

/-! Functions of the host -/

@[noinline] def triple (x : UInt32) : UInt32 := x * 3
/-- The compiler itself replaces the calls after the lemma. -/
def sum (xs : Expr × UInt32) : UInt32 := triple xs.2 + 1
@[extern "zig:host.zig#triple"] def tripleHost (x : UInt32) : UInt32 := x * 3
@[csimp] theorem triple_eq : @triple = @tripleHost := rfl

end Boundaries
