import Leanfran.Embed.Backend

open Lean System

namespace Leanfran.Embed.Project

structure StateFile where
  name : String
  format : String
  version : Nat

abbrev Sections := Array (String × Json)

def StateFile.read (file : StateFile) (root : FilePath) (invalid : String) : IO (Except Failure Sections) := do
  let text ← match ← (IO.FS.readFile (root / file.name)).toBaseIO with
    | .ok text => pure text
    | .error (.noFileOrDirectory ..) => return .ok #[]
    | .error error => return .error (.environment (toString error))
  let .ok json := Json.parse text | return .error (.content invalid)
  unless (json.getObjValAs? String "format").toOption == some file.format do return .error (.content invalid)
  unless (json.getObjValAs? Nat "version").toOption == some file.version do
    return .error (.content s!"unsupported version of {file.name}; expected {file.version}")
  let .ok (.obj fields) := json.getObjVal? "languages" | return .error (.content invalid)
  return .ok fields.toArray

/-- Preserve fields from other language packages even when their schema differs from ours. -/
def sectionDoc [FromJson α] (encode : α → Doc) (value : Json) : Doc :=
  match fromJson? value with
  | .ok sectionValue =>
    let doc := encode sectionValue
    if doc.toJson == value then doc else .ofJson value
  | .error _ => .ofJson value

def StateFile.render (file : StateFile) (sections : Sections) (lang : String) (mine : Option Doc)
    (decode : Json → Doc) : String :=
  let others := sections.filter (·.1 != lang) |>.map fun (k, v) => (k, decode v)
  let languages := (others ++ (mine.map fun doc => (lang, doc)).toArray).qsort (·.1 < ·.1)
  Doc.render (.obj [("format", .json (toJson file.format)), ("version", .json (toJson file.version)),
    ("languages", .obj languages.toList)]) ++ "\n"

def checkDirectory (root path : FilePath) : IO (Except Failure Unit) := do
  let mut parent := path
  while parent != root && parent.toString.length > root.toString.length do
    match ← parent.symlinkMetadata.toBaseIO with
    | .ok info =>
      unless info.type == .dir do
        return .error (.content s!"expected a project directory at {parent}")
    | .error (.noFileOrDirectory ..) => pure ()
    | .error error => return .error (.environment (toString error))
    let some next := parent.parent | break
    parent := next
  return .ok ()

/-- Check each component without following links, including dangling links at the destination. -/
def checkFile (root : FilePath) (name : String) : IO (Except Failure Unit) := do
  let path := FilePath.mk name
  if path.isAbsolute || name.contains (Char.ofNat 0) || (name.splitOn "/").any (fun p => p == ".." || p.isEmpty) ||
      path.fileName.isNone || name.endsWith "/." || name == "." then
    return .error (.content s!"expected a project-relative file path, got '{name}'")
  let dest := root / path
  if let .error failure ← checkDirectory root (dest.parent.getD root) then return .error failure
  match ← dest.symlinkMetadata.toBaseIO with
  | .ok info =>
    unless info.type == .file do return .error (.content s!"expected a regular file at {dest}")
  | .error (.noFileOrDirectory ..) => pure ()
  | .error error => return .error (.environment (toString error))
  return .ok ()

/-- Publish a complete file with a single rename on its destination filesystem. -/
def replaceFile (dest : FilePath) (bytes : ByteArray) : IO Unit := do
  let temp := (dest.parent.getD ".") / s!".leanfran-{← IO.Process.getPID}-{← IO.rand 0 (2^64 - 1)}.tmp"
  let handle ← IO.FS.Handle.mk temp .writeNew
  try
    handle.write bytes
    handle.flush
    IO.FS.rename temp dest
  catch error =>
    try IO.FS.removeFile temp catch _ => pure ()
    throw error

partial def findUp (file : String) (dir : FilePath) : IO (Option FilePath) := do
  if ← (dir / file).pathExists then return some dir
  match dir.parent with
  | some parent => if parent == dir then return none else findUp file parent
  | none => return none

/-- The files of `dir` that `file` names: a name, or `*.` and an extension. -/
private def matching (file : String) (dir : FilePath) : IO (Array String) := do
  let some extension := file.dropPrefix? "*." | return if ← (dir / file).pathExists then #[file] else #[]
  -- A directory above the project can be unreadable.
  let .ok entries ← dir.readDir.toBaseIO | return #[]
  let files ← entries.filterM fun entry =>
    return entry.path.extension == some extension.toString && !(← entry.path.isDir)
  return files.map (·.fileName) |>.qsort (· < ·)

/-- The nearest directory with a file that `file` names. It must be the only one. -/
private partial def findProject (lang file : String) (dir : FilePath) : IO (Except Failure (Option FilePath)) := do
  let files ← matching file dir
  if files.size > 1 then
    return .error (.content (s!"{dir} has several project files: {", ".intercalate files.toList}; " ++
      s!"create {Config.fileName} with an [embed.{lang}] table in the project root"))
  if files.size == 1 then return .ok (some dir)
  match dir.parent with
  | some parent => if parent == dir then return .ok none else findProject lang file parent
  | none => return .ok none

def start (dir : FilePath) : IO (Except Failure FilePath) := do
  match ← (IO.FS.realPath dir).toBaseIO with
  | .ok path => if ← path.isDir then return .ok path
  | .error _ => pure ()
  return .error (.content s!"not a directory: {dir}")

def root (lang : String) (projectFile? : Option String) (dir : FilePath) : IO (Except Failure FilePath) := do
  if let some root ← findUp Config.fileName dir then return .ok root
  if let some file := projectFile? then
    match ← findProject lang file dir with
    | .ok (some root) => return .ok root
    | .ok none => pure ()
    | .error failure => return .error failure
  match projectFile? with
  | some file => return .error (.content s!"no {Config.fileName} or {file} in {dir} or a directory above it")
  | none => return .error (.content
      s!"no {Config.fileName} in {dir} or a directory above it; create one with an [embed.{lang}] table")

def loadSettings (lang : String) (languages : Array Config.Language) (root : FilePath) :
    IO (Except Failure Settings) := do
  match ← Config.load root languages with
  | .error message => return .error (.content "" message)
  | .ok none => return .ok {}
  | .ok (some config) => return .ok {
      config := (config.embed? lang).getD (Json.mkObj []), require := config.require, proved := config.proved
      packagesDir? := config.packagesDir?.map (root / ·)}

def settings (backend : Backend) (root : FilePath) : IO (Except Failure Settings) :=
  loadSettings backend.lang backend.languages root

def stateDir (root : FilePath) : FilePath := root / ".leanfran"

def prepare (backend : Backend) (ctx : Context) : IO (Except Failure Unit) := do
  if let .error failure ← checkDirectory ctx.root ctx.workspace then return .error failure
  let dir := stateDir ctx.root
  IO.FS.createDirAll dir
  if let .error failure ← checkFile ctx.root ".leanfran/.gitignore" then return .error failure
  let ignore := dir / ".gitignore"
  let current ← match ← (IO.FS.readFile ignore).toBaseIO with
    | .ok text => pure text
    | .error _ => pure ""
  let lines := current.splitOn "\n" |>.map (·.trimAscii.toString)
  let missing := (#["/lock"] ++ backend.ignored).filter (!lines.contains ·)
  unless missing.isEmpty do
    let base := if current.isEmpty || current.endsWith "\n" then current else current ++ "\n"
    IO.FS.writeFile ignore (base ++ String.join (missing.toList.map (· ++ "\n")))
  return .ok ()

def withLock (root : FilePath) (exclusive : Bool) (action : IO α) : IO α := do
  let dir := stateDir root
  if !exclusive && !(← (dir / "lock").pathExists) then return ← action
  IO.FS.createDirAll dir
  let handle ← IO.FS.Handle.mk (dir / "lock") .append
  handle.lock (exclusive := exclusive)
  try action finally handle.unlock

end Leanfran.Embed.Project
