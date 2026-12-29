/-! Definitions for the comparison with Lean's C backend. The names of the item attributes are those of
`LeanDynamoTest.attributes`, and every other parameter is a value of the request. -/

set_option linter.unusedVariables false

namespace Operations

inductive Status where
  | draft
  | active
  | closed
  deriving BEq, DecidableEq

inductive Only where
  | one
  deriving BEq, DecidableEq

/-! Natural numbers. -/

def natAddLe (a r q : Nat) : Bool := a + r ≤ q
def natAddLt (a r q : Nat) : Bool := a + r < q
def natAddEq (a r q : Nat) : Bool := a + r == q
def natAddNe (a r q : Nat) : Bool := a + r != q
def natAddGe (a r q : Nat) : Bool := a + r ≥ q
def natAddGt (a r q : Nat) : Bool := a + r > q
def natNotLe (a r q : Nat) : Bool := !(a + r ≤ q)
def natFlip (a r q : Nat) : Bool := q ≤ r + a
def natSubLe (a r q : Nat) : Bool := a - r ≤ q
def natSubGe (a r q : Nat) : Bool := a - r ≥ q
def natSubEq (a r q : Nat) : Bool := a - r == q
def natSubNe (a r q : Nat) : Bool := a - r != q
def natSubFrom (a r q : Nat) : Bool := r - a < q
def natSubFromEq (a r q : Nat) : Bool := r - a == q
def natConstant (a : Nat) : Bool := a + 3 ≤ 10
def natZero (a : Nat) : Bool := a == 0
def natNe (a r : Nat) : Bool := a != r
def natMax (a r q : Nat) : Bool := max a r ≤ q
def natMinGt (a r q : Nat) : Bool := min a r > q
def natMinNe (a r q : Nat) : Bool := min a r != q
def natRequestMath (a r q : Nat) : Bool := a ≤ r * q + r / (q + 1) - r % 3
def natDivZero (a r q : Nat) : Bool := a < r / q + r % q
def natMatch (a r : Nat) : Bool := match a with
  | 0 => r > 2
  | 5 => true
  | _ => r == a
def natTwo (a b r : Nat) : Bool := a ≤ r && b < r
def natItems (a b : Nat) : Bool := a ≤ b
def natItemsNe (a b : Nat) : Bool := a != b
def natItemsOption (count : Option Nat) (a : Nat) : Bool := count.getD 0 ≤ a
def natConditional (a r : Nat) (flag : Bool) : Bool := a + (if flag then 1 else 2) ≤ r
def natTimes (r : Nat) (flag : Bool) (q : Nat) : Bool := (if flag then 2 else 3) * r ≤ q

/-! Integers. -/

def intAddLe (n x y : Int) : Bool := n + x ≤ y
def intAddEq (n x y : Int) : Bool := n + x == y
def intSubLt (n x y : Int) : Bool := n - x < y
def intSubFrom (n x y : Int) : Bool := x - n ≥ y
def intNeg (n x : Int) : Bool := -n > x
def intNe (n x : Int) : Bool := n != x
def intAbs (n x : Int) : Bool := n.natAbs ≤ x.natAbs
def intToNat (n : Int) (r : Nat) : Bool := n.toNat == r
def intRequestMath (n x y : Int) : Bool := n > x / y + x % y - x.tdiv y * x.tmod y
def intNot (n x : Int) : Bool := !(n < x) && !(n == x + 1)

/-! Fixed-width integers. -/

def byteLe (u8 : UInt8) (v8 : UInt8) : Bool := u8 ≤ v8
def byteNe (u8 : UInt8) (v8 : UInt8) : Bool := u8 != v8
def byteWide (u8 : UInt8) (v8 : UInt8) (r : Nat) : Bool := u8.toNat + v8.toNat ≤ r
def byteRequestWrap (u8 : UInt8) (v8 w8 : UInt8) : Bool := u8 == v8 * w8 - 3
def byteCast (u8 : UInt8) (v32 : UInt32) : Bool := u8.toUInt32 < v32 + 1
def smallSigned (i16 : Int16) (j16 : Int16) : Bool := i16 > j16 || i16 == -5
def signedMatch (i16 : Int16) (j16 : Int16) : Bool := match i16 with
  | 0 => j16 > 0
  | 7 => true
  | _ => i16 == j16
def signedWide (i32 : Int32) (j32 : Int32) (y : Int) : Bool := i32.toInt - j32.toInt ≤ y
def signedDiv (i32 : Int32) (j32 k32 : Int32) : Bool := i32 != j32 / k32 + j32 % k32
def wordEq (u64 : UInt64) (v64 : UInt64) : Bool := u64 == v64 + 1
def wordMax (u64 : UInt64) (v64 : UInt64) : Bool := max u64 v64 == v64
def longLt (i64 : Int64) (j64 : Int64) : Bool := i64 < j64 - 1

/-! Booleans. -/

def boolItself (flag : Bool) : Bool := flag
def boolNot (flag : Bool) : Bool := !flag
def boolEq (flag on : Bool) : Bool := flag == on
def boolXor (flag on : Bool) : Bool := flag != on
def boolItems (flag other : Bool) : Bool := flag == other
def boolItemsNe (flag other : Bool) : Bool := flag ^^ other
def boolMixed (flag : Bool) (a r : Nat) : Bool := (a ≤ r) == flag
def boolMixedNe (flag on : Bool) (a r : Nat) : Bool := (a ≤ r) != (flag || on)
def boolRequest (flag on : Bool) (r q : Nat) : Bool := (on || r < q) && (flag || (on && r == q))
def constantTrue (a : Nat) : Bool := true
def constantFalse (a : Nat) : Bool := false

/-! Text. -/

def textEq (data want : String) : Bool := data == want
def textNe (data want : String) : Bool := data != want
def textLt (data want : String) : Bool := data < want
def textLe (data want : String) : Bool := data ≤ want
def textGt (data want : String) : Bool := data > want
def textItems (data owner : String) : Bool := data == owner
def textItemsLt (data owner : String) : Bool := data < owner
def textPrefix (data want : String) : Bool := data.startsWith want
def textPrefixConstant (data : String) : Bool := data.startsWith "tenant#"
def textNoPrefix (data want : String) : Bool := !data.startsWith want
def textIsPrefix (data want : String) : Bool := want.isPrefixOf data
def textConcat (data want : String) (r : Nat) : Bool := data == "tenant#" ++ want && r ≤ want.length
def textRequestSizes (data want : String) (r : Nat) : Bool := (want.utf8ByteSize ≤ r && want.length ≤ r) && data == want
def textEmpty (data : String) : Bool := data.isEmpty
def textMatch (data : String) (r : Nat) : Bool := match data with
  | "a" => r > 1
  | "ab" => true
  | _ => false
def textCompare (data want : String) : Bool := compare data want == .gt
def textRequest (data want : String) (r : Nat) : Bool :=
  (want.startsWith "a" || want.utf8ByteSize > r) && (data == want || want < "b")

/-! Enumerations. -/

def enumEq (status : Status) : Bool := status == .active
def enumNe (status : Status) : Bool := status != .closed
def enumRequest (status wanted : Status) : Bool := status == wanted
def enumRequestNe (status wanted : Status) : Bool := status != wanted
def enumDecide (status wanted : Status) : Bool := decide (status = wanted)
def enumMatch (status wanted : Status) (r : Nat) : Bool := match status, wanted with
  | .draft, _ => true
  | .active, .closed => r > 3
  | .active, _ => false
  | .closed, .closed => true
  | .closed, _ => r == 0
def enumList (status : Status) : Bool := [Status.draft, .closed].contains status
def enumItems (status level : Status) : Bool := status == level
def enumOnly (kind : Only) (wantedKind : Only) : Bool := kind == wantedKind
def enumOption (state : Option Status) (wanted : Option Status) : Bool := state == wanted

/-! Optional attributes and optional request parameters. -/

def optionNone (count : Option Nat) : Bool := count.isNone
def optionSome (count : Option Nat) : Bool := count.isSome
def optionGetD (count : Option Nat) (delta maximum : Nat) : Bool := count.getD 0 + delta ≤ maximum
def optionGetDText (name : Option String) (want : String) : Bool := name.getD "a" == want
def optionAll (count : Option Nat) (r : Nat) : Bool := count.all fun n => n < r
def optionAny (count : Option Nat) (r : Nat) : Bool := count.any fun n => n != r
def optionNotEq (count : Option Nat) (r : Nat) : Bool := !(count == some r)
def optionNe (count expected : Option Nat) : Bool := count != expected
def optionEq (count expected : Option Nat) : Bool := count == expected
def optionBool (enabled : Option Bool) : Bool := enabled.getD true
def optionBoolRequest (enabled asked : Option Bool) : Bool := enabled == asked
def optionInt (balance : Option Int) (x : Int) : Bool := balance.getD (-1) - x ≥ 0
def optionByte (tiny : Option UInt8) (v8 : UInt8) : Bool := tiny.any fun n => n > v8
def optionPrefix (name : Option String) (want : String) : Bool := name.any fun s => s.startsWith want
def optionPrefixDefault (name : Option String) (want : String) : Bool := !(name.getD "abc").startsWith want
def optionTwo (count : Option Nat) (name : Option String) (r : Nat) (want : String) : Bool :=
  match count, name with
  | none, none => true
  | some n, none => n < r
  | none, some s => s == want
  | some n, some s => n == r && s != want
def optionItems (count : Option Nat) (balance : Option Int) : Bool := match count, balance with
  | some n, some m => (n : Int) ≤ m
  | _, _ => false
def optionRequestOnly (a : Nat) (limit : Option Nat) : Bool := limit.all fun n => a < n
def optionUnused (count : Option Nat) (on : Bool) (a : Nat) : Bool := on || a == 0
def writeCondition (key : Option String) (version : Option Nat) (expected : Option Nat) : Bool :=
  match expected with
  | none => key.isNone
  | some v => version == some v

/-! Names that DynamoDB reserves, and names that it accepts only as values. -/

def reserved (version : Option Nat) (data : String) (status : Status) (count : Option Nat) (owner : String)
    (r : Nat) (want : String) : Bool :=
  version.getD 0 == r && data != want && status != .closed && count.isNone && owner == want
def quoted (row_id : Nat) («data-type» : String) («naïve» : Bool) (r : Nat) (want : String) : Bool :=
  row_id > r || («data-type» == want && !«naïve»)

/-! Definitions that use others. -/

def limitOf (premium : Bool) (r : Nat) : Nat := if premium then 2 * r else r
def helper (count : Option Nat) (premium : Bool) (r delta : Nat) : Bool := optionGetD count delta (limitOf premium r)
def recursive (a : Nat) (r : Nat) : Bool := (List.range 4).any fun i => a == r + i
def nested (count expected : Option Nat) (status wanted : Status) (flag on : Bool) (r : Nat) : Bool :=
  if on then count == expected && status == wanted
  else if flag then count.getD r ≤ r else status == .draft && expected.isSome

structure Limits where
  remaining : Option Nat
  deriving Inhabited

structure Profile where
  limits : Limits
  active : Bool
  deriving Inhabited

def withinLimit (profile : Profile) («profile.limits.remaining» : Nat) (asked : Limits) : Bool :=
  let qty := asked.remaining.getD 0
  profile.active && qty ≤ profile.limits.remaining.getD 0 && qty == «profile.limits.remaining»

end Operations
