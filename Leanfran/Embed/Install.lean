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
  if let some header := Header.find? text then return backend.generated header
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
  (FilePath.mk path).extension.any (#["c", "clj", "cpp", "cs", "dart", "ex", "go", "h", "hpp", "java", "kt", "php",
    "py", "pyi", "typed", "rb", "rs", "swift", "ts", "zig"].contains ·)

/-- Whether `sync` may replace or remove `path`. A file of the manifest `known` that `sync` writes with the
    line of `Header` (`headed`) still has to start with that line, so a file that the user wrote at its path is kept. -/
def owned (backend : Backend) (root : FilePath) (known : Std.HashSet String) (path : String)
    (headed : Bool := false) : IO Bool := do
  if !(← (root / path).pathExists) then return true
  if known.contains path && !headed then return true
  generated backend root path

private inductive Action where
  | created (dest : FilePath)
  | saved (dest backup : FilePath)
  | directory (dir : FilePath)

private def undo : Action → IO Unit
  | .created dest => IO.FS.removeFile dest
  | .saved dest backup => IO.FS.rename backup dest
  | .directory dir => IO.FS.removeDir dir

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

private partial def ensureDir (actions : IO.Ref (Array Action)) (dir : FilePath) : IO Unit := do
  if ← dir.isDir then return
  if let some parent := dir.parent then ensureDir actions parent
  IO.FS.createDir dir
  actions.modify (·.push (.directory dir))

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

private def isLeftoverName (name : String) : Bool :=
  name.startsWith ".leanfran-" && (name.endsWith ".tmp" || name.endsWith ".previous")

private def skipRecoverDir (name : String) : Bool :=
  name == ".git" || name == ".hg" || name == ".svn" || name == ".lake" ||
    name == "node_modules" || name == ".venv" || name == "venv"

private partial def sweepLeftovers (root dir : FilePath) : IO Unit := do
  let .ok entries ← dir.readDir.toBaseIO | return
  for entry in entries do
    let .ok info ← entry.path.symlinkMetadata.toBaseIO | continue
    if info.type == .file then
      if isLeftoverName entry.fileName then
        try IO.FS.removeFile entry.path catch _ => pure ()
    else if info.type == .dir then
      if dir == root && entry.fileName == ".leanfran" then
        let .ok stateEntries ← entry.path.readDir.toBaseIO | continue
        for se in stateEntries do
          if isLeftoverName se.fileName then
            if let .ok sinfo ← se.path.symlinkMetadata.toBaseIO then
              if sinfo.type == .file then
                try IO.FS.removeFile se.path catch _ => pure ()
      else unless skipRecoverDir entry.fileName do
        sweepLeftovers root entry.path

/-- Roll back any uncommitted install journal and remove orphaned temporary or backup files under the exclusive lock. -/
def recover (root : FilePath) : IO Unit := do
  let jPath := journalPath root
  if let .ok jInfo ← jPath.symlinkMetadata.toBaseIO then
    if jInfo.type == .file then
      if let .ok text ← (IO.FS.readFile jPath).toBaseIO then
        if let .ok (j : Journal) := Json.parse text >>= fromJson? then
          for path in j.created.reverse do
            if (← Project.checkFile root path).isOk then
              let dest := root / path
              if let .ok info ← dest.symlinkMetadata.toBaseIO then
                if info.type == .file then
                  try IO.FS.removeFile dest catch _ => pure ()
          for entry in j.saved.reverse do
            if (← Project.checkFile root entry.dest).isOk && (← Project.checkFile root entry.backup).isOk then
              let backup := root / entry.backup
              let dest := root / entry.dest
              if let .ok info ← backup.symlinkMetadata.toBaseIO then
                if info.type == .file then
                  try IO.FS.rename backup dest catch _ => pure ()
          for dir in j.dirs.reverse do
            if (← Project.checkDirectory root (root / dir)).isOk then
              try IO.FS.removeDir (root / dir) catch _ => pure ()
      try IO.FS.removeFile jPath catch _ => pure ()
  sweepLeftovers root root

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
  for p in placements do
    let dest := root / p.path
    collectDirs root (dest.parent.getD root) seenDirs plannedDirs
    if ← dest.pathExists then
      plannedSaved := plannedSaved.push {dest := p.path, backup := backupRelOf p.path plannedSaved.size}
    else
      plannedCreated := plannedCreated.push p.path
  for path in removals do
    let dest := root / path
    if ← dest.pathExists then
      plannedSaved := plannedSaved.push {dest := path, backup := backupRelOf path plannedSaved.size}
  let dirs ← plannedDirs.get
  let jPath := journalPath root
  if (← (Project.stateDir root).isDir) && (!plannedSaved.isEmpty || !plannedCreated.isEmpty || !dirs.isEmpty) then
    let journal : Journal := {saved := plannedSaved, created := plannedCreated, dirs}
    Project.replaceFile jPath (toJson journal).compress.toUTF8
  let backupMap : Std.HashMap String FilePath :=
    .ofList (plannedSaved.toList.map fun e => (e.dest, root / e.backup))
  let actions ← IO.mkRef (#[] : Array Action)
  let save := fun (rel : String) (dest : FilePath) => do
    let backup ← match backupMap[rel]? with
      | some b => pure b
      | none => pure ((dest.parent.getD root) / s!".leanfran-{pid}-{nonce}-{(← actions.get).size}.previous")
    match ← backup.symlinkMetadata.toBaseIO with
    | .error (.noFileOrDirectory ..) => pure ()
    | .error error => throw error
    | .ok _ => throw (IO.userError s!"backup already exists at {backup}")
    IO.FS.rename dest backup
    actions.modify (·.push (.saved dest backup))
  try
    for placement in placements do
      let dest := root / placement.path
      ensureDir actions (dest.parent.getD root)
      if ← dest.pathExists then save placement.path dest
      else actions.modify (·.push (.created dest))
      Project.replaceFile dest (← placement.content.bytes)
    for path in removals do
      let dest := root / path
      if ← dest.pathExists then save path dest
    if let some file := manifest then Project.replaceFile (root / file.path) (← file.content.bytes)
  catch error =>
    for action in (← actions.get).reverse do
      try undo action catch _ => pure ()
    try IO.FS.removeFile jPath catch _ => pure ()
    throw error
  try IO.FS.removeFile jPath catch _ => pure ()
  for action in ← actions.get do
    if let .saved _ backup := action then
      try IO.FS.removeFile backup catch _ => pure ()
  for path in removals do
    prune root ((root / path).parent.getD root)

end Leanfran.Embed.Install
