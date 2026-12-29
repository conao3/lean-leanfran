import Lake.Toml.Load
import Leanfran.Embed.Types

open Lean Lake System

namespace Leanfran.Config

def fileName : String := "leanfran.toml"

structure Source where
  file : String
  text : String
  deriving Inhabited

abbrev Read := ReaderT Source (Except String)

def Source.error (source : Source) (pos : String.Pos.Raw) (message : String) : String :=
  let pos := source.text.toFileMap.toPosition pos
  s!"{source.file}:{pos.line}:{pos.column + 1}: error: {message}"

def failAt (ref : Syntax) (message : String) : Read α := do
  throw ((← read).error (ref.getPos?.getD 0) message)

def keyPos (text : String) (key : String) (ref : Syntax) : String.Pos.Raw :=
  let pos := ref.getPos?.getD 0
  let before := (String.Pos.Raw.extract text 0 pos).trimAsciiEnd.toString
  if before.endsWith "=" then
    let before := (before.dropEnd 1).trimAsciiEnd.toString
    if before.endsWith key then ⟨before.utf8ByteSize - key.utf8ByteSize⟩ else pos
  else pos

def failKey (key : String) (ref : Syntax) (message : String) : Read α := do
  let source ← read
  throw (source.error (keyPos source.text key ref) message)

def keyString : Name → String
  | .str .anonymous s => s
  | n => n.toString (escape := false)

def known (table : Toml.Table) (keys : List String) : Read Unit :=
  for (key, value) in table.items do
    unless keys.contains (keyString key) do failKey (keyString key) value.ref s!"unknown key '{keyString key}'"

def string? (table : Toml.Table) (key : Name) : Read (Option String) :=
  match table.find? key with
  | some (.string _ value) => pure (some value)
  | none => pure none
  | some value => failAt value.ref s!"'{keyString key}' must be a string"

def string (ref : Syntax) (table : Toml.Table) (key : Name) : Read String := do
  match ← string? table key with
  | some value => pure value
  | none => failAt ref s!"'{keyString key}' is required"

def tables (table : Toml.Table) (key : Name) : Read (Array (Syntax × Toml.Table)) :=
  let expected {α : Type} (ref : Syntax) : Read α :=
    failAt ref s!"'{keyString key}' must be an array of tables ([[{keyString key}]])"
  match table.find? key with
  | none => pure #[]
  | some (.array _ values) => values.mapM fun
    | .table ref t => pure (ref, t)
    | value => expected value.ref
  | some value => expected value.ref

def table? (table : Toml.Table) (key : Name) : Read (Option (Syntax × Toml.Table)) :=
  match table.find? key with
  | none => pure none
  | some (.table ref t) => pure (some (ref, t))
  | some value => failAt value.ref s!"'{keyString key}' must be a table ([{keyString key}])"

partial def json : Toml.Value → Json
  | .string _ value => .str value
  | .integer _ value => toJson value
  | .float _ value => (JsonNumber.fromFloat? value).elim (fun _ => .null) .num
  | .boolean _ value => .bool value
  | .dateTime _ value => .str (toString value)
  | .array _ values => .arr (values.map json)
  | .table' _ table => Json.mkObj (table.items.toList.map fun (k, v) => (keyString k, json v))

inductive Kind where
  | string
  | strings
  | paths
  | patterns
  | outputDir
  | choices (values : Array String)
  deriving BEq, Inhabited

structure Key where
  name : String
  kind : Kind

structure Language where
  name : String
  keys : Array Key := #[]
  modules : Array String := #[]

def languages : Array Language := #[
  {name := "rust", keys := #[{name := "paths", kind := .paths}], modules := #["LeanRustGen", "LeanRustCsimp"]},
  {name := "python", keys := #[{name := "paths", kind := .paths}], modules := hosted "Python"},
  {name := "typescript", keys := #[{name := "paths", kind := .paths}, {name := "tag-key", kind := .string},
    {name := "option", kind := .choices #["null", "undefined"]}], modules := hosted "Ts"},
  {name := "clojure", keys := #[{name := "paths", kind := .paths}, {name := "tag-key", kind := .string},
    {name := "target", kind := .choices #["clj", "cljc"]}],
   modules := #["LeanCljEmbed", "LeanCljCsimp", "LeanCljModel", "Clj"]},
  {name := "php", keys := #[{name := "paths", kind := .paths}], modules := hosted "Php"},
  {name := "go", keys := #[{name := "paths", kind := .paths}], modules := hosted "Go"},
  {name := "c", keys := #[{name := "sources", kind := .patterns}, {name := "lean-files", kind := .patterns},
    {name := "cflags", kind := .strings}, {name := "output-dir", kind := .outputDir}]
   modules := #["LeanfranBlocks", "LeanCCsimp", "LeanfranExport", "LeanfranModels", "LeanfranProject", "LeanfranC", "LeanCLib", "LeanCModel"]},
  {name := "java", keys := #[{name := "paths", kind := .paths}, {name := "classpath", kind := .string}],
   modules := hosted "Java"},
  {name := "ruby", keys := #[{name := "paths", kind := .paths}], modules := hosted "Ruby"},
  {name := "swift", keys := #[{name := "paths", kind := .paths}], modules := hosted "Swift"},
  {name := "csharp", keys := #[{name := "paths", kind := .paths}, {name := "cli", kind := .string}],
   modules := hosted "CSharp"},
  {name := "elixir", keys := #[{name := "paths", kind := .paths}, {name := "ebin", kind := .string}],
   modules := hosted "Elixir"},
  {name := "kotlin", keys := #[{name := "paths", kind := .paths}, {name := "classpath", kind := .string},
    {name := "compiler", kind := .string}, {name := "libraries", kind := .strings},
    {name := "language-version", kind := .string}], modules := hosted "Kotlin"},
  {name := "dart", keys := #[{name := "paths", kind := .paths}, {name := "cli", kind := .string}],
   modules := hosted "Dart"},
  {name := "zig", keys := #[{name := "paths", kind := .paths}, {name := "cli", kind := .string}],
   modules := hosted "Zig"},
  {name := "cpp", keys := #[{name := "sources", kind := .patterns}, {name := "output-dir", kind := .outputDir},
    {name := "namespace", kind := .string}, {name := "compile-commands", kind := .string},
    {name := "cxxflags", kind := .strings}, {name := "clang", kind := .string}], modules := hosted "Cpp"}]
where
  hosted (language : String) := #["Embed", "Models", "Csimp", "Lib", "Model"].map fun kind => s!"Lean{language}{kind}"

structure Embed where
  lang : String
  config : Json
  deriving Inhabited

structure Config where
  source : Source := default
  proved : Bool := false
  require : Array Json := #[]
  packagesDir? : Option String := none
  embed : Array Embed := #[]
  generate : Array (Syntax × Toml.Table) := #[]
  deriving Inhabited

def Config.embed? (config : Config) (lang : String) : Option Json :=
  (config.embed.find? (·.lang == lang)).map (·.config)

def inProject (ref : Syntax) (path : String) (root : Bool) : Read Unit := do
  let parts := (path.splitOn "/").filter fun p => p != "."
  if (FilePath.mk path).isAbsolute || path.isEmpty || (parts.isEmpty && !root) ||
      parts.any (fun part => part.isEmpty || part == ".." || part.contains '\x00') then
    failAt ref s!"expected a path inside the project, got '{path}'"

def checkOutputDir (ref : Syntax) (text : String) (root : Bool) : Read Unit := do
  inProject ref text root
  let first := ((text.splitOn "/").filter fun p => p != ".").head?.getD ""
  if [".leanfran", ".git", fileName].contains first.toLower then failAt ref s!"reserved output path '{text}'"

private def checkKey (key : Key) (value : Toml.Value) : Read Unit := do
  let strings (value : Toml.Value) : Read (Array (Syntax × String)) :=
    let expected {α : Type} (ref : Syntax) : Read α := failAt ref s!"'{key.name}' must be an array of strings"
    match value with
    | .array _ values => values.mapM fun
      | .string ref text => pure (ref, text)
      | value => expected value.ref
    | value => expected value.ref
  match key.kind with
  | .strings => discard <| strings value
  | .paths =>
    let paths ← strings value
    if paths.isEmpty then failAt value.ref s!"'{key.name}' is empty"
    for (ref, path) in paths do inProject ref path true
  | .patterns => for (ref, path) in ← strings value do inProject ref path false
  | .choices choices =>
    let .string ref text := value | failAt value.ref s!"'{key.name}' must be a string"
    unless choices.contains text do
      let expected := " or ".intercalate (choices.toList.map (fun choice => (Json.str choice).compress))
      failAt ref s!"'{key.name}' must be {expected}"
  | kind =>
    let .string ref text := value | failAt value.ref s!"'{key.name}' must be a string"
    if kind == .outputDir then
      checkOutputDir ref text false

private def embedTable (languages : Array Language) (table : Toml.Table) : Read (Array Embed) := do
  let some (_, tables) ← table? table `embed | return #[]
  tables.items.mapM fun (name, value) => do
    let lang := keyString name
    let some language := languages.find? (·.name == lang)
      | failKey lang value.ref
          s!"'{lang}' is not a language of [embed]; expected {", ".intercalate (languages.map (·.name)).toList}"
    let .table _ table := value | failAt value.ref s!"'{lang}' must be a table ([embed.{lang}])"
    let keys := language.keys.push {name := "export-lean-dir", kind := .outputDir}
    known table (keys.map (fun key => key.name)).toList
    for key in keys do
      if let some value := table.find? (.mkSimple key.name) then checkKey key value
    return {lang, config := json value}

private def requireTables (table : Toml.Table) : Read (Array Json) := do
  (← tables table `require).mapM fun (ref, dep) => do
    discard <| string ref dep `name
    discard <| string? dep `path
    return json (.table ref dep)

private def check (table : Toml.Table) : Read Bool := do
  let some (_, check) ← table? table `check | return false
  known check ["require"]
  match check.find? `require with
  | none => return false
  | some (.string _ "proved") => return true
  | some value => failAt value.ref "'require' must be \"proved\""

private def lake (table : Toml.Table) : Read (Option String) := do
  let some (_, lake) ← table? table `lake | return none
  known lake ["packages-dir"]
  let some value := lake.find? `«packages-dir» | return none
  let .string ref dir := value | failAt value.ref "'packages-dir' must be a string"
  if dir.isEmpty then failAt ref "'packages-dir' is empty"
  return some dir

private def moved (table : Toml.Table) : Read Unit := do
  for (old, new) in [("sources", "sources"), ("lean-files", "lean-files"), ("cflags", "cflags"), ("out-dir", "output-dir")] do
    if let some value := table.find? (.mkSimple old) then
      failKey old value.ref s!"move the leanfran settings to {fileName} ([embed.c]): '{old}' is '{new}' of [embed.c]"

def read (languages : Array Language) (table : Toml.Table) : Read Config := do
  moved table
  known table ["check", "require", "lake", "embed", "generate"]
  return {
    source := ← ReaderT.read, proved := ← check table, require := ← requireTables table
    packagesDir? := ← lake table, embed := ← embedTable languages table, generate := ← tables table `generate}

def messages (source : Source) (log : MessageLog) : IO String := do
  let mut lines := #[]
  for message in log.toList do
    let text ← message.data.toString
    lines := lines.push s!"{source.file}:{message.pos.line}:{message.pos.column + 1}: error: {text.trimAscii}"
  return "\n".intercalate lines.toList

def parse (source : Source) (languages : Array Language := languages) : IO (Except String Config) := do
  match ← (Toml.loadToml (Parser.mkInputContext source.text source.file)).toBaseIO with
  | .error log => return .error (← messages source log)
  | .ok table => return (read languages table).run source

def load (root : FilePath) (languages : Array Language := languages) : IO (Except String (Option Config)) := do
  let path := root / fileName
  unless ← path.pathExists do return .ok none
  let source : Source := {file := ← Leanfran.Embed.display root fileName, text := ← IO.FS.readFile path}
  return some <$> (← parse source languages)

end Leanfran.Config
