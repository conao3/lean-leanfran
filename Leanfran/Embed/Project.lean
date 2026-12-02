import Leanfran.Embed.Backend

open Lean System

namespace Leanfran.Embed.Project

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

partial def findUp (file : String) (dir : FilePath) : IO (Option FilePath) := do
  if ← (dir / file).pathExists then return some dir
  match dir.parent with
  | some parent => if parent == dir then return none else findUp file parent
  | none => return none

def start (dir : FilePath) : IO (Except Failure FilePath) := do
  match ← (IO.FS.realPath dir).toBaseIO with
  | .ok path => if ← path.isDir then return .ok path
  | .error _ => pure ()
  return .error (.content s!"not a directory: {dir}")

def root (lang : String) (projectFile? : Option String) (dir : FilePath) : IO (Except Failure FilePath) := do
  if let some root ← findUp Config.fileName dir then return .ok root
  if let some file := projectFile? then
    if let some root ← findUp file dir then return .ok root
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
