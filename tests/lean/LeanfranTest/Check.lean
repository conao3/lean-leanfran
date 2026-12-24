import Leanfran.Check
import LeanfranTest.Check.Proofs
import LeanfranTest.Check.Replaced
import LeanfranTest.Check.Theorems
import LeanfranTest.Check.Values

open Lean Meta Leanfran Leanfran.Check
open Leanfran.Embed (Status LockObligation LockFunction LockInputs LockSection)

namespace LeanfranTest.Check

def policy : Policy := {library := #[`LeanfranTest.Check.Library], models := #[`LeanfranTest.Check.Model]}

def expected : Array (String × String × Status) := #[
  ("double", "refines", .proved), ("double", "even", .proved), ("double", "even.u32", .proved),
  ("double", "unfolded", .proved), ("total", "refines", .proved), ("minus", "refines", .proved),
  ("double", "unproved", .sorry), ("double", "assumed", .axioms), ("double", "native", .axioms),
  ("double", "pending", .missing), ("double", "absent", .unextracted), ("absent", "refines", .unextracted), ("times", "refines", .unextracted),
  ("double", "other", .mismatch), ("double", "unsound", .failed), ("double", "calls", .failed)]

def refOf (model label : String) : ObligationRef := {model := .str `LeanfranTest.Check.Model model, label}

def refs : Array ObligationRef := expected.map fun (model, label, _) => refOf model label

def judgeWith (policy : Policy) (refs : Array ObligationRef) : MetaM (Array LockObligation) := do
  let judge ← Judge.new policy (← findSysroot) (← getEnv)
  return (← refs.mapM (checkObligation judge)).map (·.obligation)

def expect [BEq α] [Repr α] (what : String) (found expected : α) : MetaM Unit := do
  unless found == expected do throwError "{what}: expected {repr expected}, found {repr found}"

def contains (text part : String) : Bool := (text.splitOn part).length > 1

run_meta do
  let found ← judgeWith policy refs
  for (o, model, label, status) in found.zip expected do
    expect s!"{model}.{label}" (o.label, o.status) (label, status)
  let find := fun (model label : String) => (found.zip expected).findSome? fun (o, m, l, _) =>
    if m == model && l == label then some o else none
  let some refines := find "double" "refines" | unreachable!
  expect "file" (refines.file, refines.axioms) ("LeanfranTest/Check/Proofs.lean", #[])
  unless refines.line > 0 do throwError "no line"
  let some assumed := find "double" "assumed" | unreachable!
  expect "axioms" assumed.axioms #["LeanfranTest.Check.Model.assumption"]
  let some other := find "double" "other" | unreachable!
  expect "mismatch" other.detail "LeanfranTest.Check.Model.double.proof.other : True"
  let some calls := find "double" "calls" | unreachable!
  unless contains calls.detail "while replaying declaration 'LeanfranTest.Check.Model.unchecked'" do
    throwError "kernel: {calls.detail}"
  let some times := find "times" "refines" | unreachable!
  unless contains times.detail "from LeanfranTest.Check.Block on standard types" do throwError "instance: {times.detail}"

run_meta do
  let status := fun (policy : Policy) (model label : String) => do
    return (← judgeWith policy #[refOf model label]).map (·.status)
  expect "without replay" (← status {policy with replay := false} "double" "unsound") #[.proved]
  expect "without instances" (← status {policy with instances := false} "times" "refines") #[.proved]
  expect "without the library" (← status {policy with library := #[]} "minus" "refines") #[.unextracted]
  expect "without the models" (← status {policy with models := #[]} "times" "refines") #[.proved]

run_meta do
  let spec := fun (name : String) => Name.str `LeanfranTest.Check.Specs name
  let ref := fun (model : String) (specs : List String) =>
    ({model := .str `LeanfranTest.Check.Replaced model, label := "refines", specs := (specs.map spec).toArray} : ObligationRef)
  let found := fun (model : String) => do
    return (replaceable (← getEnv) #[ref "own" ["sumTo"], ref model ["free"]]).map (·.map fun (s, m) =>
      (s.replacePrefix `LeanfranTest.Check.Specs .anonymous, m))
  let free := (`free, `LeanfranTest.Check.Specs)
  for model in ["own", "proof", "recursive"] do
    expect model (← found model) #[#[(`sumTo, `LeanfranTest.Check.Specs)], #[free]]
  for model in ["calls", "through", "loops", "implemented", "csimped", "opaqued", "proves", "absent"] do
    expect model (← found model) #[#[(`sumTo, `LeanfranTest.Check.Specs)], #[]]
  expect "a spec reached via csimp" ((replaceable (← getEnv) #[ref "csimped" ["sumTo"]]).map fun a => a.size) #[0]
  expect "a spec that the model runs" ((replaceable (← getEnv) #[ref "opaqued" ["free"]]).map (·.size)) #[0]
  expect "an absent spec" ((replaceable (← getEnv) #[ref "own" ["absent", "free"], ref "own" []]).map (·.size)) #[1, 0]

run_meta do
  let module := `LeanfranTest.Check.Values
  let ok := #[``Except.ok, module ++ `Result.ok]
  for (model, label, spec, replaced) in [
      (`succ, `refines, `succ, true), (`two, `refines, `two, true), (`one, `refines, `one, true),
      (`fails, `refines, `succ, true), (`result, `refines, `succ, true), (`failsLength, `refines, `length, true),
      (`length, `refines, `length, true), (`length, `elaborated, `length, true), (`double, `refines, `double, true),
      (`natural, `refines, `double, true), (`succ, `small, `small, true), (`ofSmall, `refines, `succ, true),
      (`succ, `sized, `succ, true), (`fails, `unwrapped, `nested, true),
      (`larger, `refines, `larger.inst_Int, true), (`larger, `generic, `larger.inst_Int, true),
      (`succ, `refines, `double, false), (`succ, `refines, `absent, false), (`succ, `absent, `succ, false),
      (`two, `swapped, `two, false), (`two, `diagonal, `two, false), (`two, `constant, `two, false),
      (`double, `int, `succ, false), (`natural, `raised, `succ, false), (`option, `refines, `succ, false),
      (`isSome, `refines, `isSome, false), (`fails, `wrapped, `wrap, false), (`succ, `wrap, `wrap, false),
      (`succ, `unwrap, `unwrap, false), (`succ, `hidden, `hidden, false), (`succ, `scaled, `scaled, false),
      (`succ, `implicit, `implicit, false), (`succ, `same, `same, false), (`succ, `checked, `checked, false),
      (`succ, `other, `succ, false), (`succ, `ensures, `succ, false), (`larger, `generic, `larger, true),
      (`larger, `generic, `largerInt, false)] do
    let model := module ++ `Models ++ model
    let found ← try sameValues ok (model ++ `obligation ++ label) model (module ++ `Specs ++ spec) catch _ => pure false
    expect s!"{model} [{label}] of {spec}" found replaced
  let model := module ++ `Models.result
  expect "another wrapper" (← sameValues #[``Except.ok] (model ++ `obligation.refines) model (module ++ `Specs.succ)) false

#guard (toJson ({model := `A, obligation := {label := "l", status := .proved}, specs := #[(`«b-c».d, `B)]} : Judgement)).compress ==
  "{\"label\":\"l\",\"model\":\"A\",\"specs\":[{\"module\":\"B\",\"spec\":\"«b-c».d\"}],\"status\":\"proved\"}"
#guard (fromJson? (α := ObligationRef) (Json.mkObj [("model", "A"), ("label", "l"), ("specs", toJson #["«b-c».d"])])).toOption.map
  (·.specs) == some #[`«b-c».d]

#guard (toJson ({model := `A.«b-c», obligation := {label := "l", status := .missing}} : Judgement)).compress ==
  "{\"label\":\"l\",\"model\":\"A.«b-c»\",\"status\":\"missing\"}"

#guard (toJson ({model := `A, obligation := {label := "l", status := .failed, file := "A.lean", line := 3}, column := 2} :
  Judgement)).compress == "{\"column\":2,\"file\":\"A.lean\",\"label\":\"l\",\"line\":3,\"model\":\"A\",\"status\":\"failed\"}"

def execute (args : List String) : IO (UInt32 × String × String) := do
  let out ← IO.mkRef {}
  let err ← IO.mkRef {}
  let code ← IO.withStdout (.ofBuffer out) <| IO.withStderr (.ofBuffer err) <|
    Cli.runCommand "leanfran --lang toy" (command "toy" policy) args
  return (code, String.fromUTF8! (← out.get).data, String.fromUTF8! (← err.get).data)

run_meta do
  let searchPath ← searchPathRef.get
  IO.FS.withTempDir fun dir => do
    let file := (dir / "obligations.json").toString
    let see := "leanfran: see 'leanfran --lang toy obligations check --help'\n"
    let run := fun (modules : List String) => execute (["--obligations", file, "--modules"] ++ modules)
    IO.FS.writeFile file "[{\"model\": \"A\"}]"
    expect "no modules" (← execute ["--obligations", file]) (252, "", s!"leanfran: --modules is required\n{see}")
    expect "no obligations" (← execute ["--modules", "A"]) (252, "", s!"leanfran: --obligations is required\n{see}")
    expect "module name" (← run ["«"]) (252, "", s!"leanfran: '--modules': '«' is not a Lean name\n{see}")
    expect "invalid job" (← run ["Init.Prelude"]).1 252
    IO.FS.writeFile file "[]"
    expect "missing module" (← run ["Init.Prelude", "Init.Missing"])
      (254, "", "leanfran: no .olean for Init.Missing in the search path\n")
    let missing := (dir / "none.json").toString
    expect "missing file" (← execute ["--modules", "Init.Prelude", "--obligations", missing])
      (254, "", s!"leanfran: {missing}: no such file\n")
  searchPathRef.set searchPath

run_meta do
  let module := `LeanfranTest.Check.Theorems
  let judge ← Judge.new {library := #[], models := #[]} (← findSysroot) (← getEnv)
  let path := "LeanfranTest/Check/Theorems.lean"
  expect "theorems" ((← unprovedTheorems judge module).map (·.text)) #[
    s!"{path}:5:6: error: assumption: axioms: {module}.assumption",
    s!"{path}:9:8: error: assumed: axioms: {module}.assumption",
    s!"{path}:12:16: error: hidden: sorry",
    s!"{path}:14:8: error: rests: sorry",
    s!"{path}:16:4: error: inside: axioms: {module}.assumption",
    s!"{path}:25:4: error: value: sorry",
    s!"{path}:28:4: error: index: sorry",
    s!"{path}:30:4: error: held: axioms: {module}.assumption",
    s!"{path}:32:4: error: loops: sorry",
    s!"{path}:36:12: error: search: sorry",
    s!"{path}:38:4: error: carries: sorry",
    s!"{path}:41:0: error: instInhabitedPair: sorry"]
  let name := `LeanfranTest.Check.Model.double.proof.calls
  let calls ← checkDeclaration judge `LeanfranTest.Check.Proofs {name, position := ⟨3, 8⟩, theorems := #[name]}
  let some calls := calls | throwError "kernel: proved"
  expect "kernel" (calls.name, calls.status) (name, .failed)
  unless contains calls.text s!"LeanfranTest/Check/Proofs.lean:3:8: error: {name}: failed: the kernel rejected {name}" do
    throwError "kernel: {calls.text}"

run_meta do
  let searchPath ← searchPathRef.get
  let run := fun (args : List String) => do
    let out ← IO.mkRef {}
    let err ← IO.mkRef {}
    let code ← IO.withStdout (.ofBuffer out) <| IO.withStderr (.ofBuffer err) <|
      Cli.runCommand "leanfran --lang toy" (theoremsCommand "toy" policy) args
    return (code, String.fromUTF8! (← out.get).data, String.fromUTF8! (← err.get).data)
  let dirs := searchPath.map (·.toString)
  expect "proved" (← run (["--modules", "LeanfranTest.Check.Library", "--search-path"] ++ dirs)) (0, "", "")
  let modules := ["--modules", "LeanfranTest.Check.Library", "LeanfranTest.Check.Theorems"]
  let (code, out, err) ← run (modules ++ ["--search-path"] ++ dirs)
  expect "unproved" (code, (out.splitOn "\n").length, err) (1, 13, "")
  let (code, out, err) ← run (modules ++ ["--output", "json", "--search-path"] ++ dirs)
  let rows := (Json.parse out >>= fromJson? (α := Array Json)).toOption.getD #[]
  expect "json" (code, rows.size, err) (1, 12, "")
  expect "row" (rows[1]?.map (·.compress)) (some ("{\"axioms\":[\"LeanfranTest.Check.Theorems.assumption\"],\"column\":8," ++
    "\"line\":9,\"module\":\"LeanfranTest.Check.Theorems\",\"name\":\"assumed\",\"status\":\"axioms\"}"))
  expect "json without rows" (← run (["--modules", "LeanfranTest.Check.Library", "--output", "json", "--search-path"] ++ dirs)) (0, "[]\n", "")
  let (code, _, err) ← run (["--modules", "LeanfranTest.Check.Library", "LeanfranTest.Check.Missing", "--search-path"] ++ dirs)
  expect "missing module" (code, err) (254, "leanfran: no .olean for LeanfranTest.Check.Missing in the search path\n")
  searchPathRef.set searchPath

end LeanfranTest.Check
