import Leanfran.Embed.Backend
import Leanfran.Embed.Diagnostics

open Lean System

namespace Leanfran.Embed.Verify

def lockName := "leanfran.lock"

structure Lock where
  languages : Array (String × Json) := #[]
  deriving Inhabited

def Lock.section? (lock : Lock) (lang : String) : Option LockSection :=
  (lock.languages.find? (·.1 == lang)).bind fun (_, j) => (fromJson? j).toOption

def readLock (root : FilePath) (lang : String) : IO (Except Failure Lock) := do
  let .ok text ← (IO.FS.readFile (root / lockName)).toBaseIO | return .ok {}
  let .ok json := Json.parse text
    | return .error (.content s!"{lockName} is not a lock of leanfran --lang {lang}")
  unless (json.getObjValAs? String "format").toOption == some "leanfran-lock" do return .ok {}
  let .ok languages := json.getObjVal? "languages" | return .ok {}
  return .ok {languages := objFields languages}

def sectionDoc (j : Json) : Doc :=
  match fromJson? (α := LockSection) j with
  | .ok s => if s.doc.toJson == j then s.doc else .ofJson j
  | .error _ => .ofJson j

def writeLock (root : FilePath) (lock : Lock) (lang : String) (s : Option LockSection) : IO Unit := do
  let others := lock.languages.filter (·.1 != lang) |>.map fun (k, v) => (k, sectionDoc v)
  let mine := match s with
    | some s => #[(lang, s.doc)]
    | none => #[]
  let languages := (others ++ mine).qsort (·.1 < ·.1)
  let temp := root / s!".{lockName}-{← IO.Process.getPID}"
  IO.FS.writeFile temp (Doc.render (.obj [("format", .json (toJson "leanfran-lock")),
    ("version", .json (toJson (2 : Nat))), ("languages", .obj languages.toList)]) ++ "\n")
  IO.FS.rename temp (root / lockName)

def proofSources (root : FilePath) : IO (Except Failure (Array (String × String × String))) := do
  let dir := root / "lean" / "Proofs"
  unless ← dir.isDir do return .ok #[]
  let mut result := #[]
  for path in (← dir.walkDir).qsort (·.toString < ·.toString) do
    unless path.extension == some "lean" && !(← path.isDir) do continue
    let some rel := relativeTo dir path | continue
    let parts := (rel.dropEnd ".lean".length).toString.splitOn "/"
    unless parts.all fun p => !p.isEmpty && p.toList.all fun c => c.isAlphanum || c == '_' do
      return .error (.content s!"lean/Proofs/{rel}: invalid proof module name")
    result := result.push ("Proofs." ++ ".".intercalate parts, s!"lean/Proofs/{rel}", ← IO.FS.readFile path)
  return .ok result

def inputs (backend : Backend) (scan : Scan) (proofs : Array (String × String × String)) : IO LockInputs := do
  return {
    compiler := backend.compiler, library := ← filesHash backend.supportFiles, host := scan.proofInputs
    proofs := ← sha256 (Json.compress (toJson (proofs.map fun (_, path, text) => (path, text))))}

structure Row where
  id : String
  label? : Option String := none
  status : Status

def Row.text (row : Row) : String :=
  row.id ++ (row.label?.map (s!" [{·}]")).getD "" ++ s!": {row.status}"

instance : ToJson Row where
  toJson row := Json.mkObj <| [("id", toJson row.id), ("status", toJson row.status)] ++
    (row.label?.map fun label => ("label", toJson label)).toList

structure FunctionStatus where
  rows : Array Row := #[]
  stale : Bool := false
  unmet : Bool := false
  proved : Bool := true

/-- The rows of the functions of `scan`, and of the functions of `saved` that `scan` does not have.
    `sameInputs` is `true` when the inputs of the lock are the current ones. -/
def functionRows (backend : Backend) (scan : Scan) (saved : Array LockFunction) (sameInputs : Bool) : Array Row := Id.run do
  let byId : Std.HashMap String LockFunction := .ofList (saved.toList.map fun f => (f.id, f))
  let functions : Std.HashMap String Function := .ofList (scan.functions.toList.map fun f => (f.id, f))
  let rec fresh (fuel : Nat) (id : String) : Bool :=
    match fuel with
    | 0 => false
    | fuel + 1 => Id.run do
      let some f := functions[id]? | return false
      let some l := byId[id]? | return false
      return l.hash == f.hash && backend.fresh scan f l && (l.obligations.map (·.label)).qsort (· < ·) == f.labels.qsort (· < ·) &&
        l.dependencies.all (fresh fuel)
  let mut rows := #[]
  for f in scan.functions.qsort (·.id < ·.id) do
    let ok := sameInputs && fresh (scan.functions.size + 1) f.id
    for label in f.labels.qsort (· < ·) do
      let status := if ok then
          ((byId[f.id]?.bind fun l => l.obligations.find? (·.label == label)).map (·.status)).getD .stale
        else .stale
      rows := rows.push {id := f.id, label? := label, status}
  for f in saved.qsort (·.id < ·.id) do
    unless functions.contains f.id do rows := rows.push {id := f.id, status := .removed}
  return rows

def functionStatus (backend : Backend) (root : FilePath) (scan : Scan) (lock : Lock) :
    IO (Except Failure FunctionStatus) := do
  let s := lock.section? backend.lang
  let saved := ((s.map (·.functions)).getD #[]).filter (inScope scan.scope ·.source)
  if let some error := scan.functionsError then
    (← Diagnostics.sourceFailure root error).report
    let rows := saved.flatMap fun f => f.obligations.map fun o => {id := f.id, label? := o.label, status := .stale}
    return .ok {rows, stale := true, proved := false}
  if scan.functions.isEmpty && saved.isEmpty then return .ok {}
  let proofs ← match ← proofSources root with
    | .ok proofs => pure proofs
    | .error failure => return .error failure
  let current ← inputs backend scan proofs
  let rows := functionRows backend scan saved (s.any (·.inputs == current))
  return .ok {
    rows, stale := rows.any fun r => r.status == .stale || r.status == .removed, unmet := rows.any (·.status.unmet)
    proved := rows.all fun r => r.status == .proved || r.status == .removed}

end Leanfran.Embed.Verify
