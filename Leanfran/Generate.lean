import Leanfran.Config
import LeanRust.Cli
import LeanPhp.Marshal
import LeanClj.Cli
import LeanC.Export
import LeanJava.Generate
import LeanRuby.Generate
import LeanSwift.Generate
import LeanCSharp.Generate
import LeanElixir.Generate
import LeanKotlin.Generate
import LeanDart.Names
import LeanZig.Cli
import LeanCpp.Generate
import Leanfran.Cli
import Leanfran.Embed.Workspace
import Leanfran.Embed.Project
import Leanfran.Names
import Leanfran.Module.Job
import Leanfran.Module.Summary

open Lean Lake System

namespace Leanfran.Generate

def details : String := "[[generate]]
  lang = \"rust\" | \"python\" | \"go\" | \"typescript\" | \"php\" | \"clojure\" | \"c\" | \"java\" | \"ruby\" | \"swift\" | \"csharp\" | \"elixir\" | \"kotlin\" | \"dart\" | \"zig\" | \"cpp\"
  lake-dir = \"<Lake package>\"
  output-dir = \"<directory of the generated code>\"
  path = \"<Rust module path, Python package, Go import path, Java package prefix, Swift module, Ruby module prefix, Elixir module prefix, C# namespace, PHP namespace, Kotlin package, C++ namespace, or Clojure namespace prefix (required for these languages)>\"   (not for dart or zig)
  modules = [\"<Module>\", \"<Module>.*\", \"<Module>.+\", { name = \"<Module>\", as = \"<name>\", bind = { \"<Namespace>\" = \"<path>\" } }]
  bind = { \"<Namespace>\" = \"<path>\" }   (not for clojure or c)
  tag-key = \"<key>\"   (clojure or typescript)

An invalid leanfran.toml exits with 254."

structure ModuleSpec where
  ref : Syntax
  name : Name
  glob : Option Bool := none
  as? : Option String := none
  bind : Array (Name × String) := #[]

structure Entry where
  index : Nat
  ref : Syntax
  lang : String
  lakeDir : FilePath
  outDir : FilePath
  path : String
  modules : Array ModuleSpec
  bind : Array (Name × String)
  tagKey? : Option String := none

structure Module where
  name : Name
  output : String
  bind : Array (Name × String)

def languages : Array String := #["rust", "python", "go", "typescript", "php", "clojure", "c", "java", "ruby", "swift", "csharp", "elixir", "kotlin", "dart", "zig", "cpp"]

open Leanfran.Config (Read checkOutputDir failAt inProject keyString known string string?)

private def bindings (table : Toml.Table) (key : Name) : Read (Array (Name × String)) :=
  match table.find? key with
  | none => pure #[]
  | some (.table _ t) => t.items.mapM fun
    | (ns, .string _ path) => pure ((keyString ns).toName, path)
    | (ns, value) => failAt value.ref s!"'{keyString key}.\"{keyString ns}\"' must be a string"
  | some value => failAt value.ref s!"'{keyString key}' must be a table"

private def moduleSpec : Toml.Value → Read ModuleSpec
  | .string ref value =>
    pure <| if value.endsWith ".*" then { ref, name := (value.dropEnd 2).toString.toName, glob := some true }
    else if value.endsWith ".+" then { ref, name := (value.dropEnd 2).toString.toName, glob := some false }
    else { ref, name := value.toName }
  | .table ref t => do
    known t ["name", "as", "bind"]
    return { ref, name := (← string ref t `name).toName, as? := ← string? t `as, bind := ← bindings t `bind }
  | value => failAt value.ref "'modules' must contain module names or tables"

private def entry (root : FilePath) (index : Nat) (ref : Syntax) (t : Toml.Table) : Read Entry := do
  known t ["lang", "lake-dir", "output-dir", "path", "modules", "bind", "tag-key"]
  let lang ← string ref t `lang
  unless languages.contains lang do
    failAt (((t.find? `lang).map (·.ref)).getD ref)
      s!"'lang' must be one of {", ".intercalate languages.toList}, got '{lang}'"
  let lakeDir ← string ref t `«lake-dir»
  inProject (((t.find? `«lake-dir»).map fun v => v.ref).getD ref) lakeDir true
  let outDir ← string ref t `«output-dir»
  checkOutputDir (((t.find? `«output-dir»).map fun v => v.ref).getD ref) outDir true
  if lang == "dart" then
    if let some value := t.find? `path then
      failAt value.ref "'path' is not supported for dart; generated libraries import each other by relative URI"
  if lang == "zig" then
    if let some value := t.find? `path then
      failAt value.ref "'path' is not supported for zig; generated files import each other by relative path"
  let path ← if lang == "typescript" || lang == "c" || lang == "dart" || lang == "zig" then pure ((← string? t `path).getD "") else string ref t `path
  let modules ← match t.find? `modules with
    | some (.array _ values) => values.mapM moduleSpec
    | some value => failAt value.ref "'modules' must be an array"
    | none => failAt ref "'modules' is required"
  for spec in modules do
    if spec.name.isAnonymous then failAt spec.ref "expected a nonempty module name"
    if let some output := spec.as? then
      if (FilePath.mk output).isAbsolute || (output.splitOn "/").any (fun p => p.isEmpty || p == "." || p == "..") ||
          output.contains (Char.ofNat 0) then
        failAt spec.ref "'as' must name an output inside 'output-dir'"
  if modules.isEmpty then failAt (((t.find? `modules).map (·.ref)).getD ref) "'modules' is empty"
  let bind ← bindings t `bind
  if lang == "swift" then
    unless LeanSwift.validIdentifier path do failAt ref s!"invalid Swift module: {path}"
    for spec in modules do
      if let some name := spec.as? then
        unless LeanSwift.validIdentifier name do failAt spec.ref s!"invalid Swift namespace: {name}"
    for (_, dst) in bind ++ modules.flatMap (·.bind) do
      unless LeanSwift.validBinding dst do failAt ref s!"invalid Swift binding: {dst}"
  if lang == "csharp" then
    unless LeanCSharp.validNamespace path do failAt ref s!"invalid C# namespace: {path}"
    for spec in modules do
      if let some name := spec.as? then
        unless LeanCSharp.validIdentifier name do failAt spec.ref s!"invalid C# class name: {name}"
    for (_, dst) in bind ++ modules.flatMap (·.bind) do
      unless LeanCSharp.validBinding dst do failAt ref s!"invalid C# binding: {dst}"
  if lang == "ruby" then
    unless LeanRuby.validPath path do failAt ref s!"invalid Ruby module: {path}"
    for spec in modules do
      if let some name := spec.as? then
        unless LeanRuby.validOutput name do failAt spec.ref s!"invalid Ruby output name: {name}"
    for (_, target) in bind ++ modules.flatMap (·.bind) do
      unless LeanRuby.validPath target do failAt ref s!"invalid Ruby module in 'bind': {target}"
  if lang == "elixir" then
    unless LeanElixir.validPath path do failAt ref s!"invalid Elixir module: {path}"
    for spec in modules do
      if let some name := spec.as? then
        unless LeanElixir.validOutput name do failAt spec.ref s!"invalid Elixir output name: {name}"
    for (_, target) in bind ++ modules.flatMap (·.bind) do
      unless LeanElixir.validPath target do failAt ref s!"invalid Elixir module in 'bind': {target}"
  if lang == "java" then
    unless LeanJava.validPackage path do
      failAt (((t.find? `path).map (·.ref)).getD ref) s!"invalid Java package name: {path}"
    for spec in modules do
      if let some segment := spec.as? then
        unless LeanJava.validIdentifier segment do failAt spec.ref s!"invalid Java package segment: {segment}"
    for (_, pkg) in bind ++ modules.flatMap (·.bind) do
      unless LeanJava.validPackage pkg do failAt ref s!"invalid Java package in 'bind': {pkg}"
  if lang == "kotlin" then
    unless LeanKotlin.validPackage path do
      failAt (((t.find? `path).map (·.ref)).getD ref) s!"invalid Kotlin package name: {path}"
    for spec in modules do
      if let some name := spec.as? then
        unless LeanKotlin.validIdentifier name do failAt spec.ref s!"invalid Kotlin object name: {name}"
    for (_, dst) in bind ++ modules.flatMap (·.bind) do
      unless LeanKotlin.validBinding dst do failAt ref s!"invalid Kotlin binding: {dst}"
  if lang == "dart" then
    for spec in modules do
      if let some name := spec.as? then
        unless LeanDart.validOutput name do
          failAt spec.ref s!"invalid Dart output name: {name}; supply a snake_case name with 'as'"
    for (_, dst) in bind ++ modules.flatMap (·.bind) do
      unless LeanDart.validBinding dst do failAt ref s!"invalid Dart library in 'bind': {dst}"
  if lang == "zig" then
    for spec in modules do
      if let some name := spec.as? then
        unless LeanZig.Cli.validModule name do failAt spec.ref s!"invalid Zig module name: {name}"
    for (_, target) in bind ++ modules.flatMap (·.bind) do
      unless LeanZig.validImport target do failAt ref s!"invalid Zig import in 'bind': {target}"
  if lang == "cpp" then
    unless LeanCpp.validNamespace path do
      failAt (((t.find? `path).map (·.ref)).getD ref) s!"invalid C++ namespace: {path}"
    for spec in modules do
      if let some name := spec.as? then
        unless LeanCpp.validIdentifier name do failAt spec.ref s!"invalid C++ module name: {name}"
    for (_, dst) in bind ++ modules.flatMap (·.bind) do
      unless LeanCpp.validBinding dst do failAt ref s!"invalid C++ binding: {dst}"
  let bound? := if bind.isEmpty then (modules.find? (!·.bind.isEmpty)).map (·.ref)
    else (t.find? `bind).map (·.ref)
  if let some bound := bound? then
    if lang == "clojure" then
      failAt bound "'bind' is not supported for clojure; generated namespaces pass values as maps"
    if lang == "c" then
      failAt bound "'bind' is not supported for c; each generated module defines its own C types"
  let tagKey? ← string? t `«tag-key»
  if tagKey?.isSome && lang != "clojure" && lang != "typescript" then
    failAt (((t.find? `«tag-key»).map (·.ref)).getD ref) s!"'tag-key' is not supported for {lang}"
  return { index, ref, lang, lakeDir := root / lakeDir, outDir := root / outDir, path, modules, bind, tagKey? }

private def readEntries (root : FilePath) (config : Config.Config) : Except String (Array Entry) :=
  let entries : Read (Array Entry) := config.generate.zipIdx.mapM fun ((ref, t), i) => entry root (i + 1) ref t
  entries.run config.source

def readConfig (root : FilePath) : IO (Except (UInt32 × String) (Config.Source × Array Entry)) := do
  let path := root / Config.fileName
  match ← Config.load root with
  | .error message => return .error (Cli.Exit.content, message)
  | .ok none => return .error (Cli.Exit.usage, s!"{path} not found")
  | .ok (some config) =>
    if config.generate.isEmpty then return .error (Cli.Exit.usage, s!"{path} has no [[generate]] table")
    return ((config.source, ·) <$> readEntries root config).mapError (Cli.Exit.content, ·)

/-- Name of the generated code of a module in the language, unless the table names it with `as`. -/
def defaultOutput (lang : String) (module : Name) : String :=
  if lang == "swift" then LeanSwift.outputName module
  else if lang == "csharp" then LeanCSharp.outputName module
  else if lang == "kotlin" then LeanKotlin.outputName module
  else if lang == "zig" then LeanZig.Cli.outputName module
  else if lang == "cpp" then LeanCpp.outputName module
  else if lang == "go" || lang == "java" then
    match module with
    | .str _ s => s.toLower
    | _ => module.toString
  else if lang == "typescript" then "/".intercalate (module.components.map componentString)
  else if lang == "ruby" || lang == "elixir" then snakeCase (componentString module)
  else if lang == "dart" then snakeCase (componentString module)
  else if lang == "php" then componentString module
  else if lang == "clojure" then ".".intercalate (module.components.map fun c => LeanClj.kebab (c.toString (escape := false)))
  else if lang == "c" then LeanC.cSnakeCase (LeanC.lastComponent module)
  else LeanRust.Cli.rustModName module

/-- How the language names the generated code of a module of a table. -/
def target (lang path output : String) : String :=
  match lang with
  | "ruby" => s!"{path}::{capitalizeIdent output}"
  | "elixir" => s!"{path}.{capitalizeIdent output}"
  | "rust" | "cpp" => s!"{path}::{output}"
  | "swift" | "python" | "java" | "csharp" | "kotlin" => s!"{path}.{output}"
  | "php" => s!"{path}\\{output}"
  | "clojure" => s!"{path}.{output}"
  | "zig" => s!"{output}.zig"
  | _ => s!"{path}/{output}"

/-- Module bindings override table bindings. Longer namespaces come first. -/
def bindingsOf (e : Entry) (m : Module) : Array (Name × String) := Id.run do
  let mut out : Array (Name × String) := #[]
  for (ns, path) in e.bind ++ m.bind do
    out := (out.filter (·.1 != ns)).push (ns, path)
  return out.qsort fun a b =>
    if a.1.components.length == b.1.components.length then a.1.toString < b.1.toString
    else a.1.components.length > b.1.components.length

/-- The source file of the namespace of a module of a Clojure table. -/
def cljFile (e : Entry) (m : Module) : FilePath :=
  e.outDir / LeanClj.Cli.namespacePath (target e.lang e.path m.output)

def outputOf (e : Entry) (m : Module) : Leanfran.Module.Output :=
  match e.lang with
  | "swift" => .file (e.outDir / s!"{m.output}.swift")
  | "csharp" => .file (e.outDir / s!"{m.output}.g.cs")
  | "ruby" => .file (e.outDir / s!"{m.output}.rb")
  | "elixir" => .file (e.outDir / s!"{m.output}.ex")
  | "rust" => .file (e.outDir / s!"{m.output}.rs")
  | "python" => .file (e.outDir / s!"{m.output}.py")
  | "typescript" => .file (e.outDir / s!"{m.output}.ts")
  | "dart" => .file (e.outDir / s!"{m.output}.dart")
  | "zig" => .file (e.outDir / s!"{m.output}.zig")
  | "clojure" => .file (cljFile e m)
  | "java" => .dir (e.outDir / (target e.lang e.path m.output).replace "." "/")
  | "kotlin" | "cpp" => .dir e.outDir
  | _ => .dir (e.outDir / m.output)

/-- The file or directory that belongs to the module alone. The Kotlin files of a table share a directory. -/
private def ownedPath (e : Entry) (m : Module) : FilePath :=
  if e.lang == "kotlin" then e.outDir / s!"{m.output}.kt"
  else if e.lang == "cpp" then e.outDir / s!"{m.output}.hpp"
  else (outputOf e m).path

def job (e : Entry) (modules : Array Module) (m : Module) : Json :=
  let job : Leanfran.Module.Common := {
    module := m.name
    output? := some (outputOf e m)
    path? := if e.lang == "typescript" || e.lang == "c" || e.lang == "dart" || e.lang == "zig" then none
      else if e.lang == "swift" || e.lang == "csharp" || e.lang == "kotlin" then some e.path else some (target e.lang e.path m.output)
    typeGroup? := some (toString e.index)
    typeModules := (bindingsOf e m).map fun (ns, target) => {ns, target} }
  job.json <| match e.lang with
    | "swift" | "csharp" | "zig" | "cpp" => [("as", toJson m.output)]
    | "ruby" => [("dependencies", toJson (modules.map (·.output)))]
    | "php" | "kotlin" => [("facade", toJson m.output)]
    | "dart" => [("facade", toJson (capitalizeIdent m.output))]
    | "go" => [("package", toJson m.output)]
    | "c" => [("prefix", toJson m.output)]
    | "clojure" | "typescript" => match e.tagKey? with | some k => [("tag_key", toJson k)] | none => []
    | _ => []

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
  let built ← if ← lib.isDir then LeanRust.Cli.oleanModules lib lib .anonymous else pure #[]
  return { searchPath := ((leanPath.splitOn ":").filter (!·.isEmpty)).toArray, sysroot, built }

/-- Dot-separated segments that start with a letter and continue with letters, digits, `-` and `_`. -/
def cljNamespace (s : String) : Bool :=
  (s.splitOn ".").all fun seg => match seg.toList with
    | c :: cs => c.isAlpha && cs.all fun c => c.isAlphanum || c == '-' || c == '_'
    | [] => false

private def caseInsensitiveOutput (lang : String) : Bool :=
  ["swift", "php", "c", "java", "ruby", "csharp", "elixir", "kotlin", "dart", "zig", "cpp"].contains lang

private def expand (e : Entry) (built : Array Name) : Read (Array Module) := do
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
      let output := spec.as?.getD (defaultOutput e.lang name)
      if e.lang == "swift" && !LeanSwift.validIdentifier output then failAt spec.ref s!"invalid Swift namespace: {output}"
      if e.lang == "csharp" && !LeanCSharp.validIdentifier output then failAt spec.ref s!"invalid C# class name: {output}"
      if e.lang == "kotlin" && !LeanKotlin.validIdentifier output then failAt spec.ref s!"invalid Kotlin object name: {output}"
      if e.lang == "cpp" && !LeanCpp.validIdentifier output then failAt spec.ref s!"invalid C++ module name: {output}"
      if e.lang == "ruby" && !LeanRuby.validOutput output then
        failAt spec.ref s!"invalid Ruby output name: {output}; supply a snake_case name with 'as'"
      if e.lang == "elixir" && !LeanElixir.validOutput output then
        failAt spec.ref s!"invalid Elixir output name: {output}; supply a snake_case name with 'as'"
      if e.lang == "dart" && !LeanDart.validOutput output then
        failAt spec.ref s!"invalid Dart output name: {output}; supply a snake_case name with 'as'"
      if e.lang == "zig" && !LeanZig.Cli.validModule output then
        failAt spec.ref s!"invalid Zig module name: {output}; supply a snake_case name with 'as'"
      if e.lang == "java" && !LeanJava.validIdentifier output then
        failAt spec.ref s!"'{output}' is not a Java package segment; supply one with 'as' for module '{name}'"
      if e.lang == "php" && !LeanPhp.phpIdentifier output then
        failAt spec.ref s!"'{output}' is not a PHP identifier; supply a PHP identifier with 'as' for module '{name}'"
      if e.lang == "clojure" && !cljNamespace output then
        failAt spec.ref s!"'{output}' is not a Clojure namespace; supply one with 'as' for module '{name}'"
      if e.lang == "c" && !LeanC.validPrefix output then
        failAt spec.ref s!"'{output}' is not a C prefix; supply one with 'as' for module '{name}'"
      out := out.push (spec.ref, { name, output, bind := spec.bind })
  let modules := out.map fun p => p.2
  for (ref, m) in out do
    let sameName (other : Module) :=
      if caseInsensitiveOutput e.lang then other.output.toLower == m.output.toLower
      else if e.lang == "clojure" then cljFile e other == cljFile e m
      else other.output == m.output
    if (modules.filter sameName).size > 1 then
      failAt ref s!"two modules are generated as '{m.output}'; name one of them with 'as'"
  return modules

private structure Batch where
  pkg : Package
  lang : String
  tables : Array (Entry × Array Module)

/-- Compare destinations across all packages and languages before running any emitter. -/
private def validateOutputs (batches : Array Batch) : Read Unit := do
  let mut constants : Std.HashSet (String × String) := {}
  let mut owners : Std.HashMap (List String) Nat := {}
  for batch in batches do
    for (entry, modules) in batch.tables do
      if ["swift", "ruby", "csharp", "elixir", "kotlin", "cpp"].contains entry.lang then
        for m in modules do
          let name := target entry.lang entry.path m.output
          if constants.contains (entry.lang, name) then
            let kind := match entry.lang with
              | "csharp" => "C# class"
              | "kotlin" => "Kotlin object"
              | "cpp" => "C++ namespace"
              | lang => lang.capitalize ++ " module"
            failAt entry.ref s!"duplicate {kind}: {name}"
          constants := constants.insert (entry.lang, name)
      let mut paths := modules.map (ownedPath entry)
      if entry.lang == "rust" then paths := paths.push (entry.outDir / "mod.rs")
      if entry.lang == "cpp" then
        for m in modules do paths := paths.push (entry.outDir / s!"{m.output}.cpp")
      for path in paths do
        let key := path.components.foldl (init := []) fun parts p =>
          if p == "." || p.isEmpty then parts else if p == ".." then parts.drop 1 else p :: parts
        let key := if caseInsensitiveOutput entry.lang then key.map String.toLower else key
        if let some owner := owners[key]? then
          failAt entry.ref s!"output '{path}' is already used by [[generate]] table {owner}"
        owners := owners.insert key entry.index

private def fail (code : UInt32) (message : String) : IO UInt32 :=
  Leanfran.Cli.Exit.fail code message

def run (parsed : Leanfran.Cli.Parsed) : IO UInt32 := do
  let dir : FilePath := parsed.getD "--dir" "."
  let output := parsed.getD "--output" "text"
  unless ← dir.isDir do return ← fail 254 s!"not a directory: {dir}"
  let root ← IO.FS.realPath dir
  let (source, entries) ← match ← readConfig root with
    | .ok read => pure read
    | .error (code, message) =>
      if code == Cli.Exit.usage then return ← fail code message
      IO.eprintln message
      return code
  for e in entries do
    if let .error failure ← Embed.Project.checkDirectory root e.lakeDir then
      return ← fail failure.code failure.message
    if let .error failure ← Embed.Project.checkDirectory root e.outDir then
      return ← fail failure.code failure.message
  let lake := (← IO.getEnv "LAKE").getD "lake"
  let self ← IO.appPath
  let mut code : UInt32 := 0
  let mut summaries : Array Leanfran.Module.Summary := #[]
  let mut batches := #[]
  let lakeDirs := (entries.map fun e => e.lakeDir).toList.eraseDups
  for lakeDir in lakeDirs do
    let mine := entries.filter fun e => e.lakeDir == lakeDir
    let pkg ← match ← (package lake lakeDir mine).run with
      | .ok pkg => pure pkg
      | .error (status, message) => return ← fail status message
    for lang in languages do
      let mut tables := #[]
      for e in mine.filter (fun e => e.lang == lang) do
        let modules ← match (expand e pkg.built).run source with
          | .ok modules => pure modules
          | .error message => IO.eprintln message; return Cli.Exit.content
        tables := tables.push (e, modules)
      unless tables.isEmpty do batches := batches.push ({pkg, lang, tables} : Batch)
  if let .error message := (validateOutputs batches).run source then
    IO.eprintln message
    return Cli.Exit.content
  for {pkg, lang, tables} in batches do
    let mut jobs := #[]
    for (e, modules) in tables do
      for m in modules do
        let destDir := match outputOf e m with
          | .dir d => d
          | .file f => f.parent.getD e.outDir
        if let .error failure ← Embed.Project.checkDirectory root destDir then
          return ← fail failure.code failure.message
      IO.FS.createDirAll e.outDir
      jobs := jobs ++ modules.map (job e modules)
    let child ← IO.FS.withTempDir fun tmp => do
      let batch := tmp / "batch.json"
      IO.FS.writeFile batch (Json.arr jobs).pretty
      IO.Process.output {
        cmd := self.toString
        args := #["--lang", lang, "module", "generate", "--batch", batch.toString, "--output", output,
          "--search-path"] ++ pkg.searchPath
        cwd := root
        env := #[("LEAN_SYSROOT", some pkg.sysroot)] }
    IO.eprint child.stderr
    code := max code child.exitCode
    if output == "text" then IO.print child.stdout
    else match Leanfran.Module.readSummaries child.stdout with
      | .ok read => summaries := summaries ++ read
      | .error _ =>
        let failed := if child.exitCode == 0 then Leanfran.Cli.Exit.environment else child.exitCode
        code := max code failed
        discard <| fail failed s!"leanfran --lang {lang} module generate exited with {child.exitCode}"
    if lang == "rust" && child.exitCode == 0 then
      for (e, modules) in tables do
        IO.FS.writeFile (e.outDir / "mod.rs") (LeanRust.Cli.modRs (modules.map (·.output)))
  if output == "json" then IO.println (toJson summaries).compress
  return code

def command : Leanfran.Cli.Command := {
  name := "generate"
  summary := "Run every [[generate]] table of leanfran.toml."
  options := #[
    {name := "--dir", metavar := "<dir>", default? := some ".", description := "Directory of leanfran.toml."},
    {name := "--output", choices := #["json", "text"], default? := some "text", description := "Format of the summary."}]
  details
  run }

private def runConfigCheck (parsed : Cli.Parsed) : IO UInt32 := do
  let dir ← match ← Embed.Project.start (parsed.getD "--dir" ".") with
    | .ok dir => pure dir
    | .error failure => failure.report; return failure.code
  let some root ← Embed.Project.findUp Config.fileName dir
    | fail Cli.Exit.usage s!"no {Config.fileName} in {dir} or a directory above it"
  let config ← match ← Config.load root with
    | .ok (some config) => pure config
    | .ok none => return ← fail Cli.Exit.usage s!"{root / Config.fileName} not found"
    | .error message => IO.eprintln message; return Cli.Exit.content
  let entries ← match readEntries root config with
    | .ok entries => pure entries
    | .error message => IO.eprintln message; return Cli.Exit.content
  if parsed.getD "--output" "text" == "json" then
    IO.println (Json.mkObj [("embed", toJson (config.embed.map (·.lang))),
      ("generate", toJson (entries.map (·.lang)))]).compress
  else
    IO.println s!"leanfran: {config.source.file} is valid ({config.embed.size} embed, {entries.size} generate)"
  return Cli.Exit.ok

def configCheck : Cli.Command := {
  name := "config check"
  summary := "Validate leanfran.toml without running Lake or language tools."
  options := #[
    {name := "--dir", metavar := "<dir>", default? := some ".", description := "Start looking for leanfran.toml here."},
    {name := "--output", choices := #["json", "text"], default? := some "text", description := "Format of the summary."}]
  details := "Checks the shared project settings and [[generate]] table entries. Does not build or generate files."
  run := runConfigCheck }

end Leanfran.Generate
