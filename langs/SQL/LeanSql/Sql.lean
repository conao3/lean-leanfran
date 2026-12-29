import LeanSql.Ident

/-! The syntax tree of the generated SQL and its printer. No constructor holds SQL text, and the printer writes only
printable ASCII without the backslash. -/

namespace LeanSql

inductive SqlScalarType where
  | boolean
  | smallint
  | integer
  | bigint
  | numeric
  | text
  deriving BEq, DecidableEq, Hashable, Inhabited, Repr

def SqlScalarType.name : SqlScalarType → String
  | .boolean => "boolean"
  | .smallint => "smallint"
  | .integer => "integer"
  | .bigint => "bigint"
  | .numeric => "numeric"
  | .text => "text"

/-- The representation of an integer inside an expression. -/
inductive SqlIntPhys where
  | bigint
  | numeric
  | sqliteInt
  deriving BEq, DecidableEq, Hashable, Inhabited, Repr

inductive CastTarget where
  | bigint
  | integer
  | smallint
  | numeric
  | text
  | boolean
  | blob
  deriving BEq, DecidableEq, Hashable, Inhabited, Repr

def CastTarget.render : Dialect → CastTarget → Except String String
  | .postgresql, .bigint => return "bigint"
  | .postgresql, .integer => return "integer"
  | .postgresql, .smallint => return "smallint"
  | .postgresql, .numeric => return "numeric"
  | .postgresql, .text => return "text"
  | .postgresql, .boolean => return "boolean"
  | .sqlite, .integer => return "INTEGER"
  | .sqlite, .text => return "TEXT"
  | .sqlite, .blob => return "BLOB"
  | dialect, target => throw s!"{dialect.name} has no cast to {repr target}"

inductive BinOp where
  | and
  | or
  | add
  | sub
  | mul
  | div
  | mod
  | bitAnd
  | eq
  | ne
  | lt
  | le
  | gt
  | ge
  | concat
  deriving BEq, DecidableEq, Hashable, Inhabited, Repr

def BinOp.symbol : BinOp → String
  | .and => "AND"
  | .or => "OR"
  | .add => "+"
  | .sub => "-"
  | .mul => "*"
  | .div => "/"
  | .mod => "%"
  | .bitAnd => "&"
  | .eq => "="
  | .ne => "<>"
  | .lt => "<"
  | .le => "<="
  | .gt => ">"
  | .ge => ">="
  | .concat => "||"

inductive StrCmpOp where
  | eq
  | ne
  | lt
  | le
  | gt
  | ge
  deriving BEq, DecidableEq, Hashable, Inhabited, Repr

def StrCmpOp.symbol : StrCmpOp → String
  | .eq => "="
  | .ne => "<>"
  | .lt => "<"
  | .le => "<="
  | .gt => ">"
  | .ge => ">="

inductive BuiltinFn where
  | div
  | mod
  | least
  | greatest
  | charLength
  | leftText
  | substr
  | octetLength
  | typeof
  | instr
  | chr
  deriving BEq, DecidableEq, Hashable, Inhabited, Repr

def BuiltinFn.arity : BuiltinFn → Nat
  | .charLength | .octetLength | .typeof | .chr => 1
  | .substr => 3
  | .leftText | .div | .mod | .least | .greatest | .instr => 2

def BuiltinFn.render : Dialect → BuiltinFn → Except String String
  | .postgresql, .div => return "pg_catalog.div"
  | .postgresql, .mod => return "pg_catalog.mod"
  | .postgresql, .least => return "LEAST"
  | .postgresql, .greatest => return "GREATEST"
  | .postgresql, .leftText => return "pg_catalog.left"
  | .sqlite, .substr => return "substr"
  | .postgresql, .charLength => return "pg_catalog.char_length"
  | .postgresql, .octetLength => return "pg_catalog.octet_length"
  | .postgresql, .chr => return "pg_catalog.chr"
  | .sqlite, .least => return "min"
  | .sqlite, .greatest => return "max"
  | .sqlite, .charLength => return "length"
  | .sqlite, .typeof => return "typeof"
  | .sqlite, .instr => return "instr"
  | .sqlite, .chr => return "char"
  | dialect, fn => throw s!"{dialect.name} has no function for {repr fn}"

/-- `strCmp` compares strings and `inStrings` tests membership. `binOp` compares integers and Booleans. An `ELSE` that is a `CASE`
itself belongs to the outer `CASE`: the printer writes one flat `CASE`, and `stats` counts one node. -/
inductive SqlExpr where
  | col (id : Ident)
  | litBool (b : Bool)
  | litInt (n : Int) (phys : SqlIntPhys)
  | litStr (s : String)
  | litNull (ty : SqlScalarType)
  | cast (e : SqlExpr) (ty : CastTarget)
  | unNot (e : SqlExpr)
  | unNeg (e : SqlExpr)
  | binOp (op : BinOp) (a b : SqlExpr)
  | strCmp (op : StrCmpOp) (a b : SqlExpr)
  | isNull (e : SqlExpr)
  | isNotNull (e : SqlExpr)
  | isOne (e : SqlExpr)
  | inStrings (e : SqlExpr) (vals : Array String)
  | inInts (e : SqlExpr) (vals : Array Int)
  | coalesce (a b : SqlExpr)
  | nullIf (a b : SqlExpr)
  | caseWhen (branches : Array (SqlExpr × SqlExpr)) (elseExpr : SqlExpr)
  | builtinCall (fn : BuiltinFn) (args : Array SqlExpr)
  deriving Inhabited, Repr

/-- The limit for the nested operations of an expression. Parentheses do not count. -/
def maxSqlDepth : Nat := 200
/-- The limit for the nodes of an expression, where a shared expression counts at every use. -/
def maxSqlNodes : Nat := 4096
def maxSqlBytes : Nat := 65536
def maxParams : Nat := 100

/-- A part of a string literal: a quoted text or the code of one character. -/
inductive StrChunk where
  | text (s : String)
  | code (n : Nat)
  deriving BEq, Inhabited, Repr

def strChunks (s : String) : Array StrChunk := Id.run do
  let mut out := #[]
  let mut text := ""
  for c in s.toList do
    if isPlainChar c then text := text.push c
    else
      unless text.isEmpty do out := out.push (.text text)
      text := ""
      out := out.push (.code c.toNat)
  if out.isEmpty || !text.isEmpty then out := out.push (.text text)
  return out

/-- The number of the parts in the left operand of `||`, for a literal with `n` parts. -/
private def leftChunks (n : Nat) : Nat := (n + 1) / 2

/-- The nodes and the depth of a string literal as `renderChunks` prints it: a balanced tree of `||` whose leaves are
texts and calls of `chr` or `char` with a number. -/
partial def strStats (s : String) : Nat × Nat := go (strChunks s).toSubarray
where
  go (chunks : Subarray StrChunk) : Nat × Nat :=
    if chunks.size ≤ 1 then
      if chunks.toArray.any (· matches .code _) then (2, 2) else (1, 1)
    else
      let (a, x) := go chunks[0...leftChunks chunks.size]
      let (b, y) := go chunks[leftChunks chunks.size...chunks.size]
      (a + b + 1, max x y + 1)

/-- The smallest integer of 64 bits. It has no literal, so the printer writes a subtraction. -/
private def minInt64 : Int := -9223372036854775808

/-- The nodes and the depth of an integer literal. -/
def intStats (n : Int) (phys : SqlIntPhys) : Nat × Nat :=
  if phys != .numeric && n == minInt64 then (3, 2) else (1, 1)

namespace SqlExpr

/-- Adds the nodes of an expression at a depth to the nodes and the largest depth so far. The result is `none` as soon
as the nodes exceed the limit, so an expression with shared parts does not take exponential time. -/
private partial def measure (limit : Option Nat) (e : SqlExpr) (depth : Nat) (acc : Nat × Nat) :
    Option (Nat × Nat) := do
  let acc := (acc.1 + 1, max acc.2 depth)
  if limit.any (acc.1 > ·) then none
  let sub (e : SqlExpr) (acc : Nat × Nat) := measure limit e (depth + 1) acc
  match e with
  | .col _ | .litBool _ | .litNull _ => return acc
  | .litInt n phys => return literal acc (intStats n phys)
  | .litStr s => return literal acc (strStats s)
  | .cast e _ | .unNot e | .unNeg e | .isNull e | .isNotNull e | .isOne e | .inInts e _ => sub e acc
  | .binOp _ a b | .strCmp _ a b | .coalesce a b | .nullIf a b => sub b (← sub a acc)
  | .inStrings e vals => vals.foldlM (fun acc s => sub (.litStr s) acc) (← sub e acc)
  | .builtinCall _ args => args.foldlM (fun acc e => sub e acc) acc
  | .caseWhen branches other =>
    let acc ← branches.foldlM (fun acc (c, v) => do sub v (← sub c acc)) acc
    match other with
    | .caseWhen .. => measure limit other depth (acc.1 - 1, acc.2)
    | _ => sub other acc
where
  /-- `acc` has one node for the literal already. -/
  literal (acc : Nat × Nat) : Nat × Nat → Nat × Nat
    | (nodes, levels) => (acc.1 + nodes - 1, max acc.2 (depth + levels - 1))

/-- The nodes and the depth of an expression; a leaf has the depth 1. -/
def stats (e : SqlExpr) : Nat × Nat := (measure none e 1 (0, 0)).getD (0, 0)

private def renderInt (dialect : Dialect) (n : Int) (phys : SqlIntPhys) : Except String String := do
  let suffix ← match dialect, phys with
    | .postgresql, .bigint => pure "::bigint"
    | .postgresql, .numeric => pure "::numeric"
    | .sqlite, .sqliteInt => pure ""
    | _, _ => throw s!"{dialect.name} has no integer of the type {repr phys}"
  if phys != .numeric && (n < minInt64 || n > 9223372036854775807) then
    throw s!"the literal {n} does not fit into 64 bits"
  if phys != .numeric && n == minInt64 then
    return s!"((-9223372036854775807){suffix} - {if suffix.isEmpty then "1" else s!"(1){suffix}"})"
  return (if n < 0 then s!"({n})" else toString n) ++ suffix

private def renderChunk (dialect : Dialect) : StrChunk → Except String String
  | .text s => return "'" ++ s.replace "'" "''" ++ (if dialect == .postgresql then "'::text" else "'")
  | .code n => return s!"{← BuiltinFn.chr.render dialect}({n})"

private partial def renderChunks (dialect : Dialect) (chunks : Subarray StrChunk) : Except String String := do
  if h : chunks.size = 1 then renderChunk dialect chunks[0]
  else
    let half := leftChunks chunks.size
    let left ← renderChunks dialect chunks[0...half]
    let right ← renderChunks dialect chunks[half...chunks.size]
    return s!"(({left}) || ({right}))"

private partial def render (dialect : Dialect) (e : SqlExpr) : Except String String := do
  let go := render dialect
  match e with
  | .col id => return id.render dialect
  | .litBool b => match dialect with
    | .postgresql => return if b then "TRUE" else "FALSE"
    | .sqlite => return if b then "1" else "0"
  | .litInt n phys => renderInt dialect n phys
  | .litStr s =>
    if s.contains '\x00' then throw "a string literal with the character U+0000 has no SQL value"
    renderChunks dialect (strChunks s).toSubarray
  | .litNull ty => return match dialect with
    | .postgresql => s!"NULL::{ty.name}"
    | .sqlite => "NULL"
  | .cast e ty =>
    let target ← ty.render dialect
    match dialect with
    | .postgresql => return s!"({← go e})::{target}"
    | .sqlite => return s!"CAST({← go e} AS {target})"
  | .unNot e => return s!"(NOT ({← go e}))"
  | .unNeg e => return s!"(-({← go e}))"
  | .binOp op a b => return s!"(({← go a}) {op.symbol} ({← go b}))"
  | .strCmp op a b => match dialect with
    | .postgresql => return s!"(({← go a}) {op.symbol} ({← go b}) COLLATE pg_catalog.\"C\")"
    | .sqlite => return s!"((({← go a}) COLLATE BINARY) {op.symbol} (({← go b}) COLLATE BINARY))"
  | .isNull e => return s!"(({← go e}) IS NULL)"
  | .isNotNull e => return s!"(({← go e}) IS NOT NULL)"
  | .isOne e =>
    let target := if dialect == .postgresql then "TRUE" else "1"
    return s!"(({← go e}) IS {target})"
  | .inStrings e vals =>
    if vals.isEmpty then throw "an IN list must not be empty"
    let coll := if dialect == .postgresql then "pg_catalog.\"C\"" else "BINARY"
    let items ← vals.toList.mapM fun s => go (.litStr s)
    return s!"(({← go e}) COLLATE {coll} IN ({", ".intercalate items}))"
  | .inInts e vals =>
    if vals.isEmpty then throw "an IN list must not be empty"
    let vals := vals.toList.map fun n => if n < 0 then s!"({n})" else toString n
    return s!"(({← go e}) IN ({", ".intercalate vals}))"
  | .coalesce a b => return s!"COALESCE({← go a}, {← go b})"
  | .nullIf a b => return s!"NULLIF({← go a}, {← go b})"
  | .builtinCall fn args =>
    unless args.size == fn.arity do throw s!"{repr fn} takes {fn.arity} arguments, not {args.size}"
    return s!"{← fn.render dialect}({", ".intercalate (← args.toList.mapM go)})"
  | .caseWhen .. => return s!"CASE {← cases e}END"
where
  /-- The branches of a `CASE` and of the `CASE` in its `ELSE`. -/
  cases : SqlExpr → Except String String
    | .caseWhen branches other => do
      if branches.isEmpty then throw "a CASE needs a branch"
      let branches ← branches.toList.mapM fun (c, v) =>
        return s!"WHEN {← render dialect c} THEN {← render dialect v} "
      return String.join branches ++ (← cases other)
    | e => return s!"ELSE {← render dialect e} "

/-- Checks that a text has only printable ASCII without the backslash, and newlines. -/
def checkOutput (text : String) (kind := "expression") : Except String String := do
  if let some c := text.toList.find? fun c => !(isPlainChar c || c == '\n') then
    throw s!"the generated SQL has the character with the code {c.toNat}"
  if text.utf8ByteSize > maxSqlBytes then
    throw s!"the SQL {kind} is {text.utf8ByteSize} bytes (limit: {maxSqlBytes})"
  return text

/-- `atLeast` tells that the counting stopped at these numbers. -/
def checkBudget (nodes depth : Nat) (atLeast : Bool := false) : Except String Unit := do
  let more := if atLeast then "at least " else ""
  if depth > maxSqlDepth then throw s!"the SQL expression has depth {more}{depth} (limit: {maxSqlDepth})"
  if nodes > maxSqlNodes then throw s!"the SQL expression has {more}{nodes} nodes (limit: {maxSqlNodes})"

/-- The SQL text of an expression with its nodes and its depth. -/
def renderChecked (dialect : Dialect) (e : SqlExpr) : Except String (String × Nat × Nat) := do
  let some (nodes, depth) := measure (some maxSqlNodes) e 1 (0, 0)
    | throw s!"the SQL expression has at least {maxSqlNodes + 1} nodes (limit: {maxSqlNodes})"
  checkBudget nodes depth
  return (← checkOutput (← render dialect e), nodes, depth)

/-- Whether an expression is a string by its form. `textCols` has the columns that hold strings. -/
partial def isText (textCols : List Ident) : SqlExpr → Bool
  | .col id => textCols.contains id
  | .litStr _ | .litNull .text | .cast _ .text | .binOp .concat ..
  | .builtinCall .leftText _ | .builtinCall .substr _ | .builtinCall .typeof _ | .builtinCall .chr _ => true
  | .coalesce a b | .nullIf a b => a.isText textCols || b.isText textCols
  | .caseWhen branches other => other.isText textCols || branches.any (·.2.isText textCols)
  | .builtinCall .least args | .builtinCall .greatest args => args.any (·.isText textCols)
  | _ => false

/-- Whether string comparisons and membership tests use explicit collations. `textCols` has the columns
that hold strings. -/
partial def allStrCmpHaveCollate (e : SqlExpr) (textCols : List Ident := []) : Bool :=
  let go (e : SqlExpr) := e.allStrCmpHaveCollate textCols
  let text (e : SqlExpr) := e.isText textCols
  match e with
  | .col _ | .litBool _ | .litInt .. | .litStr _ | .litNull _ => true
  | .cast e _ | .unNot e | .unNeg e | .isNull e | .isNotNull e | .isOne e => go e
  | .inStrings e _ => go e
  | .inInts e _ => !text e && go e
  | .binOp op a b =>
    let compares := [BinOp.eq, .ne, .lt, .le, .gt, .ge].contains op
    !(compares && (text a || text b)) && go a && go b
  | .nullIf a b => !(text a || text b) && go a && go b
  | .strCmp _ a b | .coalesce a b => go a && go b
  | .caseWhen branches other => branches.all (fun (c, v) => go c && go v) && go other
  | .builtinCall fn args => !([BuiltinFn.least, .greatest].contains fn && args.any text) && args.all go

end SqlExpr

/-- A complete piece of output. -/
inductive SqlStmt where
  | createFunction (name : Ident) (params : Array (Ident × SqlScalarType)) (result : SqlScalarType) (body : SqlExpr)
  | expression (body : SqlExpr)
  /-- The body is a Boolean; the constraint rejects a row for which it is NULL. -/
  | checkConstraint (body : SqlExpr)
  deriving Inhabited, Repr

/-- The expression whose size counts for the limits. -/
def SqlStmt.root : SqlStmt → SqlExpr
  | .createFunction _ _ _ body | .expression body => body
  | .checkConstraint body => .isOne body

/-- The SQL text of a statement with the nodes and the depth of its expression. -/
def SqlStmt.renderChecked (dialect : Dialect) (stmt : SqlStmt) : Except String (String × Nat × Nat) := do
  let (root, nodes, depth) ← stmt.root.renderChecked dialect
  let text ← match dialect, stmt with
    | .postgresql, .createFunction name params result _ =>
      let params := params.toList.map fun (id, ty) => s!"{id.render dialect} {ty.name}"
      pure s!"CREATE OR REPLACE FUNCTION {name.render dialect}({", ".intercalate params}) RETURNS {result.name} \
        LANGUAGE SQL IMMUTABLE PARALLEL SAFE RETURN ({root});"
    | _, .expression _ => pure s!"({root})"
    | _, .checkConstraint _ => pure s!"CHECK {root}"
    | _, _ => throw s!"{dialect.name} has no output of this kind"
  return (← SqlExpr.checkOutput text "statement", nodes, depth)

end LeanSql
