import Lake.Util.IO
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
  roots = [\"<Name>\"]   ({alternatives (langs fun b => b.allowRoots)}, also on individual modules)
  skipped = \"report\" | \"error\"   (default report)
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
  let skipped := (← string? t `skipped).getD "report"
  unless ["report", "error"].contains skipped do
    failAt (((t.find? `skipped).map fun v => v.ref).getD ref) "'skipped' must be 'report' or 'error'"
  let entry : Entry := {
    rejectSkipped := skipped == "error"
    index, ref, pathRef, lakeDir := root / lakeDir, outDir := root / outDir,
    path, modules, bind, fields, roots := (← roots? t).getD #[] }
  backend.validateEntry entry
  let tagKey? ← string? t `«tag-key»
  if tagKey?.isSome && !backend.allowTagKey then
    failAt (((t.find? `«tag-key»).map (·.ref)).getD ref) s!"'tag-key' is not supported for {lang}"
  return { backend, entry := { entry with tagKey? } }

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
    discard <| lakeOutput lake #["build", "-v"] lakeDir
  unless names.isEmpty do
    discard <| lakeOutput lake (#["build", "-v"] ++ names.toList.eraseDups.toArray) lakeDir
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

private structure Batch where
  pkg : Package
  backend : Backend
  tables : Array (Entry × Array Module)

/-- Compare destinations across all packages and languages before running any emitter. -/
private def validateOutputs (batches : Array Batch) : Read Unit := do
  let mut constants : Std.HashSet (String × String) := {}
  let mut owners : Std.HashMap (List String) Nat := {}
  let mut markers := #[]
  let mut descendants : Std.HashMap (List String) Nat := {}
  for {backend, tables, ..} in batches do
    for (entry, modules) in tables do
      if let some constant := backend.constant? then
        for m in modules do
          let name := constant.name entry m
          if constants.contains (backend.lang, name) then failAt entry.ref s!"duplicate {constant.kind}: {name}"
          constants := constants.insert (backend.lang, name)
      if backend.lang == "python" then
        for m in modules do
          let dir := (backend.outputOf entry m).path.parent.getD entry.outDir
          markers := markers.push (entry.ref, dir / "py.typed")
      for path in backend.ownedPaths entry modules do
        let key := Leanfran.Module.pathKey path
        let key := if backend.caseInsensitiveOutput then key.map String.toLower else key
        if let some owner := descendants[key]? then
          failAt entry.ref s!"output '{path}' is already used by [[generate]] table {owner}"
        for i in [1:key.length + 1] do
          let part := key.take i
          if let some owner := owners[part]? then
            failAt entry.ref s!"output '{path}' is already used by [[generate]] table {owner}"
          descendants := descendants.insertIfNew part entry.index
        owners := owners.insert key entry.index
  -- Python tables may share a marker, but no other output can use it as a directory.
  for (ref, path) in markers do
    if let some owner := descendants[Leanfran.Module.pathKey path]? then
      failAt ref s!"output '{path}' is already used by [[generate]] table {owner}"

private def fail (code : UInt32) (message : String) : IO UInt32 :=
  Leanfran.Cli.Exit.fail code message

private def staged (tmp : FilePath) (e : Entry) : Entry :=
  {e with outDir := tmp / toString e.index}

private structure Result where
  backend : Backend
  entry : Entry
  modules : Array Module
  summaries : Array Leanfran.Module.Summary
  stderr : String
  status : UInt32

private def generateBatch (root tmp self : FilePath) (batch : Batch) : IO (Array Result) := do
  let {pkg, backend, tables} := batch
  let mut jobs := #[]
  for (entry, modules) in tables do
    let e := staged tmp entry
    IO.FS.createDirAll e.outDir
    jobs := jobs ++ modules.map (job backend e modules)
  let some (first, _) := tables[0]? | return #[]
  let file := tmp / s!"batch-{first.index}.json"
  IO.FS.writeFile file (Json.arr jobs).compress
  let child ← IO.Process.output {
    cmd := self.toString
    args := #["--lang", backend.lang, "module", "generate", "--batch", file.toString, "--output", "json",
      "--search-path"] ++ pkg.searchPath
    cwd := root
    env := #[("LEAN_SYSROOT", some pkg.sysroot)] }
  let names := tables.flatMap fun (_, ms) => ms.map fun m => m.name
  let mut stderr := tables.foldl (init := child.stderr) fun text (entry, _) =>
    text.replace ((staged tmp entry).outDir.toString ++ "/") (entry.outDir.toString ++ "/")
  let mut status := child.exitCode
  let summaries ← match Leanfran.Module.checkSummaries names status child.stdout with
    | .ok summaries => pure summaries
    | .error message =>
      if status == 0 then status := Cli.Exit.environment
      stderr := stderr ++ s!"leanfran: invalid {backend.lang} batch summary: {message}\n"
      pure #[]
  let mut results := #[]
  let mut start := 0
  for (entry, modules) in tables do
    let stop := start + modules.size
    let localDir := (staged tmp entry).outDir.toString ++ "/"
    let restore (s : String) := s.replace localDir (entry.outDir.toString ++ "/")
    let rows := (summaries.extract start stop).map fun row =>
      {row with
        files := row.files.map restore
        error := row.error.map fun err => {err with message := restore err.message}}
    results := results.push ({backend, entry, modules, summaries := rows, stderr, status} : Result)
    start := stop
    stderr := ""
  return results

/-- Traverse regular files only. Links never extend the scope of pruning. -/
private partial def filesUnder (dir : FilePath) (rel : FilePath := "") : IO (Array FilePath) := do
  let mut files := #[]
  for item in ← (dir / rel).readDir do
    let path := if rel.toString.isEmpty then FilePath.mk item.fileName else rel / item.fileName
    match (← item.path.symlinkMetadata).type with
    | .dir =>
      unless [".git", ".lake", ".leanfran"].contains item.fileName do
        files := files ++ (← filesUnder dir path)
    | .file => files := files.push path
    | _ => pure ()
  return files

private def owner? (bytes : ByteArray) : Option String := do
  let text ← String.fromUTF8? bytes
  if let some header := Header.find? text then return header.lang
  guard (text.trimAsciiStart.startsWith "{")
  let json ← (Json.parse text).toOption
  guard ((json.getObjValAs? String "format").toOption == some "leanfran.dynamodb.v1")
  return "dynamodb"

private def place (tmp : FilePath) (result : Result) (check : Bool)
    (expected : IO.Ref (Std.HashSet (List String))) : IO UInt32 := do
  let {backend, entry, modules, summaries, status, ..} := result
  if summaries.isEmpty then return status
  if entry.rejectSkipped && summaries.any (fun row => !row.skipped.isEmpty) then
    return Cli.Exit.content
  let stage := staged tmp entry
  if status == 0 then backend.afterBatch stage modules
  let mut writes := #[]
  let mut code : UInt32 := 0
  let successful := (summaries.filter fun row => row.error.isNone).flatMap fun row => row.files
  for rel in (← filesUnder stage.outDir).qsort (fun a b => a.toString < b.toString) do
    let dest := entry.outDir / rel
    if status != 0 && !successful.contains dest.toString then continue
    expected.modify fun paths => paths.insert (Leanfran.Module.pathKey dest)
    if let .error failure ← Embed.Project.checkFile entry.outDir rel.toString then
      return ← fail failure.code failure.message
    let bytes ← IO.FS.readBinFile (stage.outDir / rel)
    let present ← dest.pathExists
    if present then
      if backend.lang == "python" && rel.fileName == some "py.typed" then continue
      let current ← IO.FS.readBinFile dest
      if bytes == current then continue
      if !check && (owner? current).isNone then
        return ← fail Cli.Exit.content s!"refusing to overwrite handwritten file {dest}"
    if check then
      IO.eprintln s!"{if present then "changed" else "missing"}: {dest}"
      code := Cli.Exit.unmet
    else writes := writes.push (dest, bytes)
  for (dest, bytes) in writes do
    IO.FS.createDirAll (dest.parent.getD entry.outDir)
    Embed.Project.replaceFile dest bytes
  return code

private def orphans (results : Array Result) (expected : Std.HashSet (List String))
    (only : Array String) (check : Bool) : IO UInt32 := do
  let mut seen := expected
  let mut code : UInt32 := 0
  for dir in (results.map fun r => r.entry.outDir).toList.eraseDups do
    unless ← dir.isDir do continue
    for rel in (← filesUnder dir).qsort (fun a b => a.toString < b.toString) do
      let file := dir / rel
      let key := Leanfran.Module.pathKey file
      if seen.contains key || file.fileName == some "py.typed" then continue
      seen := seen.insert key
      let some lang := owner? (← IO.FS.readBinFile file) | continue
      unless only.isEmpty || only.contains lang do continue
      if check then
        IO.eprintln s!"orphan: {file}"
        code := Cli.Exit.unmet
      else IO.FS.removeFile file
  return code

private def execute (root tmp : FilePath) (batches : Array Batch) (limit : Nat) (only : Array String)
    (check prune json : Bool) : IO UInt32 := do
  let self ← IO.appPath
  let mut results := #[]
  let mut start := 0
  while start < batches.size do
    let tasks ← (batches.extract start (start + limit)).mapM fun batch =>
      IO.asTask (generateBatch root tmp self batch) .dedicated
    for task in tasks do
      results := results ++ (← IO.ofExcept task.get)
    start := start + limit
  results := results.qsort fun a b => a.entry.index < b.entry.index
  let expected ← IO.mkRef ({} : Std.HashSet (List String))
  let mut code : UInt32 := 0
  let mut rows := #[]
  for result in results do
    let {backend, entry, modules, summaries, stderr, status} := result
    IO.eprint stderr
    code := max code status
    if json then
      for summary in summaries do
        rows := rows.push (((toJson summary).setObjVal! "lang" (toJson backend.lang)).setObjVal! "table" (toJson entry.index))
        if entry.rejectSkipped then
          for skipped in summary.skipped do Cli.Exit.message skipped.text
    else
      let outputs := modules.map fun m => some (backend.outputOf entry m).path.toString
      Leanfran.Module.printSummaries false false (summaries.zip outputs)
    code := max code (← place tmp result check expected)
  if json then IO.println (Json.arr rows).compress
  if ((check && code ≤ 1) || (prune && code == 0)) && results.all (fun r => r.status == 0) then
    code := max code (← orphans results (← expected.get) only check)
  return code

/-- Build a check in a private project tree so Lake cannot update the project's
manifest, build traces or compiled modules. Keep relative package dependencies. -/
private partial def copyProject (src dst tmp : FilePath) : IO Unit := do
  IO.FS.createDirAll dst
  for item in ← src.readDir do
    if item.path == tmp || item.fileName == ".git" then continue
    if src.fileName == some ".lake" && item.fileName != "packages" then continue
    let target := dst / item.fileName
    match (← item.path.symlinkMetadata).type with
    | .dir => copyProject item.path target tmp
    | .file => Lake.copyFile item.path target
    | _ => pure ()

private def run (backends : Array Backend) (parsed : Leanfran.Cli.Parsed) : IO UInt32 := do
  let dir : FilePath := parsed.getD "--dir" "."
  let output := parsed.getD "--output" "text"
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
  let lake := (← IO.getEnv "LAKE").getD "lake"
  let only := parsed.many "--only"
  let check := parsed.flag "--check"
  let prune := parsed.flag "--prune"
  if check && prune then return ← fail 252 "--check and --prune are mutually exclusive"
  let jobs := parsed.getD "--jobs" ((← IO.getEnv "JOBS").getD "4")
  let limit := jobs.toNat?.getD 0
  if limit == 0 then return ← fail 252 "--jobs must be a positive integer"
  IO.FS.withTempDir fun tmp => do
    if check then copyProject root (tmp / "project") tmp
    let mut batches := #[]
    let lakeDirs := (tables.map (fun t => t.entry.lakeDir)).toList.eraseDups
    for lakeDir in lakeDirs do
      let mine := tables.filter (fun t => t.entry.lakeDir == lakeDir)
      let buildDir := if check then
        tmp / "project" / (lakeDir.toString.drop (root.toString.length + 1)).toString
        else lakeDir
      let pkg ← match ← (package lake buildDir (mine.map fun t => t.entry)).run with
        | .ok pkg => pure pkg
        | .error (status, message) => return ← fail status message
      for backend in backends do
        let mut expanded := #[]
        for {entry := e, ..} in mine.filter (fun t => t.backend.lang == backend.lang) do
          let modules ← match (expand backend e pkg.built).run source with
            | .ok modules => pure modules
            | .error message => IO.eprintln message; return Cli.Exit.content
          expanded := expanded.push (e, modules)
        unless expanded.isEmpty do batches := batches.push ({pkg, backend, tables := expanded} : Batch)
    if let .error message := (validateOutputs batches).run source then
      IO.eprintln message
      return Cli.Exit.content
    for {entry := e, ..} in tables do
      if let .error failure ← Embed.Project.checkDirectory root e.outDir then
        return ← fail failure.code failure.message
    for lang in only do
      unless tables.any (fun t => t.backend.lang == lang) do
        return ← fail 252 s!"no [[generate]] table for '{lang}'"
    let selected := batches.filter fun b => only.isEmpty || only.contains b.backend.lang
    execute root tmp selected limit only check prune (output == "json")

def command (backends : Array Backend) : Leanfran.Cli.Command := {
  name := "generate"
  summary := "Run every [[generate]] table of leanfran.toml."
  options := #[
    {name := "--check", arity := .flag, description := "Report missing, changed and orphan files without writing."},
    {name := "--prune", arity := .flag, description := "Remove orphan generated files after successful generation."},
    {name := "--only", arity := .many, metavar := "<lang>", description := "Generate only the listed languages."},
    {name := "--jobs", metavar := "<N>", description := "Concurrent batches (default: JOBS or 4)."},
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
