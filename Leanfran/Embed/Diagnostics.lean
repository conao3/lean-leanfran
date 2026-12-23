import Leanfran.Embed.Types

open Lean System

namespace Leanfran.Embed.Diagnostics

def unitLength (unit : ColumnUnit) (text : String) : Nat :=
  match unit with
  | .byte => text.utf8ByteSize
  | .codePoint => text.length
  | .utf16 => text.toList.foldl (fun n c => n + if c.val > 0xFFFF then 2 else 1) 0

private def lineStarts (bytes : ByteArray) : Array Nat := Id.run do
  let mut starts := #[0]
  for i in [0:bytes.size] do
    if bytes[i]! == 10 then starts := starts.push (i + 1)
  return starts

private def slice (bytes : ByteArray) (start stop : Nat) : String :=
  (String.fromUTF8? (bytes.extract start stop)).getD ""

structure Position where
  line : Nat
  column : Nat
  row : Nat

def locate (unit : ColumnUnit) (block : Block) (row col : Nat) : Position := Id.run do
  let r : Int := row - (block.prelude.toList.filter (· == '\n')).length
  let bytes := block.text.toUTF8
  let starts := lineStarts bytes
  if r < 1 || r.toNat > starts.size then
    return {line := block.origin.line, column := block.origin.column, row := r.toNat}
  let start := starts[r.toNat - 1]!
  let stop := starts[r.toNat]?.getD (bytes.size + 1) - 1
  let lineText := slice bytes start (min stop bytes.size)
  let o := start + (String.ofList (lineText.toList.take col)).utf8ByteSize
  let some entry := block.map.toList.reverse.find? (·.offset ≤ o)
    | return {line := block.origin.line, column := block.origin.column, row := r.toNat}
  return {line := entry.line, column := entry.column + unitLength unit (slice bytes entry.offset o), row := r.toNat}

private def severities : List String := ["error", "warning", "info"]

structure Message where
  path : String
  row : Nat
  column : Nat
  severity : String
  text : String

def Message.render (m : Message) : String :=
  s!"{m.path}:{m.row}:{m.column}: {m.severity}: {m.text}"

private def parseWithSeverity (line : String) : Option Message := Id.run do
  let parts := (line.splitOn ":").toArray
  for i in [1:parts.size] do
    if _ : i + 2 < parts.size then
      let some row := parts[i]!.toNat? | continue
      let some column := parts[i + 1]!.toNat? | continue
      let path := ":".intercalate (parts.extract 0 i).toList
      if path.isEmpty then continue
      let tail := (":".intercalate (parts.extract (i + 2) parts.size).toList).trimAscii.toString
      if let some severity := severities.find? (tail.startsWith s!"{·}: ") then
        return some {path, row, column, severity, text := (tail.drop (severity.length + 2)).trimAscii.toString}
  return none

private def parseLocated (rest : String) : Option (String × Nat × Nat × String) := Id.run do
  let parts := (rest.splitOn ":").toArray
  for requireSpace in [true, false] do
    for i in [1:parts.size] do
      if _ : i + 2 < parts.size then
        let some row := parts[i]!.toNat? | continue
        let some column := parts[i + 1]!.toNat? | continue
        let path := ":".intercalate (parts.extract 0 i).toList
        if path.isEmpty then continue
        let after := parts[i + 2]!
        if requireSpace && !after.isEmpty && !after.startsWith " " then continue
        let text := (":".intercalate (parts.extract (i + 2) parts.size).toList).trimAscii.toString
        return some (path, row, column, text)
  return none

def parse (line : String) : Option Message := do
  if let some severity := severities.find? (line.startsWith s!"{·}: ") then
    let (path, row, column, text) ← parseLocated (line.drop (severity.length + 2)).toString
    return {path, row, column, severity, text}
  parseWithSeverity line

def failure (code : UInt32) (text : String) : Failure :=
  let first := (text.splitOn "\n").headD ""
  if (parse first).isSome then {code, output := text} else {code, message := text}

def sourceFailure (root : FilePath) (error : SourceError) : IO Failure := do
  if error.file.isEmpty then return failure 254 error.message
  return .content "" s!"{← display root error.file}:{error.line}:{error.column}: error: {error.message}"

def unextracted (root : FilePath) (id : String) (error : SourceError) : IO String :=
  return s!"{← display root error.file}:{error.line}:{error.column}: error: unextracted {id}: {error.message}"

private partial def normalize (workspace : FilePath) (path : String) : String :=
  if path.startsWith "./" then normalize workspace (path.drop 2).toString
  else match relativeTo workspace path with
    | some relative => relative
    | none => path

private def duplicate (root : FilePath) (blocks : Array Block) (line : String) : IO (Option String) := do
  let [_, rest] := line.splitOn "import " | return none
  let [later, rest] := rest.splitOn " failed, environment already contains '" | return none
  let [name, earlier] := rest.splitOn "' from " | return none
  let some later := blocks.find? (·.module == later) | return none
  let some earlier := blocks.find? (·.module == earlier.trimAscii.toString) | return none
  return some (s!"{← display root later.origin.file}:{later.origin.line}:1: error: Lean blocks '{earlier.name}' " ++
    s!"({earlier.origin.file}:{earlier.origin.line}) and '{later.name}' both define '{name}'; " ++
    "the definitions of all Lean blocks share one namespace")

def remapLine (root workspace : FilePath) (unit : ColumnUnit) (blocks : Array Block) (files : Array WorkspaceFile)
    (line : String) : IO String := do
  if let some message ← duplicate root blocks line then return message
  let some message := parse line | return line
  let path := normalize workspace message.path
  if let some block := blocks.find? (·.path == path) then
    let pos := locate unit block message.row message.column
    return s!"{← display root block.origin.file}:{pos.line}:{pos.column}: {message.severity}: " ++
      s!"(lean block {block.name}, Lean {pos.row}:{message.column}) {message.text}"
  if path.startsWith "Proofs/" then
    return {message with path := ← display root s!"lean/{path}"}.render
  if let some file := files.find? (·.path == path) then
    if let some origin := file.origin then
      return s!"{← display root origin.file}:{origin.line}:{origin.column}: {message.severity}: " ++
        s!"(lean module {file.path}, Lean {message.row}:{message.column}) {message.text}"
  return message.render

def remap (root workspace : FilePath) (unit : ColumnUnit) (blocks : Array Block) (files : Array WorkspaceFile)
    (verbose : Bool) (output : String) : IO String := do
  let lines := (output.splitOn "\n").filter fun line => verbose || !line.startsWith "trace:"
  return "\n".intercalate (← lines.mapM (remapLine root workspace unit blocks files))

end Leanfran.Embed.Diagnostics
