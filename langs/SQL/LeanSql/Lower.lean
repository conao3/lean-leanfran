import LeanSql.Ir
import LeanSql.Sql

/-! Lowers a function to SQL. Every subexpression has a value without an error for every input, also in a branch of
`CASE` that is not selected, because a database may evaluate it early.

The rules are written once for a class of algebras. The first run computes only the size of the result, in time linear
in the graph; the second one builds the expression, and only if the size is within the limits. -/

namespace LeanSql

/-- The size of an expression, equal to `SqlExpr.stats` below the saturation limit. -/
structure Cost where
  nodes : Nat
  depth : Nat
  /-- The bytes of the string literals, a lower bound for the bytes of the SQL text. -/
  bytes : Nat := 0
  isCase : Bool := false
  deriving BEq, Inhabited, Repr

/-- The operations of `SqlExpr` that the rules use. -/
class SqlAlg (α : Type) where
  leaf : SqlExpr → α
  cast : α → CastTarget → α
  not : α → α
  neg : α → α
  bin : BinOp → α → α → α
  strCmp : StrCmpOp → α → α → α
  isNull : α → α
  isNotNull : α → α
  isOne : α → α
  inStrings : α → Array String → α
  inInts : α → Array Int → α
  coalesce : α → α → α
  nullIf : α → α → α
  case : Array (α × α) → α → α
  call : BuiltinFn → Array α → α

instance : SqlAlg SqlExpr where
  leaf := id
  cast := .cast
  not := .unNot
  neg := .unNeg
  bin := .binOp
  strCmp := .strCmp
  isNull := .isNull
  isNotNull := .isNotNull
  isOne := .isOne
  inStrings := .inStrings
  inInts := .inInts
  coalesce := .coalesce
  nullIf := .nullIf
  case := .caseWhen
  call := .builtinCall

namespace Cost

/-- Sums saturate here, so the numbers stay small for a graph of any shape. -/
def saturation : Nat := 1000000000

def ofParts (parts : List Cost) : Cost where
  nodes := min saturation (parts.foldl (· + ·.nodes) 1)
  depth := parts.foldl (max · ·.depth) 0 + 1
  bytes := min saturation (parts.foldl (· + ·.bytes) 0)

def ofLeaf : SqlExpr → Cost
  | .litStr s => let (nodes, depth) := strStats s; {nodes, depth, bytes := s.utf8ByteSize}
  | .litInt n phys => let (nodes, depth) := intStats n phys; {nodes, depth}
  | _ => {nodes := 1, depth := 1}

def ofCase (branches : Array (Cost × Cost)) (other : Cost) : Cost :=
  let parts := branches.toList.flatMap fun (c, v) => [c, v]
  if other.isCase then
    let all := ofParts parts
    {nodes := min saturation (all.nodes + other.nodes - 1), depth := max all.depth other.depth,
     bytes := min saturation (all.bytes + other.bytes), isCase := true}
  else {ofParts (other :: parts) with isCase := true}

end Cost

instance : SqlAlg Cost where
  leaf := .ofLeaf
  cast e _ := .ofParts [e]
  not e := .ofParts [e]
  neg e := .ofParts [e]
  bin _ a b := .ofParts [a, b]
  strCmp _ a b := .ofParts [a, b]
  isNull e := .ofParts [e]
  isNotNull e := .ofParts [e]
  isOne e := .ofParts [e]
  inStrings e vals := .ofParts (e :: vals.toList.map fun s => Cost.ofLeaf (.litStr s))
  inInts e _ := .ofParts [e]
  coalesce a b := .ofParts [a, b]
  nullIf a b := .ofParts [a, b]
  case := .ofCase
  call _ args := .ofParts args.toList

namespace Lower

/-- The type that holds an interval in the dialect. -/
def physOf (dialect : Dialect) (iv : Interval) : Except String SqlIntPhys :=
  match dialect with
  | .postgresql =>
    if iv.fitsSigned 64 then return .bigint
    else if iv.fitsSigned 128 then return .numeric
    else throw s!"needs an integer between {iv.lo} and {iv.hi}, which exceeds the 128-bit limit of PostgreSQL output"
  | .sqlite =>
    if iv.fitsSigned 64 then return .sqliteInt
    else throw s!"needs an integer between {iv.lo} and {iv.hi}, which exceeds the 64-bit limit of SQLite"

def int64Min : Int := Interval.int64Bounds.lo

/-- `wrap 64 true` of an operation on 64-bit operands, which needs no wider type. -/
inductive Fused where
  | neg (a : NodeId)
  | tdiv (a b : NodeId)
  | tmod (a b : NodeId)

def fused? (g : Graph) (id : NodeId) : Option Fused := do
  let .wrap 64 true inner := g.op id | none
  let fits (a : NodeId) : Bool := (g.iv a).fitsSigned 64
  match g.op inner with
  | .neg a => if fits a then some (.neg a) else none
  | .tdiv a b => if fits a && fits b then some (.tdiv a b) else none
  | .tmod a b => if fits a && fits b then some (.tmod a b) else none
  | _ => none

/-- The operands that the SQL of a node uses. -/
def operands (g : Graph) (id : NodeId) : List NodeId :=
  match fused? g id with
  | some (.neg a) => [a]
  | some (.tdiv a b) | some (.tmod a b) => [a, b]
  | none => (g.op id).operands

section
variable {α : Type} [SqlAlg α]
open SqlAlg

private def int (phys : SqlIntPhys) (n : Int) : α := leaf (.litInt n phys)
private def bool (b : Bool) : α := leaf (.litBool b)

/-- Converts between the integer types. The value must fit into the target. -/
private def convert (source target : SqlIntPhys) (e : α) : α :=
  if source == target then e
  else cast e (match target with
    | .numeric => .numeric
    | .bigint => .bigint
    | .sqliteInt => .integer)

/-- The wider one of two types of a dialect. -/
private def wider (a b : SqlIntPhys) : SqlIntPhys := if a == .numeric then a else b

/-- An integer operand with its interval, in the type of the operation. -/
private structure Operand (α : Type) where
  e : α
  iv : Interval

private def isInt (phys : SqlIntPhys) (e : α) (n : Int) : α := bin .eq e (int phys n)

private def nonzero (phys : SqlIntPhys) (b : Operand α) : α :=
  if b.iv.containsZero then nullIf b.e (int phys 0) else b.e

private def rawDiv (phys : SqlIntPhys) (a b : α) : α :=
  if phys == .numeric then call .div #[a, b] else bin .div a b

private def rawMod (phys : SqlIntPhys) (a b : α) : α :=
  if phys == .numeric then call .mod #[a, b] else bin .mod a b

/-- Adds the value for the divisor 0, when the divisor can be 0. -/
private def orAtZero (phys : SqlIntPhys) (b : Operand α) (atZero e : α) : α :=
  if b.iv.containsZero then case #[(isInt phys b.e 0, atZero)] e else e

/-- The quotient rounded to zero, and NULL for the divisor 0. The type of the operation holds the quotient, so
`INT64_MIN / -1` only occurs in `numeric`. -/
private def quotient (phys : SqlIntPhys) (a b : Operand α) : α := rawDiv phys a.e (nonzero phys b)

/-- The remainder for `quotient`, and NULL for the divisor 0. -/
private def remainder (phys : SqlIntPhys) (a b : Operand α) : α :=
  if phys != .numeric && a.iv.contains int64Min && b.iv.contains (-1) then
    case #[(isInt phys b.e (-1), int phys 0)] (rawMod phys a.e (nullIf (nonzero phys b) (int phys (-1))))
  else rawMod phys a.e (nonzero phys b)

/-- `e` with `positive` or `negative` instead where the remainder is negative, by the sign of the divisor. -/
private def adjust (phys : SqlIntPhys) (b rem positive negative e : α) : α :=
  case #[(bin .lt rem (int phys 0), case #[(bin .gt b (int phys 0), positive)] negative)] e

/-- Whether 64 bits hold every value of an interval; `numeric` holds all of them. -/
private def holds (phys : SqlIntPhys) (iv : Interval) : Bool := phys == .numeric || iv.fitsSigned 64

/-- The quotient by a divisor of 1 or -1 can be an end of the 64-bit range. Its remainder is 0, so the correction does
not apply, but it must not overflow: the operand is clamped, which changes no value that `adjust` selects. -/
private def ediv (phys : SqlIntPhys) (a b : Operand α) : α :=
  let q := quotient phys a b
  let iv := a.iv.tdiv b.iv
  let above := if holds phys (iv.sub (.const 1)) then q else call .greatest #[q, int phys (int64Min + 1)]
  let below := if holds phys (iv.add (.const 1)) then q else call .least #[q, int phys (-int64Min - 2)]
  orAtZero phys b (int phys 0) <|
    adjust phys b.e (remainder phys a b) (bin .sub above (int phys 1)) (bin .add below (int phys 1)) q

/-- `r + b` and `r - b` can overflow where `adjust` does not select them. The clamped operands are equal to `r` and `b`
where it does, for `r < 0` and the sign of `b`. -/
private def emod (phys : SqlIntPhys) (a b : Operand α) : α :=
  let r := remainder phys a b
  let iv := a.iv.tmod b.iv
  let exact := holds phys (iv.add b.iv) && holds phys (iv.sub b.iv)
  let negative := if exact then r else call .least #[r, int phys (-1)]
  let above := if exact then b.e else call .greatest #[b.e, int phys 0]
  let below := if exact then b.e else call .least #[b.e, int phys 0]
  orAtZero phys b a.e <| adjust phys b.e r (bin .add negative above) (bin .sub negative below) r

/-- `-a` in 64 bits, where `-INT64_MIN` is `INT64_MIN`. -/
private def wrappedNeg (phys : SqlIntPhys) (a : α) : α :=
  coalesce (neg (nullIf a (int phys int64Min))) (int phys int64Min)

private def lowerFused (phys : SqlIntPhys) (e : NodeId → Except String α) : Fused → Except String α
  | .neg a => return wrappedNeg phys (← e a)
  | .tdiv a b => return special (← e b) (int phys 0) (wrappedNeg phys (← e a)) (rawDiv phys (← e a))
  | .tmod a b => return special (← e b) (← e a) (int phys 0) (rawMod phys (← e a))
where
  special (b atZero atMinusOne : α) (other : α → α) : α :=
    case #[(isInt phys b 0, atZero), (isInt phys b (-1), atMinusOne)]
      (other (nullIf (nullIf b (int phys 0)) (int phys (-1))))

private def lowerWrap (dialect : Dialect) (w : Nat) (signed : Bool) (a : Operand α) (target : SqlIntPhys) :
    Except String α := do
  let source ← physOf dialect a.iv
  let half : Int := if signed then 2 ^ (w - 1) else 0
  if w < 64 && a.iv.fitsSigned 64 then
    let mask := int source (2 ^ w - 1)
    let low := bin .bitAnd a.e mask
    if !signed then return low
    let shifted (e : α) : α := bin .sub (bin .bitAnd (bin .add e (int source half)) mask) (int source half)
    if (a.iv.add (.const half)).fitsSigned 64 then return shifted a.e
    /- The sum of the low bits and the offset is less than 2^63 for these widths, whatever the operand is. -/
    if w ≤ 62 then return shifted low
  unless dialect == .postgresql do
    throw s!"wrapping an integer between {a.iv.lo} and {a.iv.hi} to {w} bits exceeds the 64-bit limit of SQLite"
  let num : Int → α := int .numeric
  let x := convert source .numeric a.e
  let x := if signed then bin .add x (num half) else x
  let period := num (2 ^ w)
  let r := call .mod #[bin .add (call .mod #[x, period]) period, period]
  return convert .numeric target (if signed then bin .sub r (num half) else r)

/-- The type of a parameter or a result in PostgreSQL. -/
def pgType : BoundaryScalar → SqlScalarType
  | .bool => .boolean
  | .int16 => .smallint
  | .int32 => .integer
  | .int64 => .bigint
  | .string | .enumeration .. => .text

private def lowerParam (dialect : Dialect) (p : Param) (phys : SqlIntPhys) : α :=
  let column : α := leaf (.col p.ident)
  match p.ty.scalar with
  | .bool => if p.ty.nullable then coalesce column (bool false) else column
  | .string | .enumeration .. =>
    if p.ty.nullable then coalesce column (leaf (.litStr ""))
    /- The affinity of a SQLite column would otherwise convert the other operand of a comparison to a number. -/
    else if dialect == .sqlite then cast column .text
    else column
  | scalar =>
    let column := if dialect == .postgresql && (scalar != .int64 || phys == .numeric) then
      cast column (if phys == .numeric then .numeric else .bigint) else column
    if p.ty.nullable then coalesce column (int phys 0) else column

/-- The SQL of the node `id`, where `e` gives the SQL of its operands. -/
private def lowerNode (dialect : Dialect) (fn : IrFunc) (e : NodeId → Except String α) (id : NodeId) :
    Except String α := do
  let g := fn.graph
  let node := g.node id
  let phys ← if node.sort == .int then physOf dialect node.iv else physOf dialect (.const 0)
  if let some f := fused? g id then return ← lowerFused phys e f
  /- An operation runs in the widest type of its operands and its result. -/
  let common (a b : NodeId) : Except String SqlIntPhys :=
    return wider (← physOf dialect (g.iv a)) (← physOf dialect (g.iv b))
  let operand (p : SqlIntPhys) (a : NodeId) : Except String (Operand α) :=
    return {e := convert (← physOf dialect (g.iv a)) p (← e a), iv := g.iv a}
  let arith (a b : NodeId) (f : SqlIntPhys → Operand α → Operand α → α) : Except String α := do
    let p := wider (← common a b) phys
    return convert p phys (f p (← operand p a) (← operand p b))
  let compare (a b : NodeId) (op : BinOp) : Except String α := do
    let p ← common a b
    return bin op (← operand p a).e (← operand p b).e
  let binary (op : BinOp) (a b : NodeId) : Except String α := arith a b fun _ a b => bin op a.e b.e
  let paramOf (idx : Nat) : Except String Param := do
    let some p := fn.params[idx]? | throw s!"the parameter {idx} does not exist"
    return p
  match node.op with
  | .constBool b => return bool b
  | .constInt n => return int phys n
  | .constStr s => return leaf (.litStr s)
  | .paramBool idx | .paramInt idx _ | .paramStr idx => return lowerParam dialect (← paramOf idx) phys
  | .paramValid idx => return isNotNull (leaf (.col (← paramOf idx).ident))
  | .not a => return not (← e a)
  | .and a b => return bin .and (← e a) (← e b)
  | .or a b => return bin .or (← e a) (← e b)
  | .boolEq a b => return bin .eq (← e a) (← e b)
  | .add a b => binary .add a b
  | .sub a b => binary .sub a b
  | .mul a b => binary .mul a b
  | .neg a =>
    let p := wider (← physOf dialect (g.iv a)) phys
    return convert p phys (neg (← operand p a).e)
  | .intMin a b => arith a b fun _ a b => call .least #[a.e, b.e]
  | .intMax a b => arith a b fun _ a b => call .greatest #[a.e, b.e]
  | .tdiv a b => arith a b fun p a b => orAtZero p b (int p 0) (quotient p a b)
  | .tmod a b => arith a b fun p a b => orAtZero p b a.e (remainder p a b)
  | .ediv a b => arith a b ediv
  | .emod a b => arith a b emod
  | .wrap w signed a => lowerWrap dialect w signed {e := ← e a, iv := g.iv a} phys
  | .intEq a b => compare a b .eq
  | .intLt a b => compare a b .lt
  | .intLe a b => compare a b .le
  | .strEq a b => return strCmp .eq (← e a) (← e b)
  | .strLt a b => return strCmp .lt (← e a) (← e b)
  | .strLe a b => return strCmp .le (← e a) (← e b)
  | .strStartsWith a b =>
    let pat ← e b
    let len := call .charLength #[pat]
    let source ← e a
    let start := match dialect with
      | .postgresql => call .leftText #[source, len]
      | .sqlite => call .substr #[source, int .sqliteInt 1, len]
    return strCmp .eq start pat
  | .strAppend a b => return bin .concat (← e a) (← e b)
  | .strCharLen a =>
    let n := call .charLength #[← e a]
    return if dialect == .postgresql then cast n .bigint else n
  | .strByteLen a =>
    let s ← e a
    return match dialect with
      | .postgresql => cast (call .octetLength #[s]) .bigint
      | .sqlite => call .charLength #[cast s .blob]
  | .ite c t f =>
    if node.sort == .int then return case #[(← e c, (← operand phys t).e)] (← operand phys f).e
    return case #[(← e c, ← e t)] (← e f)

/-- The conjunction as a balanced tree, or `none` if there are no terms. -/
private partial def conjunction (terms : Array α) : Option α :=
  if terms.size ≤ 1 then terms[0]?
  else
    let half := (terms.size + 1) / 2
    match conjunction (terms.extract 0 half), conjunction (terms.extract half terms.size) with
    | some a, some b => some (bin .and a b)
    | a, b => a <|> b

/-- Whether the database passes a value of the parameter's type; `none` if it always does. -/
private def guard? (dialect : Dialect) (p : Param) : Option α :=
  let column : α := leaf (.col p.ident)
  match dialect with
  | .postgresql =>
    match p.ty.scalar with
    | .enumeration _ labels =>
      let ok := inStrings column labels
      some (if p.ty.nullable then bin .or (isNull column) ok else bin .and (isNotNull column) ok)
    | _ => if p.ty.nullable then none else some (isNotNull column)
  | .sqlite =>
    let hasType (name : String) : α := strCmp .eq (call .typeof #[column]) (leaf (.litStr name))
    let between (iv : Interval) : Array α :=
      #[bin .ge column (int .sqliteInt iv.lo), bin .le column (int .sqliteInt iv.hi)]
    let terms : Array α := match p.ty.scalar with
      | .bool => #[hasType "integer", inInts column #[0, 1]]
      | .int16 => #[hasType "integer"] ++ between .int16Bounds
      | .int32 => #[hasType "integer"] ++ between .int32Bounds
      | .int64 => #[hasType "integer"]
      | .enumeration _ labels => #[hasType "text", inStrings column labels]
      | .string => #[hasType "text", isInt .sqliteInt (call .instr #[column, call .chr #[int .sqliteInt 0]]) 0]
    (conjunction terms).map fun ok => if p.ty.nullable then bin .or (isNull column) ok else ok

/-- The result in the type of the boundary, for arguments in the domain. -/
private def encode (dialect : Dialect) (fn : IrFunc) (e : NodeId → Except String α) : Except String α := do
  let payload ← e fn.payload
  let null : α := leaf (.litNull (pgType fn.result.scalar))
  let payload ← if dialect == .postgresql && fn.result.scalar.sort == .int then do
      let phys ← physOf dialect (fn.graph.iv fn.payload)
      pure (match fn.result.scalar with
        | .int16 => cast payload .smallint
        | .int32 => cast payload .integer
        | _ => convert phys .bigint payload)
    else pure payload
  match fn.valid? with
  | some valid => return case #[(← e valid, payload)] null
  | none => return payload

/-- The whole expression: NULL unless every parameter, used or not, is in its domain. -/
private def lowerRoot (α : Type) [SqlAlg α] [Inhabited α] (dialect : Dialect) (mode : Mode) (fn : IrFunc) :
    Except String α := do
  let g := fn.graph
  let needed := fn.reachable (operands g)
  let mut done : Array (Option α) := Array.mkEmpty g.size
  for id in [0:g.size] do
    if needed[id]! then
      let prior := done
      let value ← lowerNode dialect fn (fun a => do
        let some v := prior[a]?.join | throw s!"the node {a} is not lowered"
        return v) id
      done := prior.push (some value)
    else done := done.push none
  let final := done
  let body ← encode dialect fn fun a => do
    let some v := final[a]?.join | throw s!"the node {a} is not lowered"
    return v
  let guards : Array α := fn.params.filterMap (guard? dialect)
  let root := match conjunction guards with
    | some domain => case #[(domain, body)] (leaf (.litNull (pgType fn.result.scalar)))
    | none => body
  return if mode == .check then isOne root else root

end

end Lower

/-- The SQL of a function. -/
structure LoweredFunc where
  leanName : String
  sqlName : Ident
  dialect : Dialect
  mode : Mode
  stmt : SqlStmt
  sql : String
  nodes : Nat
  depth : Nat
  params : Array (Ident × BoundaryType)
  result : BoundaryType
  deriving Inhabited

/-- Checks the mode, the name of the function and the number of the parameters. -/
def checkMode (dialect : Dialect) (mode : Mode) (fn : IrFunc) : Except String Unit := do
  match dialect, mode with
  | .postgresql, .function | _, .expr => pure ()
  | _, .check =>
    unless fn.result == {scalar := .bool} do throw "the check mode needs a function whose result is Bool"
  | _, _ => throw s!"{dialect.name} has no {mode.name} mode"
  if mode == .function then fn.sqlName.checkFunctionName
  if fn.params.size > maxParams then throw s!"has {fn.params.size} parameters; the limit is {maxParams}"

/-- The size of the SQL expression, computed without building it. -/
def costOf (dialect : Dialect) (mode : Mode) (fn : IrFunc) : Except String Cost := do
  checkMode dialect mode fn
  fn.validate
  Lower.lowerRoot Cost dialect mode fn

def lowerFunc (dialect : Dialect) (mode : Mode) (fn : IrFunc) : Except String LoweredFunc := do
  let cost ← costOf dialect mode fn
  SqlExpr.checkBudget cost.nodes cost.depth (atLeast := cost.nodes ≥ Cost.saturation)
  if cost.bytes > maxSqlBytes then throw s!"the SQL expression is at least {cost.bytes} bytes (limit: {maxSqlBytes})"
  let root ← Lower.lowerRoot SqlExpr dialect mode fn
  let stmt : SqlStmt ← match mode, root with
    | .function, body =>
      let params := fn.params.map fun p => (p.ident, Lower.pgType p.ty.scalar)
      pure (.createFunction fn.sqlName params (Lower.pgType fn.result.scalar) body)
    | .check, .isOne body => pure (.checkConstraint body)
    | _, body => pure (.expression body)
  let (sql, nodes, depth) ← stmt.renderChecked dialect
  return {leanName := fn.leanName, sqlName := fn.sqlName, dialect, mode, stmt, sql, nodes, depth,
          params := fn.params.map fun p => (p.ident, p.ty), result := fn.result}

end LeanSql
