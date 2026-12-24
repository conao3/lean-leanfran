import LeanCpp.Embed.Files
import LeanCpp.Generate
import LeanCpp.Lex
import LeanCpp.Marshal.Names
import Leanfran.Embed.Types

/-! The Lean blocks of the C++ sources of a project. The scan runs no compiler and no user code. -/

open Lean System
open Leanfran.Embed (Failure MapEntry Origin SourceError)

namespace LeanCpp.Embed

/-- The table `[embed.cpp]` of `leanfran.toml`. -/
structure Config where
  sources : Array String := #["**/*.cpp", "**/*.cc", "**/*.cxx", "**/*.hpp", "**/*.hh", "**/*.hxx"]
  /-- The path of the output directory from the root of the project, without `.` components. -/
  outputDir : String := "leanfran-cpp"
  ns : String := "lean"
  compileCommands : String := "compile_commands.json"
  cxxflags : Array String := #[]
  clang : String := "clang++"
  deriving Inhabited

/-- Reads the table, whose types `Leanfran.Config` has checked. -/
def Config.ofJson (json : Json) : Except String Config := do
  let get {α : Type} [FromJson α] (key : String) (default : α) : α := (json.getObjValAs? α key).toOption.getD default
  let default : Config := {}
  let config : Config := {
    sources := get "sources" default.sources
    outputDir := "/".intercalate (pathParts (get "output-dir" default.outputDir))
    ns := get "namespace" default.ns
    compileCommands := get "compile-commands" default.compileCommands
    cxxflags := get "cxxflags" default.cxxflags
    clang := get "clang" default.clang}
  unless validNamespace config.ns do throw s!"'namespace' of [embed.cpp] is not a C++ namespace: '{config.ns}'"
  return config

structure Block where
  name : String
  origin : Origin
  text : String
  map : Array MapEntry
  uses : Array String := #[]
  /-- The places of `uses`. -/
  places : Array Origin := #[]
  /-- Whether the block imports the models of the functions, which exist only after the other blocks. -/
  needsModels : Bool := false
  deriving Inhabited

/-- A string literal of 65,536 bytes with its end is the longest one that a compiler must accept. -/
def maxBytes : Nat := 65535

private def form : String := "LEANFRAN_BLOCK(name, R\"lean(...)lean\", dependencies...)"

private def failAt (origin : Origin) (message : String) : Except SourceError α :=
  throw {file := origin.file, line := origin.line, column := origin.column, message}

private def blockName (origin : Origin) (tokens : Array Lex.Token) (text : String) : Except SourceError String := do
  if let #[token] := tokens then
    if token.kind == .identifier && validIdentifier token.text then return token.text
  failAt origin s!"invalid Lean block name '{text}'"

/-- The modules that the header of a Lean text imports. -/
private def imports (text : String) : Array String := Id.run do
  let chars := text.toList.toArray
  let mut i := 0
  let mut words : Array String := #[]
  let mut found := #[]
  while i < chars.size do
    let two := (chars[i]!, chars[i + 1]?)
    if chars[i]!.isWhitespace then i := i + 1
    else if two == ('-', some '-') then
      while i < chars.size && chars[i]! != '\n' do i := i + 1
    else if two == ('/', some '-') && !(chars[i + 2]? == some '-' || chars[i + 2]? == some '!') then
      let mut depth := 0
      repeat
        if i ≥ chars.size then break
        if chars[i]! == '/' && chars[i + 1]? == some '-' then
          depth := depth + 1
          i := i + 2
        else if chars[i]! == '-' && chars[i + 1]? == some '/' then
          depth := depth - 1
          i := i + 2
          if depth == 0 then break
        else i := i + 1
    else
      let mut word := ""
      while i < chars.size && !chars[i]!.isWhitespace && !(chars[i]! == '-' && chars[i + 1]? == some '-') &&
          !(chars[i]! == '/' && chars[i + 1]? == some '-') do
        word := word.push chars[i]!
        i := i + 1
      let importing := words.contains "import"
      if importing && word != "all" then
        found := found.push ((word.replace "«" "").replace "»" "")
        words := #[]
      else if ["import", "public", "meta", "all", "module", "prelude"].contains word then words := words.push word
      else break
  return found

/-- Whether `module` holds or imports the models of the functions. -/
private def isModel (module : String) : Bool :=
  module == "LeanCppModel" || module == "LeanCppModels" || module.startsWith "LeanCppModel."

private def readBlock (path : String) (file : Lex.File) (call : Lex.Call) : Except SourceError Block := do
  let place (offset : Nat) : Origin :=
    let {line, column} := file.source.position offset
    {file := path, line, column}
  let origin := place call.start
  let some arguments := call.arguments? | failAt origin s!"expected {form}"
  let argumentPlace (a : Lex.Argument) := place ((a.tokens[0]?.map (·.start)).getD a.start)
  let nameOf (a : Lex.Argument) :=
    blockName (argumentPlace a) a.tokens (file.source.slice a.start a.stop).trimAscii.toString
  let some first := arguments[0]? | failAt origin s!"expected {form}"
  let name ← nameOf first
  let some source := arguments[1]? | failAt origin s!"the Lean block '{name}' has no source; expected {form}"
  let at' := argumentPlace source
  let isString (t : Lex.Token) := t.kind == .string || t.kind == .rawString
  if source.tokens.size > 1 && source.tokens.all isString then
    failAt at' s!"the source of the Lean block '{name}' must be one raw string literal, not concatenated ones"
  let #[token] := source.tokens
    | failAt at' s!"the source of the Lean block '{name}' must be a raw string literal R\"lean(...)lean\""
  let some (text, map) := file.rawText token
    | failAt at' s!"the source of the Lean block '{name}' must be a raw string literal R\"lean(...)lean\""
  unless token.text.startsWith "R" && token.text.endsWith "\"" do
    failAt at' s!"the raw string literal of the Lean block '{name}' must have neither an encoding prefix nor a suffix"
  if text.contains '\x00' then failAt at' s!"the source of the Lean block '{name}' contains a NUL character"
  if text.utf8ByteSize > maxBytes then
    failAt at' (s!"the source of the Lean block '{name}' has {text.utf8ByteSize} bytes; " ++
      s!"the limit is {maxBytes}, so split the block")
  let mut uses := #[]
  let mut places := #[]
  for argument in arguments.extract 2 arguments.size do
    let used ← nameOf argument
    unless uses.contains used do
      uses := uses.push used
      places := places.push (argumentPlace argument)
  return {name, origin, text, map, uses, places, needsModels := (imports text).any isModel}

/-- The names of the other generated files without their extensions, in lower case, and what each is. -/
private def reservedFiles (blocks : Array Block) : Array (String × String) :=
  #[("leanfran", "the build files"), ("leanfran-sync", "leanfran-sync.sh"), ("leanfran_model_test", "leanfran_model_test.cpp")] ++
    blocks.map fun b => (s!"{specStem b.name}".toLower, s!"the specs of the Lean block '{b.name}'")

private def checkNames (blocks : Array Block) : Except SourceError Unit := do
  let reserved := reservedFiles blocks
  let mut seen : Std.HashMap String Block := {}
  for block in blocks do
    -- The generated files of names that differ in case only are the same on some file systems.
    if let some first := seen[block.name.toLower]? then
      let other := if first.name == block.name then "" else s!" and '{first.name}' differ in case only"
      failAt block.origin <| (if other.isEmpty then s!"duplicate Lean block '{block.name}'" else s!"the Lean blocks '{block.name}'{other}") ++
        s!" (first at {first.origin.file}:{first.origin.line})"
    seen := seen.insert block.name.toLower block
    if let some (file, owner) := reserved.find? (·.1 == block.name.toLower) then
      failAt block.origin s!"the files of the Lean block '{block.name}' have the name '{file}' of {owner}; rename the block"
  for block in blocks do
    for (used, place) in block.uses.zip block.places do
      unless blocks.any (·.name == used) do
        failAt place s!"Lean block '{block.name}' uses unknown block '{used}'"

private def checkCycles (blocks : Array Block) : Except SourceError Unit := do
  let byName : Std.HashMap String Block := .ofList (blocks.toList.map fun b => (b.name, b))
  let mut done : Std.HashSet String := {}
  for block in blocks do
    if done.contains block.name then continue
    -- The blocks from `block` to the current one, each with the number of its `uses` that are done.
    let mut path := #[(block, 0)]
    while let some (current, i) := path.back? do
      let some used := current.uses[i]?
        | done := done.insert current.name
          path := path.pop
          continue
      path := path.pop.push (current, i + 1)
      if let some start := path.findIdx? (·.1.name == used) then
        let names := (path.extract start path.size).map (·.1.name) |>.push used
        failAt current.places[i]! s!"the Lean blocks use each other in a cycle: {" -> ".intercalate names.toList}"
      if done.contains used then continue
      if let some next := byName[used]? then path := path.push (next, 0)

/-- `bytes` without line continuations, which can divide the name of a macro. -/
private def withoutSplices (bytes : ByteArray) : ByteArray := Id.run do
  let mut out := ByteArray.emptyWithCapacity bytes.size
  let mut i := 0
  while i < bytes.size do
    if bytes[i]! == 92 then
      let mut j := i + 1
      while j < bytes.size && [32, 9, 11, 12, 13].contains bytes[j]! do j := j + 1
      if bytes[j]? == some 10 then
        i := j + 1
        continue
    out := out.push bytes[i]!
    i := i + 1
  return out

private def contains (bytes : ByteArray) (word : String) : Bool := Id.run do
  let word := word.toUTF8
  for i in [0:bytes.size + 1 - word.size] do
    if bytes[i]! == word[0]! && (List.range word.size).all fun j => bytes[i + j]! == word[j]! then return true
  return false

/-- A use of `LEANFRAN_MODEL`. -/
structure ModelCall where
  origin : Origin
  /-- The strings of the arguments. -/
  arguments : Except String (Array String)
  deriving Inhabited

structure Sources where
  /-- The blocks in the order of their names. -/
  blocks : Array Block := #[]
  models : Array ModelCall := #[]
  /-- The first use of `LEANFRAN_MODEL`. -/
  model? : Option Origin := none
  deriving Inhabited

/-- The strings of the arguments of `LEANFRAN_MODEL`. Adjacent literals are one string. -/
def modelArguments (call : Lex.Call) : Except String (Array String) := do
  let some arguments := call.arguments? | throw "expected LEANFRAN_MODEL(\"key=value\", ...)"
  if arguments.all (·.tokens.isEmpty) && arguments.size ≤ 1 then return #[]
  arguments.mapM fun argument => do
    if argument.tokens.isEmpty then throw "empty argument of LEANFRAN_MODEL"
    let mut text := ""
    for token in argument.tokens do
      unless token.kind == .string && token.text.startsWith "\"" && token.text.endsWith "\"" && !token.text.contains '\\' do
        throw s!"the arguments of LEANFRAN_MODEL are string literals without prefixes and escapes, not {token.text}"
      text := text ++ ((token.text.drop 1).dropEnd 1).toString
    return text

/-- The blocks of the text of a file and its first use of `LEANFRAN_MODEL`. -/
def scanText (path text : String) : Except SourceError Sources := do
  let file ← (Lex.scan text).mapError fun e => {file := path, line := e.line, column := e.column, message := e.message}
  let mut found : Sources := {}
  for call in file.calls do
    if call.name == Lex.blockMacro then found := {found with blocks := found.blocks.push (← readBlock path file call)}
    else
      let {line, column} := file.source.position call.start
      let origin : Origin := {file := path, line, column}
      found := {found with
        models := found.models.push {origin, arguments := modelArguments call}, model? := found.model? <|> some origin}
  return found

def checkBlocks (blocks : Array Block) : Except SourceError (Array Block) := do
  checkNames blocks
  checkCycles blocks
  return blocks.qsort (·.name < ·.name)

def scanSources (root : FilePath) (config : Config) : IO (Except SourceError Sources) := do
  let mut found : Sources := {}
  for path in ← filesFor root (root / config.outputDir) config.sources do
    let bytes ← IO.FS.readBinFile path
    let joined := withoutSplices bytes
    unless contains joined Lex.blockMacro || contains joined Lex.modelMacro do continue
    let file := (Leanfran.Embed.relativeTo root path).getD path.toString
    let some text := String.fromUTF8? bytes
      | return .error {file, line := 1, column := 1, message := "a file with Lean code must be UTF-8"}
    match scanText file text with
    | .ok more => found := {
        blocks := found.blocks ++ more.blocks, models := found.models ++ more.models, model? := found.model? <|> more.model?}
    | .error error => return .error error
  return do return {found with blocks := ← checkBlocks found.blocks}

end LeanCpp.Embed
