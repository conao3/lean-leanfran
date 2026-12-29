/-! Definitions outside the subset. `maint/DynamoDB/test-reject.sh` has the reason that the generator prints for each. -/

set_option linter.unusedVariables false
set_option warn.sorry false

namespace Rejected

/-! Types of parameters and results. -/

def float (a : Float) : Bool := a < 1
def word (a : USize) : Bool := a < 1
def signedWord (a : ISize) : Bool := a < 1
def letter (a : Char) : Bool := a == 'a'
def list (a : List Nat) : Bool := a.isEmpty
def optionOption (a : Option (Option Nat)) : Bool := a.isSome
structure Tree where
  children : List Tree
def recursiveMap (a : Tree) : Bool := a.children.isEmpty
def structured (a : Nat × Nat) : Bool := a.1 == 0
def bits (a : BitVec 8) : Bool := a == 0
def closure (a : Nat) (f : Nat → Bool) : Bool := f a
def polymorphic {α : Type} [BEq α] (a b : α) : Bool := a == b
def proof (a : Nat) (h : a < 5) : Bool := a < 3
def natural (a : Nat) : Nat := a
def optional (a : Nat) : Option Bool := some (a == 0)
def proposition (a : Nat) : Prop := a < 1
inductive Shape where
  | circle
  | square (side : Nat)
def tagged (a : Shape) : Bool := a matches .circle

/-! Computations on item attributes. -/

def sum (a b r : Nat) : Bool := a + b ≤ r
def difference (a b r : Nat) : Bool := (a : Int) - b ≤ r
def offset (a b : Nat) : Bool := a + 1 ≤ b
def double (a r : Nat) : Bool := a * 2 == r
def square (a r : Nat) : Bool := a * a ≤ r
def even (a : Nat) : Bool := a % 2 == 0
def half (a r : Nat) : Bool := a / 2 ≤ r
def wrapping (a r : UInt8) : Bool := a + r ≤ 200
def wrappingSigned (a r : Int32) : Bool := a - r < 5
def narrowed (a : UInt32) : Bool := a.toUInt8 == 3
def append (a r : String) : Bool := a ++ r == "xy"
def characters (a : String) : Bool := a.length ≤ 3
def byteSize (a : String) : Bool := a.utf8ByteSize ≤ 3
def prefixItem (a r : String) : Bool := r.startsWith a
def prefixChar (a : String) : Bool := a.startsWith 'x'
def suffix (a r : String) : Bool := a.endsWith r
def shifted (a : Nat) (r : Nat) : Bool := a == r <<< 2

/-! Definitions whose compiled code is not their value, and definitions without one. -/

theorem admitted : ∀ a : Nat, a = a + 0 := sorry
def hole (a : Nat) : Bool := if a == 0 then sorry else true
def proofHole (a : Nat) : Bool := (⟨a, admitted a⟩ : {b : Nat // b = b + 0}).val == 0
axiom custom : ∀ a : Nat, a = a + 0
def customAxiom (a : Nat) : Bool := (⟨a, custom a⟩ : {b : Nat // b = b + 0}).val == 0
partial def forever (a : Nat) : Bool := forever (a + 1)
unsafe def notSafe (a : Nat) : Bool := unsafeCast a
opaque hidden : Nat
def callsHidden (a : Nat) : Bool := a == hidden

@[extern "host_zero"] def host (a : Nat) : Bool := a == 0
def callsHost (a : Nat) : Bool := host a
def implementation (a : Nat) : Bool := a == 1
@[implemented_by implementation] def implemented (a : Nat) : Bool := a == 0
def callsImplemented (a : Nat) : Bool := implemented a
def replacement (a : Nat) : Bool := a == 0
def replaced (a : Nat) : Bool := a == 0
@[csimp] theorem replaced_eq : @replaced = @replacement := rfl
def callsReplaced (a : Nat) : Bool := replaced a

namespace Scope
def scopedReplaced (a : Nat) : Bool := a == 0
@[scoped csimp] theorem scopedReplaced_eq : @scopedReplaced = @replacement := rfl
end Scope
def callsScoped (a : Nat) : Bool := Scope.scopedReplaced a

/-! Lean applies a `local csimp` lemma without a trace in the module. -/

@[implemented_by implementation] private def fastImplemented (a : Nat) : Bool := a == 0
@[noinline] private def fastPlain (a : Nat) : Bool := a == 4
def slowImplemented (a : Nat) : Bool := a == 0
def slowPlain (a : Nat) : Bool := a == 4
section
@[local csimp] private theorem slowImplemented_eq : @slowImplemented = @fastImplemented := rfl
@[local csimp] private theorem slowPlain_eq : @slowPlain = @fastPlain := rfl
def localImplemented (a : Nat) : Bool := slowImplemented a
def localPlain (a : Nat) : Bool := slowPlain a
end

/-! Arguments that nothing uses. Lean evaluates them. -/

private def first (p : Bool × Bool) : Bool := p.1
def unusedPanic (a : Nat) : Bool := first (a == 0, if a == 0 then panic! "zero" else true)
def unusedPartial (a : Nat) : Bool := first (a == 0, forever a)
def unusedReplaced (a : Nat) : Bool := first (a == 0, implemented a)
def panics (a : Nat) (count : Option Nat) : Bool := count.get! == a

/-! Proofs with data. Their fields have no value in compiled code. -/

set_option inductive.autoPromoteIndices false in
inductive Witness : Nat → Prop where
  | mk (n : Nat) : Witness n
noncomputable def elimination (a : Nat) : Bool :=
  Witness.casesOn (motive := fun _ _ => Bool) (Witness.mk a) fun n => n == 0

/-! Limits. -/

def unbounded (a r : Nat) : Bool := match r with
  | 0 => a == 0
  | n + 1 => unbounded a n
def huge (a : Nat) : Bool := a ≤ 10 ^ 38
def long (attribute_with_a_name_of_more_than_forty_bytes : Nat) : Bool :=
  (List.range 100).any fun i => attribute_with_a_name_of_more_than_forty_bytes == 7 * i
def operators (a : Nat) : Bool := (List.range 200).any fun i => a == 7 * i
def many (a r : Nat) : Bool := (List.range 9).foldl (fun out i => out ^^ (r % (i + 2) == 1 && a == i)) false
/-- A disjunction of 2^15 cases of the item. -/
def tests (a b c d e f g h i j k l m n o p : Bool) : Bool :=
  a ^^ b ^^ c ^^ d ^^ e ^^ f ^^ g ^^ h ^^ i ^^ j ^^ k ^^ l ^^ m ^^ n ^^ o ^^ p
def requestNodes (a x y : Nat) : Bool :=
  a ≤ (List.range 14).foldl (fun s i => (s + x) * (s + y + i)) x

end Rejected
