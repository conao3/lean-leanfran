import LeanSqlTest.Model

/-! Tests of the core without a database: identifiers, printer, intervals, constants, limits and modes, and the
lowered SQL in the model of `LeanSqlTest.Model`. -/

namespace LeanSqlTest

open LeanSql

structure Results where
  passed : Nat := 0
  failures : Array String := #[]

abbrev TestM := StateT Results IO

def check (name : String) (ok : Bool) : TestM Unit :=
  modify fun r => if ok then {r with passed := r.passed + 1} else {r with failures := r.failures.push name}

private def has (text part : String) : Bool := (text.splitOn part).length > 1

def accepts (name : String) : Except String α → TestM Unit
  | .ok _ => check name true
  | .error e => check s!"{name}: {e}" false

/-- Expects an error whose message has the given part. -/
def rejects (name : String) (part : String) : Except String α → TestM Unit
  | .ok _ => check s!"{name}: accepted" false
  | .error e => check s!"{name}: another message: {e}" (has e part)

def equal [BEq α] [Repr α] (name : String) (expected : α) : Except String α → TestM Unit
  | .ok v => check s!"{name}: {repr v} instead of {repr expected}" (v == expected)
  | .error e => check s!"{name}: {e}" false

private def dialects : List Dialect := [.postgresql, .sqlite]

private def repeated (n : Nat) (c : Char := 'a') : String := String.ofList (List.replicate n c)

def testIdent : TestM Unit := do
  for name in ["a", "x1", "line_total", "key", "value", "name", "status", "qty", "price", "total", "discount", "data",
      "state", "valid", "count", "result", "version", "code", "amount", repeated 63] do
    accepts s!"identifier {name}" (Ident.mkValid name)
  rejects "64 bytes" "limit is 63" (Ident.mkValid (repeated 64))
  rejects "empty" "empty" (Ident.mkValid "")
  for name in ["_a", "1a", "A", "é", " a"] do rejects s!"start of {name}" "must start" (Ident.mkValid name)
  for name in ["a\x00", "a\nb", "a\tb", "a\x7f", "a b", "a\"b", "a]b", "a'b", "aé", "a-b", "aB", "a.b"] do
    rejects s!"characters of {name.quote}" "only the characters" (Ident.mkValid name)
  for name in postgresKeywords ++ sqliteKeywords do rejects name "keyword" (Ident.mkValid name)
  for name in ["select", "order", "limit", "true", "false", "null", "current_date", "Select", "ORDER"] do
    rejects name "keyword" (Ident.fromLean name)
  rejects "nothing" "keyword" (Ident.fromLean "nothing")
  check "functions of pg_catalog" (Ident.postgresCatalogFunctions.size == 781)
  for name in ["abs", "length", "starts_with", "xmlagg"] do
    if Ident.postgresCatalogFunctions.contains name then
      rejects s!"function {name}" "shadows a PostgreSQL pg_catalog built-in function"
        (do (← Ident.mkValid name).checkFunctionName)
  let named (name param : String) := mkFunc name [(param, ty .int32)] (ty .int32) fun args => return (args[0]!, none)
  rejects "the function abs in PostgreSQL" "\"abs\": shadows" (do lowerFunc .postgresql .function (← named "abs" "x"))
  accepts "the function abs in SQLite" (do lowerFunc .sqlite .expr (← named "abs" "x"))
  accepts "the parameter abs" (do lowerFunc .postgresql .function (← named "f" "abs"))
  rejects "keyword from Lean" "keyword" (Ident.fromLean "currentDate")
  for name in systemColumns do rejects name "system column" (Ident.mkValid name)
  equal "snake case" "line_total" ((Ident.fromLean "lineTotal").map (·.raw))
  equal "PostgreSQL quotes" "\"qty\"" ((Ident.mkValid "qty").map (·.render .postgresql))
  equal "SQLite quotes" "[qty]" ((Ident.mkValid "qty").map (·.render .sqlite))
  accepts "comment" (validateCommentSafe "Shop.lineTotal : Int32 -> Bool ~")
  for text in ["a\nb", "a\rb", "a\x00", "a\\b", "é", "\x7f", "\t"] do
    rejects s!"comment {text.quote}" "not allowed" (validateCommentSafe text)

private def printed (dialect : Dialect) (e : SqlExpr) : Except String String := (·.1) <$> e.renderChecked dialect

/-- The SQL without the contents of literals and quoted identifiers. -/
private def withoutQuoted (sql : String) : String := Id.run do
  let mut out := ""
  let mut stop : Option Char := none
  for c in sql.toList do
    match stop with
    | some q => if c == q then stop := none
    | none =>
      if c == '\'' || c == '"' then stop := some c
      else if c == '[' then stop := some ']'
      else out := out.push c
  return out

private def words (sql : String) : List String :=
  (sql.toList.foldr (init := [""]) fun c acc =>
    if c.isAlphanum || c == '_' then (c.toString ++ acc.head!) :: acc.tail! else "" :: acc).filter (· != "")

private def checkText (name : String) (dialect : Dialect) (sql : String) : TestM Unit := do
  let code := withoutQuoted sql
  check s!"{name}: characters" (sql.toList.all fun c => c == '\n' || (0x20 ≤ c.toNat && c.toNat ≤ 0x7E && c != '\\'))
  check s!"{name}: operators without spaces" (!has code "--" && !has code "%-" && !has code "/*")
  if dialect == .sqlite then
    let words := (words code).map (·.toUpper)
    check s!"{name}: Boolean keywords in SQLite" (!words.contains "TRUE" && !words.contains "FALSE")

private def allBinOps : List BinOp :=
  [.and, .or, .add, .sub, .mul, .div, .mod, .bitAnd, .eq, .ne, .lt, .le, .gt, .ge, .concat]

def testPrinter : TestM Unit := do
  let literal (s pg sqlite : String) : TestM Unit := do
    equal s!"literal {s.quote}" pg (printed .postgresql (.litStr s))
    equal s!"literal {s.quote}" sqlite (printed .sqlite (.litStr s))
  literal "" "''::text" "''"
  literal "it's" "'it''s'::text" "'it''s'"
  literal "a\\b" "(((('a'::text) || (pg_catalog.chr(92)))) || ('b'::text))" "(((('a') || (char(92)))) || ('b'))"
  literal "a\nb" "(((('a'::text) || (pg_catalog.chr(10)))) || ('b'::text))" "(((('a') || (char(10)))) || ('b'))"
  literal "'; DROP TABLE t; --" "'''; DROP TABLE t; --'::text" "'''; DROP TABLE t; --'"
  literal "$$; SELECT 1; --" "'$$; SELECT 1; --'::text" "'$$; SELECT 1; --'"
  literal "aé𝄞" "(((('a'::text) || (pg_catalog.chr(233)))) || (pg_catalog.chr(119070)))"
    "(((('a') || (char(233)))) || (char(119070)))"
  let a : SqlExpr := .litInt (-5) .sqliteInt
  for dialect in dialects do
    rejects "literal with U+0000" "U+0000" (printed dialect (.litStr "\x00"))
    rejects "literal with U+0000" "U+0000" (printed dialect (.litStr "a\x00b"))
    let phys : SqlIntPhys := if dialect == .postgresql then .bigint else .sqliteInt
    let n : SqlExpr := .litInt (-5) phys
    for op in allBinOps do
      match printed dialect (.binOp op n (.unNeg n)) with
      | .ok sql =>
        checkText op.symbol dialect sql
        check s!"spaces around {op.symbol}" (has sql s!") {op.symbol} (")
      | .error e => check e false
    for op in [StrCmpOp.eq, .ne, .lt, .le, .gt, .ge] do
      let collate := if dialect == .postgresql then "COLLATE pg_catalog.\"C\"" else "COLLATE BINARY"
      equal s!"collation of {op.symbol}" true
        ((printed dialect (.strCmp op (.litStr "a") (.litStr "b"))).map fun sql =>
          has sql collate && has sql s!" {op.symbol} (")
    let long := repeated 500 '\n'
    equal "stats of a long literal" (1499, 11) ((SqlExpr.litStr long |>.renderChecked dialect).map (·.2))
    check "stats of a literal" ((SqlExpr.litStr long).stats == (1499, 11))
    /- Three parts: `(a || chr) || b`. -/
    equal "stats of a mixed literal" (6, 4) ((SqlExpr.litStr "a\nb" |>.renderChecked dialect).map (·.2))
    equal "stats of a character" (2, 2) ((SqlExpr.litStr "π" |>.renderChecked dialect).map (·.2))
    rejects "1500 characters outside ASCII" "the SQL expression has 4499 nodes (limit: 4096)"
      ((SqlExpr.litStr (repeated 1500 'π')).renderChecked dialect)
    equal "stats of the smallest integer" (3, 2) ((SqlExpr.litInt (-9223372036854775808) phys |>.renderChecked dialect).map (·.2))
    equal "stats of the next integer" (1, 1) ((SqlExpr.litInt (-9223372036854775807) phys |>.renderChecked dialect).map (·.2))
  equal "stats of a numeric literal" (1, 1)
    ((SqlExpr.litInt (-9223372036854775808) .numeric |>.renderChecked .postgresql).map (·.2))
  for (n, pg, sqlite) in [((5 : Int), "5::bigint", "5"), (-5, "(-5)::bigint", "(-5)"),
      (-9223372036854775808, "((-9223372036854775807)::bigint - (1)::bigint)", "((-9223372036854775807) - 1)")] do
    equal s!"{n}" pg (printed .postgresql (.litInt n .bigint))
    equal s!"{n}" sqlite (printed .sqlite (.litInt n .sqliteInt))
  equal "numeric" "(-9223372036854775809)::numeric" (printed .postgresql (.litInt (-9223372036854775809) .numeric))
  rejects "65 bits" "64 bits" (printed .sqlite (.litInt (2 ^ 63) .sqliteInt))
  rejects "integer type" "no integer" (printed .sqlite (.litInt 1 .numeric))
  equal "true" "TRUE" (printed .postgresql (.litBool true))
  equal "true" "1" (printed .sqlite (.litBool true))
  equal "null" "NULL::integer" (printed .postgresql (.litNull .integer))
  equal "null" "NULL" (printed .sqlite (.litNull .integer))
  equal "IS 1" "((1) IS 1)" (printed .sqlite (.isOne (.litBool true)))
  equal "IN" "(((-5)) IN (0, 1))" (printed .sqlite (.inInts a #[0, 1]))
  equal "IS TRUE" "((TRUE) IS TRUE)" (printed .postgresql (.isOne (.litBool true)))
  rejects "function of the other dialect" "no function" (printed .postgresql (.builtinCall .typeof #[.litNull .text]))
  rejects "cast of the other dialect" "no cast" (printed .sqlite (.cast a .numeric))
  rejects "arity" "arguments" (printed .sqlite (.builtinCall .least #[a]))
  let t : SqlExpr := .litBool true
  let nested : SqlExpr := .caseWhen #[(t, a)] (.caseWhen #[(t, a)] (.caseWhen #[(t, a)] a))
  equal "flat CASE" ("CASE WHEN 1 THEN (-5) WHEN 1 THEN (-5) WHEN 1 THEN (-5) ELSE (-5) END", 8, 2)
    (nested.renderChecked .sqlite)
  let s : SqlExpr := .litStr "a"
  check "collation check accepts strCmp" (SqlExpr.strCmp .eq s s).allStrCmpHaveCollate
  check "collation check rejects binOp" (!(SqlExpr.unNot (.binOp .eq s s)).allStrCmpHaveCollate)
  let id : Ident := default
  let c : SqlExpr := .col id
  for (name, e) in [("CASE", SqlExpr.caseWhen #[(t, c)] c), ("CASE without ELSE", .caseWhen #[(t, c)] a),
      ("COALESCE", .coalesce c c), ("NULLIF", .nullIf c a), ("CAST", .cast (.coalesce c c) .text)] do
    check s!"collation check rejects a column in {name}" (!(SqlExpr.binOp .eq e a).allStrCmpHaveCollate [id])
    check s!"collation check rejects a column in {name}" (!(SqlExpr.binOp .eq a e).allStrCmpHaveCollate [id])
  check "collation check rejects a column" (!(SqlExpr.binOp .eq (.caseWhen #[(t, c)] c) c).allStrCmpHaveCollate [id])
  check "collation check accepts a column that is no string" (SqlExpr.binOp .eq (.caseWhen #[(t, c)] c) c).allStrCmpHaveCollate

private def edges : List Int :=
  let limits := [8, 16, 32, 64].flatMap fun w =>
    let bounds := Interval.signedBounds w
    [bounds.lo, bounds.lo + 1, bounds.hi - 1, bounds.hi]
  [0, 1, -1, 2, -2, 3, -3, 7, -7] ++ limits

private def runBuild (build : Build NodeId) : Except String (Graph × NodeId) := do
  let (id, graph) ← build.run .empty
  return (graph, id)

private def binaryOps : List (String × (NodeId → NodeId → Build NodeId) × (Int → Int → Int)) := [
  ("add", Build.add, (· + ·)), ("sub", Build.sub, (· - ·)), ("mul", Build.mul, (· * ·)),
  ("min", Build.intMin, min), ("max", Build.intMax, max), ("tdiv", Build.tdiv, Int.tdiv),
  ("tmod", Build.tmod, Int.tmod), ("ediv", Build.ediv, (· / ·)), ("emod", Build.emod, (· % ·))]

private def intervalOps : List (String × (Interval → Interval → Interval) × (Int → Int → Int)) := [
  ("add", .add, (· + ·)), ("sub", .sub, (· - ·)), ("mul", .mul, (· * ·)), ("min", .intMin, min),
  ("max", .intMax, max), ("tdiv", .tdiv, Int.tdiv), ("tmod", .tmod, Int.tmod), ("ediv", .ediv, (· / ·)),
  ("emod", .emod, (· % ·))]

private def wraps : List (Nat × Bool) :=
  [(1, true), (1, false), (8, true), (8, false), (16, true), (16, false), (32, true), (32, false), (64, true),
   (64, false)]

/-- The fixed-width types of Lean, which define the value of `wrap`. -/
private def native (w : Nat) (signed : Bool) (n : Int) : Option Int :=
  match w, signed with
  | 8, true => some (Int8.ofInt n).toInt
  | 16, true => some (Int16.ofInt n).toInt
  | 32, true => some (Int32.ofInt n).toInt
  | 64, true => some (Int64.ofInt n).toInt
  | 8, false => some (UInt8.ofInt n).toNat
  | 16, false => some (UInt16.ofInt n).toNat
  | 32, false => some (UInt32.ofInt n).toNat
  | 64, false => some (UInt64.ofInt n).toNat
  | _, _ => none

def testIntervals : TestM Unit := do
  /- Every pair of intervals between -4 and 4 with every pair of their values. -/
  let small : List Int := (List.range 9).map fun n => Int.ofNat n - 4
  let intervals := small.flatMap fun lo => (small.filter (lo ≤ ·)).map (Interval.mk lo)
  for (name, interval, f) in intervalOps do
    let mut ok := true
    for a in intervals do
      for b in intervals do
        let result := interval a b
        for x in small.filter a.contains do
          for y in small.filter b.contains do ok := ok && result.contains (f x y)
    check s!"interval of {name}" ok
    for a in [Interval.int16Bounds, .int32Bounds, .int64Bounds] do
      let result := interval a a
      let values := edges.filter a.contains
      check s!"interval of {name} at {a.hi}" (values.all fun x => values.all fun y => result.contains (f x y))
  for a in intervals do
    check "interval of neg" (small.all fun x => !a.contains x || a.neg.contains (-x))
    for b in intervals do
      check "interval of join" (small.all fun x => !(a.contains x || b.contains x) || (a.join b).contains x)
  for (w, signed) in wraps do
    for a in [Interval.int8Bounds, .int16Bounds, .int32Bounds, .int64Bounds, .uint8Bounds, .uint32Bounds] do
      check s!"interval of wrap {w}"
        (edges.all fun x => !a.contains x || (a.wrap w signed).contains (wrapInt w signed x))
  check "INT64_MIN / -1" ((Interval.tdiv .int64Bounds (.const (-1))).hi == 2 ^ 63)
  check "interval of a constant" ((Interval.const 3).isConst? == some 3 && Interval.int8Bounds.isConst? == none)

def testConstants : TestM Unit := do
  for (name, op, f) in binaryOps do
    for x in edges do
      for y in edges do
        equal s!"constant {name} {x} {y}" (.constInt (f x y))
          ((runBuild do op (← Build.constInt x) (← Build.constInt y)).map fun (g, id) => g.op id)
        let result := runBuild do op (← Build.paramInt 0 .int64Bounds) (← Build.paramInt 1 .int64Bounds)
        equal s!"value of {name} {x} {y}" (some (.int (f x y)), true) (result.map fun (g, id) =>
          (Ir.evalNode g #[some (.int x), some (.int y)] id, (g.iv id).contains (f x y)))
  for x in edges do
    equal s!"constant neg {x}" (.constInt (-x))
      ((runBuild do Build.neg (← Build.constInt x)).map fun (g, id) => g.op id)
    for (w, signed) in wraps do
      for scale in [(1 : Int), 3, 2 ^ 64 + 1] do
        let n := x * scale
        let value := wrapInt w signed n
        check s!"wrap {w} {signed} {n}" ((native w signed n).all (· == value))
        check s!"wrap {w} {signed} {n} is congruent"
          ((Interval.wrapBounds w signed).contains value && (n - value) % 2 ^ w == 0)
        equal s!"constant wrap {w} {signed} {n}" (.constInt value)
          ((runBuild do Build.wrap w signed (← Build.constInt n)).map fun (g, id) => g.op id)
    /- The operations of `Int64` and `Int32`. -/
    for y in edges do
      let (a, b) := (Int64.ofInt x, Int64.ofInt y)
      let (c, d) := (Int32.ofInt x, Int32.ofInt y)
      let wrapped64 (n : Int) := wrapInt 64 true n
      let wrapped32 (n : Int) := wrapInt 32 true n
      check s!"Int64 {x} {y}" ((a / b).toInt == wrapped64 (x.tdiv y) && (a % b).toInt == wrapped64 (x.tmod y) &&
        (a * b).toInt == wrapped64 (x * y) && (a + b).toInt == wrapped64 (x + y) && (-a).toInt == wrapped64 (-x))
      check s!"Int32 {x} {y}" ((c / d).toInt == wrapped32 (c.toInt.tdiv d.toInt) &&
        (c % d).toInt == wrapped32 (c.toInt.tmod d.toInt) && (c * d).toInt == wrapped32 (c.toInt * d.toInt))
  equal "division by 0" [.constInt 0, .constInt 7, .constInt 0, .constInt 7] (do
    let ops := [Build.tdiv, Build.tmod, Build.ediv, Build.emod]
    ops.mapM fun op => (runBuild do op (← Build.constInt 7) (← Build.constInt 0)).map fun (g, id) => g.op id)
  let x := Build.paramInt 0 .int16Bounds
  equal "wrap of a fitting operand" (.paramInt 0 .int16Bounds)
    ((runBuild do Build.wrap 32 true (← x)).map fun (g, id) => g.op id)
  equal "shared nodes" 2 ((runBuild do let _ ← Build.neg (← x); Build.neg (← x)).map (·.1.size))
  equal "constant condition" (.constStr "a") ((runBuild do
    Build.ite (← Build.not (← Build.constBool false)) (← Build.constStr "a") (← Build.constStr "b")).map fun (g, id) =>
      g.op id)
  for (a, b) in [(true, true), (true, false), (false, true), (false, false)] do
    for (name, op, f) in [("and", Build.and, Bool.and), ("or", Build.or, Bool.or), ("beq", Build.boolEq, (· == ·))] do
      /- With both operands constant, and with one of them. -/
      for (left, right) in [(true, true), (true, false), (false, true), (false, false)] do
        let result := runBuild do
          op (← if left then Build.constBool a else Build.paramBool 0)
            (← if right then Build.constBool b else Build.paramBool 1)
        equal s!"{name} {a} {b}" (some (.bool (f a b)))
          (result.map fun (g, id) => Ir.evalNode g #[some (.bool a), some (.bool b)] id)
  for a in strings do
    for b in strings do
      equal s!"constant strings {a.quote} {b.quote}"
        [.constBool (a == b), .constBool (a < b), .constBool (a ≤ b), .constStr (a ++ b)] (do
          [Build.strEq, Build.strLt, Build.strLe, Build.strAppend].mapM fun op =>
            (runBuild do op (← Build.constStr a) (← Build.constStr b)).map fun (g, id) => g.op id)
  equal "characters" (.constInt 3) ((runBuild do Build.strCharLen (← Build.constStr "aé𝄞")).map fun (g, id) => g.op id)
  equal "bytes" (.constInt 7) ((runBuild do Build.strByteLen (← Build.constStr "aé𝄞")).map fun (g, id) => g.op id)
  rejects "constant with U+0000" "U+0000" (runBuild (Build.constStr "a\x00"))
  rejects "wrong sort" "wrong sort" (runBuild do Build.add (← Build.constInt 0) (← Build.constBool true))
  rejects "wrap to 0 bits" "widths" (runBuild do Build.wrap 0 false (← x))
  rejects "too many nodes" "IR nodes" (runBuild do
    let mut id ← x
    for i in [0:maxIrNodes] do id ← Build.constInt i
    return id)
  rejects "too many bits" "bits" (runBuild do
    let mut id ← Build.paramInt 0 .int64Bounds
    for _ in [0:40] do id ← Build.mul id id
    return id)

def testEval : TestM Unit := do
  let fn := mkFunc "f" [("a", ty .int16), ("b", opt .string)] (opt .string) fun args =>
    return (args[1]!, some (← Build.intEq args[0]! (← Build.constInt 1)))
  let eval (args : Array (Option Val)) := fn.map (Ir.eval · args)
  equal "some" (some (some (.str "x"))) (eval #[some (.int 1), some (.str "x")])
  equal "default payload" (some (some (.str ""))) (eval #[some (.int 1), none])
  equal "none" (some none) (eval #[some (.int 0), none])
  equal "NULL argument" none (eval #[none, none])
  equal "out of range" none (eval #[some (.int 32768), none])
  equal "another sort" none (eval #[some (.bool true), none])
  equal "U+0000" none (eval #[some (.int 1), some (.str "a\x00")])
  equal "argument count" none (eval #[some (.int 1)])

/-- `x + 1 + ... + 1 < 0`, whose depth grows by one with every step. -/
private def chain (steps : Nat) : Except String IrFunc :=
  mkFunc "chain" [("a", opt .int32)] (ty .bool) fun args => do
    let mut id := args[0]!
    for _ in [0:steps] do id ← Build.add (← Build.constInt 1) id
    return (← Build.intLt id (← Build.constInt 0), none)

private def doubling (steps : Nat) (t : BoundaryScalar := .int16) : Except String IrFunc :=
  mkFunc "doubling" [("a", ty t)] (ty .bool) fun args => do
    let mut id := args[0]!
    for _ in [0:steps] do id ← Build.add id id
    return (← Build.intLt id (← Build.constInt 0), none)

def testBudget : TestM Unit := do
  let nots (n : Nat) (e : SqlExpr) : SqlExpr := (List.range n).foldl (fun e _ => .unNot e) e
  let rec balanced : Nat → SqlExpr
    | 0 => .litBool true
    | n + 1 => .binOp .and (balanced n) (balanced n)
  for dialect in dialects do
    equal "depth 200" (200, 200) ((nots 199 (.litBool true)).renderChecked dialect |>.map (·.2))
    rejects "depth 201" "the SQL expression has depth 201 (limit: 200)" ((nots 200 (.litBool true)).renderChecked dialect)
    equal "4096 nodes" (4096, 13) ((nots 1 (balanced 11)).renderChecked dialect |>.map (·.2))
    rejects "4097 nodes" "the SQL expression has at least 4097 nodes (limit: 4096)" ((nots 2 (balanced 11)).renderChecked dialect)
    let overhead := if dialect == .postgresql then 8 else 2
    accepts "65536 bytes" (SqlExpr.renderChecked dialect (.litStr (repeated (maxSqlBytes - overhead))))
    rejects "statement overhead" "the SQL statement is 65538 bytes"
      ((SqlStmt.expression (.litStr (repeated (maxSqlBytes - overhead)))).renderChecked dialect)
    rejects "65537 bytes" "the SQL expression is 65537 bytes (limit: 65536)" (SqlExpr.renderChecked dialect (.litStr (repeated (maxSqlBytes - overhead + 1))))
    let mode : Mode := if dialect == .postgresql then .function else .expr
    let depthOf (steps : Nat) := do return (← costOf dialect mode (← chain steps)).depth
    match depthOf 100 with
    | .error e => check e false
    | .ok depth =>
      let steps := 100 + maxSqlDepth - depth
      equal "lowered depth 200" 200 (do return (← lowerFunc dialect mode (← chain steps)).depth)
      rejects "lowered depth 201" "the SQL expression has depth 201 (limit: 200)" (do lowerFunc dialect mode (← chain (steps + 1)))
    let start ← IO.monoMsNow
    let result := do lowerFunc dialect mode (← doubling 40)
    rejects "doubling" "the SQL expression has at least 1000000000 nodes (limit: 4096)" result
    rejects "actual nodes" "the SQL expression has " (do lowerFunc dialect mode (← doubling 12))
    check "actual nodes are exact" (match (do lowerFunc dialect mode (← doubling 12)) with
      | .error e => !has e "at least"
      | .ok _ => false)
    let ms := (← IO.monoMsNow) - start
    check s!"doubling took {ms} ms" (ms < 1000)
    /- The cost of a shared literal counts at every use, before the text exists. -/
    rejects "shared literals" "bytes (limit: 65536)" (do lowerFunc dialect mode (← mkFunc "f" [("a", ty .string)] (ty .bool)
      fun args => do
        let text ← Build.constStr (repeated 40000)
        let long ← Build.strAppend args[0]! text
        return (← Build.strLt long text, none)))
  /- The shared expression itself, without the check in `lowerFunc`. -/
  let shared := (List.range 60).foldl (fun e _ => SqlExpr.binOp .and e e) (.litBool true)
  rejects "shared expression" "nodes" (shared.renderChecked .sqlite)

def testModes : TestM Unit := do
  let boolean := mkFunc "f" [("a", ty .bool)] (ty .bool) fun args => return (args[0]!, none)
  let lower (dialect : Dialect) (mode : Mode) (fn : Except String IrFunc) := do lowerFunc dialect mode (← fn)
  accepts "PostgreSQL function" (lower .postgresql .function boolean)
  accepts "SQLite expr" (lower .sqlite .expr boolean)
  accepts "SQLite check" (lower .sqlite .check boolean)
  accepts "PostgreSQL check" (lower .postgresql .check boolean)
  accepts "PostgreSQL expr" (lower .postgresql .expr boolean)
  rejects "SQLite function" "no function mode" (lower .sqlite .function boolean)
  rejects "check of Int32" "is Bool" (lower .sqlite .check
    (mkFunc "f" [("a", ty .int32)] (ty .int32) fun args => return (args[0]!, none)))
  rejects "check of Option Bool" "is Bool" (lower .sqlite .check
    (mkFunc "f" [("a", opt .bool)] (opt .bool) fun args => return (args[0]!, some (← Build.paramValid 0))))
  let many (n : Nat) := mkFunc "f" ((List.range n).map fun i => (s!"p{i}", ty .bool)) (ty .bool)
    fun args => return (args[0]!, none)
  for (dialect, mode) in [(Dialect.postgresql, Mode.function), (.sqlite, .expr)] do
    accepts "100 parameters" (lower dialect mode (many 100))
    rejects "101 parameters" "limit is 100" (lower dialect mode (many 101))
    rejects "equal names" "two parameters" (lower dialect mode
      (mkFunc "f" [("aB", ty .bool), ("a_b", ty .bool)] (ty .bool) fun args => return (args[0]!, none)))
    rejects "result out of range" "does not hold" (lower dialect mode
      (mkFunc "f" [("a", ty .int32)] (ty .int32) fun args => return (← Build.neg args[0]!, none)))
    rejects "missing validity" "validity" (lower dialect mode
      (mkFunc "f" [("a", ty .int32)] (opt .int32) fun args => return (args[0]!, none)))
    rejects "validity of a parameter without Option" "not an Option" (lower dialect mode
      (mkFunc "f" [("a", ty .int32)] (ty .bool) fun _ => return (← Build.paramValid 0, none)))
  let square := mkFunc "f" [("a", ty .int64)] (ty .bool) fun args => do
    let squared ← Build.mul args[0]! args[0]!
    return (← Build.intLt args[0]! squared, none)
  accepts "128 bits in PostgreSQL" (lower .postgresql .function square)
  rejects "128 bits in SQLite" "64-bit limit" (lower .sqlite .expr square)
  rejects "192 bits in PostgreSQL" "128-bit limit" (lower .postgresql .function
    (mkFunc "f" [("a", ty .int64)] (ty .bool) fun args => do
      let cube ← Build.mul (← Build.mul args[0]! args[0]!) args[0]!
      return (← Build.intLt args[0]! cube, none)))

private def bodyOf : SqlStmt → SqlExpr
  | .createFunction _ _ _ body | .expression body => body
  | .checkConstraint body => .isOne body

/-- Runs the vectors of a conformance case in the model. -/
def runCase (c : Case) : TestM Unit := do
  let name := s!"{c.dialect.name} {c.name}"
  match lowerFunc c.dialect c.mode c.fn, costOf c.dialect c.mode c.fn with
  | .ok lowered, .ok cost =>
    let body := bodyOf lowered.stmt
    checkText name c.dialect lowered.sql
    check s!"{name}: cost {cost.nodes}, {cost.depth} and stats {body.stats}" (body.stats == (cost.nodes, cost.depth))
    check s!"{name}: stats" (body.stats == (lowered.nodes, lowered.depth))
    let textCols := (c.fn.params.filter (fun p => p.ty.scalar.sort == .string)).map (fun p => p.ident)
    check s!"{name}: collation" (body.allStrCmpHaveCollate textCols.toList)
    let type := Lower.pgType c.fn.result.scalar
    for inputs in c.vectors do
      let expected := c.expected inputs
      let columns := (inputs.zipWith (fun i (p : Param) =>
        (p.ident, Model.ofInput c.dialect (Lower.pgType p.ty.scalar) i)) c.fn.params).toList
      let value := match c.mode with
        | .check => Model.ofResult c.dialect .boolean (some (.bool (expected == some (some (.bool true)))))
        | _ => Model.ofResult c.dialect type expected.join
      equal s!"{name} {repr inputs}" value (Model.eval {dialect := c.dialect, eager := false, columns} body)
      /- SQLite passes a value of another type to the branch that the guard does not select. -/
      if c.dialect == .postgresql || expected.isSome then
        equal s!"{name} {repr inputs} (all branches)" value
          (Model.eval {dialect := c.dialect, eager := true, columns} body)
  | .error e, _ | _, .error e => check s!"{name}: {e}" false

/-- `LEAST` and `GREATEST` of PostgreSQL ignore NULL, and `min` and `max` of SQLite do not. -/
def testModel : TestM Unit := do
  for dialect in dialects do
    let phys : SqlIntPhys := if dialect == .postgresql then .bigint else .sqliteInt
    let null : SqlExpr := .litNull .bigint
    let five : SqlExpr := .litInt 5 phys
    let one : Model.Value := if dialect == .postgresql then .int .bigint 5 else .null
    for fn in [BuiltinFn.least, .greatest] do
      let value (a b : SqlExpr) := Model.eval {dialect, eager := true, columns := []} (.builtinCall fn #[a, b])
      equal s!"{dialect.name} {repr fn} (NULL, 5)" one (value null five)
      equal s!"{dialect.name} {repr fn} (5, NULL)" one (value five null)
      equal s!"{dialect.name} {repr fn} (NULL, NULL)" .null (value null null)
      equal s!"{dialect.name} {repr fn} (5, 7)" (.int .bigint (if fn == .least then 5 else 7)) (value five (.litInt 7 phys))

def testLowering : TestM Unit := do
  for dialect in dialects do
    match cases dialect with
    | .ok cases => for c in cases do runCase c
    | .error e => check e false
  match rejectedCases with
  | .ok cases => for c in cases do rejects s!"sqlite {c.name}" "64-bit limit" (lowerFunc .sqlite .expr c.fn)
  | .error e => check e false
  let exact (name : String) (dialect : Dialect) (mode : Mode) (sql : String) (fn : Except String IrFunc) :=
    equal name sql (do return (← lowerFunc dialect mode (← fn)).sql)
  let unused := mkFunc "constTrue" [("x", ty .int32)] (ty .bool) fun _ => return (← Build.constBool true, none)
  exact "unused parameter in PostgreSQL" .postgresql .function
    "CREATE OR REPLACE FUNCTION \"const_true\"(\"x\" integer) RETURNS boolean LANGUAGE SQL IMMUTABLE PARALLEL SAFE \
      RETURN (CASE WHEN ((\"x\") IS NOT NULL) THEN TRUE ELSE NULL::boolean END);" unused
  exact "unused parameter in SQLite" .sqlite .check
    "CHECK ((CASE WHEN (((((((typeof([x])) COLLATE BINARY) = (('integer') COLLATE BINARY))) AND \
      ((([x]) >= ((-2147483648)))))) AND ((([x]) <= (2147483647)))) THEN 1 ELSE NULL END) IS 1)" unused
  exact "no guard for Option parameters" .postgresql .function
    "CREATE OR REPLACE FUNCTION \"f\"(\"x\" integer) RETURNS boolean LANGUAGE SQL IMMUTABLE PARALLEL SAFE \
      RETURN (((\"x\") IS NOT NULL));"
    (mkFunc "f" [("x", opt .int32)] (ty .bool) fun _ => return (← Build.paramValid 0, none))

def suites : List (String × TestM Unit) := [
  ("identifiers", testIdent), ("printer", testPrinter), ("intervals", testIntervals), ("constants", testConstants),
  ("evaluator", testEval), ("budget", testBudget), ("modes", testModes), ("model", testModel), ("lowering", testLowering)]

/-- Runs every suite and returns the number of failures. -/
def runAll : IO Nat := do
  let mut failed := 0
  for (name, suite) in suites do
    let (_, results) ← suite.run {}
    IO.println s!"{name}: {results.passed} passed, {results.failures.size} failed"
    for failure in results.failures.extract 0 20 do IO.eprintln s!"  FAIL {failure}"
    failed := failed + results.failures.size
  return failed

end LeanSqlTest
