/-! The obligations of functions with the types of their specs and with other types. -/

namespace LeanfranTest.Check.Values

abbrev M := Except String

inductive Result (α : Type) where
  | ok (value : α)
  | fail

abbrev Small := Int
def Hidden := Int

structure Wrapped where
  value : Int

instance : Coe Wrapped Int := ⟨(·.value)⟩

instance : Coe Int Wrapped := ⟨(⟨·⟩)⟩

namespace Specs

def succ (x : Int) : Int := x + 1
def two (x y : Int) : Int := x - y
def one : Int := 1
def length (xs : List Int) : Nat := xs.length
def double (n : Nat) : Nat := n + n
def small (x : Small) : Small := x + 1
def hidden (x : Hidden) : Hidden := x
def isSome (x : Option (Option Int)) : Bool := x.isSome
def wrap (x : Int) : Wrapped := ⟨x⟩
def unwrap (x : Wrapped) : Int := x.value
def scaled (x : Int) (by_ : Int := 2) : Int := x * by_
def implicit {x : Int} (y : Int) : Int := x + y
def same {α : Type} (x : α) : α := x
def checked (x : Int) (_ : x = x) : Int := x
def nested (x : Int) : Except String Int := .ok x
def larger {α : Type} [Ord α] (a b : α) : α := if (compare a b).isGE then a else b
abbrev larger.inst_Int := @larger Int _
def largerInt (a b : Int) : Int := larger a b

end Specs

namespace Models

def succ (x : Int) : Int := x + 1
abbrev succ.obligation.refines : Prop := ∀ (x : Int), succ x = (Specs.succ x : Int)

def two (x y : Int) : Int := x - y
abbrev two.obligation.refines : Prop := ∀ (x y : Int), two x y = Specs.two x y
abbrev two.obligation.swapped : Prop := ∀ (x y : Int), two x y = Specs.two y x
abbrev two.obligation.diagonal : Prop := ∀ (x : Int), two x x = Specs.two x x
abbrev two.obligation.constant : Prop := ∀ (x : Int), two x 0 = Specs.two x 0

def one : Int := 1
abbrev one.obligation.refines : Prop := one = Specs.one

def fails (x : Int) : M Int := if x < 0 then .error "negative" else .ok x
abbrev fails.obligation.refines : Prop := ∀ (x : Int), fails x = Except.ok (Specs.succ x)
abbrev fails.obligation.wrapped : Prop := ∀ (x : Int), fails x = Except.ok (Specs.wrap x : Int)
abbrev fails.obligation.unwrapped : Prop := ∀ (x : Int), fails x = Specs.nested x

def result (x : Int) : Result Int := .ok x
def result.obligation.refines : Prop := ∀ x, result x = .ok (Specs.succ x)

def failsLength (xs : List Int) : M Int := .ok xs.length
abbrev failsLength.obligation.refines : Prop := ∀ (xs : List Int), failsLength xs = Except.ok (Specs.length xs : Int)

def length (xs : List Int) : Int := xs.length
abbrev length.obligation.refines : Prop := ∀ (xs : List Int), length xs = ((Specs.length xs : Nat) : Int)
abbrev length.obligation.elaborated : Prop := ∀ (xs : List Int), length xs = (Specs.length xs : Int)

def double (n : Nat) : Int := n + n
abbrev double.obligation.refines : Prop := ∀ (n : Nat), double n = ((Specs.double n : Nat) : Int)
abbrev double.obligation.int : Prop := ∀ (n : Nat), double n = Specs.succ n

def natural (n : Nat) : Nat := n + 1
abbrev natural.obligation.refines : Prop := ∀ (n : Nat), natural n = Specs.double n
abbrev natural.obligation.raised : Prop := ∀ (n : Nat), (natural n : Int) = Specs.succ n

def option (x : Int) : Option Int := some x
abbrev option.obligation.refines : Prop := ∀ (x : Int), option x = (Specs.succ x : Option Int)

def isSome (x : Option Int) : Bool := x.isSome
abbrev isSome.obligation.refines : Prop := ∀ (x : Option Int), isSome x = Specs.isSome x

abbrev succ.obligation.wrap : Prop := ∀ (x : Int), succ x = (Specs.wrap x : Int)
abbrev succ.obligation.unwrap : Prop := ∀ (x : Int), succ x = Specs.unwrap x
abbrev succ.obligation.small : Prop := ∀ (x : Int), succ x = Specs.small x
abbrev succ.obligation.hidden : Prop := ∀ (x : Int), succ x = Specs.hidden x
abbrev succ.obligation.scaled : Prop := ∀ (x : Int), succ x = Specs.scaled x
abbrev succ.obligation.implicit : Prop := ∀ (x : Int), succ x = Specs.implicit (x := 3) x
abbrev succ.obligation.same : Prop := ∀ (x : Int), succ x = Specs.same x
abbrev succ.obligation.checked : Prop := ∀ (x : Int), succ x = Specs.checked x rfl
abbrev succ.obligation.other : Prop := ∀ (x : Int), natural x.toNat = Specs.succ x
abbrev succ.obligation.ensures : Prop := ∀ (x : Int), decide (Specs.succ x = succ x) = true

def ofSmall (x : Small) : Small := x
abbrev ofSmall.obligation.refines : Prop := ∀ (x : Small), ofSmall x = Specs.succ x

abbrev succ.obligation.sized : Prop := ∀ (x : Int), x < 2 ^ 8 → succ x = Specs.succ x

def larger {α : Type} (inst : Ord α) (a b : α) : Result α := .ok (@Specs.larger α inst a b)
def larger.obligation.refines : Prop := ∀ a b, larger inferInstance a b = .ok (Specs.larger.inst_Int a b)
def larger.obligation.generic : Prop := ∀ {α : Type} [Ord α] (inst : Ord α) (a b : α),
  larger inst a b = .ok (Specs.larger (α := α) a b)

end Models

end LeanfranTest.Check.Values
