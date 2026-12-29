/-! Definitions of the supported subset. `Vectors.lean` has their inputs. A name with the prefix `wide` needs an integer
of more than 64 bits, so SQLite rejects the definition. -/

set_option linter.unusedVariables false

namespace Operations

/-! Fixed-width integers. -/

def int16Add (a b : Int16) : Int16 := a + b
def int16Sub (a b : Int16) : Int16 := a - b
def int16Mul (a b : Int16) : Int16 := a * b
def int16Div (a b : Int16) : Int16 := a / b
def int16Mod (a b : Int16) : Int16 := a % b
def int16Neg (a : Int16) : Int16 := -a
def int16Abs (a : Int16) : Int16 := a.abs
def int16Min (a b : Int16) : Int16 := min a b
def int16Lt (a b : Int16) : Bool := a < b

def int32Add (a b : Int32) : Int32 := a + b
def int32Sub (a b : Int32) : Int32 := a - b
def int32Mul (a b : Int32) : Int32 := a * b
def int32Div (a b : Int32) : Int32 := a / b
def int32Mod (a b : Int32) : Int32 := a % b
def int32Neg (a : Int32) : Int32 := -a
def int32Abs (a : Int32) : Int32 := a.abs
def int32Min (a b : Int32) : Int32 := min a b
def int32Max (a b : Int32) : Int32 := max a b
def int32Square (a : Int32) : Int32 := a ^ 2
def int32Horner (x : Int32) : Int32 := (x * 3 + 7) * x - 5
def int32Eq (a b : Int32) : Bool := a == b
def int32Ne (a b : Int32) : Bool := a != b
def int32Lt (a b : Int32) : Bool := a < b
def int32Le (a b : Int32) : Bool := a ≤ b
def int32Gt (a b : Int32) : Bool := a > b
def int32Ge (a b : Int32) : Bool := a ≥ b
def int32Compare (a b : Int32) : Int16 := match compare a b with
  | .lt => -1
  | .eq => 0
  | .gt => 1
def int32Clamp (x lo hi : Int32) : Int32 := if x < lo then lo else if x > hi then hi else x
def int32Within (x : Int32) : Bool := -10 ≤ x ∧ x ≤ 10 ∧ x ≠ 0

def int64Div (a b : Int64) : Int64 := a / b
def int64Mod (a b : Int64) : Int64 := a % b
def int64Neg (a : Int64) : Int64 := -a
def int64DivMinusOne (a : Int64) : Int64 := a / -1
def int64Max (a b : Int64) : Int64 := max a b
def int64Min (a b : Int64) : Int64 := min a b
def int64Eq (a b : Int64) : Bool := a == b
def int64Lt (a b : Int64) : Bool := a < b
def int64Le (a b : Int64) : Bool := a ≤ b
def int64Half (a : Int64) : Int64 := a / 2
def int64Smallest (a : Int64) : Bool := a == Int64.minValue

def int32Match (x : Int32) : Int32 := match x with
  | 0 => 5
  | 1 => 6
  | 7 => -6
  | n => n - 1
def int16Matches (x : Int16) : Bool := x matches 2 | 3
def int64Match (x : Int64) : Int64 := match x with
  | 0 => -1
  | 3 => 30
  | n => n / 3
def optionMatch (x : Option Int32) : Option String := match x with
  | some 3 => some "three"
  | some _ => none
  | none => some "nothing"
def uint8Match (x : Int16) : Int16 := match x.toUInt16.toUInt8 with
  | 0 => 5
  | 255 => 6
  | n => n.toUInt16.toInt16
def intLiterals (x : Int32) : Int32 := match x.toInt with
  | 0 => 5
  | -7 => 6
  | n => n.toInt32

/-! Conversions between the fixed-width types. -/

def int16ToInt64 (a : Int16) : Int64 := a.toInt64
def int32ToInt16 (a : Int32) : Int16 := a.toInt16
def int64ToInt32 (a : Int64) : Int32 := a.toInt32
def int64ToInt16 (a : Int64) : Int16 := a.toInt16
def int32ToInt8 (a : Int32) : Int32 := a.toInt8.toInt32
def int8Arithmetic (a b : Int32) : Int32 := (a.toInt8 * b.toInt8 - 3 / b.toInt8).toInt32
def int8Rest (a b : Int16) : Int16 := (a.toInt8 % b.toInt8 + -b.toInt8).toInt16
def uint8Arithmetic (a b : Int16) : Int16 := (a.toUInt16.toUInt8 * b.toUInt16.toUInt8 + 200).toUInt16.toInt16
def uint8Quotient (a b : Int16) : Int16 :=
  (a.toUInt16.toUInt8 / b.toUInt16.toUInt8 - a.toUInt16.toUInt8 % b.toUInt16.toUInt8).toUInt16.toInt16
def uint16Sub (a b : Int16) : Int16 := (a.toUInt16 - b.toUInt16).toInt16
def uint16Neg (a : Int16) : Int32 := (-a.toUInt16).toUInt32.toInt32
def uint32Lt (a b : Int32) : Bool := a.toUInt32 < b.toUInt32
def uint32Le (a b : Int32) : Bool := a.toUInt32 ≤ b.toUInt32
def uint32Eq (a b : Int32) : Bool := a.toUInt32 == b.toUInt32
def uint32Div (a b : Int32) : Int32 := (a.toUInt32 / b.toUInt32).toInt32
def uint32Mod (a b : Int32) : Int32 := (a.toUInt32 % b.toUInt32).toInt32
def uint32Add (a b : Int32) : Int32 := (a.toUInt32 + b.toUInt32).toInt32
def uint32ToNat (a : Int32) : Int64 := a.toUInt32.toNat.toInt64
def saturate (a b : Int32) : Int32 := .ofIntClamp (a.toInt + b.toInt)
def natToUInt8 (a : Int32) : Int16 := (UInt8.ofNat a.toNatClampNeg).toUInt16.toInt16
def intToUInt16 (a : Int32) : Int32 := (UInt16.ofInt a.toInt).toUInt32.toInt32
def boolToInt32 (b : Bool) : Int32 := b.toInt32

/-! Integers of any size inside a definition. -/

def intTdiv (a b : Int32) : Int64 := (a.toInt.tdiv b.toInt).toInt64
def intTmod (a b : Int32) : Int64 := (a.toInt.tmod b.toInt).toInt64
def intEdiv (a b : Int32) : Int64 := (a.toInt / b.toInt).toInt64
def intEmod (a b : Int32) : Int64 := (a.toInt % b.toInt).toInt64
def intFdiv (a b : Int16) : Int64 := (a.toInt.fdiv b.toInt).toInt64
def intFmod (a b : Int16) : Int64 := (a.toInt.fmod b.toInt).toInt64
def intMulExact (a b : Int32) : Int64 := (a.toInt * b.toInt).toInt64
def intSubExact (a b : Int32) : Int64 := (a.toInt - b.toInt).toInt64
def intNegExact (a : Int32) : Int64 := (-a.toInt).toInt64
def intAbs (a : Int32) : Int64 := (a.toInt.natAbs : Int).toInt64
def intAbsMod (a : Int32) : Int32 := (a.toInt.natAbs % 7 : Nat).toInt32
def intSign (a : Int32) : Int16 := a.toInt.sign.toInt16
def intToNat (a : Int32) : Int64 := a.toInt.toNat.toInt64
def intMin (a b : Int32) : Int64 := (min a.toInt b.toInt).toInt64
def intMax (a b : Int32) : Int64 := (max a.toInt b.toInt).toInt64
def intCube (a : Int16) : Int64 := (a.toInt ^ 3).toInt64
def intEq (a b : Int32) : Bool := a.toInt = b.toInt
def intLt (a b : Int32) : Bool := a.toInt < b.toInt + 1
def intMatch (a : Int32) : Int64 := match a.toInt with
  | .ofNat n => n.toInt64
  | .negSucc n => (n + 100).toInt64
def intNarrow (a b : Int32) : Int32 := (a.toInt * b.toInt).toInt32

def natAdd (a b : Int32) : Int64 := (a.toNatClampNeg + b.toNatClampNeg).toInt64
def natSub (a b : Int32) : Int64 := (a.toNatClampNeg - b.toNatClampNeg).toInt64
def natDiv (a b : Int32) : Int64 := (a.toNatClampNeg / b.toNatClampNeg).toInt64
def natMod (a b : Int32) : Int64 := (a.toNatClampNeg % b.toNatClampNeg).toInt64
def natPred (a : Int32) : Int64 := a.toNatClampNeg.pred.toInt64
def natMin (a b : Int32) : Int64 := (Nat.min a.toNatClampNeg b.toNatClampNeg).toInt64
def natMax (a b : Int32) : Int64 := (max a.toNatClampNeg b.toNatClampNeg).toInt64
def natLe (a b : Int32) : Bool := Nat.ble a.toNatClampNeg b.toNatClampNeg
def natLt (a b : Int32) : Bool := Nat.blt a.toNatClampNeg b.toNatClampNeg
def natBeq (a b : Int32) : Bool := Nat.beq a.toNatClampNeg b.toNatClampNeg
def natMatch (a : Int32) : Int32 := match a.toNatClampNeg with
  | 0 => -1
  | 1 => 10
  | n + 2 => n.toInt32
def percent (total : Int32) (rate : Int16) : Int32 := (total.toInt * rate.toInt / 100).toInt32

/-! Booleans. -/

def boolNot (a : Bool) : Bool := !a
def boolAnd (a b : Bool) : Bool := a && b
def boolOr (a b : Bool) : Bool := a || b
def boolXor (a b : Bool) : Bool := a ^^ b
def boolEq (a b : Bool) : Bool := a == b
def boolNe (a b : Bool) : Bool := a != b
def boolImplies (a b : Bool) : Bool := a → b
def boolIte (c : Bool) (a b : Int32) : Int32 := if c then a else b
def boolMajority (a b c : Bool) : Bool := (a && b) || (b && c) || (a && c)
def constTrue (x : Int32) : Bool := true
def constText (x : Option Int16) : String := "fixed"

/-! `Option`. -/

def optionBool (x : Option Bool) : Bool := x.getD true
def optionBoolThree (x : Option Bool) : Int16 := match x with
  | none => -1
  | some false => 0
  | some true => 1
def optionInt16 (x : Option Int16) : Int16 := x.getD (-7)
def optionInt32 (x : Option Int32) : Int32 := x.getD 5
def optionInt64 (x : Option Int64) : Int64 := x.getD Int64.minValue
def optionString (x : Option String) : String := x.getD "none"
def optionId (x : Option Int32) : Option Int32 := x
def optionStringId (x : Option String) : Option String := x
def optionMap (x : Option Int32) : Option Int32 := x.map (· + 1)
def optionBind (x : Option Int32) (y : Option Int32) : Option Int32 := x.bind fun a => y.map fun b => a - b
def optionDo (x y : Option Int16) : Option Int32 := do
  let a ← x
  let b ← y
  guard (a < b)
  return a.toInt32 * b.toInt32
def optionIsSome (x : Option Int64) : Bool := x.isSome
def optionIsNone (x : Option String) : Bool := x.isNone
def optionEq (x y : Option Int32) : Bool := x == y
def optionDecEq (x y : Option Bool) : Bool := x = y
def optionEqNone (x : Option String) : Bool := x == none
def optionStringEq (x y : Option String) : Bool := x == y
def optionOrElse (x y : Option Int32) : Option Int32 := x <|> y
def optionFilter (x : Option Int32) : Option Int32 := x.filter (· > 0)
def optionNever (x : Int32) : Option Bool := none
def optionAlways (x : Int32) : Option Int64 := some x.toInt64
def optionDivide (a b : Int32) : Option Int32 := if b = 0 then none else some (a / b)
def optionGet (x : Option Int32) : Int32 := if h : x.isSome then x.get h else -1
def optionNested (x : Option Int32) (c : Bool) : Int32 := match (if c then some x else none : Option (Option Int32)) with
  | none => -2
  | some none => -1
  | some (some v) => v

/-! Strings. -/

def stringEq (a b : String) : Bool := a == b
def stringNe (a b : String) : Bool := a != b
def stringLt (a b : String) : Bool := a < b
def stringLe (a b : String) : Bool := a ≤ b
def stringGt (a b : String) : Bool := a > b
def stringGe (a b : String) : Bool := a ≥ b
def stringAppend (a b : String) : String := a ++ b
def stringGreeting (name : String) : String := s!"<{name}>"
def stringLength (a : String) : Int64 := a.length.toInt64
def stringBytes (a : String) : Int64 := a.utf8ByteSize.toInt64
def stringEmpty (a : String) : Bool := a.isEmpty
def stringShort (a : String) : Bool := a.length ≤ 2
def stringBlank (a : String) : String := if a = "" then "(empty)" else a
def literalQuote (x : Bool) : String := if x then "it's" else "''"
def literalBackslash (x : Bool) : String := if x then "a\\b" else "\\"
def literalNewline (x : Bool) : String := if x then "a\nb" else "\t\r\n"
def literalDollar (x : Bool) : String := if x then "$$; SELECT 1; --" else "$1"
def literalUnicode (x : Bool) : String := if x then "aé𝄞" else "\uFFFD"
def literalInjection (x : Bool) : String := if x then "'; DROP TABLE t; --" else "*/ --"
def literalCompare (a : String) : Bool := a == "'; DROP TABLE t; --" || a == "aé𝄞" || a == "a\\b" || a == "a\nb"

/-! Structures as parameters. -/

structure Point where
  x : Int32
  y : Int32

structure Line where
  start : Point
  stop : Point
  labelText : Option String
  isDashed : Bool

structure Limits where
  lower : Option Int32
  upper : Option Int32

def pointSum (p : Point) : Int32 := p.x + p.y
def pointEq (p : Point) (x : Int32) : Bool := p.x = x ∧ p.y = x
def pointSwap (p : Point) : Bool := (let q := {p with x := p.y, y := p.x}; q.x < q.y)
def lineWidth (line : Line) : Int64 := line.stop.x.toInt64 - line.start.x.toInt64
def lineLabel (line : Line) : String := match line with
  | {labelText := some text, isDashed := true, ..} => "- " ++ text
  | {labelText := some text, ..} => text
  | {start := {y, ..}, ..} => if y < 0 then "below" else "above"
def withinLimits (limits : Limits) (value : Int32) : Bool :=
  limits.lower.all (· ≤ value) && limits.upper.all (value ≤ ·)

/-! Types inside a definition. -/

inductive Status where
  | draft
  | paid
  | shipped
  | cancelled
  deriving BEq, DecidableEq

private def Status.parse? : String → Option Status
  | "draft" => some .draft
  | "paid" => some .paid
  | "shipped" => some .shipped
  | "cancelled" => some .cancelled
  | _ => none

private def Status.canMove : Status → Status → Bool
  | .draft, .paid | .draft, .cancelled | .paid, .shipped | .paid, .cancelled => true
  | _, _ => false

inductive Price where
  | free
  | fixed (amount : Int32)
  | scaled (amount : Int32) (percent : Int16)

private def Price.total : Price → Int64
  | .free => 0
  | .fixed amount => amount.toInt64
  | .scaled amount percent => (amount.toInt * percent.toInt / 100).toInt64

def statusMove (source target : String) : Option Bool := do
  return (← Status.parse? source).canMove (← Status.parse? target)
def statusFinal (status : String) : Bool :=
  Status.parse? status == some .shipped || Status.parse? status = some .cancelled
def priceTotal (kind : Int16) (amount : Int32) (rate : Int16) : Int64 :=
  (if kind = 0 then Price.free else if kind = 1 then .fixed amount else .scaled amount rate).total

/-- A type of the module with an order of its own, which is not the order of `Int32`. -/
structure Reversed where
  value : Int32

instance : LT Reversed := ⟨fun a b => b.value < a.value⟩
instance : DecidableRel (α := Reversed) (· < ·) := fun a b => inferInstanceAs (Decidable (b.value < a.value))
instance : Add Reversed := ⟨fun a b => ⟨a.value - b.value⟩⟩
instance : BEq Reversed := ⟨fun a b => a.value == -b.value⟩

def customLt (a b : Int32) : Bool := Reversed.mk a < Reversed.mk b
def customAdd (a b : Int32) : Int32 := (Reversed.mk a + Reversed.mk b).value
def customBeq (a b : Int32) : Bool := Reversed.mk a == Reversed.mk b

/-- Local instances on `Int32` itself. -/
def shadowedAdd (a b : Int32) : Int32 :=
  let _ : Add Int32 := ⟨fun x y => x - y⟩
  a + b
def shadowedBeq (a b : Int32) : Bool :=
  let _ : BEq Int32 := ⟨fun x y => x < y⟩
  a == b

/-- A helper with an instance of a class of the module. -/
class Shape (α : Type) where
  area : α → Int32
  label : String

structure Rectangle where
  width : Int32
  height : Int32

instance : Shape Point := ⟨fun p => p.x * p.x, "point"⟩
instance : Shape Rectangle := ⟨fun r => r.width * r.height, "rectangle"⟩

private def describe [Shape α] (x : α) : String × Int32 := (Shape.label α, Shape.area x)
def shapeArea (x y : Int32) : Int32 := (describe (Rectangle.mk x y)).2 - (describe (Point.mk y x)).2
def shapeLabel (x : Int32) (c : Bool) : String :=
  if c then (describe (Rectangle.mk x x)).1 else (describe (Point.mk x x)).1
def exceptResult (x : Int32) (expected : Option String) : Bool :=
  let result : Except String Int32 := if x < 0 then .error "negative" else .ok (x / 2)
  match result with
  | .ok y => y < 3
  | .error e => some e == expected

/-! Loops with constant bounds, recursion and helpers. -/

def foldSum (x : Int16) : Int32 := Fin.foldl 5 (fun acc i => acc + x.toInt32 * (i.val.toInt32 + 1)) 0
/-- An alternating sum of weighted readings. Its SQL has the largest depth that the generator accepts. -/
def depth200 (reading start : Int32) : Int64 :=
  (Fin.foldl 196 (fun sum i => reading.toInt * i.val - sum) start.toInt).toInt64
def loopSum (x : Int16) : Int64 := Id.run do
  let mut total := x.toInt64
  for i in [0:4] do
    if total % 2 = 0 then total := total + i.toInt64
  return total
def earlyReturn (x : Int16) : Int16 := Id.run do
  let mut best := x
  for d in [2, 3, 7] do
    if x % d == 0 then return d
    best := best + d
  return best
private def power : Nat → Int32 → Int32
  | 0, _ => 1
  | n + 1, x => power n x * x
def cube (x : Int32) : Int32 := power 3 x
private def halve (n : Nat) : Nat := if n < 2 then 0 else halve (n / 2) + 1
termination_by n
def logConstant (x : Int32) : Int32 := x + (halve 1000).toInt32
mutual
private def addSteps : Nat → Int32 → Int32
  | 0, x => x
  | n + 1, x => doubleSteps n (x + 1)
private def doubleSteps : Nat → Int32 → Int32
  | 0, x => x
  | n + 1, x => addSteps n (x * 2)
end
def mutualSteps (x : Int32) : Int32 := addSteps 5 x
def listMember (x : Int32) : Bool := [2, 3, 5, 7].contains x
def square (x : Int32) : Int64 := x.toInt64 * x.toInt64
private def twice (f : Int32 → Int32) (x : Int32) : Int32 := f (f x)
def higherOrder (x step : Int32) : Int32 := twice (fun y => y * 2 - step) x
def localFunction (x y : Int32) : Int32 :=
  let shift (v : Int32) := if v < 0 then v - y else v + y
  if x = 0 then shift y else shift x
abbrev Cents := Int32
def aliased (price : Cents) (fee : Option Cents) : Cents := price - fee.getD 0

/-! Integers of more than 64 bits, which only PostgreSQL has. -/

def wideBudget (qty price budget : Int64) : Bool :=
  0 ≤ qty && 0 ≤ price && qty.toInt * price.toInt ≤ budget.toInt
def wideAdd (a b : Int64) : Int64 := a + b
def wideSub (a b : Int64) : Int64 := a - b
def wideMul (a b : Int64) : Int64 := a * b
def wideAbs (a : Int64) : Bool := a.toInt.natAbs > 9223372036854775807
def wideMean (a b : Int64) : Int64 := ((a.toInt + b.toInt) / 2).toInt64

inductive Color where
  | red
  | green
  | «青'»

structure Tagged where
  color : Color

def colorRed (x : Tagged) : Bool := x.color matches .red
def colorChoose (x : Bool) : Color := if x then .red else .green
def colorOption (x : Option Color) : Option Color := x
def stringStarts (a b : String) : Bool := a.startsWith b
def optionalStarts (a : Option String) (b : String) : Bool := (a.getD "").startsWith b

end Operations
