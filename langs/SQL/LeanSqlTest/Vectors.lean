import LeanSqlTest.L3Gen
import LeanSqlTest.Operations

/-! The test inputs of the definitions in `Operations.lean`, and their values from Lean's C backend. -/

namespace LeanSqlTest

open LeanSql Operations

/-- A type of a parameter: the SQL parameters that it becomes, and its value from theirs. -/
class Arg (α : Type) where
  types : List BoundaryType
  decode : List (Option Val) → Option (α × List (Option Val))

/-- A type of a result. -/
class Ret (α : Type) where
  type : BoundaryType
  encode : α → Option Val

@[instance_reducible] private def scalarArg (type : BoundaryScalar) (f : Val → Option α) : Arg α where
  types := [{scalar := type}]
  decode
    | some v :: rest => (f v).map (·, rest)
    | _ => none

@[instance_reducible] private def scalarRet (type : BoundaryScalar) (f : α → Val) : Ret α := ⟨{scalar := type}, fun x => some (f x)⟩

private def int? : Val → Option Int
  | .int n => some n
  | _ => none

instance : Arg Bool := scalarArg .bool fun | .bool b => some b | _ => none
instance : Arg Int16 := scalarArg .int16 fun v => (int? v).map Int16.ofInt
instance : Arg Int32 := scalarArg .int32 fun v => (int? v).map Int32.ofInt
instance : Arg Int64 := scalarArg .int64 fun v => (int? v).map Int64.ofInt
instance : Arg String := scalarArg .string fun | .str s => some s | _ => none
instance : Ret Bool := scalarRet .bool .bool
instance : Ret Int16 := scalarRet .int16 fun x => .int x.toInt
instance : Ret Int32 := scalarRet .int32 fun x => .int x.toInt
instance : Ret Int64 := scalarRet .int64 fun x => .int x.toInt
instance : Ret String := scalarRet .string .str

instance [Arg α] : Arg (Option α) where
  types := (Arg.types α).map ({· with nullable := true})
  decode
    | none :: rest => some (none, rest)
    | args => (Arg.decode args).map fun (x, rest) => (some x, rest)

instance [Ret α] : Ret (Option α) := ⟨{Ret.type α with nullable := true}, fun x => x.bind Ret.encode⟩

instance [Arg α] [Arg β] : Arg (α × β) where
  types := Arg.types α ++ Arg.types β
  decode args := do
    let (x, rest) ← Arg.decode args
    let (y, rest) ← Arg.decode rest
    return ((x, y), rest)

/-- The instance of a structure from the tuple of its fields. -/
@[instance_reducible] def viaArg [Arg α] (f : α → β) : Arg β where
  types := Arg.types α
  decode args := (Arg.decode args).map fun (x, rest) => (f x, rest)

private def colorType : BoundaryScalar := .enumeration "Operations.Color" #["red", "green", "青'"]

instance : Arg Color := scalarArg colorType fun
  | .str "red" => some .red
  | .str "green" => some .green
  | .str "青'" => some .«青'»
  | _ => none
instance : Ret Color := scalarRet colorType fun
  | .red => .str "red"
  | .green => .str "green"
  | .«青'» => .str "青'"
instance : Arg Tagged := viaArg Tagged.mk

instance : Arg Point := viaArg fun (x, y) => {x, y}
instance : Arg Line := viaArg fun (start, stop, labelText, isDashed) => {start, stop, labelText, isDashed}
instance : Arg Limits := viaArg fun (lower, upper) => {lower, upper}

/-- A function on boundary types. -/
class Fn (φ : Type) where
  params : List BoundaryType
  result : BoundaryType
  apply : φ → List (Option Val) → Option (Option Val)

instance (priority := low) [Ret α] : Fn α where
  params := []
  result := Ret.type α
  apply x args := if args.isEmpty then some (Ret.encode x) else none

instance [Arg α] [Fn β] : Fn (α → β) where
  params := Arg.types α ++ Fn.params β
  result := Fn.result β
  apply f args := do
    let (x, rest) ← Arg.decode args
    Fn.apply (f x) rest

structure Entry where
  name : String
  params : Array BoundaryType
  result : BoundaryType
  /-- The value of the compiled function; the outer `none` for arguments of other types. -/
  native : Array (Option Val) → Option (Option Val)
  /-- More strings for the parameters. -/
  strings : List String

def entry [Fn φ] (name : String) (f : φ) (strings : List String := []) : Entry where
  name
  params := (Fn.params φ).toArray
  result := Fn.result φ
  native args := Fn.apply f args.toList
  strings

/-- The definitions whose names start with `wide` need more than 64 bits. -/
def Entry.isWide (e : Entry) : Bool := e.name.startsWith "wide"

private def statuses : List String := ["draft", "paid", "shipped", "cancelled", "Paid", "paid "]

/-- `entries% a b c` is the list of the entries of these definitions. -/
syntax "entries% " ident* : term

macro_rules
  | `(entries% $names:ident*) => do
    let items ← names.raw.mapM fun raw => do
      let name : Lean.Ident := ⟨raw⟩
      `(entry $(Lean.quote name.getId.toString) $name)
    `([$items,*])

def entries : List Entry :=
  (entries% int16Add int16Sub int16Mul int16Div int16Mod int16Neg int16Abs int16Min int16Lt
    int32Add int32Sub int32Mul int32Div int32Mod int32Neg int32Abs int32Min int32Max int32Square int32Horner
    int32Eq int32Ne int32Lt int32Le int32Gt int32Ge int32Compare int32Clamp int32Within
    int64Div int64Mod int64Neg int64DivMinusOne int64Max int64Min int64Eq int64Lt int64Le int64Half int64Smallest int32Match int16Matches
    int64Match optionMatch uint8Match intLiterals) ++
  (entries% int16ToInt64 int32ToInt16 int64ToInt32 int64ToInt16 int32ToInt8 int8Arithmetic int8Rest uint8Arithmetic
    uint8Quotient uint16Sub uint16Neg uint32Lt uint32Le uint32Eq uint32Div uint32Mod uint32Add uint32ToNat saturate
    natToUInt8 intToUInt16 boolToInt32) ++
  (entries% intTdiv intTmod intEdiv intEmod intFdiv intFmod intMulExact intSubExact intNegExact intAbs intAbsMod intSign
    intToNat intMin intMax intCube intEq intLt intMatch intNarrow natAdd natSub natDiv natMod natPred natMin natMax
    natLe natLt natBeq natMatch percent) ++
  (entries% boolNot boolAnd boolOr boolXor boolEq boolNe boolImplies boolIte boolMajority constTrue constText) ++
  (entries% optionBool optionBoolThree optionInt16 optionInt32 optionInt64 optionString optionId optionStringId
    optionMap optionBind optionDo optionIsSome optionIsNone optionEq optionDecEq optionEqNone optionStringEq
    optionOrElse optionFilter optionNever optionAlways optionDivide optionGet optionNested) ++
  (entries% stringEq stringNe stringLt stringLe stringGt stringGe stringAppend stringGreeting stringLength
    stringBytes stringEmpty stringShort stringBlank literalQuote literalBackslash literalNewline literalDollar
    literalUnicode literalInjection literalCompare) ++
  (entries% pointSum pointEq pointSwap lineWidth lineLabel withinLimits priceTotal customLt customAdd customBeq
    shadowedAdd shadowedBeq depth200 shapeArea shapeLabel exceptResult foldSum loopSum earlyReturn cube logConstant mutualSteps listMember square higherOrder localFunction aliased) ++
  (entries% wideBudget wideAdd wideSub wideMul wideAbs wideMean) ++
  (entries% colorRed colorChoose colorOption optionalStarts) ++
  [entry "stringStarts" stringStarts ["%", "_", "%_", "%_x", "é", "é𝄞", "A"],
   entry "statusMove" statusMove statuses, entry "statusFinal" statusFinal statuses]

/-- The inputs of a parameter. -/
def Entry.domain (e : Entry) (type : BoundaryType) : List Input :=
  domainInputs type ++ if type.scalar == .string then e.strings.map .str else []

/-- The next number of a linear congruential generator, whose sequence is the same in every run. -/
private def next (seed : Nat) : Nat := (seed * 6364136223846793005 + 1442695040888963407) % 2 ^ 64

/-- An input and the next seed. A number is an edge of the domain, a small one, or any one of the type. The low bits of
the generator have a short period, so the kind and each half of the 64 bits come from the high bits of a step. -/
def randomInput (domain : List Input) (seed : Nat) : Input × Nat :=
  let kind := next seed
  let high := next kind
  let low := next high
  let half (seed : Nat) : Nat := seed / 2 ^ 32
  let bits := half high * 2 ^ 32 + half low
  let input := match domain.getLast! with
    | .int hi => match half kind % 4 with
      | 0 => domain[bits % domain.length]!
      | 1 => .int ((bits % 41 : Nat) - 20)
      | _ => .int ((bits : Int) % (2 * hi + 2) - hi - 1)
    | _ => domain[bits % domain.length]!
  (input, low)

/-- All the combinations of the inputs if there are at most 400, and otherwise each input around two rows. Random rows
follow. The rows are in the domain of the parameters. -/
def Entry.rows (e : Entry) : Array (Array Input) := Id.run do
  let domains := e.params.map e.domain
  let mut out : Array (Array Input) := #[]
  if domains.foldl (· * ·.length) 1 ≤ 400 then
    out := #[#[]]
    for domain in domains do out := out.flatMap fun row => domain.toArray.map row.push
  else
    let bases := #[domains.map (·.head!), domains.map (·.getLast!), domains.map fun d => d[d.length / 2]!]
    out := bases
    for h : i in [0:domains.size] do
      for value in domains[i] do
        for base in bases do out := out.push (base.set! i value)
  let mut seed := e.name.foldl (fun acc c => next (acc + c.toNat)) 1
  for _ in [0:40] do
    let mut row := #[]
    for domain in domains do
      let (input, after) := randomInput domain seed
      seed := after
      row := row.push input
    out := out.push row
  let mut seen : Std.HashSet String := {}
  let mut rows := #[]
  for row in out do
    let key := toString (repr row)
    unless seen.contains key do
      seen := seen.insert key
      rows := rows.push row
  return rows

/-- Rows with one input outside the domain of its parameter. The result is NULL. -/
def Entry.outside (e : Entry) (dialect : Dialect) : Array (Array Input) := Id.run do
  let base := e.params.map fun type => (e.domain type).getLast!
  let mut out := #[]
  for h : i in [0:e.params.size] do
    for value in outsideInputs dialect e.params[i] do out := out.push (base.set! i value)
  return out

/-- The value of the compiled function on a row of its domain. -/
def Entry.expected (e : Entry) (row : Array Input) : Option (Option Val) :=
  e.native (row.zipWith (fun input type => input.arg .postgresql type) e.params)

/-- Results that were computed by hand, which check the oracle itself. -/
def known : List (String × List Input × Option Val) := [
  ("int16Add", [.int 32767, .int 1], some (.int (-32768))),
  ("int16Mul", [.int 256, .int 256], some (.int 0)),
  ("int16Div", [.int (-32768), .int (-1)], some (.int (-32768))),
  ("int32Add", [.int 2147483647, .int 1], some (.int (-2147483648))),
  ("int32Div", [.int (-7), .int 2], some (.int (-3))),
  ("int32Div", [.int 7, .int 0], some (.int 0)),
  ("int32Mod", [.int (-7), .int 2], some (.int (-1))),
  ("int32Mod", [.int 7, .int 0], some (.int 7)),
  ("int32Mod", [.int (-2147483648), .int (-1)], some (.int 0)),
  ("int32Neg", [.int (-2147483648)], some (.int (-2147483648))),
  ("int64Div", [.int (-9223372036854775808), .int (-1)], some (.int (-9223372036854775808))),
  ("int64Mod", [.int (-9223372036854775808), .int (-1)], some (.int 0)),
  ("intEdiv", [.int (-7), .int 2], some (.int (-4))),
  ("intEdiv", [.int (-7), .int (-2)], some (.int 4)),
  ("intEmod", [.int (-7), .int (-2)], some (.int 1)),
  ("intFdiv", [.int 7, .int (-2)], some (.int (-4))),
  ("intFmod", [.int 7, .int (-2)], some (.int (-1))),
  ("natSub", [.int 3, .int 5], some (.int 0)),
  ("uint32Lt", [.int (-1), .int 0], some (.bool false)),
  ("saturate", [.int 2147483647, .int 2147483647], some (.int 2147483647)),
  ("optionMap", [.null], none),
  ("optionMap", [.int 2147483647], some (.int (-2147483648))),
  ("optionBool", [.null], some (.bool true)),
  ("optionEq", [.null, .null], some (.bool true)),
  ("optionEq", [.null, .int 0], some (.bool false)),
  ("optionDivide", [.int 1, .int 0], none),
  ("stringLength", [.str "aé𝄞"], some (.int 3)),
  ("stringBytes", [.str "aé𝄞"], some (.int 7)),
  ("stringLt", [.str "B", .str "a"], some (.bool true)),
  ("stringLt", [.str "\uFFFD", .str "𝄞"], some (.bool true)),
  ("literalInjection", [.bool true], some (.str "'; DROP TABLE t; --")),
  ("statusMove", [.str "draft", .str "paid"], some (.bool true)),
  ("statusMove", [.str "paid", .str "draft"], some (.bool false)),
  ("statusMove", [.str "paid", .str "lost"], none),
  ("customLt", [.int 1, .int 2], some (.bool false)),
  ("shadowedAdd", [.int 5, .int 3], some (.int 2)),
  ("cube", [.int (-3)], some (.int (-27))),
  ("wideAdd", [.int 9223372036854775807, .int 1], some (.int (-9223372036854775808))),
  ("wideMul", [.int 4294967296, .int 4294967296], some (.int 0)),
  ("wideBudget", [.int 9223372036854775807, .int 9223372036854775807, .int 9223372036854775807], some (.bool false)),
  ("wideBudget", [.int 3, .int 4, .int 12], some (.bool true))]

end LeanSqlTest
