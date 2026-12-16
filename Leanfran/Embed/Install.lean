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

def owned (backend : Backend) (root : FilePath) (known : Std.HashSet String) (path : String) : IO Bool := do
  if !(← (root / path).pathExists) || known.contains path then return true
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

/-- Record each filesystem change before attempting the next one. The manifest commits the batch. -/
def install (root : FilePath) (placements : Array Placement) (removals : Array String)
    (manifest : Option Placement) : IO Unit := do
  let pid ← IO.Process.getPID
  let actions ← IO.mkRef (#[] : Array Action)
  let save := fun (dest : FilePath) => do
    let backup := (dest.parent.getD root) / s!".leanfran-{pid}-{(← actions.get).size}.previous"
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
      if ← dest.pathExists then save dest
      else actions.modify (·.push (.created dest))
      Project.replaceFile dest (← placement.content.bytes)
    for path in removals do
      let dest := root / path
      if ← dest.pathExists then save dest
    if let some file := manifest then Project.replaceFile (root / file.path) (← file.content.bytes)
  catch error =>
    for action in (← actions.get).reverse do
      try undo action catch _ => pure ()
    throw error
  for action in ← actions.get do
    if let .saved _ backup := action then
      try IO.FS.removeFile backup catch _ => pure ()
  for path in removals do
    prune root ((root / path).parent.getD root)

end Leanfran.Embed.Install
