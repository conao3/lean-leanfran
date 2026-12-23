import Shapes

/-! Types and functions for `maint/Cpp/test-types.sh` and `maint/Cpp/test-depth-types.sh`. `main` prints
the descriptions of the samples, which the generated code must print too. -/

namespace Types

open Shapes

structure Scalars where
  flag : Bool
  letter : Char
  u8 : UInt8
  text : String
  u16 : UInt16
  u32 : UInt32
  u64 : UInt64
  i8 : Int8
  i16 : Int16
  bytes : ByteArray
  i32 : Int32
  i64 : Int64
  size : USize
  offset : ISize
  double : Float
  single : Float32
  nothing : Unit
  color : Color

structure Containers where
  flags : List Bool
  rows : Array (List (Option UInt8))
  nested : Option (Option Nat)
  present : Option Unit
  pair : Nat × String
  outcome : Except String Int
  index : Fin 10
  small : { n : Nat // n < 5 }
  words : Array UInt64
  offsets : List Int64
  sizes : Array USize
  letters : List Char
  doubles : Array Float
  points : List (Option Point)

/-- Every field of the first three is in the object header or the object itself. -/
structure Byte where
  value : UInt8

structure OddByte where
  value : UInt8
  odd : value % 2 = 1

structure Wrapped where
  text : String

structure Nothing where

/-- Names that C++ or the generated class use. -/
structure Names where
  «class» : Nat
  int : Int
  toJson : Bool
  «a b» : Nat
  major : Nat
  value : Nat
  path : String
  out : String

structure Ticket where
  count : Nat
  positive : 0 < count
  limited : count ≤ 7
  allowed : count ≠ 4
  label : String
  short : label.length < 4

structure Label where
  text : String
  filled : text ≠ ""

structure Range where
  low : Nat
  high : Nat
  ordered : low ≤ high

/-- The order of the words of the proof is not that of the fields in the object. -/
structure Level where
  name : String
  current : UInt8
  largest : UInt32
  fits : current.toUInt32 ≤ largest

def Even := { n : Nat // n % 2 = 0 }

inductive Event where
  | tick
  | move (dx dy : Int) (moves : dx ≠ 0 ∨ dy ≠ 0)
  | say (text : String) (volume : UInt8)
  | state (value : Nat)

structure Holder where
  ticket : Ticket
  range : Range
  even : Even
  events : List Event
  best : Option Ticket
  percent : Percent

inductive Tree where
  | leaf (value : Nat)
  | node (left right : Tree)

/-- The fields of a list. -/
inductive Chain where
  | stop
  | link (head : Nat) (tail : Chain)

inductive Rose where
  | rose (label : String) (children : List Rose)

mutual
inductive Ping where
  | zero
  | pong (next : Pong)

inductive Pong where
  | ping (next : Ping) (note : Option Ping)
end

/-- A recursive type with an invariant. -/
inductive Bounded where
  | leaf (value : Nat) (small : value < 10)
  | many (items : Array Bounded)

structure Choice (α : Type) where
  first : α
  second : α

/-! Functions -/

def Scalars.describe (s : Scalars) : String :=
  s!"{s.flag} {s.letter.toNat} {s.u8} {s.text} {s.u16} {s.u32} {s.u64} {s.i8} {s.i16} {s.bytes.toList} {s.i32} {s.i64} " ++
  s!"{s.size} {s.offset} {s.double.toBits} {s.single.toBits} {match s.color with | .red => "red" | .green => "green" | .blue => "blue"}"

def Containers.describe (c : Containers) : String :=
  let outcome := match c.outcome with | .ok v => s!"ok {v}" | .error e => s!"error {e}"
  s!"{c.flags} {c.rows} {c.nested} {c.present.isSome} {c.pair} {outcome} {c.index} {c.small.val} {c.words} {c.offsets} " ++
  s!"{c.sizes} {c.letters} {c.doubles.map (·.toBits)} {c.points.map fun p => p.map fun p => (p.x, p.y)}"

def Event.describe : Event → String
  | .tick => "tick"
  | .move dx dy _ => s!"move {dx} {dy}"
  | .say text volume => s!"say {text} {volume}"
  | .state value => s!"state {value}"

def Holder.describe (h : Holder) : String :=
  s!"{h.ticket.count} {h.ticket.label} {h.range.low} {h.range.high} {h.even.val} {h.events.map Event.describe} " ++
  s!"{h.best.map (·.count)} {h.percent.value}"

def scalarSamples : Array Scalars := #[
  { flag := true, letter := 'λ', u8 := 255, text := "a\x00\"é", u16 := 65535, u32 := 4294967295
    u64 := 18446744073709551615, i8 := -128, i16 := -32768, bytes := ⟨#[0, 255, 1]⟩, i32 := -2147483648
    i64 := -9223372036854775808, size := 18446744073709551615, offset := -9223372036854775808
    double := 0.1, single := 0.1, nothing := (), color := .blue },
  { flag := false, letter := '\x00', u8 := 0, text := "", u16 := 1, u32 := 2, u64 := 9007199254740993, i8 := 127
    i16 := 3, bytes := ⟨#[]⟩, i32 := 4, i64 := 9223372036854775807, size := 5, offset := 6
    double := -0.0, single := 16777216, nothing := (), color := .red }]

def containerSamples : Array Containers := #[
  { flags := [true, false, true], rows := #[[some 1, none], []], nested := some none, present := some ()
    pair := (123456789012345678901234567890, "x"), outcome := .ok (-98765432109876543210), index := 9, small := ⟨4, by decide⟩
    words := #[0, 18446744073709551615], offsets := [-1, -9223372036854775808], sizes := #[7], letters := ['a', '😀']
    doubles := #[1e308, 5e-324, -0.0], points := [none, some ⟨1, -2⟩] },
  { flags := [], rows := #[], nested := none, present := none, pair := (0, ""), outcome := .error "bad", index := 0
    small := ⟨0, by decide⟩, words := #[], offsets := [], sizes := #[], letters := [], doubles := #[], points := [] }]

def holderSamples : Array Holder := #[
  { ticket := ⟨3, by decide, by decide, by decide, "abc", by decide⟩, range := ⟨2, 2, by decide⟩, even := ⟨8, by decide⟩
    events := [.tick, .move 0 (-1) (by decide), .say "hi" 200, .state 18446744073709551616], best := none
    percent := ⟨100, by decide⟩ },
  { ticket := ⟨7, by decide, by decide, by decide, "", by decide⟩, range := ⟨0, 18446744073709551616, by decide⟩
    even := ⟨0, by decide⟩, events := [], best := some ⟨1, by decide, by decide, by decide, "é", by decide⟩
    percent := ⟨0, by decide⟩ }]

def scalarsAt (i : Nat) : Option Scalars := scalarSamples[i]?
def containersAt (i : Nat) : Option Containers := containerSamples[i]?
def holderAt (i : Nat) : Option Holder := holderSamples[i]?
def describeScalars (x : Scalars) : String := x.describe
def describeContainers (x : Containers) : String := x.describe
def describeHolder (x : Holder) : String := x.describe

def sameByte (x : Byte) (y : OddByte) (z : Wrapped) (w : Nothing) : Byte × OddByte × Wrapped × Nothing := (x, y, z, w)
def sameNames (x : Names) : Names := x
def sameLabel (x : Label) : Label := x
def sameRange (x : Range) : Range := x
def sameEvent (x : Event) : Event := x
def sameOutcome (x : Except String Int) : Except String Int := x
def sameLevel (x : Level) : Level := x
def sameBounded (x : Bounded) : Bounded := x
def samePing (x : Ping) : Ping := x
def swap (x : Choice Nat) (y : Choice String) : Choice Nat × Choice String :=
  (⟨x.second, x.first⟩, ⟨y.second, y.first⟩)
def halve (x : Even) : Nat := x.val / 2
def double (n : Nat) : Even := ⟨2 * n, Nat.mul_mod_right 2 n⟩
def sumFlags (xs : Array Bool) : Nat := xs.foldl (fun n b => if b then n + 1 else n) 0

/-- Floating-point numbers and words that are not in an object. -/
def words (a : Bool) (b : Char) (c : UInt16) (d : Int32) (e : USize) (f : ISize) (g : Float) (h : Float32) (i : Color) :
    Char × Color := (if a && c > 1 && d < 0 && e > f.toUSize && g != 0 && h != 0 then b else 'x', next i)
def negateFloat (x : Float) : Float := -x
def sameFloat32 (x : Float32) : Float32 := x
def nan : Float := 0.0 / 0.0
def floats : Array Float := #[1.0 / 0.0, 0.5]
def nextColor (x : Color) : Color := next x

def mirror : Tree → Tree
  | .leaf n => .leaf n
  | .node l r => .node (mirror r) (mirror l)

def Chain.length (c : Chain) : Nat := go c 0 where
  go : Chain → Nat → Nat
    | .stop, n => n
    | .link _ c, n => go c (n + 1)

def chainOf (n : Nat) : Chain := n.fold (fun i _ c => .link i c) .stop
def sameChain (x : Chain) : Chain := x

def sameRose (x : Rose) : Rose := x

partial def Rose.size : Rose → Nat
  | .rose _ children => children.foldl (fun n c => n + c.size) 1

/-- The result does not depend on the arguments, which are checked all the same. -/
def ignore (_x : Ticket) (_y : Nat) (_z : Bool) : Nat := 3
def lengths (a : String) (b : ByteArray) : Nat × Nat := (a.length, b.size)
def constant : Nat := 123456789012345678901234567890
def constantList : List Nat := [1, 2, 3]
def delete (class' I : Nat) : Nat := class' + 2 * I
def leanfranBox (a0 root result : Nat) : Nat := a0 + root * result

def readText (path : String) : IO String := IO.FS.readFile path
def failWith (message : String) : IO Nat := throw (.userError message)
def noResult (n : Nat) : IO Unit := if n == 0 then throw (.userError "zero") else pure ()
def neverFails (n : Nat) : BaseIO (Option Nat) := pure (some n)
def emptyError (n : Nat) : EIO Empty Nat := pure (n + 1)
def checkedIo (x : Ticket) : IO Ticket := pure x
def wordIo (x : UInt64) : IO UInt64 := pure (x + 1)

def lines : Array String :=
  scalarSamples.map Scalars.describe ++ containerSamples.map Containers.describe ++ holderSamples.map Holder.describe

end Types

def main : IO Unit := Types.lines.forM IO.println
