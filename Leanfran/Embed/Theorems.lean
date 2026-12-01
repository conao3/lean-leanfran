import Leanfran.Embed.Verify

open Lean System

namespace Leanfran.Embed.Theorems

structure Row where
  block : String
  name? : Option String := none
  status : Status

def Row.text (row : Row) : String :=
  s!"{row.block} [{row.name?.getD "theorems"}]: {row.status}"

instance : ToJson Row where
  toJson row := Json.mkObj <| [("block", toJson row.block), ("status", toJson row.status)] ++
    (row.name?.map fun name => ("name", toJson name)).toList

def Row.ofTheorem (t : LockTheorem) : Row := {block := t.block, name? := t.name, status := t.status}

def unmet (require : Bool) (rows : Array Row) : Bool :=
  rows.any fun row => require || row.status.unmet || row.status == .stale

private def closure (scan : Scan) (block : Block) : Array Block := Id.run do
  let mut pending := #[block.name]
  let mut found : Array Block := #[]
  while let some name := pending.back? do
    pending := pending.pop
    if found.any (·.name == name) then continue
    let some b := scan.blocks.find? (·.name == name) | continue
    found := found.push b
    pending := pending ++ b.uses
  return found.qsort (·.name < ·.name)

def blocks (backend : Backend) (root : FilePath) (scan : Scan) : IO (Except Failure (Array LockBlock)) := do
  if scan.blocks.isEmpty then return .ok #[]
  let late := scan.late
  let recorded : Std.HashMap String String := .ofList
    (← scan.blocks.toList.mapM fun b => return (b.name, ← Manifest.recordedHash scan late b))
  let mut proofs := #[]
  unless late.isEmpty do
    match ← Verify.proofSources root with
    | .ok sources => proofs := sources.map fun (_, path, text) => (path, text)
    | .error failure => return .error failure
  let library ← Sync.filesHash backend.supportFiles
  let mut result := #[]
  for block in scan.blocks.qsort (·.name < ·.name) do
    let used := (closure scan block).map fun b => (b.name, recorded.getD b.name "")
    let ownProofs := if late.any (·.name == block.name) then proofs else #[]
    let hash ← sha256 (Json.compress (toJson
      ((backend.compiler, library, scan.theoremInputs), toJson scan.require, used, ownProofs)))
    result := result.push {name := block.name, source := block.origin.file, hash}
  return .ok result

def status (section? : Option LockSection) (current : Array LockBlock) (stale : Array String) (require : Bool) :
    Array Row := Id.run do
  if section?.isNone && !require then return #[]
  let judged := (section?.bind (·.blocks?)).getD #[]
  let mut rows := #[]
  for block in current do
    if judged.any (fun b => b.name == block.name && b.hash == block.hash) then
      rows := rows ++ (((section?.map (·.theorems)).getD #[]).filter (·.block == block.name)).map Row.ofTheorem
    else unless stale.contains block.name do rows := rows.push {block := block.name, status := .stale}
  return rows

structure Judgement where
  module : String
  name : String
  status : Status
  detail : String
  axioms : Array String
  line : Nat
  column : Nat

instance : FromJson Judgement where
  fromJson? j := return {
    module := ← j.getObjValAs? String "module", name := ← j.getObjValAs? String "name"
    status := ← j.getObjValAs? Status "status", line := ← j.getObjValAs? Nat "line", column := ← j.getObjValAs? Nat "column"
    detail := (j.getObjValAs? String "detail").toOption.getD ""
    axioms := (j.getObjValAs? (Array String) "axioms").toOption.getD #[]}

private def localName (block : Block) (name : String) : String :=
  match block.job.getObjValAs? String "namespace" with
  | .ok ns => (name.dropPrefix s!"{ns}.").toString
  | .error _ => name

def judge (backend : Backend) (ctx : Context) (scan : Scan) : ExceptT Failure IO (Array LockTheorem) := do
  if scan.blocks.isEmpty then return #[]
  let args := #["env", ctx.app.toString, "--lang", ctx.lang, "theorems", "check", "--output", "json", "--modules"] ++
    scan.blocks.map (·.module)
  let output ← IO.Process.output {cmd := ctx.lake, cwd := some ctx.workspace, args}
  unless output.exitCode == 0 || output.exitCode == Cli.Exit.unmet do
    throw (.environment s!"leanfran --lang {ctx.lang} theorems check exited with {output.exitCode}" output.stderr)
  let judged ← match Json.parse output.stdout >>= fromJson? (α := Array Judgement) with
    | .ok judged => pure judged
    | .error _ => throw (.environment s!"invalid theorems check response: {output.stdout}")
  let mut result := #[]
  for j in judged do
    let some block := scan.blocks.find? (·.module == j.module)
      | throw (.environment s!"invalid theorems check response: {output.stdout}")
    if j.status.unmet then
      IO.eprintln (← Diagnostics.remapLine ctx.root ctx.workspace backend.columnUnit scan.blocks scan.workspace
        s!"{block.path}:{j.line}:{j.column}: error: {j.detail}")
    let position := Diagnostics.locate backend.columnUnit block j.line j.column
    result := result.push {
      block := block.name, name := localName block j.name, status := j.status, detail := j.detail, axioms := j.axioms
      file := block.origin.file, line := position.line}
  return result

end Leanfran.Embed.Theorems
