import Lean.Data.Json
import Leanfran.Embed.Types
import LeanCpp.Lex

/-! Runs `clang++` on a translation unit: compile commands, predefined macros, dependencies and the JSON dump of the
declarations of a namespace. Clang parses the sources; no user code runs. -/

open Lean System

namespace LeanCpp.Clang

/-- The settings `clang`, `cxxflags` and `compile-commands` of `[embed.cpp]`. -/
structure Settings where
  clang : String := "clang++"
  cxxflags : Array String := #[]
  compileCommands? : Option String := none
  /-- Options before and after the flags of each command. -/
  before : Array String := #[]
  after : Array String := #[]
  /-- The most bytes without indentation that the program keeps from both output streams of a run of `clang`. -/
  outputLimit : Nat := 64 * 1024 * 1024
  /-- The most milliseconds that a run of `clang` takes. -/
  timeout : Nat := 60 * 1000
  deriving Inhabited

/-- The most bytes with indentation that the program reads from both output streams. The indentation of the tree of a
    deep expression, which grows with the square of its depth, can be 100 times its content. -/
def Settings.rawLimit (settings : Settings) : Nat := 4 * settings.outputLimit

def Settings.ofJson (config : Json) : Settings :=
  let string := fun key => (config.getObjValAs? String key).toOption
  {clang := (string "clang").getD "clang++", compileCommands? := string "compile-commands"
   cxxflags := (config.getObjValAs? (Array String) "cxxflags").toOption.getD #[]}

def absolute (dir path : FilePath) : FilePath :=
  let path := (if path.isAbsolute then path else dir / path).normalize
  let parts := path.components.foldl (init := #[]) fun parts part =>
    if part == "." || (part.isEmpty && !parts.isEmpty) then parts
    else if part == ".." && parts.size > 1 then parts.pop
    else parts.push part
  ⟨"/".intercalate parts.toList⟩

def realPath (path : FilePath) : IO FilePath :=
  return (← (IO.FS.realPath path).toBaseIO).toOption.getD path

/-! ## Compile commands -/

structure Command where
  directory : FilePath
  file : FilePath
  flags : Array String
  /-- The name of the compiler that the database runs. -/
  compiler : String := "c++"
  deriving Inhabited, BEq

private def splitWords (command : String) : Except String (Array String) := do
  let mut quote := none
  let mut escaped := false
  let mut word := none
  let mut words := #[]
  for c in command.toList do
    if escaped then
      escaped := false
      -- The shell removes an escaped line end. In double quotes, a backslash escapes only these characters.
      if c == '\n' then continue
      let kept := if quote == some '"' && !['$', '`', '"', '\\'].contains c then "\\" else ""
      word := some ((word.getD "" ++ kept).push c)
    else if c == '\\' && quote != some '\'' then escaped := true
    else if some c == quote then quote := none
    else if quote.isNone && (c == '"' || c == '\'') then
      quote := some c
      word := some (word.getD "")
    else if quote.isNone && c.isWhitespace then
      if let some value := word then words := words.push value
      word := none
    else word := some ((word.getD "").push c)
  if escaped || quote.isSome then throw "unterminated quote or escape in a compile command"
  return if let some value := word then words.push value else words

private def launchers : List String := ["ccache", "sccache", "distcc"]

private def baseName (path : String) : String := (FilePath.mk path).fileName.getD ""

/-- Options with the output of the compilation, whose value is the next argument. -/
private def outputOptions : List String := ["-o", "-MF", "-MT", "-MQ", "-MJ", "--serialize-diagnostics"]

private def modeOptions : List String := ["-c", "-S", "-E", "-MD", "-MMD", "-MP", "-MG", "-M", "-MM", "--"]

/-- The arguments that decide the meaning of the file: those of the compiler without its input and outputs. -/
private def meaningFlags (directory file : FilePath) (arguments : List String) : Array String := Id.run do
  let mut flags := #[]
  let mut rest := arguments
  while let argument :: tail := rest do
    rest := tail
    if outputOptions.contains argument then rest := tail.drop 1
    else if modeOptions.contains argument || ["-o", "-MF", "-MT", "-MQ", "-MJ"].any (argument.startsWith ·) then continue
    else if !argument.startsWith "-" && absolute directory ⟨argument⟩ == file then continue
    else flags := flags.push argument
  return flags

private def readEntry (base : FilePath) (entry : Json) : Except String Command := do
  let directory := absolute base ⟨← entry.getObjValAs? String "directory"⟩
  let file := absolute directory ⟨← entry.getObjValAs? String "file"⟩
  let argv ← match entry.getObjVal? "arguments" with
    | .ok arguments => fromJson? arguments
    | .error _ => splitWords (← entry.getObjValAs? String "command")
  let compiler :: arguments := argv.toList.dropWhile fun word => launchers.contains (baseName word)
    | throw s!"empty compile command for {file}"
  return {directory, file, flags := meaningFlags directory file arguments, compiler := baseName compiler}

/-- The compile commands of the project, or `none` without a database. -/
def readDatabase (root : FilePath) (settings : Settings) : IO (Option (Array Command)) := do
  let mut path := absolute root ⟨settings.compileCommands?.getD "compile_commands.json"⟩
  if ← path.isDir then path := path / "compile_commands.json"
  unless ← path.pathExists do
    if settings.compileCommands?.isNone then return none
    throw <| IO.userError s!"{path}: the file of the setting compile-commands does not exist"
  let source ← IO.FS.readFile path
  let entries : Except String (Array Command) := do
    (← (← Json.parse source).getArr?).mapM (readEntry (path.parent.getD root))
  let commands ← IO.ofExcept (entries.mapError fun message => s!"{path}: {message}")
  some <$> commands.mapM fun command =>
    return {command with directory := ← realPath command.directory, file := ← realPath command.file}

/-- The different commands that compile `file`. A file without a command in the database, such as a header, is C++20
    with the flags of the setting `cxxflags`. -/
def commandsFor (root file : FilePath) (settings : Settings) (database? : Option (Array Command)) : Array Command :=
  let added := fun (command : Command) => {command with flags := settings.before ++ command.flags ++ settings.after}
  let found := (database?.getD #[]).filter (·.file == file)
  Array.map added <| if found.isEmpty then #[{directory := root, file, flags := #["-std=c++20"] ++ settings.cxxflags}]
  else found.foldl (init := #[]) fun all command => if all.contains command then all else all.push command

/-! ## Runs of clang -/

structure Output where
  exitCode : UInt32
  stdout : ByteArray
  stderr : String

/-- `chunk` with one space for the indentation of each line, and whether it ends in an indentation. The indentation of
    the JSON of a deep expression is much larger than its content. No string of JSON has a line break. -/
private def withoutIndentation (chunk : ByteArray) (state : UInt8) : ByteArray × UInt8 := Id.run do
  -- 0: in a line, 1: at its start, 2: after a space at its start
  let mut state := state
  let mut out := ByteArray.emptyWithCapacity chunk.size
  for byte in chunk do
    if byte == 10 then
      out := out.push byte
      state := 1
    else if byte == 32 && state != 0 then
      if state == 1 then out := out.push byte
      state := 2
    else
      out := out.push byte
      state := 0
  return (out, state)

/-- `raw` and `kept` count the bytes of all streams of the program, before and after the removal of the indentation. -/
private partial def drain (stream : IO.FS.Handle) (settings : Settings) (raw kept : IO.Ref Nat)
    (exceeded : String → IO Unit) (bytes : ByteArray := .empty) (state : UInt8 := 1) : IO ByteArray := do
  let count := fun (total : IO.Ref Nat) (size : Nat) => total.modifyGet fun n => (n + size, n + size)
  let chunk ← stream.read 65536
  if chunk.isEmpty then return bytes
  if (← count raw chunk.size) > settings.rawLimit then
    exceeded s!"{settings.rawLimit} bytes"
    return bytes
  let (chunk, state) := withoutIndentation chunk state
  if (← count kept chunk.size) > settings.outputLimit then
    exceeded s!"{settings.outputLimit} bytes without indentation"
    return bytes
  drain stream settings raw kept exceeded (bytes ++ chunk) state

/-- Runs a program in a process group of its own, and kills the group at the limits of `settings`. -/
def run (settings : Settings) (cwd : FilePath) (args : Array String) : IO Output := do
  let child ← IO.Process.spawn {
    cmd := settings.clang, args, cwd := some cwd, stdin := .null, stdout := .piped, stderr := .piped, setsid := true}
  let failure ← IO.mkRef (none : Option String)
  let stop (message : String) : IO Unit := do
    failure.modify (· <|> some message)
    discard child.kill.toBaseIO
  let exceeded := fun size => stop s!"{settings.clang} wrote more than {size}"
  let raw ← IO.mkRef 0
  let kept ← IO.mkRef 0
  let stdout ← IO.asTask (drain child.stdout settings raw kept exceeded) .dedicated
  let stderr ← IO.asTask (drain child.stderr settings raw kept exceeded) .dedicated
  let start ← IO.monoMsNow
  -- The program can close its streams before it ends.
  let mut exitCode? : Option UInt32 := none
  while exitCode?.isNone do
    if (← failure.get).isSome then break
    if (← IO.hasFinished stdout) && (← IO.hasFinished stderr) then
      exitCode? ← child.tryWait
      if exitCode?.isSome then break
    if (← IO.monoMsNow) - start > settings.timeout then
      stop s!"{settings.clang} ran for more than {settings.timeout} ms"
      break
    IO.sleep 2
  let bytes ← IO.ofExcept (← IO.wait stdout)
  let errors ← IO.ofExcept (← IO.wait stderr)
  let exitCode ← match exitCode? with
    | some code => pure code
    | none => child.wait
  if let some message ← failure.get then throw <| IO.userError message
  return {exitCode, stdout := bytes, stderr := (String.fromUTF8? errors).getD ""}

private def checked (settings : Settings) (command : Command) (args : Array String) : IO String := do
  let output ← try run settings command.directory args
    catch e => throw <| IO.userError s!"{command.file}: {e}"
  unless output.exitCode == 0 do
    throw <| IO.userError s!"{command.file}: {settings.clang} exited with {output.exitCode}\n{output.stderr}"
  let some text := String.fromUTF8? output.stdout
    | throw <| IO.userError s!"{command.file}: the output of {settings.clang} is not UTF-8"
  return text

private def scanning : Array String := #["-DLEANFRAN_SCANNING=1", "-w"]

def found (settings : Settings) : IO Bool := do
  let output ← (run settings "." #["--version"]).toBaseIO
  return output.toOption.any (·.exitCode == 0)

/-- The macros that the compiler defines for the flags of `command`. -/
def predefined (settings : Settings) (command : Command) : IO (Std.HashMap String String) := do
  let text ← checked settings command (command.flags ++ scanning ++ #["-dM", "-E", "-x", "c++", "/dev/null"])
  return (text.splitOn "\n").foldl (init := {}) fun macros line =>
    match line.splitOn " " with
    | "#define" :: name :: value => macros.insert name (" ".intercalate value)
    | _ => macros

def inProject (root path : FilePath) : Bool := path.toString.startsWith (root.toString ++ "/")

/-- The file of `command` and the headers of the project that it includes, from `clang++ -MM`. -/
def dependencies (settings : Settings) (root : FilePath) (command : Command) : IO (Array FilePath) := do
  let text ← checked settings command
    (command.flags ++ scanning ++ #["-MM", "-MT", "leanfran", command.file.toString])
  let mut words := #[]
  let mut escaped := false
  let mut word := ""
  for c in ((text.drop "leanfran:".length).toString.replace "\\\n" " ").toList do
    if escaped then
      word := word.push c
      escaped := false
    else if c == '\\' then escaped := true
    else if c.isWhitespace then
      unless word.isEmpty do words := words.push (word.replace "$$" "$")
      word := ""
    else word := word.push c
  unless word.isEmpty do words := words.push (word.replace "$$" "$")
  let mut files := #[command.file]
  for path in words do
    let file ← realPath (absolute command.directory ⟨path⟩)
    if inProject root file && !files.contains file then files := files.push file
  return files

/-! ## Flags that change the meaning of a function -/

/-- Checks that stop operations that C++20 defines. -/
private def stoppingSanitizers : List String :=
  ["integer", "unsigned-integer-overflow", "unsigned-shift-base", "implicit-conversion", "implicit-integer-conversion",
    "implicit-integer-truncation", "implicit-unsigned-integer-truncation", "implicit-signed-integer-truncation",
    "implicit-integer-sign-change", "implicit-integer-arithmetic-value-change", "float-divide-by-zero"]

def layoutProblem (flags : Array String) : Option String :=
  flags.find? (fun flag => flag == "-fshort-enums" || flag == "-fpack-struct" || flag.startsWith "-fpack-struct=")
    |>.map (s!"compiled with {·}, which changes the size of the type")

def sanitizerProblem (flags : Array String) : Option String := do
  guard <| flags.any fun flag => flag.startsWith "-fno-sanitize-recover" || flag.startsWith "-fsanitize-trap" ||
    flag == "-fsanitize-undefined-trap-on-error"
  let flag ← flags.findSome? fun flag =>
    if flag.startsWith "-fsanitize=" then ((flag.drop 11).toString.splitOn ",").find? stoppingSanitizers.contains else none
  return s!"compiled with -fsanitize={flag}, which stops operations that the translation computes"

/-- The language of the last `-x` option. -/
private def language? (flags : Array String) : Option String := Id.run do
  let mut language := none
  for (flag, i) in flags.zipIdx do
    if flag == "-x" || flag == "--language" then language := flags[i + 1]?
    else if flag.startsWith "--language=" then language := some (flag.drop 11).toString
    else if flag.startsWith "-x" then language := some (flag.drop 2).toString
  return language.filter (· != "none")

/-- Why the target or the language of the command is not the one of the translation. -/
def targetProblem (command : Command) (macros : Std.HashMap String String) : Option String :=
  let sizes := [("__SIZEOF_SHORT__", "short", 2), ("__SIZEOF_INT__", "int", 4), ("__SIZEOF_LONG__", "long", 8),
    ("__SIZEOF_LONG_LONG__", "long long", 8), ("__SIZEOF_POINTER__", "a pointer", 8), ("__SIZEOF_SIZE_T__", "std::size_t", 8),
    ("__SIZEOF_PTRDIFF_T__", "std::ptrdiff_t", 8)]
  let size := sizes.findSome? fun (key, name, size) =>
    let actual := macros[key]?.getD "unknown"
    if actual == toString size then none
    else some s!"the target is not LP64: {name} has {actual} bytes, the translation needs {size}"
  let language := match language? command.flags with
    | some name => if ["c++", "c++-header", "c++-cpp-output"].contains name then none
      else some s!"compiled with -x {name}, the translation needs C++20"
    | none => if command.file.extension == some "c" && (command.compiler.splitOn "++").length < 2 then
        some s!"compiled with {command.compiler} as C, the translation needs C++20" else none
  let version := macros["__cplusplus"]?.getD ""
  let standard := if ((version.takeWhile Char.isDigit).toString.toNat?.getD 0) ≥ 202002 then none
    else some s!"__cplusplus is {if version.isEmpty then "undefined" else version}, the translation needs C++20 (202002L); add -std=c++20"
  size <|> language <|> standard

/-- The first flag that makes `clang` load a plugin, with the `-Xclang` before it. -/
private def pluginFlag? (flags : Array String) : Option String := Id.run do
  for (flag, i) in flags.zipIdx do
    if ["-fplugin=", "-fpass-plugin="].any (fun name => flag.startsWith name) then return some flag
    if flag == "-Xclang" then
      if let some option := flags[i + 1]? then
        if ["-load", "-add-plugin", "-plugin"].contains option then return some s!"-Xclang {option}"
  return none

/-- Flags that name files with more flags, which the other checks do not see, flags that change the tokens of the
    source, which `Lex` does not read, and flags that load a plugin, which can change the declarations. This check needs
    no run of the compiler. -/
def hiddenProblem (flags : Array String) : Option String :=
  (pluginFlag? flags).map (fun flag =>
    s!"compiled with {flag}, which loads a compiler plugin; the translation does not support plugins") <|>
  flags.findSome? fun flag =>
  if flag.startsWith "@" || ["--config", "--config-system-dir", "--config-user-dir"].any fun name =>
      flag == name || flag.startsWith (name ++ "=") then
    some s!"the translation cannot read the flags of {flag}; write them in the compile command"
  else if ["-trigraphs", "--trigraphs", "-ftrigraphs"].contains flag then some s!"{flag} is not supported"
  else none

def flagsProblem (command : Command) (macros : Std.HashMap String String) : Option String :=
  hiddenProblem command.flags <|> targetProblem command macros <|> sanitizerProblem command.flags <|> layoutProblem command.flags

/-! ## Declarations -/

/-- A place of the source. In the expansion of a macro it is the place of the use of the macro. -/
structure Location where
  file : String := ""
  /-- The offset in the bytes of the file. -/
  offset : Nat := 0
  /-- Whether the place is in the expansion of a macro. -/
  expansion : Bool := false
  deriving Inhabited, BEq

structure Node where
  json : Json := .null
  kind : String := ""
  /-- The place of the name of a declaration, or else the start. -/
  location : Location := {}
  start : Location := {}
  /-- The place of the last token. -/
  stop : Location := {}
  children : Array Node := #[]
  deriving Inhabited

def Node.get? (node : Node) (key : String) : Option Json := (node.json.getObjVal? key).toOption

def Node.string (node : Node) (key : String) : String := (node.get? key >>= (·.getStr?.toOption)).getD ""

def Node.flag (node : Node) (key : String) : Bool := node.get? key == some (.bool true)

def Node.id (node : Node) : String := node.string "id"

/-- The type as the source writes it. -/
def Node.type (node : Node) (key : String := "type") : String :=
  ((node.get? key).getD .null |>.getObjValAs? String "qualType").toOption.getD ""

/-- The type without its names from `typedef` and `using`. -/
def Node.canonical (node : Node) (key : String := "type") : String :=
  ((node.get? key).getD .null |>.getObjValAs? String "desugaredQualType").toOption.getD (node.type key)

partial def Node.walk (node : Node) : Array Node := #[node] ++ node.children.flatMap Node.walk

private def readFile (json : Json) (last : String) : String := (json.getObjValAs? String "file").toOption.getD last

/-- Clang writes the file of a place only when it differs from that of the last place. -/
private def readLocation (json : Json) (last : String) : Option Location × String :=
  match json.getObjVal? "expansionLoc" with
  | .ok expansion =>
    let file := readFile expansion (readFile ((json.getObjVal? "spellingLoc").toOption.getD .null) last)
    (some {file, offset := (expansion.getObjValAs? Nat "offset").toOption.getD 0, expansion := true}, file)
  | .error _ =>
    match json.getObjValAs? Nat "offset" with
    | .ok offset => let file := readFile json last; (some {file, offset}, file)
    | .error _ => (none, last)

private partial def readNode (json : Json) (parent : Location) (last : String) : Node × String :=
  let field := fun (json : Json) key => (json.getObjVal? key).toOption.getD .null
  let (loc, last) := readLocation (field json "loc") last
  let (start, last) := readLocation (field (field json "range") "begin") last
  let (stop, last) := readLocation (field (field json "range") "end") last
  let location := (loc <|> start).getD parent
  let (children, last) := ((json.getObjVal? "inner" >>= (·.getArr?)).toOption.getD #[]).foldl (init := (#[], last))
    fun (children, last) child =>
      let (node, last) := readNode child location last
      (children.push node, last)
  ({json, kind := (json.getObjValAs? String "kind").toOption.getD "", location, start := start.getD location,
    stop := stop.getD location, children}, last)

/-- The nodes of JSON documents that follow each other, each of which ends with a line `}`. -/
def readDocuments (text : String) : Except String (Array Node) := do
  let mut nodes := #[]
  for part in text.splitOn "\n}\n" do
    if part.trimAscii.isEmpty then continue
    nodes := nodes.push (readNode (← Json.parse (part ++ "\n}")) {} "").1
  return nodes

/-- The declarations of the project in the outermost namespace `ns`, in the order of the translation unit.

    `-ast-dump-filter` accepts each qualified name that contains `<ns>::`, such as that of `other::<ns>::f` or
    `my<ns>::f`. `file?` returns the scan of a file of the project, and the namespaces of the scan decide. -/
def declarations (settings : Settings) (command : Command) (ns : String) (file? : FilePath → IO (Option Lex.File)) :
    IO (Array Node) := do
  let text ← checked settings command (command.flags ++ scanning ++ #["-fsyntax-only", "-Xclang", "-ast-dump=json",
    "-Xclang", s!"-ast-dump-filter={ns}::", command.file.toString])
  let nodes ← IO.ofExcept ((readDocuments text).mapError fun message => s!"{command.file}: {settings.clang}: {message}")
  nodes.filterM fun node => do
    if node.location.file.isEmpty then return false
    let some file ← file? (absolute command.directory ⟨node.location.file⟩) | return false
    let path := file.scopeAt (file.source.ofByte node.location.offset)
    return path[0]?.any (·.name == ns)

end LeanCpp.Clang
