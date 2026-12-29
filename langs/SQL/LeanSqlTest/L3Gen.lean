import LeanSql.Lower
import Lean.Data.Json

/-! The conformance cases that a script runs in a real database. The expected values come from `Ir.eval`.

A value is `{"null": true}`, `{"bool": true}`, `{"int": "123"}`, `{"hex": "6162"}` for a string in UTF-8,
`{"real": "1.5"}` or `{"blob": "6162"}`. The last two occur only as inputs of SQLite, outside the domain of a
parameter. SQLite reads and returns a Boolean as the integers 1 and 0. The `expected_type` is the type of the result
in PostgreSQL and the value of `typeof` in SQLite. In the `check` mode it is `check`, and the Boolean tells whether
the constraint accepts the row. -/

namespace LeanSqlTest

open LeanSql Lean

inductive Input where
  | null
  | bool (b : Bool)
  | int (n : Int)
  | str (s : String)
  | real (text : String)
  | blob (bytes : List UInt8)
  deriving BEq, Inhabited, Repr

/-- The argument of `Ir.eval`. A value of a type that no parameter has becomes one of another sort. -/
def Input.arg (dialect : Dialect) (ty : BoundaryType) : Input → Option Val
  | .null => none
  | .bool b => some (.bool b)
  | .int n => some <|
    if dialect == .sqlite && ty.scalar == .bool && (n == 0 || n == 1) then .bool (n == 1) else .int n
  | .str s => some (.str s)
  | .real _ | .blob _ => some (if ty.scalar.sort == .bool then .str "" else .bool false)

structure Case where
  name : String
  dialect : Dialect
  mode : Mode
  fn : IrFunc
  vectors : Array (Array Input)

def Case.expected (c : Case) (inputs : Array Input) : Option (Option Val) :=
  Ir.eval c.fn (inputs.zipWith (fun i (p : Param) => i.arg c.dialect p.ty) c.fn.params)

def ty (scalar : BoundaryScalar) : BoundaryType := {scalar}
def opt (scalar : BoundaryScalar) : BoundaryType := {scalar, nullable := true}

/-- Builds a function whose body gets the payloads of the parameters. -/
def mkFunc (name : String) (params : List (String × BoundaryType)) (result : BoundaryType)
    (body : Array NodeId → Build (NodeId × Option NodeId)) : Except String IrFunc := do
  let params ← params.toArray.mapM fun (name, ty) =>
    return {ident := ← Ident.fromLean name, ty, leanName := name : Param}
  let build : Build (NodeId × Option NodeId) := do
    let mut args := #[]
    for h : i in [0:params.size] do args := args.push (← Build.param i params[i].ty)
    body args
  let ((payload, valid?), graph) ← build.run .empty
  return {leanName := name, sqlName := ← Ident.fromLean name, params, result, graph, payload, valid?}

def boundaryInts (lo hi : Int) : List Int := [lo, lo + 1, -7, -3, -2, -1, 0, 1, 2, 3, 7, hi - 1, hi]

def strings : List String :=
  ["", "a", "B", "1", "!", "ab", "aé𝄞", "\uFFFD", "it's", "a\\b", "a\nb", "'; DROP TABLE t; --", "$$; SELECT 1; --"]

def domainInputs (t : BoundaryType) : List Input :=
  let values : List Input := match t.scalar.bounds?, t.scalar with
    | some iv, _ => (boundaryInts iv.lo iv.hi).map .int
    | none, .bool => [.bool false, .bool true]
    | none, .enumeration _ labels => labels.map .str
    | none, _ => strings.map .str
  if t.nullable then .null :: values else values

/-- Values that the wrapper turns into NULL. An enumeration also rejects unknown labels. -/
def outsideInputs (dialect : Dialect) (t : BoundaryType) : List Input :=
  let null := if t.nullable then [] else [.null]
  let unknown := if t.scalar matches .enumeration .. then [Input.str "RED", .str "unknown"] else []
  null ++ unknown ++ match dialect with
    | .postgresql => []
    | .sqlite => .blob [0x61] :: match t.scalar.bounds?, t.scalar with
      | some _, .int64 => [.str "x", .real "1.5"]
      | some iv, _ => [.str "x", .real "1.5", .int (iv.lo - 1), .int (iv.hi + 1), .int (iv.hi * 65536)]
      | none, .bool => [.str "x", .real "0.5", .int 2, .int (-1)]
      | none, _ => [.str "a\x00b", .str "\x00"]

/-- All the pairs for up to two parameters; for more, one parameter varies at a time around two base rows. Values
outside the domain also vary one at a time. -/
def vectorsOf (dialect : Dialect) (types : Array BoundaryType) : Array (Array Input) := Id.run do
  let domain := types.map domainInputs
  let bases := [domain.map (·.head!), domain.map (·.getLast!)]
  let mut out : Array (Array Input) := #[]
  if types.size ≤ 2 then
    let mut rows : List (Array Input) := [#[]]
    for values in domain do rows := rows.flatMap fun row => values.map row.push
    out := rows.toArray
  else
    out := bases.toArray
    for h : i in [0:domain.size] do
      for value in domain[i] do
        for base in bases do out := out.push (base.set! i value)
  for h : i in [0:types.size] do
    for value in outsideInputs dialect types[i] do out := out.push ((bases.getLast!).set! i value)
  return out.foldl (fun acc row => if acc.contains row then acc else acc.push row) #[]

private structure Def where
  name : String
  params : List (String × BoundaryType)
  result : BoundaryType
  body : Array NodeId → Build (NodeId × Option NodeId)

private def plain (name : String) (params : List BoundaryType) (result : BoundaryType)
    (body : Array NodeId → Build NodeId) : Def :=
  {name, params := (["a", "b", "c", "d"].zip params), result, body := fun args => return (← body args, none)}

private def unary (name : String) (p result : BoundaryScalar) (f : NodeId → Build NodeId) : Def :=
  plain name [ty p] (ty result) fun args => f args[0]!

private def binary (name : String) (p result : BoundaryScalar) (f : NodeId → NodeId → Build NodeId) : Def :=
  plain name [ty p, ty p] (ty result) fun args => f args[0]! args[1]!

private def widths : List (Nat × BoundaryScalar) := [(16, .int16), (32, .int32), (64, .int64)]

private def comparisons : List (String × (NodeId → NodeId → Build NodeId)) := [
  ("eq", Build.intEq), ("ne", fun a b => do Build.not (← Build.intEq a b)), ("lt", Build.intLt),
  ("le", Build.intLe), ("gt", fun a b => Build.intLt b a), ("ge", fun a b => Build.intLe b a)]

private def stringComparisons : List (String × (NodeId → NodeId → Build NodeId)) := [
  ("eq", Build.strEq), ("ne", fun a b => do Build.not (← Build.strEq a b)), ("lt", Build.strLt),
  ("le", Build.strLe), ("gt", fun a b => Build.strLt b a), ("ge", fun a b => Build.strLe b a)]

/-- An operation of a fixed-width integer type of Lean. `wrap` gives back an operand that already fits. -/
private def wrapped (w : Nat) (f : NodeId → NodeId → Build NodeId) (a b : NodeId) : Build NodeId := do
  Build.wrap w true (← f a b)

/-- Both sides `none`, or both `some` with equal payloads. -/
private def optionEq (eq : NodeId → NodeId → Build NodeId) (args : Array NodeId) : Build NodeId := do
  let va ← Build.paramValid 0
  let vb ← Build.paramValid 1
  let same ← Build.and (← Build.and va vb) (← eq args[0]! args[1]!)
  Build.or (← Build.and (← Build.not va) (← Build.not vb)) same

private def arithmetic : List Def := widths.flatMap fun (w, t) =>
  let name (op : String) := s!"int{w}_{op}"
  let fits : List Def := if w == 64 then [] else [
    binary (name "add") t t (wrapped w Build.add),
    binary (name "sub") t t (wrapped w Build.sub),
    binary (name "mul") t t (wrapped w Build.mul)]
  fits ++ [
    binary (name "div") t t (wrapped w Build.tdiv),
    binary (name "rem") t t (wrapped w Build.tmod),
    unary (name "neg") t t (fun a => do Build.wrap w true (← Build.neg a)),
    binary (name "min") t t Build.intMin,
    binary (name "max") t t Build.intMax] ++
  comparisons.map fun (op, f) => binary (name op) t .bool f

/-- Operations on `Int` without `wrap`, whose results fit into 64 bits. -/
private def unbounded : List Def := [
  binary "int_add_exact" .int32 .int64 Build.add,
  binary "int_sub_exact" .int32 .int64 Build.sub,
  binary "int_mul_exact" .int32 .int64 Build.mul,
  unary "int_neg_exact" .int32 .int64 Build.neg,
  binary "int_tdiv" .int32 .int64 Build.tdiv,
  binary "int_tmod" .int32 .int64 Build.tmod,
  binary "int_ediv" .int32 .int64 Build.ediv,
  binary "int_emod" .int32 .int64 Build.emod,
  binary "int64_tmod_exact" .int64 .int64 Build.tmod,
  /- The remainder by the smallest divisor is as large as 2^63 - 1. -/
  binary "int64_emod_exact" .int64 .int64 Build.emod,
  /- The quotient by 1 or -1 reaches the ends of the 64-bit range. -/
  binary "int64_ediv_positive" .int64 .int64 fun a b => do Build.ediv a (← Build.intMax b (← Build.constInt 1)),
  binary "int64_ediv_above_min" .int64 .int64 fun a b => do
    Build.ediv (← Build.intMax a (← Build.constInt (-9223372036854775807))) b,
  unary "int_ediv_by_3" .int64 .int64 fun a => do Build.ediv a (← Build.constInt 3),
  unary "int_emod_by_neg_3" .int64 .int64 fun a => do Build.emod a (← Build.constInt (-3)),
  unary "int_tdiv_by_neg_2" .int64 .int64 fun a => do Build.tdiv a (← Build.constInt (-2)),
  binary "nat_sub" .int32 .int64 fun a b => do
    let origin ← Build.constInt 0
    Build.intMax (← Build.sub (← Build.intMax a origin) (← Build.intMax b origin)) origin,
  unary "wrap_u8" .int32 .int64 (Build.wrap 8 false),
  unary "wrap_u16" .int64 .int64 (Build.wrap 16 false),
  unary "wrap_u32" .int64 .int64 (Build.wrap 32 false),
  unary "wrap_i8" .int32 .int16 (Build.wrap 8 true),
  unary "wrap_i16" .int32 .int16 (Build.wrap 16 true),
  unary "int64_to_int32" .int64 .int32 (Build.wrap 32 true),
  unary "wrap_i33" .int64 .int64 (Build.wrap 33 true),
  unary "wrap_i40" .int64 .int64 (Build.wrap 40 true),
  unary "wrap_i62" .int64 .int64 (Build.wrap 62 true),
  unary "wrap_u62" .int64 .int64 (Build.wrap 62 false),
  unary "wrap_u63" .int64 .int64 (Build.wrap 63 false),
  unary "int_literals" .int64 .bool fun a => do
    Build.or (← Build.intEq a (← Build.constInt (-9223372036854775808)))
      (← Build.intLt (← Build.constInt 9223372036854775806) a)]

private def logic : List Def := [
  unary "bool_not" .bool .bool Build.not,
  binary "bool_and" .bool .bool Build.and,
  binary "bool_or" .bool .bool Build.or,
  binary "bool_eq" .bool .bool Build.boolEq,
  plain "bool_ite" [ty .bool, ty .bool, ty .bool] (ty .bool) fun a => Build.ite a[0]! a[1]! a[2]!,
  plain "int_ite" [ty .bool, ty .int32, ty .int64] (ty .int64) fun a => Build.ite a[0]! a[1]! a[2]!,
  plain "string_ite" [ty .bool, ty .string, ty .string] (ty .string) fun a => Build.ite a[0]! a[1]! a[2]!,
  binary "int_sign_chain" .int32 .int16 fun a b => do
    let gt ← Build.intLt b a
    let lt ← Build.intLt a b
    Build.ite lt (← Build.constInt (-1)) (← Build.ite gt (← Build.constInt 1) (← Build.constInt 0)),
  plain "const_true" [ty .int32] (ty .bool) fun _ => Build.constBool true,
  plain "const_no_params" [] (ty .int32) fun _ => Build.constInt (-5),
  plain "unused_all" [ty .bool, ty .int16, ty .int64, ty .string] (ty .string) fun _ => Build.constStr "it's"]

private def options : List Def :=
  let scalars : List (String × BoundaryScalar × (NodeId → NodeId → Build NodeId) × Val) := [
    ("bool", .bool, Build.boolEq, .bool true), ("int16", .int16, Build.intEq, .int 7),
    ("int32", .int32, Build.intEq, .int 7), ("int64", .int64, Build.intEq, .int 7),
    ("string", .string, Build.strEq, .str "none")]
  let perType := scalars.flatMap fun (name, t, eq, other) => [
    {name := s!"option_{name}_id", params := [("a", opt t)], result := opt t,
     body := fun args => return (args[0]!, some (← Build.paramValid 0))},
    plain s!"option_{name}_is_none" [opt t] (ty .bool) fun _ => do Build.not (← Build.paramValid 0),
    plain s!"option_{name}_get_d" [opt t] (ty t) fun args => do
      Build.ite (← Build.paramValid 0) args[0]! (← Build.constVal other),
    plain s!"option_{name}_eq" [opt t, opt t] (ty .bool) (optionEq eq),
    {name := s!"option_{name}_none", params := [("a", ty t)], result := opt t,
     body := fun args => return (args[0]!, some (← Build.constBool false))}]
  perType ++ [
    {name := "option_int32_map_add", params := [("a", opt .int32), ("b", ty .int32)], result := opt .int32,
     body := fun args => return (← Build.wrap 32 true (← Build.add args[0]! args[1]!), some (← Build.paramValid 0))},
    {name := "option_checked_div", params := [("a", ty .int32), ("b", ty .int32)], result := opt .int64,
     body := fun args => do
       let isZero ← Build.intEq args[1]! (← Build.constInt 0)
       return (← Build.tdiv args[0]! args[1]!, some (← Build.not isZero))}]

private def text : List Def :=
  stringComparisons.map (fun (op, f) => binary s!"string_{op}" .string .bool f) ++ [
  binary "string_prefix" .string .bool Build.startsWith,
  binary "string_append" .string .string Build.strAppend,
  unary "string_char_length" .string .int64 Build.strCharLen,
  unary "string_octet_length" .string .int64 Build.strByteLen,
  unary "string_octet_length_i32" .string .int32 Build.strByteLen,
  unary "string_is_empty" .string .bool fun a => do Build.strEq a (← Build.constStr ""),
  unary "string_wrap" .string .string fun a => do
    Build.strAppend (← Build.strAppend (← Build.constStr "<'\\\n") a) (← Build.constStr "é𝄞--$$>")] ++
  strings.zipIdx.map fun (s, i) => unary s!"string_literal_{i}" .string .bool fun a => do
    Build.strEq a (← Build.constStr s)

/-- Functions with an intermediate value of more than 64 bits, which only PostgreSQL has. -/
private def wide : List Def := [
  binary "int64_add" .int64 .int64 (wrapped 64 Build.add),
  binary "int64_sub" .int64 .int64 (wrapped 64 Build.sub),
  binary "int64_mul" .int64 .int64 (wrapped 64 Build.mul),
  plain "int64_mul_le" [ty .int64, ty .int64, ty .int64] (ty .bool) fun a => do
    Build.intLe (← Build.mul a[0]! a[1]!) a[2]!,
  /- An offset of 2^62 does not fit next to an operand of 64 bits. -/
  unary "wrap_i63" .int64 .int64 (Build.wrap 63 true),
  unary "wrap_u64_rest" .int64 .int64 fun a => do
    Build.emod (← Build.wrap 64 false a) (← Build.constInt 1000003),
  binary "int64_mul_to_u32" .int64 .int64 fun a b => do Build.wrap 32 false (← Build.mul a b),
  unary "int64_to_uint64_half" .int64 .int64 fun a => do
    Build.ediv (← Build.wrap 64 false a) (← Build.constInt 2),
  plain "wide_tdiv" [ty .int64, ty .int64, ty .int64] (ty .int64) fun a => do
    Build.wrap 64 true (← Build.tdiv (← Build.mul a[0]! a[1]!) a[2]!),
  plain "wide_tmod" [ty .int64, ty .int64, ty .int64] (ty .int64) fun a => do
    Build.wrap 64 true (← Build.tmod (← Build.mul a[0]! a[1]!) a[2]!),
  plain "wide_ediv" [ty .int64, ty .int64, ty .int64] (ty .int64) fun a => do
    Build.wrap 64 true (← Build.ediv (← Build.mul a[0]! a[1]!) a[2]!),
  plain "wide_emod" [ty .int64, ty .int64, ty .int64] (ty .int64) fun a => do
    Build.wrap 64 true (← Build.emod (← Build.mul a[0]! a[1]!) a[2]!),
  binary "int64_ediv" .int64 .int64 (wrapped 64 Build.ediv),
  binary "wide_clamp" .int64 .int64 fun a b => do
    let sum ← Build.add a b
    Build.intMax (← Build.intMin sum (← Build.constInt (2 ^ 63 - 1))) (← Build.constInt (-(2 ^ 63))),
  binary "wide_ite" .int64 .bool fun a b => do
    let c ← Build.intLt a b
    Build.intLt (← Build.ite c (← Build.mul a b) a) (← Build.neg b)]

/-- One constraint over every parameter type. -/
private def checks : List Def := [
  {name := "check_all_types",
   params := [("flag", ty .bool), ("small", ty .int16), ("medium", ty .int32), ("large", ty .int64),
     ("label", ty .string), ("extra", opt .int32)],
   result := ty .bool,
   body := fun args => do
     let origin ← Build.constInt 0
     let label ← Build.not (← Build.strEq args[4]! (← Build.constStr ""))
     let numbers ← Build.or (← Build.intLe args[1]! args[2]!) (← Build.intLt args[3]! origin)
     let extra ← Build.or (← Build.not (← Build.paramValid 5)) (← Build.intLt origin args[5]!)
     let all ← Build.and (← Build.and label numbers) extra
     return (← Build.or args[0]! all, none)},
  plain "check_positive" [ty .int32] (ty .bool) fun a => do Build.intLt (← Build.constInt 0) a[0]!,
  plain "check_flag" [ty .bool] (ty .bool) fun a => return a[0]!,
  plain "check_text" [ty .string] (ty .bool) fun a => do
    Build.intLe (← Build.strCharLen a[0]!) (← Build.constInt 3),
  plain "check_unused" [ty .int64] (ty .bool) fun _ => Build.constBool true]

private def Def.toCase (d : Def) (dialect : Dialect) (mode : Mode) : Except String Case := do
  let fn ← (mkFunc s!"l3_{d.name}" d.params d.result d.body).mapError fun e => s!"{d.name}: {e}"
  return {name := d.name, dialect, mode, fn, vectors := vectorsOf dialect (fn.params.map (·.ty))}

def cases (dialect : Dialect) : Except String (Array Case) := do
  let mode := if dialect == .postgresql then .function else .expr
  let common := arithmetic ++ unbounded ++ logic ++ options ++ text ++ checks
  let defs := if dialect == .postgresql then common ++ wide else common
  let main ← defs.toArray.mapM (·.toCase dialect mode)
  if dialect == .postgresql then return main
  let constraints ← checks.toArray.mapM fun d => return {(← d.toCase dialect .check) with name := s!"{d.name}_mode"}
  return main ++ constraints

/-- The functions that SQLite must reject. -/
def rejectedCases : Except String (Array Case) := wide.toArray.mapM (·.toCase .sqlite .expr)

def hex (bytes : List UInt8) : String :=
  String.join (bytes.map fun b => String.ofList [Nat.digitChar (b.toNat / 16), Nat.digitChar (b.toNat % 16)])

def Input.json : Input → Json
  | .null => .mkObj [("null", true)]
  | .bool b => .mkObj [("bool", b)]
  | .int n => .mkObj [("int", toString n)]
  | .str s => .mkObj [("hex", hex s.toUTF8.toList)]
  | .real text => .mkObj [("real", text)]
  | .blob bytes => .mkObj [("blob", hex bytes)]

def Val.input : Val → Input
  | .bool b => .bool b
  | .int n => .int n
  | .str s => .str s

/-- The declared type of a column or a result. -/
def sqlType (dialect : Dialect) (scalar : BoundaryScalar) : String :=
  match dialect, scalar with
  | .postgresql, scalar => (Lower.pgType scalar).name
  | .sqlite, .string | .sqlite, .enumeration .. => "TEXT"
  | .sqlite, _ => "INTEGER"

private def Case.vectorJson (c : Case) (inputs : Array Input) : Json :=
  let expected := (c.expected inputs).join
  let (value, type) : Input × String := match c.mode with
    | .check => (.bool (expected == some (.bool true)), "check")
    | _ => ((expected.map Val.input).getD .null, match c.dialect, expected with
      | .postgresql, _ => sqlType .postgresql c.fn.result.scalar
      | .sqlite, none => "null"
      | .sqlite, some (.str _) => "text"
      | .sqlite, some _ => "integer")
  .mkObj [("inputs", .arr (inputs.map Input.json)), ("expected", value.json), ("expected_type", type)]

private def Case.json (c : Case) : Except String Json := do
  let lowered ← (lowerFunc c.dialect c.mode c.fn).mapError fun e => s!"{c.name}: {e}"
  let params := c.fn.params.map fun p => Json.mkObj
    [("name", p.ident.raw), ("sql_type", sqlType c.dialect p.ty.scalar), ("nullable", p.ty.nullable)]
  let result := Json.mkObj
    [("sql_type", sqlType c.dialect c.fn.result.scalar), ("nullable", c.fn.result.nullable)]
  return .mkObj [("name", c.name), ("function", c.fn.sqlName.raw), ("dialect", c.dialect.name),
    ("mode", c.mode.name), ("params", .arr params), ("result", result), ("sql", lowered.sql),
    ("nodes", lowered.nodes), ("depth", lowered.depth), ("vectors", .arr (c.vectors.map c.vectorJson))]

def document (dialect : Dialect) : Except String Json := do
  let accepted ← (← cases dialect).mapM Case.json
  let rejected ← if dialect == .postgresql then pure #[] else
    (← rejectedCases).mapM fun c => match lowerFunc c.dialect c.mode c.fn with
      | .ok _ => throw s!"{c.name}: SQLite accepts an integer of more than 64 bits"
      | .error e => return Json.mkObj [("name", c.name), ("error", e)]
  return .mkObj [("dialect", dialect.name), ("cases", .arr accepted), ("rejected", .arr rejected)]

end LeanSqlTest
