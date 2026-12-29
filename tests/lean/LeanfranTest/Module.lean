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
def batchText := (toJson #[summary, .failure `B 254 "failed"]).compress

#guard (checkSummaries #[`A, `B] 254 batchText).toOption.isSome
#guard (checkSummaries #[`A, `B] 0 batchText).toOption.isNone
#guard (checkSummaries #[`B, `A] 254 batchText).toOption.isNone
#guard (checkSummaries #[`A] 254 batchText).toOption.isNone
#guard (checkSummaries #[`A] 0 "[").toOption.isNone
#guard (checkSummaries #[`A] 0 (toJson #[Summary.failure `A 0 "failed"]).compress).toOption.isNone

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

    write #[job `Init.Prelude "same", job `Init.Core "./same"]
    let (code, out, _) ← execute ["--batch", batch.toString]
    expect "duplicate output file" (code, out, ← (dir / "same").pathExists) (252, "", false)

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
