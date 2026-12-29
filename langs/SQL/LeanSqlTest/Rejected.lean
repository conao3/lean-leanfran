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
  | green (shade : Int32)
def enumeration (x : Color) : Bool := x matches .red
def enumerationResult (x : Bool) : Color := if x then .red else .green 0

inductive LargeEnum where
  | c0 | c1 | c2 | c3 | c4 | c5 | c6 | c7 | c8 | c9
  | c10 | c11 | c12 | c13 | c14 | c15 | c16 | c17 | c18 | c19
  | c20 | c21 | c22 | c23 | c24 | c25 | c26 | c27 | c28 | c29
  | c30 | c31 | c32 | c33 | c34 | c35 | c36 | c37 | c38 | c39
  | c40 | c41 | c42 | c43 | c44 | c45 | c46 | c47 | c48 | c49
  | c50 | c51 | c52 | c53 | c54 | c55 | c56 | c57 | c58 | c59
  | c60 | c61 | c62 | c63 | c64 | c65 | c66 | c67 | c68 | c69
  | c70 | c71 | c72 | c73 | c74 | c75 | c76 | c77 | c78 | c79
  | c80 | c81 | c82 | c83 | c84 | c85 | c86 | c87 | c88 | c89
  | c90 | c91 | c92 | c93 | c94 | c95 | c96 | c97 | c98 | c99
  | c100

def largeEnum (x : LargeEnum) : Bool := x matches .c0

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
def hugeConstPower (x : Int32) : Int32 := x + (1 : Int32) ^ 1025
def startsWith (a : String) : Bool := a.startsWith 'x'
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

/-! A `BitVec` or a `UInt64` outside the code of a `match` with literals. -/

def bv100Bypass (x : Int32) : Bool := BitVec.ofNat 100 x.toNatClampNeg == BitVec.ofNat 100 5
def bv7Sqlite (x : Int32) : Bool := BitVec.ofNat 7 x.toNatClampNeg = 3
def bvVariable (x : Int32) : Bool := BitVec.ofNat x.toNatClampNeg 3 = 3
def u64Sneak (x : Int64) : Int64 := Int64.ofUInt64 (UInt64.ofBitVec (BitVec.ofNat 64 x.toNatClampNeg))
def uRound (x : Int64) : Int64 := match x with
  | ⟨bits⟩ => Int64.ofUInt64 bits
def bitsCases (x : Int32) : Int32 := Int32.casesOn x fun bits => bits.toInt32

/-! Arguments that nothing uses. Lean evaluates them. -/

private def fstVal (p : Int32 × Int32) : Int32 := p.1
private def fstText (p : Int32 × String) : Int32 := p.1
private partial def forever (x : Int32) : Int32 := forever (x + 1)
private def checked (x : Int32) : Int32 := if x == 0 then panic! "zero" else x
def doPanic (x : Int32) : Int32 := fstVal (x, if x == 0 then panic! "zero" else x)
def doGet (x : Int32) (o : Option Int32) : Int32 := fstVal (x, o.get!)
def doRec (x : Int32) : Int32 := fstVal (x, forever x)
def doBit (x : Int32) : Int32 := fstVal (x, x &&& 3)
def doFloat (x : Int32) : Int32 := fstVal (x, x.toInt64.toFloat.toInt32)
def unusedNul (x : Int32) : Int32 := fstText (x, "a\x00b")
def doHelper (x : Int32) : Int32 := fstVal (x, checked x)
def doLet (x : Int32) : Int32 :=
  let _unused := x >>> 1
  x

/-! Proofs with data. Their fields have no value in compiled code. -/

set_option inductive.autoPromoteIndices false in
inductive Wit2 : Int32 → Prop where
  | mk (n : Int32) : Wit2 n
private theorem accessible (n : Int32) : Acc (fun _ _ : Int32 => False) n := ⟨n, fun _ h => h.elim⟩
noncomputable def casesAbsorb (n : Int32) (c : Bool) : Int32 :=
  if c then 7 else Wit2.casesOn (motive := fun _ _ => Int32) (Wit2.mk n) fun m => m
noncomputable def accAbsorb (n : Int32) (c : Bool) : Int32 :=
  if c then 7 else Acc.rec (motive := fun _ _ => Int32) (fun m _ _ => m) (accessible n)
noncomputable def fixAbsorb (n : Int32) (c : Bool) : Int32 :=
  if c then 7 else WellFounded.fixF (C := fun _ => Int32) (fun m _ => m) n (accessible n)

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

/-! Lean applies a `local csimp` lemma without a trace in the module. -/

@[implemented_by implementation] private def fastImplemented (x : Int32) : Int32 := x + 1
@[extern "host_fast"] private def fastExtern (x : Int32) : Int32 := x + 3
@[noinline] private def fastPlain (x : Int32) : Int32 := x + 4
def slowImplemented (x : Int32) : Int32 := x + 1
def slowExtern (x : Int32) : Int32 := x + 3
def slowPlain (x : Int32) : Int32 := x + 4
section
@[local csimp] private theorem slowImplemented_eq : @slowImplemented = @fastImplemented := rfl
@[local csimp] private theorem slowExtern_eq : @slowExtern = @fastExtern := rfl
@[local csimp] private theorem slowPlain_eq : @slowPlain = @fastPlain := rfl
def localImplemented (x : Int32) : Int32 := slowImplemented x
def localExtern (x : Int32) : Int32 := slowExtern x
def localPlain (x : Int32) : Int32 := slowPlain x
end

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
/-- Without recursion, but with 2^25 calls. -/
noncomputable def cpsExplosion (x : Int32) : Int32 :=
  let s0 := fun (k : Int32 → Int32) (v : Int32) => k v
  let s1 := fun (k : Int32 → Int32) (v : Int32) => s0 (s0 k) v
  let s2 := fun (k : Int32 → Int32) (v : Int32) => s1 (s1 k) v
  let s3 := fun (k : Int32 → Int32) (v : Int32) => s2 (s2 k) v
  let s4 := fun (k : Int32 → Int32) (v : Int32) => s3 (s3 k) v
  let s5 := fun (k : Int32 → Int32) (v : Int32) => s4 (s4 k) v
  let s6 := fun (k : Int32 → Int32) (v : Int32) => s5 (s5 k) v
  let s7 := fun (k : Int32 → Int32) (v : Int32) => s6 (s6 k) v
  let s8 := fun (k : Int32 → Int32) (v : Int32) => s7 (s7 k) v
  let s9 := fun (k : Int32 → Int32) (v : Int32) => s8 (s8 k) v
  let s10 := fun (k : Int32 → Int32) (v : Int32) => s9 (s9 k) v
  let s11 := fun (k : Int32 → Int32) (v : Int32) => s10 (s10 k) v
  let s12 := fun (k : Int32 → Int32) (v : Int32) => s11 (s11 k) v
  let s13 := fun (k : Int32 → Int32) (v : Int32) => s12 (s12 k) v
  let s14 := fun (k : Int32 → Int32) (v : Int32) => s13 (s13 k) v
  let s15 := fun (k : Int32 → Int32) (v : Int32) => s14 (s14 k) v
  let s16 := fun (k : Int32 → Int32) (v : Int32) => s15 (s15 k) v
  let s17 := fun (k : Int32 → Int32) (v : Int32) => s16 (s16 k) v
  let s18 := fun (k : Int32 → Int32) (v : Int32) => s17 (s17 k) v
  let s19 := fun (k : Int32 → Int32) (v : Int32) => s18 (s18 k) v
  let s20 := fun (k : Int32 → Int32) (v : Int32) => s19 (s19 k) v
  let s21 := fun (k : Int32 → Int32) (v : Int32) => s20 (s20 k) v
  let s22 := fun (k : Int32 → Int32) (v : Int32) => s21 (s21 k) v
  let s23 := fun (k : Int32 → Int32) (v : Int32) => s22 (s22 k) v
  let s24 := fun (k : Int32 → Int32) (v : Int32) => s23 (s23 k) v
  let s25 := fun (k : Int32 → Int32) (v : Int32) => s24 (s24 k) v
  s25 (fun v => v) x
def wideCube (x : Int64) : Bool := x.toInt * x.toInt * x.toInt < 0

open Lean in
/-- A string literal of 1500 characters outside ASCII. -/
macro "greek%" : term => return Syntax.mkStrLit ("".pushn 'π' 1500)
def longLiteral (x : Bool) : String := greek%

/-! Names. -/

def reservedSelect (select : Int32) : Int32 := select
def reservedOrder (order : Int32) : Int32 := order
def reservedLimit (limit : Int32) : Int32 := limit
def reservedTrue («true» : Int32) : Int32 := «true»
def reservedNull (null : Int32) : Int32 := null
def reservedNothing (nothing : Bool) : Bool := nothing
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

def abs (x : Int32) : Int32 := x + 1
def length (s : String) : Int32 := 42

def accepted (x : Int32) : Bool := x < 1

end Rejected
