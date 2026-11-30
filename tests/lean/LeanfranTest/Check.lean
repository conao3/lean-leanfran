import Leanfran.Check
import LeanfranTest.Check.Proofs
import LeanfranTest.Check.Theorems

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
  let lines ← unprovedTheorems judge module
  let path := "LeanfranTest/Check/Theorems.lean"
  expect "theorems" lines #[
    s!"{path}:9:8: error: assumed: axioms: {module}.assumption",
    s!"{path}:12:16: error: hidden: sorry",
    s!"{path}:14:8: error: rests: sorry",
    s!"{path}:16:4: error: inside: axioms: {module}.assumption"]
  let calls ← checkTheorem judge {name := `LeanfranTest.Check.Model.double.proof.calls, declaration := .anonymous, position := ⟨0, 0⟩}
  unless calls.any (contains · "failed: the kernel rejected LeanfranTest.Check.Model.double.proof.calls") do
    throwError "kernel: {calls}"

run_meta do
  let searchPath ← searchPathRef.get
  let run := fun (args : List String) => do
    let out ← IO.mkRef {}
    let err ← IO.mkRef {}
    let code ← IO.withStdout (.ofBuffer out) <| IO.withStderr (.ofBuffer err) <|
      Cli.runCommand "leanfran --lang toy" (theoremsCommand "toy" policy) args
    return (code, String.fromUTF8! (← out.get).data, String.fromUTF8! (← err.get).data)
  let dirs := searchPath.map (·.toString)
  expect "proved" (← run (["--module-name", "LeanfranTest.Check.Library", "--search-path"] ++ dirs)) (0, "", "")
  let (code, out, err) ← run (["--module-name", "LeanfranTest.Check.Theorems", "--search-path"] ++ dirs)
  expect "unproved" (code, (out.splitOn "\n").length, err) (1, 5, "")
  searchPathRef.set searchPath

end LeanfranTest.Check
