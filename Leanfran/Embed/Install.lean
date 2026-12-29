import Leanfran.Embed.Project
import Leanfran.Embed.Manifest

open Lean System

namespace Leanfran.Embed.Install

inductive Content where
  | text (value : String)
  | file (path : FilePath)
  deriving Inhabited

def Content.bytes : Content → IO ByteArray
  | .text t => pure t.toUTF8
  | .file path => IO.FS.readBinFile path

structure Placement where
  path : String
  content : Content
  deriving Inhabited

def generated (backend : Backend) (root : FilePath) (path : String) : IO Bool := do
  let file := root / path
  let .ok info ← file.symlinkMetadata.toBaseIO | return false
  if info.type != .file then return false
  let read : IO String := do
    let handle ← IO.FS.Handle.mk file .read
    return (← handle.getLine) ++ (← handle.getLine)
  let .ok text ← read.toBaseIO | return false
  if let some header := Header.find? text then
    return backend.generated header || (path.endsWith ".lean" && header.lang == backend.lang)
  let .ok text ← (IO.FS.readFile file).toBaseIO | return false
  return backend.recognizes path text

/-- Whether the content starts with the line of `Header`, as an output in a format with comments does. -/
def Placement.headed (placement : Placement) : IO Bool := do
  match placement.content with
  | .text text => return (Header.find? text).isSome
  | .file path =>
    let read : IO String := do
      let handle ← IO.FS.Handle.mk path .read
      return (← handle.getLine) ++ (← handle.getLine)
    return ((← read.toBaseIO).toOption.bind Header.find?).isSome

/-- Whether every output with the extension of `path` starts with the line of `Header`. -/
def headedPath (path : String) : Bool :=
  (FilePath.mk path).extension.any (#["c", "clj", "cpp", "cs", "dart", "ex", "go", "h", "hpp", "java", "kt", "lean", "php",
    "py", "pyi", "typed", "rb", "rs", "swift", "ts", "zig"].contains ·)

/-- Whether `sync` may replace or remove `path`. A file of the manifest `known` that `sync` writes with the
    line of `Header` (`headed`) still has to start with that line, so a file that the user wrote at its path is kept. -/
def owned (backend : Backend) (root : FilePath) (known : Std.HashSet String) (path : String)
    (headed : Bool := false) : IO Bool := do
  if !(← (root / path).pathExists) then return true
  if known.contains path && !headed then return true
  generated backend root path

private partial def prune (root dir : FilePath) : IO Unit := do
  if dir == root || dir.toString.length ≤ root.toString.length then return
  unless ← dir.isDir do return
  unless (← dir.readDir).isEmpty do return
  IO.FS.removeDir dir
  if let some parent := dir.parent then prune root parent

def changed (root : FilePath) (placement : Placement) : IO Bool := do
  let dest := root / placement.path
  match ← (IO.FS.readBinFile dest).toBaseIO with
  | .ok current => return current != (← placement.content.bytes)
  | .error _ => return true

private structure JournalEntry where
  dest : String
  backup : String
  deriving FromJson, ToJson

private structure Journal where
  saved : Array JournalEntry := #[]
  created : Array String := #[]
  dirs : Array String := #[]
  deriving FromJson, ToJson

private def journalPath (root : FilePath) : FilePath :=
  Project.stateDir root / "install-journal.json"

private def isLeftoverName (name : String) : Bool := Id.run do
  let some suffix := name.dropPrefix? ".leanfran-" | return false
  let [numbers, ext] := suffix.toString.splitOn "." | return false
  let parts := numbers.splitOn "-"
  return parts.all (fun n => n.toNat?.isSome) &&
    ((ext == "tmp" && parts.length == 2) || (ext == "previous" && parts.length == 3))

private def pathPresent (path : FilePath) : IO Bool := do
  match ← path.symlinkMetadata.toBaseIO with
  | .ok _ => return true
  | .error (.noFileOrDirectory ..) => return false
  | .error error => throw error

private def checked (root : FilePath) (path : String) : IO FilePath := do
  if let .error failure ← Project.checkFile root path then throw (IO.userError failure.message)
  return root / path

private def readJournal (root path : FilePath) (committed := false) : IO Journal := do
  unless (← path.symlinkMetadata).type == .file do throw (IO.userError s!"invalid journal {path}")
  let text ← IO.FS.readFile path
  let .ok (j : Journal) := Json.parse text >>= fromJson? | throw (IO.userError s!"invalid journal {path}")
  for e in j.saved do
    let dest ← checked root e.dest
    let backup ← checked root e.backup
    unless dest.parent == backup.parent && backup.fileName.any isLeftoverName &&
        e.backup.endsWith ".previous" && (committed || (← pathPresent backup) || (← pathPresent dest)) do
      throw (IO.userError s!"invalid backup for {dest}")
  for name in j.created do discard <| checked root name
  for dir in j.dirs do discard <| checked root (dir ++ "/.probe")
  return j

private def cleanupPath (root : FilePath) := Project.stateDir root / "install-cleanup.json"

/-- A renamed journal denotes a committed batch. Cleanup can resume without undoing it. -/
private def cleanup (root : FilePath) (j : Journal) : IO Unit := do
  for e in j.saved do
    if ← pathPresent (root / e.backup) then IO.FS.removeFile (root / e.backup)
  IO.FS.removeFile (cleanupPath root)

def recover (root : FilePath) : IO Unit := do
  let path := journalPath root
  if ← pathPresent (cleanupPath root) then cleanup root (← readJournal root (cleanupPath root) true)
  let mut dirs := #[root, Project.stateDir root]
  if ← pathPresent path then
    let j ← readJournal root path
    for name in j.created.reverse do
      let dest := root / name
      if ← pathPresent dest then IO.FS.removeFile dest
      dirs := dirs.push (dest.parent.getD root)
    for e in j.saved.reverse do
      let dest := root / e.dest
      let backup := root / e.backup
      if ← pathPresent backup then IO.FS.rename backup dest
      dirs := dirs.push (dest.parent.getD root)
    for dir in dirs.toList.eraseDups do
      if ← pathPresent dir then
        for entry in ← dir.readDir do
          if isLeftoverName entry.fileName && (← entry.path.symlinkMetadata).type == .file then
            IO.FS.removeFile entry.path
    for dir in j.dirs.reverse do
      if ← pathPresent (root / dir) then IO.FS.removeDir (root / dir)
    IO.FS.removeFile path

private partial def collectDirs (root dir : FilePath) (seen : IO.Ref (Std.HashSet String))
    (out : IO.Ref (Array String)) : IO Unit := do
  if dir == root || dir.toString.length ≤ root.toString.length then return
  if ← dir.isDir then return
  if let some parent := dir.parent then collectDirs root parent seen out
  if let some rel := relativeTo root dir then
    unless (← seen.get).contains rel do
      seen.modify (·.insert rel)
      out.modify (·.push rel)

/-- Record each filesystem change before attempting the next one. The manifest commits the batch. -/
def install (root : FilePath) (placements : Array Placement) (removals : Array String)
    (manifest : Option Placement) : IO Unit := do
  if placements.isEmpty && removals.isEmpty && manifest.isNone then return
  let pid ← IO.Process.getPID
  let nonce ← IO.rand 0 (2^64 - 1)
  let mut plannedSaved : Array JournalEntry := #[]
  let mut plannedCreated : Array String := #[]
  let plannedDirs ← IO.mkRef (#[] : Array String)
  let seenDirs ← IO.mkRef ({} : Std.HashSet String)
  let backupRelOf := fun (path : String) (idx : Nat) =>
    let backupName := s!".leanfran-{pid}-{nonce}-{idx}.previous"
    match (FilePath.mk path).parent with
    | some parent => if parent.toString == "." || parent.toString.isEmpty then backupName else s!"{parent}/{backupName}"
    | none => backupName
  let placements := placements ++ manifest.toArray
  for p in placements do
    let dest := root / p.path
    collectDirs root (dest.parent.getD root) seenDirs plannedDirs
    if ← pathPresent dest then
      plannedSaved := plannedSaved.push {dest := p.path, backup := backupRelOf p.path plannedSaved.size}
    else
      plannedCreated := plannedCreated.push p.path
  for path in removals do
    let dest := root / path
    if ← pathPresent dest then
      plannedSaved := plannedSaved.push {dest := path, backup := backupRelOf path plannedSaved.size}
  let dirs ← plannedDirs.get
  let jPath := journalPath root
  let journal : Journal := {saved := plannedSaved, created := plannedCreated, dirs}
  for entry in plannedSaved do
    if ← pathPresent (root / entry.backup) then throw (IO.userError s!"backup already exists at {entry.backup}")
  Project.replaceFile jPath (toJson journal).compress.toUTF8
  let backups : Std.HashMap String String :=
    .ofList (plannedSaved.toList.map fun e => (e.dest, e.backup))
  try
    for dir in dirs do IO.FS.createDir (root / dir)
    for placement in placements do
      let dest := root / placement.path
      if let some backup := backups[placement.path]? then IO.FS.rename dest (root / backup)
      Project.replaceFile dest (← placement.content.bytes)
    for path in removals do
      if let some backup := backups[path]? then IO.FS.rename (root / path) (root / backup)
    IO.FS.rename jPath (cleanupPath root)
  catch error =>
    recover root
    throw error
  cleanup root journal
  for path in removals do
    prune root ((root / path).parent.getD root)

end Leanfran.Embed.Install
