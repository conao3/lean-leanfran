import Leanfran.Embed

open Lean Leanfran.Embed

namespace LeanfranTest.Lock

#guard Status.all.all fun status => (fromJson? (toJson status)).toOption == some status
#guard Status.all.map toString == #["proved", "replaced", "sorry", "axioms", "missing", "mismatch", "failed", "unextracted", "stale", "removed"]
#guard (fromJson? (α := Status) (toJson "unchecked")).toOption.isNone
#guard Status.all.filter Status.unmet == #[.failed, .unextracted]

def full : LockObligation := {
  label := "refines", status := .failed, detail := "d", axioms := #["propext"], file := "Proofs/A.lean", line := 3}

def bare : LockObligation := {label := "ge.u32", status := .missing}

def lock : LockSection := {
  inputs := {compiler := "1/4", library := "l", host := "h", proofs := "p"}
  functions := #[{id := "a.f", source := "a", hash := "x", model := "M.f", dependencies := #["a.g"]
                  obligations := #[full, bare], data := Json.mkObj [("k", 1)]}]}

#guard (toJson full).compress ==
  "{\"axioms\":[\"propext\"],\"detail\":\"d\",\"file\":\"Proofs/A.lean\",\"label\":\"refines\",\"line\":3,\"status\":\"failed\"}"
#guard (toJson bare).compress == "{\"label\":\"ge.u32\",\"status\":\"missing\"}"
#guard #[full, bare].all fun o => (fromJson? (toJson o)).toOption == some o
#guard lock.doc.render == "{
  \"inputs\": {
    \"compiler\": \"1/4\",
    \"library\": \"l\",
    \"host\": \"h\",
    \"proofs\": \"p\"
  },
  \"functions\": [
    {
      \"id\": \"a.f\",
      \"source\": \"a\",
      \"hash\": \"x\",
      \"model\": \"M.f\",
      \"dependencies\": [\"a.g\"],
      \"obligations\": [
        {
          \"label\": \"refines\",
          \"status\": \"failed\",
          \"detail\": \"d\",
          \"axioms\": [\"propext\"],
          \"file\": \"Proofs/A.lean\",
          \"line\": 3
        },
        {
          \"label\": \"ge.u32\",
          \"status\": \"missing\"
        }
      ],
      \"data\": {
        \"k\": 1
      }
    }
  ]
}"

def read (text : String) : Option LockSection := (Json.parse text >>= fromJson?).toOption

#guard (read (toJson lock).compress).map (·.doc.render) == some lock.doc.render
#guard (read (lock.doc.render)).map (·.doc.render) == some lock.doc.render
def judged : LockSection := {lock with
  blocks? := some #[{name := "a", source := "src/a", hash := "b"}]
  theorems := #[{block := "a", name := "t", status := .sorry, axioms := #["sorryAx"], file := "src/a", line := 4},
    {block := "a", name := "u", status := .failed, detail := "d", file := "src/a", line := 5}]}

#guard (Doc.obj [("theorems", .arr (judged.theorems.map (·.doc)))]).render == "{
  \"theorems\": [
    {
      \"block\": \"a\",
      \"name\": \"t\",
      \"status\": \"sorry\",
      \"axioms\": [\"sorryAx\"],
      \"file\": \"src/a\",
      \"line\": 4
    },
    {
      \"block\": \"a\",
      \"name\": \"u\",
      \"status\": \"failed\",
      \"detail\": \"d\",
      \"file\": \"src/a\",
      \"line\": 5
    }
  ]
}"
#guard (judged.doc.render.splitOn "\n  \"theorems\": [").length == 2
#guard (({lock with blocks? := some #[]} : LockSection).doc.render.splitOn "\n  \"blocks\": [],\n  \"theorems\": [],\n").length == 2
#guard (read judged.doc.render).map (·.doc.render) == some judged.doc.render
#guard (Verify.sectionDoc judged.doc.toJson).render == judged.doc.render
#guard (Verify.sectionDoc lock.doc.toJson).render == lock.doc.render

def judgedScan (scope : Array String) : Scan := {scope, blocks := #[{(default : Block) with name := "b"}]}
def merged (scope : Array String) : Option LockSection :=
  Verify.merge judged (judgedScan scope) none {} #[{name := "b", source := "src/b", hash := "c"}] #[]

#guard (merged #["."]).map (fun s => (s.blocks?.map (·.map (·.name)), s.theorems.size, s.functions.size)) == some (some #["b"], 0, 0)
#guard (merged #["other"]).map (fun s => (s.blocks?.map (·.map (·.name)), s.theorems.size, s.functions.size)) ==
  some (some #["a", "b"], 2, 1)
#guard (Verify.merge none {} none {} #[] #[]).isNone

#guard (read ((toJson lock).compress.replace "\"source\"" "\"file\"")).map (·.functions.size) == some 0
#guard (read ((toJson lock).compress.replace "\"missing\"" "\"unchecked\"")).map (·.functions.size) == some 0
#guard (read ((toJson lock).compress.replace "\"inputs\"" "\"input\"")).isNone
#guard (read ((toJson judged).compress.replace "\"sorry\"" "\"unchecked\"")).map (·.theorems.size) == some 1

def located (text : String) : Bool := (Diagnostics.failure 254 text).message.isEmpty

#guard located "src/a.c:3:1: error: no"
#guard located "error: src/a.c:3:1: no\nmore"
#guard !located "leanfran.toml not found"
#guard !located "src/a.c: clang exited with 1\nsrc/a.c:3:1: error: no"

def rust : LockFunction := {
  id := "app::bits::max_u32", source := "src/bits.rs", hash := "f", model := "LeanRustGen.max_u32"
  obligations := #[{label := "refines", status := .proved, axioms := #["propext"], file := "lean/Proofs/Bits.lean", line := 14}]
  csimp := #[{label := "refines", spec := "Bits.max", module := "Bits", extern := "rs:crate::bits::max_u32(_)"}]
  data := toJson ({
    instances := #["u32"], items := #[{rust := "app::bits::max_u32", hash := "i"}]
    specs := #[{label := "refines", spec := "Bits.max", block := "app::spec::bits", blockHash := "sha256:b", hash := "s"}]} : Rust.Data)}

#guard rust.data.compress == "{\"instances\":[\"u32\"],\"items\":[{\"hash\":\"i\",\"rust\":\"app::bits::max_u32\"}]," ++
  "\"specs\":[{\"hash\":\"s\",\"label\":\"refines\",\"spec\":\"Bits.max\",\"spec_block\":\"app::spec::bits\",\"spec_hash\":\"sha256:b\"}]}"
#guard (fromJson? (α := Rust.Data) rust.data).toOption == some {
  instances := #["u32"], items := #[{rust := "app::bits::max_u32", hash := "i"}]
  specs := #[{label := "refines", spec := "Bits.max", block := "app::spec::bits", blockHash := "sha256:b", hash := "s"}]}

def rustSection : LockSection := {inputs := {compiler := "6/4.35.0", host := "aeneas charon"}, functions := #[rust]}

#guard (Verify.sectionDoc rustSection.doc.toJson).render == rustSection.doc.render
#guard (rust.doc.render.splitOn "
  \"csimp\": [
    {
      \"label\": \"refines\",
      \"spec\": \"Bits.max\",
      \"module\": \"Bits\",
      \"extern\": \"rs:crate::bits::max_u32(_)\"
    }
  ],
  \"data\": {").length == 2
#guard (fromJson? (α := LockFunction) (toJson rust)).toOption.map (·.csimp) == some rust.csimp
#guard (Verify.sectionDoc (Json.mkObj [("later", 1), ("inputs", 2)])).toJson == Json.mkObj [("inputs", 2), ("later", 1)]
#guard (Verify.sectionDoc ((toJson rustSection).setObjVal! "later" 1)).toJson == (toJson rustSection).setObjVal! "later" 1
#guard (Verify.sectionDoc ((Json.parse ((toJson rustSection).compress.replace "\"proved\"" "\"later\"")).toOption.getD .null)).toJson.compress ==
  (toJson rustSection).compress.replace "\"proved\"" "\"later\""

#guard (Csimp.validate {label := "refines", spec := "Bits.max", module := "Bits", extern := "rs:crate::bits::max_u32(_)"}).isOk
#guard (Csimp.validate {label := "refines", spec := "Foo.«h-1»", module := "Bar.«m-1»", extern := "fake:sym"}).isOk
#guard !(Csimp.validate {label := "refines", spec := "Bits.max\nrun_elab", module := "Bits", extern := "x"}).isOk
#guard !(Csimp.validate {label := "refines", spec := "Bits.«max»", module := "Bits", extern := "x"}).isOk
#guard !(Csimp.validate {label := "refines", spec := "Bits..max", module := "Bits", extern := "x"}).isOk
#guard !(Csimp.validate {label := "refines", spec := "Bits.max", module := "«Bits.max»", extern := "x"}).isOk
#guard !(Csimp.validate {label := "refines", spec := "Bits.max", module := "../../escape", extern := "x"}).isOk
#guard !(Csimp.validate {label := "refines", spec := "Bits.max", module := "«../../escape»", extern := "x"}).isOk
#guard !(Csimp.validate {label := "refines", spec := "Bits.max", module := "Bits", extern := ""}).isOk
#guard !(Csimp.validate {label := "refines", spec := "Bits.max", module := "Bits", extern := "a\nb"}).isOk

def testBackend : Backend := {
  lang := "test", generatorVersion := "1", State := Unit, projectFile? := none
  scan := fun _ => pure (.ok ({}, ()))
  translate := fun _ _ _ => pure (.ok {})
  lakefile := "", supportFiles := #[], csimp := "TestCsimp", ownedDirs := #[], verificationDir := "."
  columnUnit := .byte
  generate := fun _ _ _ _ => pure (.ok #[])
  extraOutputs := fun _ _ _ _ => pure (.ok #[])}

def scanFn (id hash : String) : Function :=
  {id, labels := #["refines"], hash, origin := {file := "src/a", line := 1, column := 1}}

def savedFn (id hash : String) (dependencies : Array String) : LockFunction :=
  {id, source := "src/a", hash, model := s!"M.{id}", dependencies
   obligations := #[{label := "refines", status := .proved}]}

def rowTexts (fns : Array Function) (saved : Array LockFunction) (sameInputs : Bool := true) : Array String :=
  (Verify.functionRows testBackend {functions := fns} saved sameInputs).map (·.text)

-- Self-recursion f -> f
#guard rowTexts #[scanFn "f" "h1"] #[savedFn "f" "h1" #["f"]] == #["f [refines]: proved"]
#guard rowTexts #[scanFn "f" "h2"] #[savedFn "f" "h1" #["f"]] == #["f [refines]: stale"]

-- Mutual recursion even -> odd -> even
def mutualSaved : Array LockFunction :=
  #[savedFn "even" "he" #["odd"], savedFn "odd" "ho" #["even"]]

#guard rowTexts #[scanFn "even" "he", scanFn "odd" "ho"] mutualSaved ==
  #["even [refines]: proved", "odd [refines]: proved"]
#guard rowTexts #[scanFn "even" "he", scanFn "odd" "ho2"] mutualSaved ==
  #["even [refines]: stale", "odd [refines]: stale"]
#guard rowTexts #[scanFn "even" "he"] mutualSaved ==
  #["even [refines]: stale", "odd: removed"]

-- 64-stage diamond dependency graph (2^64 distinct paths from d_0 to d_64)
def diamondSaved : Array LockFunction := Id.run do
  let mut out : Array LockFunction := #[]
  for i in [0:64] do
    out := out.push (savedFn s!"d_{i}" "h" #[s!"l_{i}", s!"r_{i}"])
    out := out.push (savedFn s!"l_{i}" "h" #[s!"d_{i + 1}"])
    out := out.push (savedFn s!"r_{i}" "h" #[s!"d_{i + 1}"])
  return out.push (savedFn "d_64" "h" #[])

def diamondScan (leafHash : String) : Array Function :=
  diamondSaved.map fun f => scanFn f.id (if f.id == "d_64" then leafHash else "h")

#guard (Verify.functionRows testBackend {functions := diamondScan "h"} diamondSaved true).size == 193
#guard (Verify.functionRows testBackend {functions := diamondScan "h"} diamondSaved true).all (·.status == .proved)
#guard (Verify.functionRows testBackend {functions := diamondScan "changed"} diamondSaved true).all (·.status == .stale)

-- Colon-containing paths in Diagnostics.parse and remapLine
#guard (Diagnostics.parse "/tmp/work:dir:1/FakeModel/Parts.lean:7:4: error: unknown identifier").map
    (fun m => (m.path, m.row, m.column, m.severity, m.text)) ==
  some ("/tmp/work:dir:1/FakeModel/Parts.lean", 7, 4, "error", "unknown identifier")
#guard (Diagnostics.parse "error: /tmp/work:dir:1/src/a.c:3:1: no: really").map
    (fun m => (m.path, m.row, m.column, m.severity, m.text)) ==
  some ("/tmp/work:dir:1/src/a.c", 3, 1, "error", "no: really")
#guard located "/tmp/a:b/src/a.c:3:1: error: no"

#eval show IO Unit from do
  let root : System.FilePath := "/tmp/proj:1"
  let ws : System.FilePath := "/tmp/proj:1/.leanfran/c/workspace"
  let blk : Block := {(default : Block) with
    name := "alpha", path := "Blocks/Alpha.lean", text := "def x := bad\n"
    map := #[{offset := 0, line := 10, column := 5}]
    origin := {file := "src/dir:2/a.c", line := 9, column := 1}}
  let remapped ← Diagnostics.remapLine root ws .byte #[blk] #[]
    "/tmp/proj:1/.leanfran/c/workspace/Blocks/Alpha.lean:1:9: error: unknown identifier 'bad'"
  unless remapped == "/tmp/proj:1/src/dir:2/a.c:10:14: error: (lean block alpha, Lean 1:9) unknown identifier 'bad'" do
    throw (IO.userError s!"unexpected remapped diagnostic: {remapped}")

-- Batch.order cycle detection
def testBlock (name file : String) (line : Nat) (uses : Array String) : Block :=
  {(default : Block) with name, origin := {file, line, column := 1}, uses}

#guard (Batch.order #[testBlock "b" "src/b" 6 #["a"], testBlock "a" "src/a" 2 #[]]).toOption.map (·.map (·.name)) ==
  some #["a", "b"]
#guard match Batch.order #[testBlock "c" "src/c" 9 #["a"], testBlock "b" "src/b" 6 #["a"], testBlock "a" "src/a" 2 #["b"]] with
  | .error f => f.code == 254 && (f.output.splitOn "a (src/a:2), b (src/b:6)").length == 2 &&
      (f.output.splitOn "c (").length == 1
  | .ok _ => false

end LeanfranTest.Lock
