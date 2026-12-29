import Leanfran.Generate
import LeanfranTest.RootFixture
import Lean.AddDecl
import Leanfran.Module
import Leanfran.Names

open Lean System Leanfran Leanfran.Module

namespace LeanfranTest.Module

def toy : Language Nat := {
  lang := "toy"
  summary := "Generate toy code."
  shape := {outputDir := true}
  pathOption? := some {name := "--toy-path", metavar := "<path>", description := "The path."}
  target := "<toy>"
  jobOptions := #[{name := "--level", metavar := "<n>", description := "The level."}]
  runOptions := #[{name := "--shout", arity := .flag, description := "Shout."}]
  keys := #["level"]
  read := fun _ fields => return (← fields.nat? "level").getD 0
  parse := fun parsed => match parsed.get? "--level" with
    | some text => match text.toNat? with
      | some n => pure n
      | none => throw s!"expected '--level <n>', got '--level {text}'"
    | none => pure 0
  check := fun job => do
    if job.typeGroup?.isSome && job.path?.isNone then throw "'type_group' requires 'path'"
  loadExts := fun _ => false
  emit := fun parsed => do
    let seen ← IO.mkRef 0
    return fun job => do
      let n ← seen.modifyGet fun n => (n, n + 1)
      if job.data == 9 then return .failure job.module 254 "level 9"
      if job.data == 8 then throwError "level 8"
      let env ← getEnv
      if env.contains `LeanfranTest.added then throwError "the environment of another job"
      addDecl <| .defnDecl {
        name := `LeanfranTest.added, levelParams := [], type := mkConst ``Nat, value := mkNatLit 0
        hints := .opaque, safety := .safe }
      let text := s!"{job.module} {n}\n"
      let files ← match job.output? with
        | some (.dir dir) => do
          IO.FS.createDirAll dir
          IO.FS.writeFile (dir / "toy.txt") text
          pure #[(dir / "toy.txt").toString]
        | _ => job.write text
      return {
        module := job.module.toString, files
        functions := job.roots.map fun root => {lean := root.toString, name := s!"toy_{componentString root}"}
        externs := if parsed.flag "--shout" then #["LOUD"] else #[]
        skipped := if job.data == 1 then #[{name := "x", reason := "level 1"}] else #[]
        data := Json.mkObj [("order", toJson n)] } }

def jobs (text : String) : Except String (Array (Job Nat)) :=
  Json.parse text >>= readJobs toy.shape toy.keys (toy.read {}) toy.check

def failure (text : String) : String :=
  match jobs text with
  | .error message => message
  | .ok _ => ""

def failures (shape : Shape) (text : String) : String :=
  match Json.parse text >>= readJobs shape #[] (fun _ => pure ()) (fun _ => pure ()) with
  | .error message => message
  | .ok _ => ""

def full : String := "[{\"module\": \"A.B\", \"roots\": [\"A.B.f\", \"A.B.g\"], \"namespace\": \"A\", \"output_dir\": \"out\",
  \"path\": \"p\", \"type_group\": \"1\", \"level\": 3,
  \"type_modules\": [{\"namespace\": \"C\", \"target\": \"c\"}, {\"namespace\": \"C.D\", \"target\": \"d\"}]}]"

def fullJob : Common := {
  module := `A.B, roots := #[`A.B.f, `A.B.g], namespace? := some `A, output? := some (.dir "out")
  path? := some "p", typeGroup? := some "1"
  typeModules := #[{ns := `C.D, target := "d"}, {ns := `C, target := "c"}] }

#guard ((jobs full).toOption.getD #[]).map (·.toCommon) == #[fullJob]
#guard ((jobs full).toOption.getD #[]).map (·.data) == #[3]
#guard ((jobs (Json.arr #[fullJob.json [("level", toJson 5)]]).compress).toOption.getD #[]).map (·.toCommon) == #[fullJob]
#guard failures {namespaces := false} "[{\"module\": \"A\", \"output_file\": \"a\", \"namespace\": \"A\"}]" ==
  "job 1: unknown key 'namespace'"
#guard failures {path := false} "[{\"module\": \"A\", \"output_file\": \"a\", \"path\": \"p\"}]" ==
  "job 1: unknown key 'path'"
#guard ((jobs "[{\"module\": \"A\", \"output_file\": \"a\"}]").toOption.getD #[]).map (·.toCommon) ==
  #[{module := `A, output? := some (.file "a")}]
#guard ({module := `A, output? := some (.file "a")} : Common).json.compress ==
  "{\"module\":\"A\",\"output_file\":\"a\"}"

#guard failure "{}" == "expected an array of jobs"
#guard failure "[]" == "expected at least one job"
#guard failure "[1]" == "job 1: expected an object"
#guard failure "[{\"output_file\": \"a\"}]" == "job 1: 'module' is required"
#guard failure "[{\"module\": \"A\", \"output_file\": \"a\"}, {\"module\": \"B\", \"output_fil\": \"b\"}]" ==
  "job 2: unknown key 'output_fil'"
#guard failure "[{\"module\": 1, \"output_file\": \"a\"}]" == "job 1: 'module' must be a string"
#guard failure "[{\"module\": \"\", \"output_file\": \"a\"}]" == "job 1: 'module' is empty"
#guard failure "[{\"module\": \"1-\", \"output_file\": \"a\"}]" == "job 1: 'module': '1-' is not a Lean name"
#guard failure "[{\"module\": \"A\", \"output_file\": \"a\", \"roots\": \"f\"}]" ==
  "job 1: 'roots' must be an array of strings"
#guard failure "[{\"module\": \"A\", \"output_file\": \"a\", \"roots\": [1]}]" ==
  "job 1: 'roots' must be an array of strings"
#guard failure "[{\"module\": \"A\", \"output_file\": null}]" == "job 1: 'output_file' must be a string"
#guard failure "[{\"module\": \"A\", \"output_file\": \"a\", \"type_group\": 1}]" ==
  "job 1: 'type_group' must be a string"
#guard failure "[{\"module\": \"A\", \"output_file\": \"a\", \"path\": \"\"}]" == "job 1: 'path' is empty"
#guard failure "[{\"module\": \"A\", \"output_file\": \"a\", \"type_group\": \"1\"}]" ==
  "job 1: 'type_group' requires 'path'"
#guard failure "[{\"module\": \"A\", \"output_file\": \"a\", \"level\": -1}]" ==
  "job 1: 'level' must be a natural number"
#guard failure "[{\"module\": \"A\"}]" == "job 1: expected exactly one of 'output_file' and 'output_dir'"
#guard failure "[{\"module\": \"A\", \"output_file\": \"a\", \"output_dir\": \"b\"}]" ==
  "job 1: expected exactly one of 'output_file' and 'output_dir'"
#guard failure "[{\"module\": \"A\", \"output_file\": \"a\", \"type_modules\": [\"C=c\"]}]" ==
  "job 1: 'type_modules' must be an array of objects"
#guard failure "[{\"module\": \"A\", \"output_file\": \"a\", \"type_modules\": [{\"namespace\": \"C\", \"module\": \"c\"}]}]" ==
  "job 1: 'type_modules': unknown key 'module'"
#guard failure "[{\"module\": \"A\", \"output_file\": \"a\", \"type_modules\": [{\"namespace\": \"C\"}]}]" ==
  "job 1: 'type_modules': 'target' is required"
#guard failure "[{\"module\": \"A\", \"output_file\": \"a\", \"type_modules\":
    [{\"namespace\": \"C\", \"target\": \"c\"}, {\"namespace\": \"C\", \"target\": \"d\"}]}]" ==
  "job 1: 'type_modules': namespace 'C' is listed twice"
#guard failures {} "[{\"module\": \"A\"}]" == "job 1: 'output_file' is required"
#guard failures {outputFile := false, outputDir := true} "[{\"module\": \"A\"}]" == "job 1: 'output_dir' is required"
#guard failures {} "[{\"module\": \"A\", \"output_dir\": \"a\"}]" == "job 1: unknown key 'output_dir'"
#guard failures {typeModules := false} "[{\"module\": \"A\", \"output_file\": \"a\", \"type_modules\": []}]" ==
  "job 1: unknown key 'type_modules'"

def index : Name → Option Nat
  | `A => some 4
  | `B => some 2
  | `C => some 7
  | _ => none

def group (module : Name) (typeGroup? : Option String) : Common := {module, typeGroup?}

#guard order index #[group `C none, group `A none, group `B none] == #[0, 1, 2]
#guard order index #[group `C "1", group `A "1", group `B "1"] == #[2, 1, 0]
#guard order index #[group `C "1", group `A "2", group `A none, group `B "1"] == #[2, 3, 1, 0]
#guard order index #[group `A "1", group `A "2"] == #[0, 1]
#guard order index #[] == #[]

def toyCommand : Cli.Command := Leanfran.Module.command toy

def parsed (args : List String) : Cli.Parsed := (Cli.parse toyCommand args).toOption.getD {}

def optionFailure (args : List String) : String :=
  match Cli.parse toyCommand args with
  | .error message => message
  | .ok parsed => match optionJob toy parsed with
    | .error message => message
    | .ok _ => ""

def optionCommon (args : List String) : Option Common :=
  (optionJob toy (parsed args)).toOption.map (·.toCommon)

#guard optionFailure [] == "--module-name is required"
#guard optionFailure ["--module-name", "1-"] == "'--module-name': '1-' is not a Lean name"
#guard optionFailure ["--module-name", "A", "--output-file", "a", "--output-dir", "b"] ==
  "'--output-dir' cannot be used with '--output-file'"
#guard optionFailure ["--module-name", "A", "--type-module", "C"] ==
  "expected '--type-module <Name>=<target>', got '--type-module C'"
#guard optionFailure ["--module-name", "A", "--type-module", "C=c", "C=d"] ==
  "'--type-module': namespace 'C' is listed twice"
#guard optionFailure ["--module-name", "A", "--level", "x"] == "expected '--level <n>', got '--level x'"
#guard optionFailure ["--module-name", "A", "--output", "xml"] == "expected '--output json|text', got '--output xml'"
#guard optionCommon ["--module-name", "A"] == some {module := `A}
#guard optionCommon ["--module-name", "A.B", "--roots", "A.B.f", "A.B.g", "--namespace", "A", "--output-dir", "out",
  "--toy-path", "p", "--type-module", "C=c", "C.D=d"] == some {fullJob with typeGroup? := none}

#guard batchConflict? toy (parsed ["--batch", "b", "--search-path", "s", "--import", "I", "--shout"]) == none
#guard batchConflict? toy (parsed ["--batch", "b", "--roots", "f"]) == some "--roots"
#guard batchConflict? toy (parsed ["--batch", "b", "--level", "1"]) == some "--level"

def summary : Summary := {
  module := "A", files := #["a"], functions := #[{lean := "A.f", name := "f"}], externs := #["e"]
  skipped := #[{name := "A.g", reason := "why"}], data := Json.mkObj [("k", 1)] }

#guard (toJson summary).compress ==
  "{\"data\":{\"k\":1},\"externs\":[\"e\"],\"files\":[\"a\"],\"functions\":[{\"lean\":\"A.f\",\"name\":\"f\"}]," ++
  "\"module\":\"A\",\"skipped\":[{\"name\":\"A.g\",\"reason\":\"why\"}]}"
#guard (toJson (Summary.failure `A 254 "no")).compress ==
  "{\"data\":{},\"error\":{\"code\":254,\"message\":\"no\"},\"externs\":[],\"files\":[],\"functions\":[]," ++
  "\"module\":\"A\",\"skipped\":[]}"
#guard ((readSummaries (toJson #[summary, .failure `B 255 "no"]).compress).toOption.map (toJson ·)) ==
  some (toJson #[summary, .failure `B 255 "no"])
#guard (readSummaries "[{\"module\": \"A\"}]").toOption.isNone
#guard (readSummaries "[{\"module\": \"A\", \"functions\": 1, \"files\": [], \"externs\": [], \"skipped\": [], \"data\": {}}]").toOption.isNone
#guard (readSummaries "{}").toOption.isNone
#guard (readSummaries "").toOption.isNone
#guard summary.text (some "out/a") == "A: 1 functions, 1 externs, 1 skipped -> out/a"
#guard summary.text none == "A: 1 functions, 1 externs, 1 skipped"
#guard exitCode #[] == 0
#guard exitCode #[summary] == 0
#guard exitCode #[.failure `A 254 "", summary, .failure `B 255 "", .failure `C 252 ""] == 255

def execute (args : List String) : IO (UInt32 × String × String) := do
  let out ← IO.mkRef {}
  let err ← IO.mkRef {}
  let code ← IO.withStdout (.ofBuffer out) <| IO.withStderr (.ofBuffer err) <|
    Cli.runCommand toy.place toyCommand args
  return (code, String.fromUTF8! (← out.get).data, String.fromUTF8! (← err.get).data)

def expect [BEq α] [Repr α] (what : String) (found expected : α) : IO Unit := do
  unless found == expected do
    throw (IO.userError s!"{what}: expected {repr expected}, found {repr found}")

#eval show IO Unit from do
  let searchPath ← searchPathRef.get
  IO.FS.withTempDir fun dir => do
    let batch := dir / "batch.json"
    let write (jobs : Array Json) : IO Unit := IO.FS.writeFile batch (Json.arr jobs).compress
    let job (module : Name) (file : String) (level := 0) (typeGroup? : Option String := none) : Json :=
      ({module, output? := some (.file (dir / file)), path? := some "p", typeGroup?} : Common).json [("level", toJson level)]
    let summaries (text : String) : IO (Array Summary) := IO.ofExcept (readSummaries text)

    write #[job `Init.Data.List.Basic "list/a" 0 "1", job `Init.Prelude "prelude" 0 "1", job `Init.Core "core"]
    let (code, out, err) ← execute ["--batch", batch.toString, "--shout"]
    expect "batch code" (code, err) (0, "")
    let found ← summaries out
    expect "batch modules" (found.map (·.module)) #["Init.Data.List.Basic", "Init.Prelude", "Init.Core"]
    expect "batch order" (found.map (·.data.compress)) #["{\"order\":2}", "{\"order\":1}", "{\"order\":0}"]
    expect "batch files" (found.map (·.files)) #[#[s!"{dir / "list/a"}"], #[s!"{dir / "prelude"}"], #[s!"{dir / "core"}"]]
    expect "batch externs" (found.map (·.externs)) #[#["LOUD"], #["LOUD"], #["LOUD"]]
    expect "batch output" (← IO.FS.readFile (dir / "list/a")) "Init.Data.List.Basic 2\n"

    write #[job `Init.Prelude "dup", job `Init.Core "./dup"]
    expect "duplicate output" (← execute ["--batch", batch.toString]).1 252
    expect "no duplicate writes" (← (dir / "dup").pathExists) false

    write #[job `Init.Prelude "a" 9, job `Init.Prelude "b" 1, job `Init.Prelude "c" 8]
    let (code, out, err) ← execute ["--batch", batch.toString]
    expect "failed code" (code, err) (255, "")
    let found ← summaries out
    expect "failed jobs" (found.map (·.code)) #[254, 0, 255]
    let (code, out, err) ← execute ["--batch", batch.toString, "--output", "text"]
    expect "text" (code, out, err) (255, s!"Init.Prelude: 0 functions, 0 externs, 1 skipped -> {dir / "b"}\n",
      "leanfran: Init.Prelude: level 9\nleanfran: skipped x: level 1\nleanfran: Init.Prelude: level 8\n")

    let (code, out, err) ← execute ["--module-name", "Init.Prelude", "--roots", "Nat.add"]
    expect "standard output" (code, out) (0, "Init.Prelude 0\n")
    let found ← summaries err
    expect "standard output summary" (found.map (·.functions.map (·.name))) #[#["toy_add"]]
    expect "standard output files" (found.map (·.files)) #[#[]]
    let (code, out, err) ← execute ["--module-name", "Init.Prelude", "--output-dir", (dir / "d").toString, "--output", "text"]
    expect "output dir" (code, out, err) (0, s!"Init.Prelude: 0 functions, 0 externs, 0 skipped -> {dir / "d"}\n", "")

    let (code, out, err) ← execute ["--module-name", "Init.Missing"]
    expect "missing module" (code, out, err) (254, "", "leanfran: no .olean for Init.Missing in the search path\n")
    let (code, out, err) ← execute ["--module-name", "Init.Prelude", "--import", "Init.Missing"]
    expect "missing import" (code, out, err) (254, "", "leanfran: no .olean for Init.Missing in the search path\n")
    write #[job `Init.Prelude "a", Json.mkObj [("module", "Init.Core"), ("output_file", "a"), ("rooots", Json.arr #[])]]
    let (code, out, err) ← execute ["--batch", batch.toString]
    expect "unknown key" (code, out, err) (252, "", s!"leanfran: {batch}: job 2: unknown key 'rooots'\n")
    let (code, out, _) ← execute ["--batch", (dir / "none.json").toString]
    expect "missing batch file" (code, out) (254, "")
    let (code, out, err) ← execute ["--batch", batch.toString, "--level", "1"]
    expect "batch and job option" (code, out, err)
      (252, "", "leanfran: '--level' cannot be used with '--batch'\nleanfran: see 'leanfran --lang toy module generate --help'\n")
    let (code, out, err) ← execute []
    expect "no module" (code, out, err)
      (252, "", "leanfran: --module-name is required\nleanfran: see 'leanfran --lang toy module generate --help'\n")
  searchPathRef.set searchPath


#guard (matchSummaries #[`A] "{").toOption.isNone
#guard (matchSummaries #[`A] "[]").toOption.isNone
#guard (matchSummaries #[`B, `A] (toJson #[summary, .failure `B 254 "bad"]).compress).toOption.isNone
#guard !succeeded #[summary, .failure `B 254 "bad"]
#guard succeeded #[summary]

private def mockBatch (dir : FilePath) (index : Nat) (lang : String) (rejectSkipped := false) :
    Generate.Batch :=
  let backend := { Generate.fileBackend toy ".txt" with
    lang
    afterBatch := fun e _ => IO.FS.writeFile (e.outDir / "index") ("# " ++ (Header.mk lang "1" none).text) }
  let entry : Generate.Entry := {
    index, ref := .missing, pathRef := .missing, lakeDir := dir, outDir := dir / lang, path := ""
    modules := #[], bind := #[], rejectSkipped }
  { backend, pkg := {searchPath := #[], sysroot := "", built := #[]}
    tables := #[(entry, #[{name := `A, output := "a", bind := #[]}])] }

private def mockChild (row : Summary) : Generate.Child := fun batch _ inputs => do
  let some input := inputs[0]? | throw (IO.userError "missing job")
  let path ← IO.ofExcept (input.getObjValAs? String "output_file")
  IO.FS.writeFile path ("# " ++ (Header.mk batch.backend.lang "1" none).text ++ "\n")
  if batch.backend.lang == "python" then
    IO.FS.writeFile ((FilePath.mk path).parent.getD "." / "py.typed") ""
  return { exitCode := 0, stderr := "", stdout := (toJson #[{row with files := #[path]}]).compress }

#eval show IO Unit from IO.FS.withTempDir fun dir => do
  let a := mockBatch dir 1 "python"
  let b := mockBatch dir 2 "toy"
  let child := mockChild summary
  let invoke (bs := #[b, a]) (only : Array String := #[]) (check := false) (prune := false)
      (emit := child) : IO (UInt32 × String × String) := do
    let out ← IO.mkRef {}
    let err ← IO.mkRef {}
    let code ← IO.withStdout (.ofBuffer out) <| IO.withStderr (.ofBuffer err) <|
      Generate.executeBatches bs emit only 2 check prune true
    return (code, String.fromUTF8! (← out.get).data, String.fromUTF8! (← err.get).data)
  let file := dir / "python/a.txt"
  let marker := dir / "python/py.typed"
  let indexFile := dir / "python/index"
  let (code, _, err) ← invoke (check := true)
  expect "missing" (code, err.contains s!"missing {file}", ← (dir / "python").pathExists) (1, true, false)
  expect "unknown" (← invoke (only := #["bad"])).1 252
  expect "invalid response" (← invoke (emit := fun _ _ _ => pure {
    exitCode := 0, stdout := "[]", stderr := "" })).1 255
  expect "error summary" (← invoke (emit := mockChild (.failure `A 254 "bad"))).1 254
  expect "no index" (← indexFile.pathExists) false
  let (code, _, err) ← invoke #[mockBatch dir 1 "python" true]
  expect "strict skips" (code, err.contains "why", ← file.pathExists) (254, true, false)
  expect "only" (← invoke (only := #["python"])).1 0
  expect "unselected" (← (dir / "toy").pathExists) false
  expect "index" (← indexFile.pathExists) true
  let before := (← file.metadata).modified
  IO.FS.writeFile marker "partial"
  IO.sleep 20
  let (code, out, _) ← invoke
  let rows ← IO.ofExcept (Json.parse out >>= Json.getArr?)
  expect "aggregate" (code, rows.map fun (j : Json) => (j.getObjValAs? String "lang").toOption) (0, #[some "python", some "toy"])
  expect "paths" (out.contains file.toString && out.contains "\"table\":1") true
  expect "mtime" (← file.metadata).modified before
  expect "marker" (← IO.FS.readFile marker) "partial"
  expect "clean" (← invoke (check := true)).1 0
  let old := dir / "python/old"
  IO.FS.writeFile old (← IO.FS.readFile file)
  IO.FS.writeFile file "mine"
  let (code, _, err) ← invoke (check := true)
  expect "drift" (code, err.contains s!"changed {file}", err.contains s!"orphan {old}") (1, true, true)
  expect "ownership" (← invoke (prune := true)).1 254
  expect "protected" (← IO.FS.readFile file, ← old.pathExists) ("mine", true)
  let manual := dir / "python/manual"
  IO.FS.writeFile manual "mine"
  IO.FS.writeFile file ((← IO.FS.readFile old) ++ "stale")
  expect "prune" (← invoke (prune := true)).1 0
  expect "orphans" (← old.pathExists, ← manual.pathExists) (false, true)
  let some (entry, ms) := a.tables[0]? | throw (IO.userError "missing entry")
  let nestedEntry : Generate.Entry := {entry with outDir := file, index := 2}
  let nested : Generate.Batch := { a with tables := #[(nestedEntry, ms)] }
  for bs in [#[a, nested], #[nested, a]] do
    expect "ancestor" ((Generate.validateOutputs bs).run default).toOption.isNone true
  let upper : Generate.Entry := {entry with outDir := dir / "PYTHON", index := 2}
  let sensitive : Generate.Batch := {a with backend := {a.backend with caseInsensitiveOutput := false}}
  let other : Generate.Batch := {sensitive with tables := #[(upper, ms)]}
  for bs in [#[a, other], #[other, a]] do
    expect "mixed case policy" ((Generate.validateOutputs bs).run default).toOption.isNone true
  expect "case sensitive" ((Generate.validateOutputs #[sensitive, other]).run default).toOption.isSome true
  let shared := dir / "python/foreign"
  IO.FS.writeFile shared (← IO.FS.readFile (dir / "toy/a.txt"))
  let dynamo := dir / "python/old.json"
  IO.FS.writeFile dynamo "{\"format\":\"leanfran.dynamodb.v1\"}"
  expect "limited prune" (← invoke (only := #["python"]) (prune := true)).1 0
  expect "other languages" (← shared.pathExists, ← dynamo.pathExists) (true, true)
  expect "full prune" (← invoke (prune := true)).1 0
  expect "owned files" (← shared.pathExists, ← dynamo.pathExists) (false, false)
  let config := dir / "leanfran.toml"
  IO.FS.writeFile config "[[generate]]\nlang = \"python\"\nlake-dir = \".\"\noutput-dir = \"out\"\nmodules = [\"A\"]\nroots = [\"A.x\"]\nskipped = \"error\"\n"
  let .ok (_, tables) ← Generate.readConfig #[a.backend] dir | throw (IO.userError "config")
  IO.FS.writeFile config ((← IO.FS.readFile config).replace "\"error\"" "\"ignore\"")
  expect "invalid skipped" (← Generate.readConfig #[a.backend] dir).toOption.isNone true
  expect "config" (tables.map fun (t : Generate.Table) => (t.entry.rejectSkipped, t.entry.roots)) #[(true, #[`A.x])]

end LeanfranTest.Module

#eval show CoreM Unit from do
  let env ← getEnv
  let mod := `LeanfranTest.RootFixture
  let some idx := env.getModuleIdx? mod | throwError "missing fixture"
  let registered := Leanfran.Module.instanceNames env #[idx.toNat]
  let roots := Leanfran.Module.defaultRoots env mod
  let all := Leanfran.Module.defaultRoots env mod true registered.contains
  unless roots.contains `RootFixture.read && roots.contains `RootFixture.count &&
      roots == Leanfran.Module.defaultRoots env mod false registered.contains &&
      roots.all (fun n => !isPrivateName n && !isAuxRecursor env n) &&
      registered.contains `RootFixture.ticketDefault &&
      all.all (fun n => !Name.isPrefixOf `RootFixture.ticketDefault n) &&
      all.any (fun n => privateToUserName n == `RootFixture.hidden) do
    throwError "unexpected public roots {roots} or private roots {all}"
