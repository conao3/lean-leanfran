import Leanfran.Embed.Project
import Leanfran.Embed.Diagnostics

open Lean System

namespace Leanfran.Embed.Verify

private def stateFile : Project.StateFile := ⟨"leanfran.lock", "leanfran-lock", 2⟩

def lockName := stateFile.name

structure Lock where
  languages : Array (String × Json) := #[]
  deriving Inhabited

def Lock.section? (lock : Lock) (lang : String) : Except Failure (Option LockSection) :=
  match lock.languages.find? (·.1 == lang) with
  | none => .ok none
  | some (_, j) =>
    (fromJson? j).map some |>.mapError fun err => .content s!"invalid '{lang}' section in {lockName}: {err}"

def readLock (root : FilePath) (lang : String) : IO (Except Failure Lock) := do
  return (← stateFile.read root s!"{lockName} is not a lock of leanfran --lang {lang}").map Lock.mk

def sectionDoc := Project.sectionDoc LockSection.doc

def writeLock (root : FilePath) (lock : Lock) (lang : String) (s : Option LockSection) : IO Unit := do
  let text := stateFile.render lock.languages lang (s.map LockSection.doc) sectionDoc
  let path := root / lockName
  unless (← (IO.FS.readFile path).toBaseIO).toOption == some text do
    Project.replaceFile path text.toUTF8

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
    proofs := sha256 (Json.compress (toJson (proofs.map fun (_, path, text) => (path, text))))}

structure Row where
  id : String
  label? : Option String := none
  status : Status
  replaces? : Option String := none

def Row.text (row : Row) : String :=
  row.id ++ (row.label?.map (fun label => s!" [{label}]")).getD "" ++ s!": {row.status}" ++
    (row.replaces?.map (fun spec => s!" (replaces {spec})")).getD ""

instance : ToJson Row where
  toJson row := Json.mkObj <| [("id", toJson row.id), ("status", toJson row.status)] ++
    (row.label?.map fun label => ("label", toJson label)).toList ++
    (row.replaces?.map fun spec => ("replaces", toJson spec)).toList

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
  let ownFresh := fun (id : String) =>
    match functions[id]?, byId[id]? with
    | some f, some l =>
      l.hash == f.hash && backend.fresh scan f l &&
        (l.obligations.map (·.label)).qsort (· < ·) == f.labels.qsort (· < ·)
    | _, _ => false
  let mut revDeps : Std.HashMap String (Array String) := {}
  let mut stale : Std.HashSet String := {}
  let mut pending : Array String := #[]
  if sameInputs then
    for f in scan.functions do
      if !ownFresh f.id && !stale.contains f.id then
        stale := stale.insert f.id
        pending := pending.push f.id
    for l in saved do
      if !ownFresh l.id && !stale.contains l.id then
        stale := stale.insert l.id
        pending := pending.push l.id
      for dep in l.dependencies do
        revDeps := revDeps.insert dep ((revDeps.getD dep #[]).push l.id)
        if !ownFresh dep && !stale.contains dep then
          stale := stale.insert dep
          pending := pending.push dep
    while let some id := pending.back? do
      pending := pending.pop
      for caller in revDeps.getD id #[] do
        unless stale.contains caller do
          stale := stale.insert caller
          pending := pending.push caller
  let mut rows := #[]
  for f in scan.functions.qsort (·.id < ·.id) do
    let ok := sameInputs && !stale.contains f.id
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
  let s ← match lock.section? backend.lang with
    | .ok s => pure s
    | .error failure => return .error failure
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
