import LeanSqlTest.L3Gen

/-! A model of the SQL subset that the backend prints, to test the lowering without a database. It is strict: an
integer overflow, a cast out of range, a division by zero and operands of different types are errors. A database may
evaluate a branch of `CASE` that it does not select, so the eager mode reports an error in every branch. -/

namespace LeanSqlTest.Model

open LeanSql

inductive Value where
  | null
  | bool (b : Bool)
  | int (type : SqlScalarType) (n : Int)
  | text (s : String)
  /-- A SQLite value of another type, by the result of `typeof`. -/
  | other (type : String)
  deriving BEq, Inhabited, Repr

structure Context where
  dialect : Dialect
  eager : Bool
  columns : List (Ident × Value)

private def bounds : SqlScalarType → Option Interval
  | .smallint => some .int16Bounds
  | .integer => some .int32Bounds
  | .bigint => some .int64Bounds
  | _ => none

private def mkInt (type : SqlScalarType) (n : Int) : Except String Value := do
  if (bounds type).any (!·.contains n) then throw s!"{n} is out of the range of {type.name}"
  return .int type n

private def truth (dialect : Dialect) (b : Bool) : Value :=
  if dialect == .sqlite then .int .bigint (if b then 1 else 0) else .bool b

private def asBool (dialect : Dialect) : Value → Except String (Option Bool)
  | .null => return none
  | .bool b => return some b
  | .int _ n =>
    if dialect == .sqlite && (n == 0 || n == 1) then return some (n == 1) else throw s!"{n} is not a Boolean"
  | v => throw s!"{repr v} is not a Boolean"

private def compared (op : BinOp) (o : Ordering) : Except String Bool :=
  match op with
  | .eq => return o == .eq
  | .ne => return o != .eq
  | .lt => return o == .lt
  | .le => return o != .gt
  | .gt => return o == .gt
  | .ge => return o != .lt
  | _ => throw "not a comparison"

private def strOp : StrCmpOp → BinOp
  | .eq => .eq
  | .ne => .ne
  | .lt => .lt
  | .le => .le
  | .gt => .gt
  | .ge => .ge

private def arith (op : BinOp) (type : SqlScalarType) (a b : Int) : Except String Value := do
  match op with
  | .add => mkInt type (a + b)
  | .sub => mkInt type (a - b)
  | .mul => mkInt type (a * b)
  | .div =>
    if type == .numeric then throw "/ on numeric is not an integer division"
    if b == 0 then throw "division by zero"
    mkInt type (a.tdiv b)
  | .mod =>
    if b == 0 then throw "division by zero"
    if b == -1 && a == Interval.int64Bounds.lo then throw "the remainder of the smallest integer by -1"
    mkInt type (a.tmod b)
  | .bitAnd =>
    if type == .numeric then throw "& on numeric"
    mkInt type (BitVec.ofInt 64 a &&& BitVec.ofInt 64 b).toInt
  | _ => throw "not an arithmetic operation"

/-- The rank of a type in the order of SQLite, for a guard on a value of another type. -/
private def rank : Value → Nat
  | .int .. | .other "real" => 1
  | .text _ => 2
  | _ => 3

private def binary (dialect : Dialect) (op : BinOp) (a b : Value) : Except String Value := do
  let comparison := [BinOp.eq, .ne, .lt, .le, .gt, .ge].contains op
  match op with
  | .and => return match ← asBool dialect a, ← asBool dialect b with
    | some false, _ | _, some false => truth dialect false
    | some true, some true => truth dialect true
    | _, _ => .null
  | .or => return match ← asBool dialect a, ← asBool dialect b with
    | some true, _ | _, some true => truth dialect true
    | some false, some false => truth dialect false
    | _, _ => .null
  | _ => match a, b with
    | .null, _ | _, .null => return .null
    | .int s a, .int t b =>
      unless s == t do throw s!"operands of the types {s.name} and {t.name}"
      if comparison then return truth dialect (← compared op (compare a b)) else arith op s a b
    | .bool a, .bool b => return truth dialect (← compared op (compare a b))
    | .text a, .text b => if op == .concat then return .text (a ++ b) else throw "a comparison without a collation"
    | a, b =>
      if dialect == .sqlite && comparison then return truth dialect (← compared op (compare (rank a) (rank b)))
      throw s!"no operator {op.symbol} for {repr a} and {repr b}"

private def cast (dialect : Dialect) (v : Value) (target : CastTarget) : Except String Value := do
  match v, target with
  | .null, _ => return .null
  | .int _ n, .bigint => mkInt .bigint n
  | .int _ n, .integer => mkInt .integer n
  | .int _ n, .smallint => mkInt .smallint n
  | .int _ n, .numeric => mkInt .numeric n
  | .text s, .text => return .text s
  | .text s, .blob => if dialect == .sqlite then return .other s!"blob {s.utf8ByteSize}" else throw "a cast to blob"
  | v, target => throw s!"no cast of {repr v} to {repr target}"

private def call (dialect : Dialect) (fn : BuiltinFn) (args : List Value) : Except String Value := do
  if fn == .typeof then return .text (match args with
    | [.int ..] => "integer"
    | [.text _] => "text"
    | [.other type] => type
    | _ => "null")
  if fn == .least || fn == .greatest then
    -- PostgreSQL ignores NULL here, and SQLite returns it.
    if dialect == .sqlite && args.contains .null then return .null
    match args.filter (· != .null) with
    | [] => return .null
    | [.int s a] => return .int s a
    | [.int s a, .int t b] =>
      unless s == t do throw s!"{repr fn} of two types"
      return ← mkInt s (if fn == .least then min a b else max a b)
    | args => throw s!"no function {repr fn} for {repr args}"
  if args.contains .null then return .null
  match fn, args with
  | .div, [.int .numeric a, .int .numeric b] =>
    if b == 0 then throw "division by zero" else mkInt .numeric (a.tdiv b)
  | .mod, [.int .numeric a, .int .numeric b] =>
    if b == 0 then throw "division by zero" else mkInt .numeric (a.tmod b)
  /- SQLite counts the characters before the first U+0000. -/
  | .charLength, [.text s] => mkInt (if dialect == .sqlite then .bigint else .integer) (s.splitOn "\x00").head!.length
  | .charLength, [.other blob] => match (blob.dropPrefix? "blob ").bind (·.toNat?) with
    | some n => mkInt .bigint n
    | none => throw "the length of a number"
  | .leftText, [.text s, .int _ n] | .substr, [.text s, .int _ 1, .int _ n] =>
    return .text (s.take n.toNat).toString
  | .octetLength, [.text s] => mkInt .integer s.utf8ByteSize
  | .chr, [.int _ n] => return .text (Char.ofNat n.toNat).toString
  | .instr, [.text s, .text part] => mkInt .bigint (match s.splitOn part with
    | [_] => 0
    | head :: _ => head.length + 1
    | [] => 0)
  | .instr, _ => return .int .bigint 0
  | fn, args => throw s!"no function {repr fn} for {repr args}"

private def sameType : Value → Value → Bool
  | .null, _ | _, .null => true
  | .bool _, .bool _ | .text _, .text _ => true
  | .int s _, .int t _ => s == t
  | _, _ => false

partial def eval (ctx : Context) (e : SqlExpr) : Except String Value := do
  let go := eval ctx
  let same (a b : Value) : Except String Unit := do
    unless !ctx.eager || sameType a b do throw s!"the types of {repr a} and {repr b} differ"
  match e with
  | .col id => match ctx.columns.lookup id with
    | some v => return v
    | none => throw s!"no column {id}"
  | .litBool b => return truth ctx.dialect b
  | .litInt n phys => mkInt (if phys == .numeric then .numeric else .bigint) n
  | .litStr s => return .text s
  | .litNull _ => return .null
  | .cast e ty => cast ctx.dialect (← go e) ty
  | .unNot e => return match ← asBool ctx.dialect (← go e) with
    | some b => truth ctx.dialect !b
    | none => .null
  | .unNeg e => match ← go e with
    | .null => return .null
    | .int type n => mkInt type (-n)
    | v => throw s!"the negation of {repr v}"
  | .binOp op a b => binary ctx.dialect op (← go a) (← go b)
  | .strCmp op a b => match ← go a, ← go b with
    | .null, _ | _, .null => return .null
    | .text a, .text b => return truth ctx.dialect (← compared (strOp op) (compare a b))
    | _, _ => throw "strCmp of values that are not strings"
  | .isNull e => return truth ctx.dialect ((← go e) == .null)
  | .isNotNull e => return truth ctx.dialect ((← go e) != .null)
  | .isOne e => return truth ctx.dialect ((← go e) == truth ctx.dialect true)
  | .inStrings e vals => match ← go e with
    | .null => return .null
    | .text s => return truth ctx.dialect (vals.contains s)
    | _ => return truth ctx.dialect false
  | .inInts e vals => match ← go e with
    | .null => return .null
    | .int _ n => return truth ctx.dialect (vals.contains n)
    | _ => return truth ctx.dialect false
  | .coalesce a b =>
    let a ← go a
    let b ← go b
    same a b
    return if a == .null then b else a
  | .nullIf a b =>
    let a ← go a
    let b ← go b
    same a b
    return if a == b then .null else a
  | .builtinCall fn args => call ctx.dialect fn (← args.toList.mapM go)
  | .caseWhen branches other =>
    if ctx.eager then
      let values ← branches.mapM fun (c, v) => return (← asBool ctx.dialect (← go c), ← go v)
      let other ← go other
      for (_, v) in values do same v other
      return ((values.find? (·.1 == some true)).map (·.2)).getD other
    for (c, v) in branches do
      if (← asBool ctx.dialect (← go c)) == some true then return ← go v
    go other

def ofInput (dialect : Dialect) (type : SqlScalarType) : Input → Value
  | .null => .null
  | .bool b => truth dialect b
  | .int n => .int (if dialect == .sqlite then .bigint else type) n
  | .str s => .text s
  | .real _ => .other "real"
  | .blob _ => .other "blob"

/-- The value that the database must return for an expected result. -/
def ofResult (dialect : Dialect) (type : SqlScalarType) : Option Val → Value
  | none => .null
  | some (.bool b) => truth dialect b
  | some (.int n) => .int (if dialect == .sqlite then .bigint else type) n
  | some (.str s) => .text s

end LeanSqlTest.Model
