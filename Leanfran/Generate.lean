import Leanfran.Header
import Leanfran.Config
import Leanfran.Cli
import Leanfran.Embed.Workspace
import Leanfran.Embed.Project
import Leanfran.Generate.Backend
import Leanfran.Module.Job
import Leanfran.Module.Summary

open Lean Lake System

namespace Leanfran.Generate

private def alternatives (langs : List String) : String :=
  match langs.reverse with
  | [] => ""
  | [lang] => lang
  | last :: rest => s!"{", ".intercalate rest.reverse} or {last}"

private def details (backends : Array Backend) : String :=
  let langs (p : Backend → Bool) := ((backends.filter p).map (·.lang)).toList
  s!"[[generate]]
  lang = {" | ".intercalate ((langs fun _ => true).map fun lang => s!"\"{lang}\"")}
  lake-dir = \"<Lake package>\"
  output-dir = \"<directory of the generated code>\"
  path = \"<Rust module path, Python package, Go import path, Java package prefix, Swift module, Ruby module prefix, Elixir module prefix, C# namespace, PHP namespace, Kotlin package, C++ namespace, or Clojure namespace prefix (required for these languages)>\"   (not for {alternatives (langs (·.pathPolicy.isRejected))})
  modules = [\"<Module>\", \"<Module>.*\", \"<Module>.+\", \{ name = \"<Module>\", as = \"<name>\", bind = \{ \"<Namespace>\" = \"<path>\" } }]
  bind = \{ \"<Namespace>\" = \"<path>\" }   (not for {alternatives (langs (·.bindPolicy.isRejected))})
  tag-key = \"<key>\"   ({alternatives (langs (·.allowTagKey))})
  target = \"clj\" | \"cljc\"   (clojure, default clj)
  skipped = \"report\" | \"error\"   (default report)
  roots = [\"<Name>\"]   ({alternatives (langs fun b => b.allowRoots)}, also on individual modules)
  dialect = \"postgresql\" | \"sqlite\"   (required for sql)
  mode = \"function\" | \"expr\" | \"check\"   (sql, default function for postgresql and expr for sqlite)
  sequential = [\"<Name>\"]   (verilog)
  init = [\"<Name>\"]   (verilog, one per sequential function)
  allow-comb-div = false   (verilog)
  attrs = [\"<parameter>\"]   (required for dynamodb, also on individual modules)

An invalid leanfran.toml exits with 254."

/-- A `[[generate]]` table with the backend that its `lang` names. -/
structure Table where
  backend : Backend
  entry : Entry

open Leanfran.Config (Read checkOutputDir failAt inProject keyString known string string?)

private def bindings (table : Toml.Table) (key : Name) : Read (Array (Name × String)) :=
  match table.find? key with
  | none => pure #[]
  | some (.table _ t) => t.items.mapM fun
    | (ns, .string _ path) => pure ((keyString ns).toName, path)
    | (ns, value) => failAt value.ref s!"'{keyString key}.\"{keyString ns}\"' must be a string"
  | some value => failAt value.ref s!"'{keyString key}' must be a table"

private def roots? (t : Toml.Table) : Read (Option (Array Name)) := do
  let some value := t.find? `roots | return none
  let .array _ values := value | failAt value.ref "'roots' must be an array"
  return some (← values.mapM fun v => do
    let .string _ text := v | failAt v.ref "'roots' must contain strings"
    let some name := Leanfran.Module.leanName text | failAt v.ref s!"invalid root '{text}'"
    return name)

/-- The fields of a job from the keys of a table or of an item of `modules`. -/
private def jobFields (keys : Array String) (t : Toml.Table) : List (String × Json) :=
  keys.toList.filterMap fun key =>
    (t.find? (.mkSimple key)).map fun value => (key.replace "-" "_", Config.json value)

private def moduleSpec (backend : Backend) : Toml.Value → Read ModuleSpec
  | .string ref value =>
    pure <| if value.endsWith ".*" then { ref, name := (value.dropEnd 2).toString.toName, glob := some true }
    else if value.endsWith ".+" then { ref, name := (value.dropEnd 2).toString.toName, glob := some false }
    else { ref, name := value.toName }
  | .table ref t => do
    let keys := backend.moduleKeys.map fun key => key.replace "_" "-"
    known t (["name", "as", "bind"] ++ keys.toList ++ if backend.allowRoots then ["roots"] else [])
    if let (some _, .rejected reason) := (t.find? `bind, backend.bindPolicy) then
      failAt ref s!"'bind' is not supported for {backend.lang}; {reason}"
    return {
      ref, roots? := ← roots? t, name := (← string ref t `name).toName,
      as? := ← string? t `as, bind := ← bindings t `bind
      fields := jobFields keys t }
  | value => failAt value.ref "'modules' must contain module names or tables"

private def table (backends : Array Backend) (root : FilePath) (index : Nat) (ref : Syntax) (t : Toml.Table) :
    Read Table := do
  let lang ← string ref t `lang
  let some backend := backends.find? (·.lang == lang)
    | failAt (((t.find? `lang).map (·.ref)).getD ref)
        s!"'lang' must be one of {", ".intercalate (backends.map (·.lang)).toList}, got '{lang}'"
  let keys := backend.fieldKeys.map (·.replace "_" "-")
  known t (["lang", "lake-dir", "output-dir", "path", "modules", "bind", "tag-key", "skipped"] ++
    keys.toList ++ if backend.allowRoots then ["roots"] else [])
  let skipped := (← string? t `skipped).getD "report"
  unless skipped == "report" || skipped == "error" do
    failAt ref "'skipped' must be 'report' or 'error'"
  let fields := jobFields keys t
  let lakeDir ← string ref t `«lake-dir»
  inProject (((t.find? `«lake-dir»).map fun v => v.ref).getD ref) lakeDir true
  let outDir ← string ref t `«output-dir»
  checkOutputDir (((t.find? `«output-dir»).map fun v => v.ref).getD ref) outDir true
  let pathRef := ((t.find? `path).map (·.ref)).getD ref
  let path ← match backend.pathPolicy with
    | .required => string ref t `path
    | .rejected reason =>
      if (t.find? `path).isSome then failAt pathRef s!"'path' is not supported for {lang}; {reason}"
      pure ""
  let modules ← match t.find? `modules with
    | some (.array _ values) => values.mapM (moduleSpec backend)
    | some value => failAt value.ref "'modules' must be an array"
    | none => failAt ref "'modules' is required"
  for spec in modules do
    if spec.name.isAnonymous then failAt spec.ref "expected a nonempty module name"
    if let some output := spec.as? then
      if (FilePath.mk output).isAbsolute || (output.splitOn "/").any (fun p => p.isEmpty || p == "." || p == "..") ||
          output.contains (Char.ofNat 0) then
        failAt spec.ref "'as' must name an output inside 'output-dir'"
  if modules.isEmpty then failAt (((t.find? `modules).map (·.ref)).getD ref) "'modules' is empty"
  if let (some value, .rejected reason) := (t.find? `bind, backend.bindPolicy) then
    failAt value.ref s!"'bind' is not supported for {lang}; {reason}"
  let bind ← bindings t `bind
  let entry : Entry := {
    index, ref, pathRef, lakeDir := root / lakeDir, outDir := root / outDir,
    path, modules, bind, fields, roots := (← roots? t).getD #[] }
  backend.validateEntry entry
  let tagKey? ← string? t `«tag-key»
  if tagKey?.isSome && !backend.allowTagKey then
    failAt (((t.find? `«tag-key»).map (·.ref)).getD ref) s!"'tag-key' is not supported for {lang}"
  return { backend, entry := { entry with tagKey?, rejectSkipped := skipped == "error" } }

private def readTables (backends : Array Backend) (root : FilePath) (config : Config.Config) :
    Except String (Array Table) :=
  let tables : Read (Array Table) := config.generate.zipIdx.mapM fun ((ref, t), i) => table backends root (i + 1) ref t
  tables.run config.source

def readConfig (backends : Array Backend) (root : FilePath) :
    IO (Except (UInt32 × String) (Config.Source × Array Table)) := do
  let path := root / Config.fileName
  match ← Config.load root with
  | .error message => return .error (Cli.Exit.content, message)
  | .ok none => return .error (Cli.Exit.usage, s!"{path} not found")
  | .ok (some config) =>
    if config.generate.isEmpty then return .error (Cli.Exit.usage, s!"{path} has no [[generate]] table")
    return ((config.source, ·) <$> readTables backends root config).mapError (Cli.Exit.content, ·)

/-- Module bindings override table bindings. Longer namespaces come first. -/
def bindingsOf (e : Entry) (m : Module) : Array (Name × String) := Id.run do
  let mut out : Array (Name × String) := #[]
  for (ns, path) in e.bind ++ m.bind do
    out := (out.filter (·.1 != ns)).push (ns, path)
  return out.qsort fun a b =>
    if a.1.components.length == b.1.components.length then a.1.toString < b.1.toString
    else a.1.components.length > b.1.components.length

def job (backend : Backend) (e : Entry) (modules : Array Module) (m : Module) : Json :=
  let job : Leanfran.Module.Common := {
    module := m.name
    output? := some (backend.outputOf e m)
    path? := backend.jobPath? e m
    roots := m.roots
    typeGroup? := if backend.typeGroup then some (toString e.index) else none
    typeModules := (bindingsOf e m).map fun (ns, target) => {ns, target} }
  job.json (backend.jobFields e modules m)

/-- The modules of the `.olean` files below a directory. -/
private partial def oleanModules (dir : FilePath) (pre : Name := .anonymous) : IO (Array Name) := do
  let mut out := #[]
  for e in ← dir.readDir do
    if ← e.path.isDir then
      out := out ++ (← oleanModules e.path (pre.str e.fileName))
    else if e.fileName.endsWith ".olean" then
      out := out.push (pre.str (e.path.fileStem.getD ""))
  return out

private def lakeOutput (lake : String) (args : Array String) (cwd : FilePath) : ExceptT (UInt32 × String) IO String := do
  let out ← IO.Process.output { cmd := lake, args, cwd }
  if out.exitCode != 0 then
    IO.eprint (out.stdout ++ out.stderr)
    throw (Leanfran.Cli.Exit.content, s!"{lake} {" ".intercalate args.toList} in {cwd} exited with {out.exitCode}")
  return out.stdout.trimAscii.toString

structure Package where
  searchPath : Array String
  sysroot : String
  built : Array Name

private def package (lake : String) (lakeDir : FilePath) (entries : Array Entry) :
    ExceptT (UInt32 × String) IO Package := do
  unless ← lakeDir.isDir do throw (Leanfran.Cli.Exit.content, s!"not a directory: {lakeDir}")
  if let .error failure ← Leanfran.Embed.Workspace.checkLake lake (some lakeDir) then
    throw (failure.code, failure.message)
  let specs := entries.flatMap (·.modules)
  let names := (specs.filter (·.glob.isNone)).map (·.name.toString)
  if specs.any (·.glob.isSome) then
    discard <| lakeOutput lake #["build"] lakeDir
  unless names.isEmpty do
    discard <| lakeOutput lake (#["build"] ++ names.toList.eraseDups.toArray) lakeDir
  let leanPath ← lakeOutput lake #["env", "printenv", "LEAN_PATH"] lakeDir
  let sysroot ← lakeOutput lake #["env", "printenv", "LEAN_SYSROOT"] lakeDir
  let lib := lakeDir / ".lake" / "build" / "lib" / "lean"
  let built ← if specs.any (fun spec => spec.glob.isSome) && (← lib.isDir) then oleanModules lib else pure #[]
  return { searchPath := ((leanPath.splitOn ":").filter (!·.isEmpty)).toArray, sysroot, built }

private def expand (backend : Backend) (e : Entry) (built : Array Name) : Read (Array Module) := do
  let mut out : Array (Syntax × Module) := #[]
  for spec in e.modules do
    let names ← match spec.glob with
      | none => pure #[spec.name]
      | some self =>
        let found := (built.filter fun m => spec.name.isPrefixOf m && (self || m != spec.name)).qsort
          (fun a b => a.toString < b.toString)
        if found.isEmpty then failAt spec.ref s!"no module of {e.lakeDir} matches '{spec.name}'"
        pure found
    for name in names do
      if out.any (fun p => p.2.name == name) then failAt spec.ref s!"module '{name}' is listed twice"
      let output := spec.as?.getD (backend.defaultOutput name)
      let m : Module := { name, output, bind := spec.bind, roots := spec.roots?.getD e.roots, fields := spec.fields }
      if let .error message := backend.validateOutput m then failAt spec.ref message
      out := out.push (spec.ref, m)
  let modules := out.map fun p => p.2
  let files (m : Module) := (backend.ownedPaths e #[m]).map fun path =>
    if backend.caseInsensitiveOutput then path.toString.toLower else path.toString
  for (ref, m) in out do
    if (modules.filter fun other => files other == files m).size > 1 then
      failAt ref s!"two modules are generated as '{m.output}'; name one of them with 'as'"
  return modules

structure Batch where
  pkg : Package
  backend : Backend
  tables : Array (Entry × Array Module)

/-- Record both occupied paths and their parents so either insertion order detects overlap. -/
private structure Destinations where
  files : Std.HashMap (List String) Nat := {}
  parents : Std.HashMap (List String) Nat := {}
  deriving Inhabited

private def Destinations.owner? (d : Destinations) (parts : List String) : Option Nat := Id.run do
  let mut key := []
  for part in parts do
    key := part :: key
    if let some owner := d.files[key]? then return some owner
  return d.parents[key]?

private def Destinations.add (d : Destinations) (parts : List String) (index : Nat) : Destinations := Id.run do
  let mut key := []
  let mut parents := d.parents
  for part in parts do
    key := part :: key
    unless parents.contains key do parents := parents.insert key index
  return { files := d.files.insert key index, parents }

/-- Compare destinations across all packages and languages before running any emitter. -/
def validateOutputs (batches : Array Batch) : Read Unit := do
  let mut constants : Std.HashSet (String × String) := {}
  let mut exact : Destinations := {}
  let mut folded : Destinations := {}
  let mut insensitive : Destinations := {}
  for {backend, tables, ..} in batches do
    for (entry, modules) in tables do
      if let some constant := backend.constant? then
        for m in modules do
          let name := constant.name entry m
          if constants.contains (backend.lang, name) then failAt entry.ref s!"duplicate {constant.kind}: {name}"
          constants := constants.insert (backend.lang, name)
      for path in backend.ownedPaths entry modules do
        let parts := Leanfran.Module.destinationKey path
        let lower := parts.map String.toLower
        let owner? := if backend.caseInsensitiveOutput then folded.owner? lower
          else exact.owner? parts <|> insensitive.owner? lower
        if let some owner := owner? then
          failAt entry.ref s!"output '{path}' is already used by [[generate]] table {owner}"
        exact := exact.add parts entry.index
        folded := folded.add lower entry.index
        if backend.caseInsensitiveOutput then insensitive := insensitive.add lower entry.index

private def fail (code : UInt32) (message : String) : IO UInt32 :=
  Leanfran.Cli.Exit.fail code message

private def owner? (bytes : ByteArray) : Option String := do
  let text ← String.fromUTF8? bytes
  if let some header := Header.find? text then return header.lang
  guard (text.trimAsciiStart.startsWith "{")
  let json ← (Json.parse text).toOption
  guard ((json.getObjValAs? String "format").toOption == some "leanfran.dynamodb.v1")
  return "dynamodb"

/-- Walk regular files only. Never follow links into another output tree. -/
private partial def filesUnder (root : FilePath) (parts : List String := []) : IO (Array String) := do
  let dir := parts.foldl (fun dir part => dir / part) root
  let mut files := #[]
  for item in (← dir.readDir).qsort (fun a b => a.fileName < b.fileName) do
    if [".git", ".lake", ".leanfran"].contains item.fileName then continue
    let path := parts ++ [item.fileName]
    match (← item.path.symlinkMetadata).type with
    | .dir => files := files ++ (← filesUnder root path)
    | .file => files := files.push ("/".intercalate path)
    | _ => pure ()
  return files

private def stage (tmp : FilePath) (e : Entry) : Entry :=
  { e with outDir := tmp / toString e.index }

private structure Report where
  entry : Entry
  backend : Backend
  modules : Array Module
  summaries : Array Leanfran.Module.Summary := #[]
  stderr : String := ""
  code : UInt32 := 0
  ready : Bool := false

abbrev Child := Batch → FilePath → Array Json → IO IO.Process.Output

private def emitBatch (tmp : FilePath) (child : Child) (batch : Batch) : IO (Array Report) := do
  let backend := batch.backend
  let mut jobs := #[]
  for (e, modules) in batch.tables do
    let staged := stage tmp e
    IO.FS.createDirAll staged.outDir
    jobs := jobs ++ modules.map (job backend staged modules)
  let some (first, _) := batch.tables[0]? | return #[]
  let result ← child batch (tmp / s!"{first.index}.json") jobs
  let restore (s : String) := batch.tables.foldl (fun t (e, _) =>
    t.replace ((stage tmp e).outDir.toString ++ "/") (e.outDir.toString ++ "/")) s
  let expected := batch.tables.flatMap fun (_, ms) => ms.map (fun m => m.name)
  let mut stderr := restore result.stderr
  let mut code := result.exitCode
  let summaries ← match Leanfran.Module.matchSummaries expected result.stdout with
    | .ok found => pure found
    | .error message =>
      if code == 0 then code := Cli.Exit.environment
      stderr := stderr ++ s!"leanfran: {backend.lang}: invalid batch summary: {message}\n"
      pure #[]
  let success := code == 0 && Leanfran.Module.succeeded summaries
  code := max code (Leanfran.Module.exitCode summaries)
  let mut reports := #[]
  let mut offset := 0
  for (entry, modules) in batch.tables do
    let rows := (summaries.extract offset (offset + modules.size)).map fun row =>
      { row with
        files := row.files.map restore
        error := row.error.map fun err => { err with message := restore err.message } }
    let rejected := entry.rejectSkipped && rows.any (fun row => !row.skipped.isEmpty)
    let ready := success && !rejected
    if ready then backend.afterBatch (stage tmp entry) modules
    reports := reports.push ({
      entry, backend, modules, summaries := rows, stderr, ready
      code := if rejected then max code Cli.Exit.content else code } : Report)
    stderr := ""
    offset := offset + modules.size
  return reports

private def publish (tmp : FilePath) (r : Report) (check : Bool) :
    IO (UInt32 × Array FilePath) := do
  let dir := (stage tmp r.entry).outDir
  let dest := r.entry.outDir
  let mut paths := #[]
  let mut changes := #[]
  for name in ← filesUnder dir do
    let path := dest / name
    paths := paths.push path
    if let .error failure ← Embed.Project.checkFile dest name then
      return (← fail failure.code failure.message, paths)
    let bytes ← IO.FS.readBinFile (dir / name)
    let present ← path.pathExists
    if present then
      if r.backend.lang == "python" && path.fileName == some "py.typed" then continue
      let old ← IO.FS.readBinFile path
      if !check && (owner? old).isNone then
        return (← fail Cli.Exit.content s!"refusing to overwrite {path}, which leanfran did not generate", paths)
      if old == bytes then continue
    if check then IO.eprintln s!"{if present then "changed" else "missing"} {path}"
    changes := changes.push (path, bytes)
  if check then return (if changes.isEmpty then 0 else 1, paths)
  for (path, bytes) in changes do
    IO.FS.createDirAll (path.parent.getD dest)
    Embed.Project.replaceFile path bytes
  return (0, paths)

private def orphans (reports : Array Report) (paths : Array FilePath) (only : Array String)
    (check : Bool) : IO UInt32 := do
  let mut seen := Std.HashSet.ofArray (paths.map Leanfran.Module.destinationKey)
  let mut code := 0
  for r in reports do
    let dir := r.entry.outDir
    unless ← dir.isDir do continue
    for name in ← filesUnder dir do
      let path := dir / name
      let key := Leanfran.Module.destinationKey path
      if seen.contains key || path.fileName == some "py.typed" then continue
      seen := seen.insert key
      let some lang := owner? (← IO.FS.readBinFile path) | continue
      unless only.isEmpty || only.contains lang do continue
      if check then
        IO.eprintln s!"orphan {path}"
        code := 1
      else IO.FS.removeFile path
  return code

def executeBatches (batches : Array Batch) (child : Child) (only : Array String)
    (jobs : Nat) (check prune json : Bool) : IO UInt32 := IO.FS.withTempDir fun tmp => do
  let selected := batches.filter fun b => only.isEmpty || only.contains b.backend.lang
  for lang in only do
    unless selected.any (fun b => b.backend.lang == lang) do
      return ← fail Cli.Exit.usage s!"no [[generate]] table for '{lang}'"
  let mut reports := #[]
  let mut code : UInt32 := 0
  let jobs := max 1 jobs
  let mut start := 0
  while start < selected.size do
    let tasks ← (selected.extract start (start + jobs)).mapM fun batch =>
      IO.asTask (emitBatch tmp child batch) Task.Priority.dedicated
    start := start + jobs
    for task in tasks do
      match task.get with
      | .ok rows => reports := reports ++ rows
      | .error err => code := ← fail Cli.Exit.environment (toString err)
  reports := reports.qsort (fun a b => a.entry.index < b.entry.index)
  let mut paths := #[]
  let mut summaries := #[]
  for r in reports do
    IO.eprint r.stderr
    code := max code r.code
    if json then
      for row in r.summaries do
        summaries := summaries.push (((toJson row).setObjVal! "lang" (toJson r.backend.lang)).setObjVal!
          "table" (toJson r.entry.index))
        if r.entry.rejectSkipped then
          for skipped in row.skipped do Cli.Exit.message skipped.text
    else
      let outputs := r.modules.map fun m => some (r.backend.outputOf r.entry m).path.toString
      Leanfran.Module.printSummaries false false (r.summaries.zip outputs)
    if r.ready then
      let (status, files) ← publish tmp r check
      code := max code status
      paths := paths ++ files
  if json then IO.println (Json.arr summaries).compress
  if (check || prune) && reports.all (fun r => r.ready) && (code == 0 || (check && code == 1)) then
    code := max code (← orphans reports paths only check)
  return code

private def run (backends : Array Backend) (parsed : Leanfran.Cli.Parsed) : IO UInt32 := do
  let dir : FilePath := parsed.getD "--dir" "."
  let output := parsed.getD "--output" "text"
  let check := parsed.flag "--check"
  let prune := parsed.flag "--prune"
  if check && prune then return ← fail Cli.Exit.usage "--check conflicts with --prune"
  let count := parsed.getD "--jobs" ((← IO.getEnv "JOBS").getD "4")
  let some jobs := count.toNat?.filter (fun n => n > 0)
    | return ← fail Cli.Exit.usage "expected a positive job count"
  unless ← dir.isDir do return ← fail 254 s!"not a directory: {dir}"
  let root ← IO.FS.realPath dir
  let (source, tables) ← match ← readConfig backends root with
    | .ok read => pure read
    | .error (code, message) =>
      if code == Cli.Exit.usage then return ← fail code message
      IO.eprintln message
      return code
  for {entry := e, ..} in tables do
    if let .error failure ← Embed.Project.checkDirectory root e.lakeDir then
      return ← fail failure.code failure.message
    if let .error failure ← Embed.Project.checkDirectory root e.outDir then
      return ← fail failure.code failure.message
  let lake := (← IO.getEnv "LAKE").getD "lake"
  let self ← IO.appPath
  let mut batches := #[]
  let lakeDirs := (tables.map (·.entry.lakeDir)).toList.eraseDups
  for lakeDir in lakeDirs do
    let mine := tables.filter (·.entry.lakeDir == lakeDir)
    let pkg ← match ← (package lake lakeDir (mine.map (·.entry))).run with
      | .ok pkg => pure pkg
      | .error (status, message) => return ← fail status message
    for backend in backends do
      let mut expanded := #[]
      for {entry := e, ..} in mine.filter (·.backend.lang == backend.lang) do
        let modules ← match (expand backend e pkg.built).run source with
          | .ok modules => pure modules
          | .error message => IO.eprintln message; return Cli.Exit.content
        expanded := expanded.push (e, modules)
      unless expanded.isEmpty do batches := batches.push ({pkg, backend, tables := expanded} : Batch)
  if let .error message := (validateOutputs batches).run source then
    IO.eprintln message
    return Cli.Exit.content
  let child : Child := fun batch file inputs => do
    IO.FS.writeFile file (Json.arr inputs).compress
    IO.Process.output {
      cmd := self.toString
      args := #["--lang", batch.backend.lang, "module", "generate", "--batch", file.toString, "--output",
        "json", "--search-path"] ++ batch.pkg.searchPath
      cwd := root
      env := #[("LEAN_SYSROOT", some batch.pkg.sysroot)] }
  executeBatches batches child (parsed.many "--only") jobs check prune (output == "json")

def command (backends : Array Backend) : Leanfran.Cli.Command := {
  name := "generate"
  summary := "Run every [[generate]] table of leanfran.toml."
  options := #[
    {name := "--check", arity := .flag, description := "Report missing, changed and orphan files without writing."},
    {name := "--prune", arity := .flag, description := "Remove orphan generated files after success."},
    {name := "--only", arity := .many, metavar := "<lang>", description := "Generate only the listed languages."},
    {name := "--jobs", metavar := "<N>", description := "Concurrent batches (default JOBS or 4)."},
    {name := "--dir", metavar := "<dir>", default? := some ".", description := "Directory of leanfran.toml."},
    {name := "--output", choices := #["json", "text"], default? := some "text", description := "Format of the summary."}]
  details := details backends
  run := run backends }

private def runConfigCheck (backends : Array Backend) (parsed : Cli.Parsed) : IO UInt32 := do
  let dir ← match ← Embed.Project.start (parsed.getD "--dir" ".") with
    | .ok dir => pure dir
    | .error failure => failure.report; return failure.code
  let some root ← Embed.Project.findUp Config.fileName dir
    | fail Cli.Exit.usage s!"no {Config.fileName} in {dir} or a directory above it"
  let config ← match ← Config.load root with
    | .ok (some config) => pure config
    | .ok none => return ← fail Cli.Exit.usage s!"{root / Config.fileName} not found"
    | .error message => IO.eprintln message; return Cli.Exit.content
  let tables ← match readTables backends root config with
    | .ok tables => pure tables
    | .error message => IO.eprintln message; return Cli.Exit.content
  if parsed.getD "--output" "text" == "json" then
    IO.println (Json.mkObj [("embed", toJson (config.embed.map (·.lang))),
      ("generate", toJson (tables.map (·.backend.lang)))]).compress
  else
    IO.println s!"leanfran: {config.source.file} is valid ({config.embed.size} embed, {tables.size} generate)"
  return Cli.Exit.ok

def configCheck (backends : Array Backend) : Cli.Command := {
  name := "config check"
  summary := "Validate leanfran.toml without running Lake or language tools."
  options := #[
    {name := "--dir", metavar := "<dir>", default? := some ".", description := "Start looking for leanfran.toml here."},
    {name := "--output", choices := #["json", "text"], default? := some "text", description := "Format of the summary."}]
  details := "Checks the shared project settings and [[generate]] table entries. Does not build or generate files."
  run := runConfigCheck backends }

end Leanfran.Generate
