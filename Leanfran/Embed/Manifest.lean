import Leanfran.Embed.Types

open Lean System

namespace Leanfran.Embed.Manifest

def fileName := "leanfran.manifest.json"

structure BlockEntry where
  name : String
  source : String
  hash : String
  support : String := ""
  files : Array String
  deriving Inhabited, BEq

def BlockEntry.doc (b : BlockEntry) : Doc :=
  .obj <| [("name", .json (toJson b.name)), ("source", .json (toJson b.source)), ("hash", .json (toJson b.hash))] ++
    (if b.support.isEmpty then [] else [("support", .json (toJson b.support))]) ++ [("files", .json (toJson b.files))]

instance : ToJson BlockEntry := ⟨fun b => b.doc.toJson⟩

instance : FromJson BlockEntry where
  fromJson? j := return {
    name := ← j.getObjValAs? String "name", source := ← j.getObjValAs? String "source"
    hash := ← j.getObjValAs? String "hash", support := ((j.getObjValAs? String "support").toOption).getD ""
    files := ← j.getObjValAs? (Array String) "files"}

structure Section where
  compiler : String := ""
  require : Array Json := #[]
  inputs : String := ""
  blocks : Array BlockEntry := #[]
  files : Array String := #[]
  deriving FromJson, ToJson, Inhabited, BEq

structure Manifest where
  languages : Array (String × Json) := #[]
  deriving Inhabited

def Manifest.section? (manifest : Manifest) (lang : String) : Option Section :=
  (manifest.languages.find? (·.1 == lang)).bind fun (_, json) => (fromJson? json).toOption

def Manifest.files (manifest : Manifest) (lang : String) : Array String :=
  match manifest.section? lang with
  | some s => s.files ++ s.blocks.flatMap (·.files)
  | none => #[]

def read (root : FilePath) : IO Manifest := do
  let .ok text ← (IO.FS.readFile (root / fileName)).toBaseIO | return {}
  let parsed : Except String Manifest := do
    let json ← Json.parse text
    unless (json.getObjValAs? String "format").toOption == some "leanfran-manifest" do return {}
    let languages ← json.getObjVal? "languages"
    return {languages := objFields languages}
  return parsed.toOption.getD {}

def sectionDoc (s : Section) : Doc :=
  .obj [("compiler", .json (toJson s.compiler)), ("require", .json (toJson s.require)),
    ("inputs", .json (toJson s.inputs)), ("blocks", .arr (s.blocks.map (·.doc))),
    ("files", .json (toJson s.files))]

def render (manifest : Manifest) (lang : String) (s : Option Section) : String :=
  let others := manifest.languages.filter (·.1 != lang) |>.map fun (k, v) =>
    match fromJson? (α := Section) v with
    | .ok s => (k, if (sectionDoc s).toJson == v then sectionDoc s else .ofJson v)
    | .error _ => (k, .ofJson v)
  let mine := match s with
    | some s => #[(lang, sectionDoc s)]
    | none => #[]
  let languages := (others ++ mine).qsort (·.1 < ·.1)
  Doc.render (.obj [("format", .json (toJson "leanfran-manifest")), ("version", .json (toJson (1 : Nat))),
    ("languages", .obj languages.toList)]) ++ "\n"

def recordedHash (scan : Scan) (late : Array Block) (block : Block) : IO String := do
  unless late.any (·.name == block.name) do return block.hash
  let needed := scan.functions.filter fun f => block.functions?.all (·.contains f.id)
  sha256 (Json.compress (toJson (block.hash, scan.proofInputs, (needed.map fun f => (f.id, f.hash)).qsort (·.1 < ·.1))))

structure BlockRow where
  name : String
  status : String
  file? : Option String := none
  changed : Bool := false

def BlockRow.text (row : BlockRow) : String :=
  s!"{row.name}: {row.status}" ++ (row.file?.map (s!" {·}")).getD ""

instance : ToJson BlockRow where
  toJson row := Json.mkObj <| [("name", toJson row.name), ("status", toJson row.status)] ++
    (row.file?.map fun file => ("file", toJson file)).toList ++
    if row.changed then [("changed", toJson true)] else []

def blockStatus (root : FilePath) (lang : String) (compiler : String) (supports : Array (String × String))
    (manifest : Manifest) (scan : Scan) : IO (Array BlockRow) := do
  let s := manifest.section? lang
  let late := scan.late
  let sectionFresh := s.any fun s => s.compiler == compiler && s.require == scan.require &&
    s.inputs == scan.inputs
  let mut rows : Array BlockRow := #[]
  for block in scan.blocks do
    let entry := s.bind fun s => s.blocks.find? (·.name == block.name)
    match entry with
    | some entry =>
      let changed := entry.hash != (← recordedHash scan late block)
      if !sectionFresh || changed || !supports.contains (entry.name, entry.support) then
        rows := rows.push {name := block.name, status := "stale", changed}
      else
        let missing ← entry.files.filterM fun (file : String) => return !(← (root / file).pathExists)
        if let some file := missing[0]? then rows := rows.push {name := block.name, status := "missing", file? := some file}
    | none => rows := rows.push {name := block.name, status := "stale", changed := true}
  if let some s := s then
    for file in s.files do
      unless !inScope scan.scope file || (← (root / file).pathExists) do
        rows := rows.push {name := lang, status := "missing", file? := some file}
    for entry in s.blocks do
      if inScope scan.scope entry.source && !scan.blocks.any (·.name == entry.name) then
        rows := rows.push {name := entry.name, status := "removed"}
  let known : Std.HashSet String := .ofList (manifest.files lang ++ scan.files.map (·.path) ++ scan.blocks.filterMap fun b =>
    match b.output with
    | .file path => some path
    | .dir _ => none).toList
  for path in scan.stray do
    if !known.contains path && (← (root / path).pathExists) then rows := rows.push {name := path, status := "removed"}
  return rows.qsort (·.name < ·.name)

end Leanfran.Embed.Manifest
