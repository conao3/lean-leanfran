import LeanSql.Cli
import LeanSqlTest.CoreTest
import LeanSqlTest.Oracle

/-! Tests from Lean source to SQL text: the graph of each definition against its compiled code, the lowered SQL in the
model of `Model.lean`, and the command line with its files, messages and exit codes. -/

open Lean

namespace LeanSqlTest.EndToEnd

open LeanSql

def operations : Name := `LeanSqlTest.Operations
def rejectedModule : Name := `LeanSqlTest.Rejected

structure Paths where
  /-- The directory of the compiled test modules. -/
  lib : System.FilePath
  /-- The directory for the output of the tests. -/
  out : System.FilePath
  /-- The directory of the toolchain. A process that knows it does not have to ask for it. -/
  sysroot : System.FilePath

def paths : IO Paths := do
  let some build := (← IO.appPath).parent.bind (·.parent) | throw (IO.userError "no build directory")
  let some package := build.parent.bind (·.parent) | throw (IO.userError "no package directory")
  return {lib := build / "lib" / "lean", out := package / "test-out" / "e2e",
          sysroot := ← findSysroot}

private def has (text part : String) : Bool := part.isEmpty || (text.splitOn part).length > 1

/-! ## Definitions -/

private def runCore (env : Environment) (x : CoreM α) : IO α := do
  return (← x.toIO {fileName := "<sql-e2e-test>", fileMap := default, maxHeartbeats := 0} {env}).1

def testPrimitives (env : Environment) : TestM Unit := do
  try
    runCore env Domain.checkPrimitives
    check "primitives" true
  catch e => check s!"primitives: {e}" false

/-- Every definition of the two modules has a test. -/
def testCoverage (env : Environment) (rejections : List Name) : TestM Unit := do
  let same (what : String) (names expected : Array Name) : TestM Unit := do
    for n in names do unless expected.contains n do check s!"{what}: {n} has no test" false
    for n in expected do check s!"{what}: {n} does not exist" (names.contains n)
  same "operations" (← runCore env (Cli.publicDefinitions operations))
    (entries.toArray.map fun e => `Operations ++ e.name.toName)
  let special : List Name := [`accepted, `host, `hidden, `implementation, `replacement, `seed, `structural.go,
    `slowImplemented, `slowExtern, `slowPlain, `«termGreek%»]
  same "rejected" (← runCore env (Cli.publicDefinitions rejectedModule))
    -- A definition of a type is no default root.
    ((rejections.filter (· != `proposition) ++ special).toArray.map (`Rejected ++ ·))

/-- The graph of a definition has the value of the compiled code, and its SQL has that value in the model. -/
def testEntry (env : Environment) (library : Library) (e : Entry) : TestM Unit := do
  match ← runCore env (compile library `Operations (`Operations ++ e.name.toName)) with
  | .error reason => check s!"{e.name}: {reason}" false
  | .ok fn =>
    check s!"{e.name}: types" (fn.params.map (·.ty) == e.params && fn.result == e.result)
    let rows := e.rows
    for row in rows do
      let native := e.expected row
      let args := row.zipWith (fun input type => input.arg .postgresql type) e.params
      let graph := Ir.eval fn args
      check s!"{e.name} {repr row}: {repr graph} instead of {repr native}" (native.isSome && graph == native)
    for row in e.outside .postgresql do
      let args := row.zipWith (fun input type => input.arg .postgresql type) e.params
      check s!"{e.name} {repr row}: outside the domain" (Ir.eval fn args).isNone
    for reason in e.wrongKnown do check reason false
    let sample := if rows.size ≤ 80 then rows else (Array.range 80).map fun i => rows[i * rows.size / 80]!
    let case (dialect : Dialect) (mode : Mode) : Case :=
      {name := e.name, dialect, mode, fn, vectors := sample ++ e.outside dialect}
    runCase (case .postgresql .function)
    runCase (case .postgresql .expr)
    if e.result == ty .bool then runCase (case .postgresql .check)
    if e.isWide then rejects s!"{e.name} in SQLite" "limit of SQLite" (lowerFunc .sqlite .expr fn)
    else
      runCase (case .sqlite .expr)
      if e.result == ty .bool then runCase (case .sqlite .check)

/-- `depth200` reaches the limit of the depth in PostgreSQL and is next to it in SQLite. -/
def testDepth (env : Environment) (library : Library) : TestM Unit := do
  match ← runCore env (compile library `Operations `Operations.depth200) with
  | .error reason => check s!"depth200: {reason}" false
  | .ok fn =>
    equal "depth200 in PostgreSQL" maxSqlDepth ((lowerFunc .postgresql .function fn).map (·.depth))
    equal "depth200 in SQLite" (maxSqlDepth - 1) ((lowerFunc .sqlite .expr fn).map (·.depth))

/-- An expression with many calls and no recursion stops early. -/
def testSteps (env : Environment) (library : Library) : TestM Unit := do
  let start ← IO.monoMsNow
  let result ← runCore env (compile library `Rejected `Rejected.cpsExplosion)
  let ms := (← IO.monoMsNow) - start
  rejects "cpsExplosion" "evaluation steps" result
  check s!"cpsExplosion took {ms} ms" (ms < 1000)

/-- The random numbers of 64 bits have both signs and every size. -/
def testRandom : TestM Unit := do
  let mut seed := 1
  let mut numbers : Array Int := #[]
  for _ in [0:4000] do
    let (input, after) := randomInput (domainInputs (ty .int64)) seed
    seed := after
    if let .int n := input then numbers := numbers.push n
  let count (p : Int → Bool) : Nat := (numbers.filter p).size
  check "random numbers: domain" (numbers.size == 4000 && numbers.all Interval.int64Bounds.contains)
  check "random numbers: large" (count (· > 2 ^ 62) > 200 && count (· < -(2 ^ 62)) > 200)
  check "random numbers: middle" (count (fun n => 2 ^ 40 < n && n < 2 ^ 62) > 200 &&
    count (fun n => -(2 ^ 62) < n && n < -(2 ^ 40)) > 200)
  check "random numbers: small" (count (fun n => 20 ≥ n && n ≥ 1) > 200 && count (fun n => -20 ≤ n && n ≤ -1) > 200)
  check "random numbers: low bits" ((List.range 8).all fun r => count (fun n => n > 2 ^ 40 && n % 8 == r) > 50)

/-! ## The command line -/

structure Run where
  code : UInt32
  out : String
  err : String

/-- Runs `LeanSql.Cli.main` in a process of its own, because an imported environment stays in the memory. The program of
the tests calls it for the first argument `--cli`. -/
def cli (args : List String) (sysroot? : Option System.FilePath := none) : IO Run := do
  let env := (sysroot?.map fun dir => ("LEAN_SYSROOT", some dir.toString)).toArray
  let r ← IO.Process.output {cmd := (← IO.appPath).toString, args := #["--cli"] ++ args, env}
  return {code := r.exitCode, out := r.stdout, err := r.stderr}

def generate (p : Paths) (args : List String) : IO Run :=
  cli (["module", "generate"] ++ args ++ ["--search-path", p.lib.toString]) p.sysroot

/-- Expects an exit code and a part of the standard error. -/
def expectRun (name : String) (code : UInt32) (part : String) (r : Run) : TestM Unit := do
  check s!"{name}: exit {r.code} instead of {code}: {r.err}" (r.code == code)
  check s!"{name}: the message {r.err.quote} does not have {part.quote}" (has r.err part)

private def ascii (text : String) : Bool := text.toList.all fun c => c == '\n' || isPlainChar c

/-- The statements of a file without its comments and the check of `search_path`. -/
private def statements (text : String) : List String :=
  ((text.replace Emit.searchPathCheck "").splitOn "\n").filter fun line => !line.startsWith "--" && !line.isEmpty

def testOutput (p : Paths) : TestM Unit := do
  let base := ["--module-name", operations.toString, "--namespace", "Operations"]
  let pg := base ++ ["--dialect", "postgresql"]
  let file (name : String) := (p.out / name).toString
  let first ← generate p (pg ++ ["--output-file", file "operations.pg.sql"])
  expectRun "PostgreSQL" 0 "" first
  let text ← IO.FS.readFile (file "operations.pg.sql")
  check "PostgreSQL: characters" (ascii text)
  check "PostgreSQL: one statement for each definition" ((statements text).length == entries.length)
  check "PostgreSQL: header" (text.startsWith (s!"-- Code generated by leanfran --lang sql (generator {Cli.generatorVersion}) " ++
    s!"from {operations}. DO NOT EDIT.\n-- dialect: postgresql; mode: function\n{Emit.searchPathCheck}-- Lean definition: Operations.aliased\n"))
  match Leanfran.Module.readSummaries first.out with
  | .error e => check s!"PostgreSQL: summary: {e}" false
  | .ok summaries =>
    check "PostgreSQL: one summary" (summaries.size == 1)
    for s in summaries do
      check "PostgreSQL: functions of the summary" (s.functions.size == entries.length)
      let field (key : String) := (s.data.getObjValAs? String key).toOption
      check "PostgreSQL: data" (field "dialect" == some "postgresql" && field "mode" == some "function" &&
        field "generator" == some Cli.generatorVersion)
      let functions := ((s.data.getObjVal? "functions").bind Json.getArr?).toOption.getD #[]
      check "PostgreSQL: functions of the data" (functions.size == entries.length)
      for (info, sql) in functions.zip (statements text).toArray do
        check "PostgreSQL: statement bytes" ((info.getObjValAs? Nat "bytes").toOption == some sql.utf8ByteSize)
      let line := functions.find? fun f => (f.getObjValAs? String "name").toOption == some "line_label"
      let names := (line.bind fun f => ((f.getObjVal? "params").bind Json.getArr?).toOption).map
        (·.filterMap fun q => (q.getObjValAs? String "name").toOption)
      check s!"PostgreSQL: names of the fields: {repr names}" (names == some #["line_start_x", "line_start_y",
        "line_stop_x", "line_stop_y", "line_label_text", "line_is_dashed"])
      let types (key : String) := (line.bind fun f => ((f.getObjVal? "params").bind Json.getArr?).toOption).map
        (·.filterMap fun q => (q.getObjValAs? String key).toOption)
      check s!"PostgreSQL: Lean types of the parameters: {repr (types "lean")}" (types "lean" == some #["Int32", "Int32",
        "Int32", "Int32", "Option String", "Bool"])
      check s!"PostgreSQL: SQL types of the parameters: {repr (types "sql")}" (types "sql" == some #["integer", "integer",
        "integer", "integer", "text", "boolean"])
      let nullable := (line.bind fun f => ((f.getObjVal? "params").bind Json.getArr?).toOption).map
        (·.filterMap fun q => (q.getObjValAs? Bool "nullable").toOption)
      check s!"PostgreSQL: nullable parameters: {repr nullable}" (nullable == some #[false, false, false, false, true, false])
    check "PostgreSQL: no SQL in the summary" (!has first.out "CREATE")
  let second ← generate p (pg ++ ["--output-file", file "operations.pg.sql"])
  check "PostgreSQL: the second run differs" (second.out == first.out && (← IO.FS.readFile (file "operations.pg.sql")) == text)
  let printed ← generate p (pg ++ ["--roots", "Operations.int32Add", "Operations.constTrue"])
  expectRun "standard output" 0 "\"functions\"" printed
  check s!"standard output: {printed.out}" ((statements printed.out).length == 2 && has printed.out "\"int32_add\"")
  let plain ← generate p (pg ++ ["--output", "text", "--output-file", file "text.sql"])
  check s!"text summary: {plain.out}" (plain.code == 0 && plain.out ==
    s!"{operations}: {entries.length} functions, 0 externs, 0 skipped -> {file "text.sql"}\n")
  /- A job of SQLite has one definition. -/
  let narrow := entries.filter (!·.isWide)
  let job (dialect name : String) (mode? : Option String) (out : String) : Json :=
    .mkObj <| [("module", Json.str operations.toString), ("namespace", "Operations"), ("dialect", dialect),
      ("roots", .arr #[.str s!"Operations.{name}"]), ("output_file", out)] ++ (mode?.map fun m => ("mode", Json.str m)).toList
  let expr := narrow.map fun e => (file s!"expr/{e.name}.sql", job "sqlite" e.name none (file s!"expr/{e.name}.sql"))
  let checks := (narrow.filter (·.result == ty .bool)).map fun e =>
    (file s!"check/{e.name}.sql", job "sqlite" e.name (some "check") (file s!"check/{e.name}.sql"))
  let mixed := [(file "batch.pg.sql", job "postgresql" "int64Neg" none (file "batch.pg.sql"))]
  let jobs := expr ++ checks ++ mixed
  IO.FS.writeFile (file "jobs.json") (Json.arr (jobs.map (·.2)).toArray).compress
  let read : IO (List String) := jobs.mapM fun (path, _) => IO.FS.readFile path
  let batch ← generate p ["--batch", file "jobs.json"]
  expectRun "batch" 0 "" batch
  if batch.code == 0 then
    let texts ← read
    for ((path, _), text) in jobs.zip texts do
      check s!"{path}: characters" (ascii text)
      check s!"{path}: one statement" ((statements text).length == 1)
    for (path, _) in expr do
      let text ← IO.FS.readFile path
      check s!"{path}: header" (has text "\n-- dialect: sqlite; mode: expr\n-- Lean definition: ")
      check s!"{path}: expression" ((statements text).all fun s => s.startsWith "(" && s.endsWith ")")
    for (path, _) in checks do
      let text ← IO.FS.readFile path
      check s!"{path}: header" (has text "\n-- dialect: sqlite; mode: check\n-- Lean definition: ")
      check s!"{path}: constraint" ((statements text).all fun s => s.startsWith "CHECK (" && s.endsWith " IS 1)")
    let again ← generate p ["--batch", file "jobs.json"]
    check "batch: the second run differs" (again.out == batch.out && (← read) == texts)
  match Leanfran.Module.readSummaries batch.out with
  | .ok summaries => check "batch: summaries" (summaries.size == jobs.length && summaries.all (·.error.isNone))
  | .error e => check s!"batch: summary: {e}" false
  let single ← generate p (base ++ ["--dialect", "sqlite", "--roots", "Operations.int32Lt"])
  let fromBatch ← IO.FS.readFile (file "expr/int32Lt.sql")
  check "the default mode of SQLite is expr" (single.code == 0 && single.out == fromBatch)
  let checked ← generate p (base ++ ["--dialect", "sqlite", "--mode", "check", "--roots", "Operations.int32Lt"])
  let fromBatch ← IO.FS.readFile (file "check/int32Lt.sql")
  check "the mode check" (checked.code == 0 && checked.out == fromBatch)
  /- A module with one public definition needs no roots. -/
  let only ← generate p ["--module-name", "LeanSqlTest.Single", "--dialect", "sqlite"]
  check s!"one public definition: {only.err}" (only.code == 0 && has only.out "-- Lean definition: LeanSqlTest.Single.positive\n")
  let version ← cli ["--generator-version"]
  check "--generator-version" (version.code == 0 && version.out == Cli.generatorVersion ++ "\n")
  let version ← cli ["--version"]
  check "--version" (version.code == 0 && !version.out.isEmpty)
  let help ← cli ["module", "generate", "--help"]
  check "--help" (help.code == 0 && has help.out "--dialect postgresql|sqlite" && has help.out "--mode function|check|expr")

/-- A definition that the generator rejects: its name, a part of the reason, and the dialect and mode. -/
structure Rejection where
  name : Name
  reason : String
  targets : List (Dialect × Mode) := [(.postgresql, .function), (.sqlite, .expr)]

private def sqliteOnly : List (Dialect × Mode) := [(.sqlite, .expr)]
private def postgresOnly : List (Dialect × Mode) := [(.postgresql, .function)]
private def checkOnly : List (Dialect × Mode) := [(.sqlite, .check), (.postgresql, .check)]

private def boundary (type : String) : String := s!"the type `{type}` is not a boundary type: "

private def both (name : Name) (reason : String) : Rejection := {name, reason}

def rejections : List Rejection := [
  both `float (boundary "Float" ++ "floating point"),
  both `float32 (boundary "Float32" ++ "floating point"),
  both `uint64 (boundary "UInt64" ++ "no SQL integer type holds its values"),
  both `int8 (boundary "Int8" ++ "it has no SQL type of the same range"),
  both `uint8 (boundary "UInt8"),
  both `uint16 (boundary "UInt16"),
  both `uint32 (boundary "UInt32"),
  both `word (boundary "USize" ++ "its width depends on the platform"),
  both `signedWord (boundary "ISize" ++ "its width depends on the platform"),
  both `natural (boundary "Nat" ++ "it has arbitrary precision"),
  both `integer (boundary "Int" ++ "it has arbitrary precision"),
  both `letter (boundary "Char" ++ "it has no SQL type"),
  both `vector (boundary "BitVec 8"),
  both `unit "it has no SQL value",
  both `array (boundary "Array Int32" ++ "its length is dynamic"),
  both `list (boundary "List Int32" ++ "its length is dynamic"),
  both `pair (boundary "Int32 × Int32"),
  both `closure "functions have no SQL value",
  both `effect "`IO` has side effects",
  both `naturalResult (boundary "Nat"),
  both `proposition "use `decide` for a `Bool`",
  both `enumeration "an inductive type with 2 constructors",
  both `enumerationResult "an inductive type with 2 constructors",
  both `largeEnum "101 constructors; the limit is 100",
  both `tree "it is recursive",
  both `structureResult "a result cannot be a structure",
  both `proofField "the field `small` is a proof",
  both `nestedEnumeration "an inductive type with 2 constructors",
  both `parameterized "a structure with type parameters",
  both `noFields "a structure without fields",
  both `optionOption (boundary "Option (Option Int32)" ++ "only `Bool`"),
  both `optionStructure "may be in an `Option`",
  both `optionUnit "may be in an `Option`",
  both `optionNatural "may be in an `Option`",
  both `polymorphic "polymorphic (takes the type `α`)",
  both `instanceArgument "is an instance argument",
  both `proofArgument "is a proof, which SQL cannot check",
  both `dependent "depends on another value",
  both `bitAnd "uses `Int32.land`, but bitwise operations",
  both `bitOr "uses `Int64.lor`, but bitwise operations",
  both `bitXor "uses `Int16.xor`, but bitwise operations",
  both `bitNot "uses `Int32.complement`, but bitwise operations",
  both `shiftLeft "uses `Int32.shiftLeft`, but bitwise operations",
  both `shiftRight "uses `Int32.shiftRight`, but bitwise operations",
  both `shiftNatural "uses `Nat.shiftRight`, but bitwise operations",
  both `bitUnsigned "uses `UInt32.land`, but bitwise operations",
  both `innerUInt64 "no SQL integer type holds the values of `UInt64`",
  both `innerFloat "floating point has no exact SQL translation",
  both `innerBitVec "a `BitVec` has no SQL representation",
  both `negativeLiteral "has no negative literals in SQL; match on its `toInt`",
  both `variablePower "uses `Int.pow` with an exponent that is not constant",
  both `variablePowerInt32 "uses `Int32.pow` with an exponent that is not constant",
  both `hugePower "needs an integer of more than 4096 bits",
  both `hugeConstPower "uses a power with the exponent 1025; the limit is 1024",
  both `bv100Bypass "a `BitVec` has no SQL representation",
  both `bv7Sqlite "a `BitVec` has no SQL representation",
  both `bvVariable "a `BitVec` has no SQL representation",
  both `u64Sneak "no SQL integer type holds the values of `UInt64`",
  both `uRound "no SQL integer type holds the values of `UInt64`",
  both `bitsCases "which reads the representation of `Int32`",
  both `doPanic "it may panic",
  both `doGet "uses `Option.get!`, but it may panic",
  both `doRec "because the function is `partial`",
  both `doBit "uses `Int32.land`, but bitwise operations",
  both `doFloat "floating point has no exact SQL translation",
  both `unusedNul "a string constant with the character U+0000 has no SQL value",
  both `doHelper "it may panic",
  both `doLet "uses `Int32.shiftRight`, but bitwise operations",
  both `casesAbsorb "eliminating a proposition with data fields is not supported",
  both `accAbsorb "eliminating a proposition with data fields is not supported",
  both `fixAbsorb "uses the axiom `Classical.choice`, which has no value",
  both `startsWith "pattern that is not a `String`",
  both `stringExtract "uses `String.Pos.Raw.extract`, but only comparisons",
  both `stringPosition "but only comparisons",
  both `stringGet "uses `String.Pos.Raw.get`, but only comparisons",
  both `toUpper "uses `String.toUpper`, but only comparisons",
  both `toLower "uses `String.toLower`, but only comparisons",
  both `toList "uses `String.toList`, but only comparisons",
  both `stringPush "uses `String.push`, but only comparisons",
  both `rawSubstring "but only comparisons",
  both `dynamicChar "uses `Char.ofNat`, but a `Char` has no SQL representation",
  both `numberText "the text of a number has no SQL translation",
  both `nulLiteral "a string constant with the character U+0000 has no SQL value",
  both `innerArray "but the length of the value is dynamic",
  both `panics "it may panic",
  both `hole "`Rejected.hole` depends on `sorry`",
  both `proofHole "`Rejected.proofHole` depends on `sorry`",
  both `customAxiom "depends on the axiom `Rejected.custom`",
  both `nativeAxiom "`Rejected.nativeAxiom` depends on the axiom `",
  both `chosen "uses the axiom `Classical.choice`, which has no value",
  both `undecided "uses the axiom `Classical.choice`, which has no value",
  both `callsHost "uses `Rejected.host`, but it is an `extern` function",
  both `hostDouble "uses `Rejected.hostDouble`, but it is an `extern` function",
  both `callsHidden "uses `Rejected.hidden`, which has no SQL translation",
  both `implemented "`implemented_by` replaces it in compiled code",
  both `callsImplemented "uses `Rejected.implemented`, but `implemented_by` replaces it",
  both `replaced "a `csimp` lemma replaces it in compiled code",
  both `callsReplaced "uses `Rejected.replaced`, but a `csimp` lemma replaces it",
  both `localImplemented "the lemma `Rejected.slowImplemented_eq` may replace it in compiled code as a `csimp` lemma",
  both `localExtern "the lemma `Rejected.slowExtern_eq` may replace it in compiled code as a `csimp` lemma",
  both `localPlain "a csimp lemma or compiler replacement changes `Rejected.localPlain` in compiled code",
  both `notSafe "uses `Rejected.notSafe`, but it is `unsafe`",
  both `initialized "uses `Rejected.seed`, which `IO` initializes",
  both `countdown "the recursion of `Rejected.countdown` is not bounded by constants, because the function is `partial`",
  both `structural "the recursion of `Rejected.structural.go` is not bounded by constants (1024 nested calls unfolded)",
  both `unbounded "is not bounded by constants (1024 nested calls unfolded)",
  both `longLoop "is not bounded by constants (1024 nested calls unfolded)",
  both `doubling "nodes (limit: 4096)",
  both `longLiteral "nodes (limit: 4096)",
  both `cpsExplosion "needs more than 1000000 evaluation steps",
  both `wideCube "limit",
  both `reservedSelect "the parameter `select`: \"select\" is an SQL keyword",
  both `reservedOrder "\"order\" is an SQL keyword",
  both `reservedLimit "\"limit\" is an SQL keyword",
  both `reservedTrue "\"true\" is an SQL keyword",
  both `reservedNull "\"null\" is an SQL keyword",
  both `reservedNothing "\"nothing\" is an SQL keyword",
  both `systemXmin "\"xmin\" is the name of a system column",
  both `systemRowid "\"rowid\" is the name of a system column",
  both `systemOid "\"oid\" is the name of a system column",
  both `longName "has 64 bytes; the limit is 63",
  both `unicodeName "must have only the characters",
  both `collision "the parameters `fooBar` and `foo_bar` have the same SQL name `foo_bar`",
  both `fieldCollision "the parameters `p.x` and `p_x` have the same SQL name `p_x`",
  both `anonymous "the parameter 1 has no name",
  both `unnamed "the parameter 1 has no name",
  both `select "the name of the function: \"select\" is an SQL keyword",
  both `«back\slash» "is not allowed in an SQL comment",
  both `manyParameters "has more than 100 SQL parameters",
  {both `abs "\"abs\": shadows a PostgreSQL pg_catalog built-in function" with targets := postgresOnly},
  {both `length "\"length\": shadows a PostgreSQL pg_catalog built-in function" with targets := postgresOnly},
  {both `wideMul "limit of SQLite" with targets := sqliteOnly},
  {both `checkInt32 "the check mode needs a function whose result is Bool" with targets := checkOnly},
  {both `checkOption "the check mode needs a function whose result is Bool" with targets := checkOnly}]

private def Rejection.root (r : Rejection) : Name := `Rejected ++ r.name

private def Rejection.message (r : Rejection) : String := s!"leanfran: {rejectedModule}: {r.root}: "

/-- One command for one definition, whose JSON summary goes to the standard output. -/
def testRejection (p : Paths) (r : Rejection) (dialect : Dialect) (mode : Mode) : TestM Unit := do
  let name := s!"{r.root} {dialect.name} {mode.name}"
  let index := rejections.findIdx fun other => other.name == r.name
  let absent := p.out / s!"absent-{index}-{dialect.name}.sql"
  if ← absent.pathExists then IO.FS.removeFile absent
  let run ← generate p ["--module-name", rejectedModule.toString, "--namespace", "Rejected", "--roots", r.root.toString,
    "--dialect", dialect.name, "--mode", mode.name, "--output-file", absent.toString]
  expectRun name Leanfran.Cli.Exit.content r.message run
  expectRun name Leanfran.Cli.Exit.content r.reason run
  check s!"{name}: more than one line" ((run.err.splitOn "\n").length == 2)
  check s!"{name}: wrote a file" (!(← absent.pathExists))

/-- A batch of every rejected definition with files that exist. The commands of the other jobs do not stop. -/
def testRejectedBatch (p : Paths) : TestM Unit := do
  let cases := rejections.flatMap fun r => r.targets.map (r, ·)
  let file (i : Nat) := p.out / s!"sentinel-{i}.sql"
  let jobs := cases.zipIdx.map fun ((r, dialect, mode), i) => Json.mkObj [("module", rejectedModule.toString),
    ("namespace", "Rejected"), ("roots", .arr #[r.root.toString]), ("dialect", dialect.name), ("mode", mode.name),
    ("output_file", (file i).toString)]
  let accepted := Json.mkObj [("module", rejectedModule.toString), ("namespace", "Rejected"), ("dialect", "sqlite"),
    ("roots", .arr #["Rejected.accepted"]), ("output_file", (file cases.length).toString)]
  for i in [0:cases.length + 1] do IO.FS.writeFile (file i) "sentinel"
  let path := p.out / "rejected.json"
  IO.FS.writeFile path (Json.arr (jobs ++ [accepted]).toArray).compress
  let run ← generate p ["--batch", path.toString, "--output", "text"]
  check s!"rejected batch: exit {run.code}" (run.code == Leanfran.Cli.Exit.content)
  let lines := run.err.splitOn "\n"
  check s!"rejected batch: {lines.length} lines" (lines.length == cases.length + 1)
  for (((r, dialect, mode), i), line) in cases.zipIdx.zip lines do
    let name := s!"rejected batch: {r.root} {dialect.name} {mode.name}"
    check s!"{name}: {line}" (line.startsWith r.message && has line r.reason)
    check s!"{name}: changed a file" ((← IO.FS.readFile (file i)) == "sentinel")
  check "rejected batch: the accepted definition" ((← IO.FS.readFile (file cases.length)) != "sentinel")

/-- Four workers share the rejections. -/
def testRejections (p : Paths) : TestM Unit := do
  let cases := (rejections.flatMap fun r => r.targets.map (r, ·)).toArray
  let workers ← (List.range 4).mapM fun worker => IO.asTask (prio := .dedicated) do
    let mut results : Results := {}
    for h : i in [0:cases.size] do
      if i % 4 == worker then
        let (r, dialect, mode) := cases[i]
        results := (← (testRejection p r dialect mode).run results).2
    return results
  for worker in workers do
    let results ← IO.ofExcept worker.get
    modify fun r => {passed := r.passed + results.passed, failures := r.failures ++ results.failures}

def testExitCodes (p : Paths) : TestM Unit := do
  let base := ["--module-name", operations.toString, "--namespace", "Operations"]
  let usage (name part : String) (args : List String) : TestM Unit := do
    let r ← generate p args
    expectRun name Leanfran.Cli.Exit.usage part r
    check s!"{name}: printed {r.out}" r.out.isEmpty
  let one := base ++ ["--roots", "Operations.int32Lt"]
  let two := base ++ ["--roots", "Operations.int32Lt", "Operations.int32Le"]
  usage "no dialect" "--dialect is required" one
  usage "unknown dialect" "expected '--dialect postgresql|sqlite'" (one ++ ["--dialect", "mysql"])
  usage "unknown mode" "expected '--mode function|check|expr'" (one ++ ["--dialect", "sqlite", "--mode", "view"])
  usage "SQLite function" "the dialect sqlite has no mode function" (one ++ ["--dialect", "sqlite", "--mode", "function"])
  usage "two roots of expr" "one definition, got 2 roots" (two ++ ["--dialect", "sqlite"])
  usage "two roots of check" "one definition, got 2 roots" (two ++ ["--dialect", "sqlite", "--mode", "check"])
  usage "duplicate root" "duplicate root 'Operations.int32Lt'"
    (base ++ ["--roots", "Operations.int32Lt", "Operations.int32Lt", "--dialect", "postgresql"])
  usage "no module" "--module-name is required" ["--dialect", "sqlite"]
  let jobs := p.out / "invalid.json"
  let batch (name part : String) (fields : List (String × Json)) : TestM Unit := do
    let job := Json.mkObj ([("module", Json.str operations.toString),
      ("output_file", (p.out / "invalid.sql").toString)] ++ fields)
    IO.FS.writeFile jobs (Json.arr #[job]).compress
    usage name part ["--batch", jobs.toString]
  batch "batch without dialect" "job 1: 'dialect' is required" []
  batch "batch with an unknown dialect" "expected 'dialect' postgresql|sqlite, got 'mysql'" [("dialect", "mysql")]
  batch "batch with an unknown mode" "expected 'mode' function|check|expr, got 'view'" [("dialect", "sqlite"), ("mode", "view")]
  batch "batch with another mode" "the dialect sqlite has no mode function" [("dialect", "sqlite"), ("mode", "function")]
  batch "batch with a mode that is no string" "'mode' must be a string" [("dialect", "sqlite"), ("mode", 1)]
  batch "batch with a type group" "'type_group' has no meaning for SQL" [("dialect", "postgresql"), ("type_group", "a")]
  batch "batch with an unknown key" "unknown key 'path'" [("dialect", "postgresql"), ("path", "a")]
  batch "batch with two roots" "one definition, got 2 roots" [("dialect", "sqlite"),
    ("roots", .arr #["Operations.int32Lt", "Operations.int32Le"])]
  usage "--dialect with --batch" "'--dialect' cannot be used with '--batch'" ["--batch", jobs.toString, "--dialect", "sqlite"]
  usage "--mode with --batch" "'--mode' cannot be used with '--batch'" ["--batch", jobs.toString, "--mode", "expr"]
  /- Two spellings of one path. No job writes a file. -/
  let twice := p.out / "twice.sql"
  IO.FS.writeFile twice "sentinel"
  let relative := (p.out / "missing" / ".." / "." / "twice.sql").toString
  let same (path : String) : TestM Unit := do
    let first := p.out / "first.sql"
    if ← first.pathExists then IO.FS.removeFile first
    let job (root out : String) := Json.mkObj [("module", Json.str operations.toString), ("dialect", "sqlite"),
      ("roots", .arr #[.str root]), ("output_file", out)]
    IO.FS.writeFile jobs (Json.arr #[job "Operations.int32Le" first.toString, job "Operations.int32Lt" twice.toString,
      job "Operations.int32Eq" path]).compress
    usage s!"batch with one file for two jobs: {path}" "jobs 2 and 3 write the same output_file" ["--batch", jobs.toString]
    check s!"{path}: changed a file" ((← IO.FS.readFile twice) == "sentinel" && !(← first.pathExists))
  same twice.toString
  same relative
  same (p.out / "." / "twice.sql").toString
  check "an invalid command wrote a file" (!(← (p.out / "invalid.sql").pathExists))
  let content (name part : String) (args : List String) : TestM Unit := do
    expectRun name Leanfran.Cli.Exit.content part (← generate p args)
  content "several definitions for expr" "select one with --roots, or several with --batch" (base ++ ["--dialect", "sqlite"])
  content "candidates" "Operations.int32Lt, " (base ++ ["--dialect", "sqlite", "--mode", "check"])
  content "no definitions" "the module has no public definitions"
    ["--module-name", "LeanSqlTest", "--dialect", "postgresql"]
  content "unknown definition" "Operations.missing: unknown definition"
    (base ++ ["--dialect", "sqlite", "--roots", "Operations.missing"])
  content "unknown module" "no .olean for Missing" ["--module-name", "Missing", "--dialect", "sqlite"]
  /- One rejected root stops a file with accepted roots, and every rejected root has a message. -/
  let sentinel := p.out / "sentinel.sql"
  IO.FS.writeFile sentinel "sentinel"
  let r ← generate p ["--module-name", rejectedModule.toString, "--dialect", "postgresql", "--output-file",
    sentinel.toString, "--roots", "Rejected.accepted", "Rejected.float", "Rejected.toUpper"]
  expectRun "mixed roots" Leanfran.Cli.Exit.content "Rejected.float: " r
  expectRun "mixed roots" Leanfran.Cli.Exit.content "Rejected.toUpper: " r
  check "mixed roots: changed a file" ((← IO.FS.readFile sentinel) == "sentinel")

/-- Compiles a module of the tests without its C code, and returns the command that generates from one definition. -/
def compileModule (p : Paths) (mod : Name) (source : String) : TestM (String → IO Run) := do
  let dir := p.out / "modules" / mod.toString
  let file := modToFilePath dir mod "lean"
  if let some parent := file.parent then IO.FS.createDirAll parent
  IO.FS.writeFile file source
  let args := #["-o", (file.withExtension "olean").toString, file.toString]
  let r ← IO.Process.output {cmd := (p.sysroot / "bin" / "lean").toString, args, env := #[("LEAN_PATH", none)]}
  check s!"{mod}: {r.stdout}{r.stderr}" (r.exitCode == 0)
  return fun definition => cli ["module", "generate", "--module-name", mod.toString,
    "--dialect", "postgresql", "--roots", definition, "--search-path", dir.toString] p.sysroot

/-- Functions with a definition where the compiler puts the code of a recursive one. They are not in `Rejected.lean`,
because Lean does not finish the C code of such a module. -/
def testTwins (p : Paths) : TestM Unit := do
  let run ← compileModule p `Twins "
def twin (x : Int32) : Int32 := x + 1
unsafe def twin._unsafe_rec (x : Int32) : Int32 := x + 2
def callsTwin (x : Int32) : Int32 := twin x
def unusedTwin (x : Int32) : Int32 := (x, twin x).1
def safeTwin (x : Int32) : Int32 := x + 1
def safeTwin._unsafe_rec (x : Int32) : Int32 := x + 2
def partialTwin (x : Int32) : Int32 := x + 1
partial def partialTwin._unsafe_rec (x : Int32) : Int32 := partialTwin._unsafe_rec x
def power : Nat → Int32 → Int32
  | 0, _ => 1
  | n + 1, x => power n x * x
def cube (x : Int32) : Int32 := power 3 x
"
  for name in ["twin", "callsTwin", "unusedTwin", "safeTwin", "partialTwin"] do
    expectRun name Leanfran.Cli.Exit.content "uses a hand-written _unsafe_rec definition" (← run name)
  expectRun "cube" 0 "" (← run "cube")

/-- A module of a package can have the root of a module of Lean, and its definitions are still the user's. -/
def testLibraryNames (p : Paths) : TestM Unit := do
  let source := "
structure Pair where
  (a b : Int32)
def implementation (x : Int32) : Int32 := x + 2
@[implemented_by implementation] def implemented (x : Int32) : Int32 := x + 1
@[extern \"host_double\"] def host (x : Int32) : Int32 := x + x
def replaced (x : Int32) : Int32 := x
def replacement (x : Int32) : Int32 := x
@[csimp] theorem replaced_eq : @replaced = @replacement := rfl
def callsReplaced (x : Int32) : Int32 := replaced x
unsafe def notSafe (x : Int32) : Int32 := unsafeCast x
@[implemented_by Int32.sub] def otherAdd (a b : Int32) : Int32 := Int32.add a b
@[local csimp] theorem add_eq : @Int32.add = @otherAdd := rfl
def callsAdd (a b : Int32) : Int32 := Int32.add a b
def pair (p : Pair) : Bool := p.a < p.b
"
  for mod in [`Std.UserBypass, `Lean.Evil] do
    let run ← compileModule p mod source
    for (definition, reason) in [("implemented", "`implemented_by` replaces it"), ("host", "it is an `extern` function"),
        ("replaced", "a `csimp` lemma replaces it"), ("callsReplaced", "a `csimp` lemma replaces it"),
        ("notSafe", "it is `unsafe`"), ("callsAdd", "uses `Int32.add`, but the lemma `add_eq` may replace it")] do
      expectRun s!"{mod}: {definition}" Leanfran.Cli.Exit.content reason (← run definition)
    expectRun s!"{mod}: pair" 0 "" (← run "pair")

/-- Runs every suite and returns the number of failures. -/
unsafe def runAll : IO Nat := do
  enableInitializersExecution
  let p ← paths
  IO.FS.createDirAll p.out
  let env ← match ← Leanfran.Module.importAll #[p.lib] #[operations, rejectedModule, `Lean] with
    | .ok env => pure env
    | .error module => throw (IO.userError s!"{module} is not built")
  let library ← runCore env Domain.library
  let suites : List (String × TestM Unit) := [
    ("primitives", testPrimitives env),
    ("coverage", testCoverage env (rejections.map (·.name))),
    ("definitions", for e in entries do testEntry env library e),
    ("depth", testDepth env library),
    ("steps", testSteps env library),
    ("random inputs", testRandom),
    ("output", testOutput p),
    ("names of the library", testLibraryNames p),
    ("recursive code", testTwins p),
    ("exit codes", testExitCodes p),
    ("rejected definitions", testRejections p),
    ("rejected batch", testRejectedBatch p)]
  let mut failed := 0
  for (name, suite) in suites do
    let start ← IO.monoMsNow
    let (_, results) ← suite.run {}
    IO.println s!"{name}: {results.passed} passed, {results.failures.size} failed ({(← IO.monoMsNow) - start} ms)"
    (← IO.getStdout).flush
    for failure in results.failures.extract 0 40 do IO.eprintln s!"  FAIL {failure}"
    failed := failed + results.failures.size
  return failed

end LeanSqlTest.EndToEnd
