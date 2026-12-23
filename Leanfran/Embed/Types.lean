import Lean.Data.Json
import Leanfran.Cli.Exit

open Lean System

namespace Leanfran.Embed

inductive ColumnUnit where
  | byte
  | utf16
  | codePoint
  deriving BEq, Inhabited

structure Settings where
  config : Json := Json.mkObj []
  require : Array Json := #[]
  packagesDir? : Option FilePath := none
  proved : Bool := false

structure Failure where
  code : UInt32
  message : String := ""
  output : String := ""
  deriving Inhabited

def Failure.content (message : String) (output : String := "") : Failure := {code := 254, message, output}

def Failure.environment (message : String) (output : String := "") : Failure := {code := 255, message, output}

def Failure.report (failure : Failure) : IO Unit := do
  let output := failure.output.trimAsciiEnd.toString
  unless output.isEmpty do IO.eprintln output
  unless failure.message.isEmpty do Cli.Exit.message failure.message

def sha256Tool : String := if Platform.isOSX then "shasum" else "sha256sum"

def sha256Args : Array String := if Platform.isOSX then #["-a", "256"] else #[]

def sha256Missing : IO (Option String) := do
  let probe ← (IO.Process.output {cmd := sha256Tool, args := sha256Args.push "/dev/null"}).toBaseIO
  if probe.toOption.any (·.exitCode == 0) then return none
  return some s!"{sha256Tool} is not on PATH; leanfran runs it to compute sha256 hashes"

def sha256 (text : String) : IO String := do
  let output ← IO.Process.run {cmd := sha256Tool, args := sha256Args} (some text)
  return (output.splitOn " ").head!

abbrev Packages := Array (String × Array (String × String))

private def Settings.hashWith (settings : Settings) (packages : Packages) (check : List (String × Json))
    (hash : String) : IO String := do
  if check.isEmpty && settings.require.isEmpty && settings.config == Json.mkObj [] then return hash
  let packages := if packages.isEmpty then [] else [("packages", toJson packages)]
  sha256 (Json.compress (Json.mkObj ([("config", settings.config), ("require", toJson settings.require),
    ("hash", toJson hash)] ++ packages ++ check)))

def Settings.inputs (settings : Settings) (packages : Packages) (hash : String) : IO String :=
  settings.hashWith packages (if settings.proved then [("check", Json.mkObj [("require", "proved")])] else []) hash

def Settings.proofInputs (settings : Settings) (packages : Packages) (hash : String) : IO String :=
  settings.hashWith packages [] hash

private def field? [FromJson α] (j : Json) (key : String) : Except String (Option α) :=
  match j.getObjVal? key with
  | .ok .null => pure none
  | .ok value => some <$> fromJson? value
  | .error _ => pure none

private def fieldD [FromJson α] (j : Json) (key : String) (default : α) : Except String α :=
  return (← field? j key).getD default

private def withOptional (fields : List (String × Json)) (optional : List (String × Option Json)) : Json :=
  Json.mkObj (fields ++ optional.filterMap fun (key, value) => value.map (key, ·))

structure Origin where
  file : String
  line : Nat
  column : Nat
  deriving FromJson, ToJson, Inhabited, BEq

structure SourceError where
  file : String
  line : Nat
  column : Nat
  message : String
  deriving FromJson, ToJson, Inhabited

structure MapEntry where
  offset : Nat
  line : Nat
  column : Nat
  deriving Inhabited

instance : ToJson MapEntry where
  toJson e := Json.arr #[toJson e.offset, toJson e.line, toJson e.column]

instance : FromJson MapEntry where
  fromJson? j := do
    let #[offset, line, column] ← j.getArr? | throw "expected [offset, line, column]"
    return {offset := ← fromJson? offset, line := ← fromJson? line, column := ← fromJson? column}

inductive Output where
  | dir (path : String)
  | file (path : String)
  deriving Inhabited

instance : ToJson Output where
  toJson
    | .dir path => Json.mkObj [("dir", toJson path)]
    | .file path => Json.mkObj [("file", toJson path)]

instance : FromJson Output where
  fromJson? j := do
    if let some path ← field? j "dir" then return .dir path
    if let some path ← field? j "file" then return .file path
    throw "expected {\"dir\": ...} or {\"file\": ...}"

def Output.dirPath : Output → String
  | .dir path => path
  | .file path => match (FilePath.mk path).parent with
    | some parent => parent.toString
    | none => "."

structure Block where
  name : String
  module : String
  path : String
  prelude : String
  text : String
  postlude : String
  map : Array MapEntry
  origin : Origin
  uses : Array String
  hash : String
  job : Json
  output : Output
  needsModels : Bool := false
  functions? : Option (Array String) := none
  /-- Whether `check` judges the theorems of the block. -/
  theorems : Bool := true
  deriving Inhabited

instance : ToJson Block where
  toJson b := withOptional [("name", toJson b.name), ("module", toJson b.module), ("path", toJson b.path),
    ("prelude", toJson b.prelude), ("text", toJson b.text), ("postlude", toJson b.postlude), ("map", toJson b.map),
    ("origin", toJson b.origin), ("uses", toJson b.uses), ("hash", toJson b.hash), ("job", b.job),
    ("output", toJson b.output)] [("needs_models", if b.needsModels then some true else none),
      ("functions", b.functions?.map toJson), ("theorems", if b.theorems then none else some false)]

instance : FromJson Block where
  fromJson? j := return {
    name := ← j.getObjValAs? String "name", module := ← j.getObjValAs? String "module"
    path := ← j.getObjValAs? String "path", prelude := ← j.getObjValAs? String "prelude"
    text := ← j.getObjValAs? String "text", postlude := ← j.getObjValAs? String "postlude"
    map := ← j.getObjValAs? (Array MapEntry) "map", origin := ← j.getObjValAs? Origin "origin"
    uses := ← j.getObjValAs? (Array String) "uses", hash := ← j.getObjValAs? String "hash"
    job := ← j.getObjVal? "job", output := ← j.getObjValAs? Output "output"
    needsModels := ← fieldD j "needs_models" false, functions? := ← field? j "functions"
    theorems := ← fieldD j "theorems" true}

structure WorkspaceFile where
  path : String
  text : String
  origin : Option Origin := none
  deriving Inhabited

instance : ToJson WorkspaceFile where
  toJson f := withOptional [("path", toJson f.path), ("text", toJson f.text)] [("origin", f.origin.map toJson)]

instance : FromJson WorkspaceFile where
  fromJson? j := return {
    path := ← j.getObjValAs? String "path", text := ← j.getObjValAs? String "text", origin := ← field? j "origin"}

structure Context where
  lang : String
  root : FilePath
  dir : FilePath
  state : FilePath
  workspace : FilePath
  app : FilePath
  lake : String
  verbose : Bool
  settings : Settings := {}
  csimp : String := ""
  lakefile : String := ""
  support : Array WorkspaceFile := #[]
  deriving Inhabited

def filesHash (files : Array WorkspaceFile) : IO String :=
  sha256 (Json.compress (toJson (files.map fun f => (f.path, f.text))))

structure ProjectFile where
  path : String
  text : String := ""
  block : Option String := none
  source : Option FilePath := none
  deriving Inhabited

instance : ToJson ProjectFile where
  toJson f := withOptional [("path", toJson f.path), ("text", toJson f.text)] [("block", f.block.map toJson)]

instance : FromJson ProjectFile where
  fromJson? j := return {
    path := ← j.getObjValAs? String "path", text := ← j.getObjValAs? String "text", block := ← field? j "block"}

structure Function where
  id : String
  labels : Array String
  hash : String
  origin : Origin
  data : Json := Json.mkObj []
  deriving Inhabited

instance : ToJson Function where
  toJson f := Json.mkObj [("id", toJson f.id), ("labels", toJson f.labels), ("hash", toJson f.hash),
    ("origin", toJson f.origin), ("data", f.data)]

instance : FromJson Function where
  fromJson? j := return {
    id := ← j.getObjValAs? String "id", labels := ← j.getObjValAs? (Array String) "labels"
    hash := ← j.getObjValAs? String "hash", origin := ← j.getObjValAs? Origin "origin"
    data := ← fieldD j "data" (Json.mkObj [])}

structure Scan where
  scope : Array String := #["."]
  require : Array Json := #[]
  inputs : String := ""
  blocks : Array Block := #[]
  workspace : Array WorkspaceFile := #[]
  files : Array ProjectFile := #[]
  stray : Array String := #[]
  functions : Array Function := #[]
  functionsError : Option SourceError := none
  proofInputs : String := ""
  theoremInputs : String := ""
  data : Json := Json.mkObj []
  deriving Inhabited

instance : ToJson Scan where
  toJson s := withOptional [("format", toJson (1 : Nat)), ("scope", toJson s.scope), ("require", toJson s.require),
    ("inputs", toJson s.inputs), ("blocks", toJson s.blocks), ("workspace", toJson s.workspace),
    ("files", toJson s.files), ("stray", toJson s.stray), ("functions", toJson s.functions),
    ("proof_inputs", toJson s.proofInputs)] [("functions_error", s.functionsError.map toJson),
    ("data", if s.data == Json.mkObj [] then none else some s.data)]

instance : FromJson Scan where
  fromJson? j := do
    unless (← j.getObjValAs? Nat "format") == 1 do throw "expected format 1"
    return {
      scope := ← j.getObjValAs? (Array String) "scope", require := ← fieldD j "require" #[]
      inputs := ← j.getObjValAs? String "inputs", blocks := ← j.getObjValAs? (Array Block) "blocks"
      workspace := ← j.getObjValAs? (Array WorkspaceFile) "workspace"
      files := ← j.getObjValAs? (Array ProjectFile) "files", stray := ← j.getObjValAs? (Array String) "stray"
      functions := ← j.getObjValAs? (Array Function) "functions"
      functionsError := ← field? j "functions_error"
      proofInputs := ← j.getObjValAs? String "proof_inputs"
      data := ← fieldD j "data" (Json.mkObj [])}

/-- `scan` with the functions that a later scan of the same blocks found. -/
def Scan.refresh (scan now : Scan) : Scan :=
  let blocks := scan.blocks.map fun block =>
    match now.blocks.find? (·.name == block.name) with
    | some found => {block with functions? := found.functions?}
    | none => block
  {scan with blocks, functions := now.functions, functionsError := now.functionsError, proofInputs := now.proofInputs}

def Scan.late (scan : Scan) : Array Block := Id.run do
  let mut names : Std.HashSet String := .ofList ((scan.blocks.filter (·.needsModels)).toList.map (·.name))
  let mut grew := true
  while grew do
    grew := false
    for block in scan.blocks do
      if !names.contains block.name && block.uses.any names.contains then
        names := names.insert block.name
        grew := true
  return scan.blocks.filter fun block => names.contains block.name

/-- `block` and the blocks that its `uses` reach. -/
def Scan.closure (scan : Scan) (block : Block) : Array Block := Id.run do
  let mut pending := #[block.name]
  let mut found : Array Block := #[]
  while let some name := pending.back? do
    pending := pending.pop
    if found.any (·.name == name) then continue
    let some b := scan.blocks.find? (·.name == name) | continue
    found := found.push b
    pending := pending ++ b.uses
  return found.qsort (·.name < ·.name)

def Scan.early (scan : Scan) : Array Block :=
  let late := scan.late
  scan.blocks.filter fun block => !late.any (·.name == block.name)

structure Generated where
  block : String
  stage : FilePath
  files : Array String
  summary : Json := Json.mkObj []
  deriving Inhabited

abbrev Summaries := Array (String × Json)

structure TranslateBlock where
  module : String
  files : Array String
  summary : Json
  deriving ToJson, FromJson

structure TranslateInput where
  workspace : FilePath
  scan : Scan
  blocks : Array (String × TranslateBlock)
  deriving Inhabited

instance : ToJson TranslateInput where
  toJson i := Json.mkObj [("format", toJson (1 : Nat)), ("workspace", toJson i.workspace.toString),
    ("scan", toJson i.scan), ("blocks", Json.mkObj (i.blocks.toList.map fun (name, b) => (name, toJson b)))]

/-- A part of a model module. Lean checks the module without the part when it rejects the part or each of
    `functions`, the functions that need it. -/
structure ModelPart where
  text : String
  functions : Array String
  deriving Inhabited

instance : ToJson ModelPart where
  toJson p := Json.mkObj [("text", toJson p.text), ("functions", toJson p.functions)]

instance : FromJson ModelPart where
  fromJson? j := return {text := ← j.getObjValAs? String "text", functions := ← j.getObjValAs? (Array String) "functions"}

structure ModelModule where
  module : String
  path : String
  /-- The text before `parts`, the whole text of a module without them. -/
  text : String
  parts : Array ModelPart := #[]
  /-- The text after `parts`. -/
  tail : String := ""
  functions : Array String := #[]
  deriving Inhabited

def ModelModule.source (m : ModelModule) : String :=
  m.text ++ String.join (m.parts.toList.map (·.text)) ++ m.tail

instance : ToJson ModelModule where
  toJson m := Json.mkObj <| [("module", toJson m.module), ("path", toJson m.path), ("text", toJson m.text),
    ("functions", toJson m.functions)] ++
    (if m.parts.isEmpty then [] else [("parts", toJson m.parts)]) ++
    (if m.tail.isEmpty then [] else [("tail", toJson m.tail)])

instance : FromJson ModelModule where
  fromJson? j := return {
    module := ← j.getObjValAs? String "module", path := ← j.getObjValAs? String "path"
    text := ← j.getObjValAs? String "text", parts := ← fieldD j "parts" #[], tail := ← fieldD j "tail" ""
    functions := ← fieldD j "functions" #[]}

inductive Doc where
  | json (value : Json)
  | arr (items : Array Doc)
  | obj (fields : List (String × Doc))
  deriving Inhabited

private def quote (text : String) : String := (Json.str text).compress

def objFields : Json → Array (String × Json)
  | .obj fields => fields.foldl (init := #[]) fun acc k v => acc.push (k, v)
  | _ => #[]

partial def Doc.ofJson : Json → Doc
  | .arr items => .arr (items.map Doc.ofJson)
  | .obj fields => .obj ((objFields (.obj fields)).toList.map fun (k, v) => (k, Doc.ofJson v))
  | value => .json value

partial def Doc.toJson : Doc → Json
  | .json value => value
  | .arr items => .arr (items.map Doc.toJson)
  | .obj fields => Json.mkObj (fields.map fun (k, v) => (k, Doc.toJson v))

partial def Doc.render (doc : Doc) (indent : String := "") : String :=
  let inner := indent ++ "  "
  match doc with
  | .json (.arr items) => Doc.render (.arr (items.map Doc.ofJson)) indent
  | .json (.obj fields) => Doc.render (Doc.ofJson (.obj fields)) indent
  | .json value => value.compress
  | .arr items =>
    let scalar := items.all fun
      | .json (.arr _) | .json (.obj _) | .arr _ | .obj _ => false
      | .json _ => true
    if items.isEmpty then "[]"
    else if scalar then "[" ++ ", ".intercalate (items.toList.map (·.render inner)) ++ "]"
    else "[\n" ++ ",\n".intercalate (items.toList.map fun item => inner ++ item.render inner) ++ "\n" ++ indent ++ "]"
  | .obj fields =>
    if fields.isEmpty then "{}"
    else "{\n" ++ ",\n".intercalate (fields.map fun (k, v) => s!"{inner}{quote k}: {v.render inner}") ++
      "\n" ++ indent ++ "}"

/-- The constant `spec` that generated code replaces by the function of the language that `extern`
    names, when the obligation `label` is proved. `module` defines `spec`. -/
structure Csimp where
  label : String
  spec : String
  extern : String
  module : String := ""
  deriving Inhabited, BEq, Repr

instance : FromJson Csimp where
  fromJson? j := return {
    label := ← j.getObjValAs? String "label", spec := ← j.getObjValAs? String "spec"
    extern := ← j.getObjValAs? String "extern", module := ← fieldD j "module" ""}

def Csimp.doc (c : Csimp) : Doc :=
  .obj [("label", .json (toJson c.label)), ("spec", .json (toJson c.spec)), ("module", .json (toJson c.module)),
    ("extern", .json (toJson c.extern))]

structure TranslatedFunction where
  id : String
  model : String
  dependencies : Array String := #[]
  csimp : Array Csimp := #[]
  error : Option SourceError := none
  data : Json := Json.mkObj []
  deriving Inhabited

instance : FromJson TranslatedFunction where
  fromJson? j := return {
    id := ← j.getObjValAs? String "id", model := ← j.getObjValAs? String "model"
    dependencies := ← fieldD j "dependencies" #[], csimp := ← fieldD j "csimp" #[], error := ← field? j "error"
    data := ← fieldD j "data" (Json.mkObj [])}

structure Translation where
  modules : Array ModelModule := #[]
  aggregates : Array ModelModule := #[]
  functions : Array TranslatedFunction := #[]
  blocked : Array String := #[]
  deriving Inhabited

instance : FromJson Translation where
  fromJson? j := do
    unless (← j.getObjValAs? Nat "format") == 1 do throw "expected format 1"
    return {
      modules := ← j.getObjValAs? (Array ModelModule) "modules"
      aggregates := ← j.getObjValAs? (Array ModelModule) "aggregates"
      functions := ← j.getObjValAs? (Array TranslatedFunction) "functions"
      blocked := ← fieldD j "blocked" #[]}

inductive Status where
  | proved
  | «sorry»
  | axioms
  | missing
  | mismatch
  | failed
  | unextracted
  | stale
  | removed
  deriving DecidableEq, Repr, Inhabited

def Status.all : Array Status :=
  #[.proved, .sorry, .axioms, .missing, .mismatch, .failed, .unextracted, .stale, .removed]

def Status.name : Status → String
  | .proved => "proved"
  | .sorry => "sorry"
  | .axioms => "axioms"
  | .missing => "missing"
  | .mismatch => "mismatch"
  | .failed => "failed"
  | .unextracted => "unextracted"
  | .stale => "stale"
  | .removed => "removed"

def Status.unmet (status : Status) : Bool :=
  status == .failed || status == .unextracted

instance : ToString Status := ⟨Status.name⟩

instance : ToJson Status := ⟨fun status => toJson status.name⟩

instance : FromJson Status where
  fromJson? j := do
    let text ← j.getStr?
    let some status := Status.all.find? (·.name == text) | throw s!"unknown status '{text}'"
    return status

structure LockObligation where
  label : String
  status : Status
  detail : String := ""
  axioms : Array String := #[]
  file : String := ""
  line : Nat := 0
  deriving Inhabited, BEq, Repr

def LockObligation.doc (o : LockObligation) : Doc :=
  .obj <| [("label", .json (toJson o.label)), ("status", .json (toJson o.status))] ++
    (if o.detail.isEmpty then [] else [("detail", .json (toJson o.detail))]) ++
    (if o.axioms.isEmpty then [] else [("axioms", .json (toJson o.axioms))]) ++
    (if o.file.isEmpty then [] else [("file", .json (toJson o.file)), ("line", .json (toJson o.line))])

instance : ToJson LockObligation := ⟨fun o => o.doc.toJson⟩

instance : FromJson LockObligation where
  fromJson? j := return {
    label := ← j.getObjValAs? String "label", status := ← j.getObjValAs? Status "status"
    detail := ← fieldD j "detail" "", axioms := ← fieldD j "axioms" #[]
    file := ← fieldD j "file" "", line := ← fieldD j "line" 0}

structure LockFunction where
  id : String
  source : String
  hash : String
  model : String
  dependencies : Array String := #[]
  obligations : Array LockObligation := #[]
  csimp : Array Csimp := #[]
  data : Json := Json.mkObj []
  deriving Inhabited

def LockFunction.doc (f : LockFunction) : Doc :=
  .obj <| [("id", .json (toJson f.id)), ("source", .json (toJson f.source)), ("hash", .json (toJson f.hash)),
    ("model", .json (toJson f.model)), ("dependencies", .json (toJson f.dependencies)),
    ("obligations", .arr (f.obligations.map (·.doc)))] ++
    (if f.csimp.isEmpty then [] else [("csimp", .arr (f.csimp.map (·.doc)))]) ++ [("data", .json f.data)]

instance : ToJson LockFunction := ⟨fun f => f.doc.toJson⟩

instance : FromJson LockFunction where
  fromJson? j := return {
    id := ← j.getObjValAs? String "id", source := ← j.getObjValAs? String "source"
    hash := ← j.getObjValAs? String "hash", model := ← j.getObjValAs? String "model"
    dependencies := ← fieldD j "dependencies" #[]
    obligations := ← j.getObjValAs? (Array LockObligation) "obligations"
    csimp := ← fieldD j "csimp" #[]
    data := ← fieldD j "data" (Json.mkObj [])}

structure LockInputs where
  compiler : String := ""
  library : String := ""
  host : String := ""
  proofs : String := ""
  deriving Inhabited, BEq, FromJson

def LockInputs.doc (i : LockInputs) : Doc :=
  .obj [("compiler", .json (toJson i.compiler)), ("library", .json (toJson i.library)),
    ("host", .json (toJson i.host)), ("proofs", .json (toJson i.proofs))]

instance : ToJson LockInputs := ⟨fun i => i.doc.toJson⟩

structure LockBlock where
  name : String
  source : String
  hash : String
  deriving FromJson, Inhabited, BEq, Repr

def LockBlock.doc (b : LockBlock) : Doc :=
  .obj [("name", .json (toJson b.name)), ("source", .json (toJson b.source)), ("hash", .json (toJson b.hash))]

structure LockTheorem where
  block : String
  name : String
  status : Status
  detail : String := ""
  axioms : Array String := #[]
  file : String
  line : Nat
  deriving Inhabited, BEq, Repr

def LockTheorem.before (a b : LockTheorem) : Bool :=
  a.block < b.block || (a.block == b.block && a.name < b.name)

def LockTheorem.doc (t : LockTheorem) : Doc :=
  .obj <| [("block", .json (toJson t.block)), ("name", .json (toJson t.name)), ("status", .json (toJson t.status))] ++
    (if t.detail.isEmpty then [] else [("detail", .json (toJson t.detail))]) ++
    (if t.axioms.isEmpty then [] else [("axioms", .json (toJson t.axioms))]) ++
    [("file", .json (toJson t.file)), ("line", .json (toJson t.line))]

instance : FromJson LockTheorem where
  fromJson? j := return {
    block := ← j.getObjValAs? String "block", name := ← j.getObjValAs? String "name"
    status := ← j.getObjValAs? Status "status", detail := ← fieldD j "detail" "", axioms := ← fieldD j "axioms" #[]
    file := ← j.getObjValAs? String "file", line := ← j.getObjValAs? Nat "line"}

structure LockSection where
  inputs : LockInputs := {}
  blocks? : Option (Array LockBlock) := none
  theorems : Array LockTheorem := #[]
  functions : Array LockFunction := #[]
  deriving Inhabited

def LockSection.doc (s : LockSection) : Doc :=
  let judged := match s.blocks? with
    | some blocks => [("blocks", .arr (blocks.map (·.doc))), ("theorems", .arr (s.theorems.map (·.doc)))]
    | none => []
  .obj ([("inputs", s.inputs.doc)] ++ judged ++ [("functions", .arr (s.functions.map (·.doc)))])

instance : ToJson LockSection := ⟨fun s => s.doc.toJson⟩

instance : FromJson LockSection where
  fromJson? j := return {
    inputs := ← j.getObjValAs? LockInputs "inputs"
    blocks? := ← field? j "blocks"
    theorems := (← fieldD (α := Array Json) j "theorems" #[]).filterMap fun t => (fromJson? t).toOption
    functions := (← j.getObjValAs? (Array Json) "functions").filterMap fun f => (fromJson? f).toOption}

namespace Rust

structure Item where
  rust : String
  hash : String
  deriving FromJson, ToJson, Inhabited, BEq, Repr

structure Spec where
  label : String
  spec : String
  block : String := ""
  blockHash : String := ""
  hash : String := ""
  deriving Inhabited, BEq, Repr

instance : ToJson Spec where
  toJson s := Json.mkObj [("label", toJson s.label), ("spec", toJson s.spec), ("spec_block", toJson s.block),
    ("spec_hash", toJson s.blockHash), ("hash", toJson s.hash)]

instance : FromJson Spec where
  fromJson? j := return {
    label := ← j.getObjValAs? String "label", spec := ← j.getObjValAs? String "spec"
    block := ← fieldD j "spec_block" "", blockHash := ← fieldD j "spec_hash" "", hash := ← fieldD j "hash" ""}

structure Data where
  instances : Array String := #[]
  items : Array Item := #[]
  specs : Array Spec := #[]
  deriving FromJson, ToJson, Inhabited, BEq, Repr

end Rust

def writeChanged (path : FilePath) (text : String) : IO Bool := do
  if (← (IO.FS.readFile path).toBaseIO).toOption == some text then return false
  if let some parent := path.parent then IO.FS.createDirAll parent
  IO.FS.writeFile path text
  return true

def relativeTo (base path : FilePath) : Option String :=
  if path == base then some "."
  else
    let pre := base.toString ++ "/"
    if path.toString.startsWith pre then some (path.toString.drop pre.length).toString else none

def display (root : FilePath) (file : String) : IO String := do
  let path := if (FilePath.mk file).isAbsolute then FilePath.mk file else root / file
  let cwd ← IO.currentDir
  let cwd := (← (IO.FS.realPath cwd).toBaseIO).toOption.getD cwd
  return (relativeTo cwd path).getD path.toString

def inScope (scope : Array String) (path : String) : Bool :=
  scope.any fun s => s == "." || path == s || path.startsWith (s ++ "/")

end Leanfran.Embed
