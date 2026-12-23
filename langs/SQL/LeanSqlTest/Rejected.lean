/-! Definitions outside the subset. `EndToEndTest.lean` has the reason that the generator prints for each. -/

set_option linter.unusedVariables false
set_option warn.sorry false

namespace Rejected

/-! Types of parameters and results. -/

def float (x : Float) : Bool := x < 1
def float32 (x : Float32) : Bool := x < 1
def uint64 (x : UInt64) : Bool := x < 1
def int8 (x : Int8) : Bool := x < 1
def uint8 (x : UInt8) : Bool := x < 1
def uint16 (x : UInt16) : Bool := x < 1
def uint32 (x : UInt32) : Bool := x < 1
def word (x : USize) : Bool := x < 1
def signedWord (x : ISize) : Bool := x < 1
def natural (n : Nat) : Bool := n < 1
def integer (n : Int) : Bool := n < 1
def letter (c : Char) : Bool := c == 'a'
def vector (x : BitVec 8) : Bool := x == 0
def unit (x : Unit) : Bool := true
def array (xs : Array Int32) : Int32 := xs[0]?.getD 0
def list (xs : List Int32) : Int32 := xs.head?.getD 0
def pair (x : Int32 × Int32) : Int32 := x.1
def closure (f : Int32 → Int32) : Int32 := f 0
def effect (x : Int32) : IO Int32 := return x
def naturalResult (x : Int32) : Nat := x.toNatClampNeg
def proposition (x : Int32) : Prop := x < 1

inductive Color where
  | red
  | green
def enumeration (x : Color) : Bool := x matches .red
def enumerationResult (x : Bool) : Color := if x then .red else .green

inductive Tree where
  | leaf
  | node (left right : Tree)
def tree (x : Tree) : Bool := x matches .leaf

structure Point where
  x : Int32
  y : Int32
def structureResult (x : Int32) : Point := {x, y := x}

structure Small where
  value : Int32
  small : value < 5
def proofField (x : Small) : Int32 := x.value

structure Tagged where
  color : Color
def nestedEnumeration (x : Tagged) : Bool := x.color matches .red

structure Box (α : Type) where
  value : α
def parameterized (x : Box Int32) : Int32 := x.value

structure Nothing where
def noFields (x : Nothing) : Bool := true

def optionOption (x : Option (Option Int32)) : Bool := x.isSome
def optionStructure (x : Option Point) : Bool := x.isSome
def optionUnit (x : Option Unit) : Bool := x.isSome
def optionNatural (x : Option Nat) : Bool := x.isSome

def polymorphic (α : Type) (x : α) : Int32 := 0
def instanceArgument [Inhabited Int32] (x : Int32) : Int32 := x + default
def proofArgument (x : Int32) (h : x < 5) : Int32 := x
def dependent (b : Bool) (x : if b then Int32 else Int16) : Bool := b

/-! Operations. -/

def bitAnd (a b : Int32) : Int32 := a &&& b
def bitOr (a b : Int64) : Int64 := a ||| b
def bitXor (a b : Int16) : Int16 := a ^^^ b
def bitNot (a : Int32) : Int32 := ~~~a
def shiftLeft (a b : Int32) : Int32 := a <<< b
def shiftRight (a b : Int32) : Int32 := a >>> b
def shiftNatural (a : Int32) : Int32 := (a.toNatClampNeg >>> 2).toInt32
def bitUnsigned (a : Int32) : Int32 := (a.toUInt32 &&& 255).toInt32
def innerUInt64 (a : Int32) : Bool := a.toUInt32.toUInt64 < 5
def innerFloat (a : Int32) : Bool := a.toInt64.toFloat < 1
def innerBitVec (a : Int32) : Bool := a.toBitVec.msb
def negativeLiteral (a : Int32) : Int32 := match a with
  | -3 => 1
  | n => n
def variablePower (a b : Int32) : Int64 := (a.toInt ^ b.toNatClampNeg).toInt64
def variablePowerInt32 (a b : Int32) : Int32 := a ^ b.toNatClampNeg
def hugePower (a : Int32) : Bool := a.toInt ^ 500 < 0
def startsWith (a : String) : Bool := a.startsWith "x"
def stringExtract (a : String) : String := String.Pos.Raw.extract a 0 ⟨2⟩
def stringPosition (a : String) : Bool := a.startPos == a.endPos
def stringGet (a : String) : Bool := String.Pos.Raw.get a 0 == 'a'
def toUpper (a : String) : String := a.toUpper
def toLower (a : String) : String := a.toLower
def toList (a : String) : Bool := a.toList.isEmpty
def stringPush (a : String) : String := a.push 'x'
def rawSubstring (a : String) : Bool := a.toRawSubstring.bsize == 0
def dynamicChar (a : Int32) : Bool := Char.ofNat a.toNatClampNeg == 'a'
def numberText (a : Int32) : String := toString a
def nulLiteral (a : String) : Bool := a == "a\x00b"
def innerArray (a : Int32) : Int32 := (Array.replicate 4 a).foldl (· + ·) 0
def panics (a : Int32) : Int32 := if a == 0 then panic! "zero" else a

/-! Definitions without a value that the generator can trust. -/

theorem admitted : ∀ x : Int32, x = x + 0 := sorry
def hole (x : Int32) : Int32 := if x == 0 then sorry else x
def proofHole (x : Int32) : Int32 := (⟨x, admitted x⟩ : {y : Int32 // y = y + 0}).val
axiom custom : ∀ x : Int32, x = x + 0
def customAxiom (x : Int32) : Int32 := (⟨x, custom x⟩ : {y : Int32 // y = y + 0}).val
theorem compiled : (3 : Nat) = 3 := by native_decide
def nativeAxiom (x : Int32) : Int32 := (⟨x, compiled⟩ : {_y : Int32 // (3 : Nat) = 3}).val
noncomputable def chosen (x : Int32) : Int32 := Classical.choice ⟨x⟩
noncomputable def undecided (x : Int32) : Bool := open Classical in decide (∃ y : Nat, y > x.toNatClampNeg)

@[extern "host_function"] opaque host (x : Int32) : Int32
def callsHost (x : Int32) : Int32 := host x
@[extern "host_double"] def hostDouble (x : Int32) : Int32 := x + x
opaque hidden : Int32
def callsHidden (x : Int32) : Int32 := x + hidden
def implementation (x : Int32) : Int32 := x + 2
@[implemented_by implementation] def implemented (x : Int32) : Int32 := x + 1
def callsImplemented (x : Int32) : Int32 := implemented x
def replacement (x : Int32) : Int32 := x
def replaced (x : Int32) : Int32 := x
@[csimp] theorem replaced_eq : @replaced = @replacement := rfl
def callsReplaced (x : Int32) : Int32 := replaced x
unsafe def notSafe (x : Int32) : Int32 := unsafeCast x
initialize seed : Int32 ← pure 7
def initialized (x : Int32) : Int32 := x + seed

/-! Recursion and size. -/

partial def countdown (n total : Int32) : Int32 := if n ≤ 0 then total else countdown (n - 1) (total + n)
def structural (x : Int32) : Int32 := go x.toNatClampNeg 0
where go : Nat → Int32 → Int32
  | 0, k => k
  | n + 1, k => go n (k + 1)
def unbounded (x : Int32) : Int64 := (Nat.gcd x.toNatClampNeg 12).toInt64
def longLoop (x : Int32) : Int32 := Id.run do
  let mut total := x
  for i in [0:5000] do total := total * 3 + i.toInt32
  return total
def doubling (x : Int32) : Int32 := Fin.foldl 30 (fun acc _ => acc + acc) x
def wideCube (x : Int64) : Bool := x.toInt * x.toInt * x.toInt < 0

/-! Names. -/

def reservedSelect (select : Int32) : Int32 := select
def reservedOrder (order : Int32) : Int32 := order
def reservedLimit (limit : Int32) : Int32 := limit
def reservedTrue («true» : Int32) : Int32 := «true»
def reservedNull (null : Int32) : Int32 := null
def systemXmin (xmin : Int32) : Int32 := xmin
def systemRowid (rowid : Int32) : Int32 := rowid
def systemOid (oid : Int32) : Int32 := oid
def longName (aaaaaaaaaabbbbbbbbbbccccccccccddddddddddeeeeeeeeeeffffffffffgggg : Int32) : Int32 :=
  aaaaaaaaaabbbbbbbbbbccccccccccddddddddddeeeeeeeeeeffffffffffgggg
def unicodeName (größe : Int32) : Int32 := größe
def collision (fooBar foo_bar : Int32) : Int32 := fooBar + foo_bar
def fieldCollision (p : Point) (p_x : Int32) : Int32 := p.x + p_x
def anonymous (_ : Int32) : Int32 := 0
def unnamed : Int32 → Int32 := fun x => x
def «select» (x : Int32) : Int32 := x
def «back\slash» (x : Int32) : Int32 := x

structure Ten where
  (a b c d e f g h i j : Bool)
structure Fifty where
  (a b c d e : Ten)
structure Hundred where
  (a b : Fifty)
def manyParameters (p : Hundred) (q : Bool) : Bool := p.a.a.a && q

/-! Definitions that only some dialects or modes reject. -/

def wideMul (a b : Int64) : Int64 := a * b
def checkInt32 (x : Int32) : Int32 := x
def checkOption (x : Bool) : Option Bool := some x

def accepted (x : Int32) : Bool := x < 1

end Rejected
