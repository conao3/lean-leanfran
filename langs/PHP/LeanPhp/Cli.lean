import Leanfran.Header
import LeanPhp
import LeanPhp.Embed
import Leanfran.Check
import Leanfran.Module
import Leanfran.Version

open Lean LeanPhp Leanfran
open Leanfran.Cli (Parsed)
open Leanfran.Module (Fields Job Language Summary)

namespace LeanPhp.Cli

def generatorVersion : String := "8"

structure Data where
  class? : Option String := none
  main? : Option Name := none
  facade? : Option String := none
  facadeKind : FacadeKind := .cls
  blockKey? : Option String := none
  models : Array String := #[]

def defaultRoots (env : Environment) (mod : Name) (includePrivate := false) : Array Name := Id.run do
  let some idx := env.getModuleIdx? mod | return #[]
  let mut instances : Std.HashSet Name := {}
  for i in [0:env.header.moduleNames.size] do
    for e in Meta.instanceExtension.ext.getModuleEntries env i do
      let entry := match e with
        | .global entry | .scoped _ entry => entry
      if let some n := entry.globalName? then
        instances := instances.insert n
  let mut out := #[]
  for c in env.header.moduleData[idx.toNat]!.constNames do
    if !includePrivate && isPrivateName c then continue
    if (privateToUserName c).isInternalDetail || isAuxRecursor env c then continue
    if instances.contains c || instances.contains c.getPrefix then continue
    let defined := (declRangeExt.find? (level := .exported) env c).isSome ||
      (includePrivate && (declRangeExt.find? (level := .server) env c).isSome)
    if !defined then continue
    if (IR.findEnvDecl env c).isSome then out := out.push c
  return out

structure PhpClass where
  ns : String
  name : String

def phpClass (module : Name) (class? : Option String) : Except String PhpClass := do
  match class? with
  | none =>
    let cls := "Lean" ++ "_".intercalate ((toString module).splitOn ".")
    return { ns := "Leanfran\\Generated", name := if phpIdentifier cls then cls else module.mangle "Lean" }
  | some cls =>
    let parts := ((if cls.startsWith "\\" then cls.drop 1 else cls.toSlice).toString).splitOn "\\"
    let name := parts.getLast!
    if !parts.all phpIdentifier || parts.head!.toLower == "namespace" || reservedClasses.contains name.toLower then
      throw s!"invalid PHP class name: {cls}"
    if name.toLower == "l" then throw s!"PHP class name conflicts with the runtime alias L: {cls}"
    return { ns := "\\".intercalate parts.dropLast, name }

def moduleLabel (mod : Name) : String :=
  (toString mod).replace "\n" "\\n" |>.replace "\r" "\\r" |>.replace "?>" "? >"

def marker (mod : Name) : String :=
  let label := moduleLabel mod
  s!"<?php\n// {({lang := "php", generator := generatorVersion, module? := some label} : Leanfran.Header).text}\n\n"

def header (mod : Name) (cls : PhpClass) (files : String := "") : String :=
  let ns := if cls.ns.isEmpty then "" else s!"namespace {cls.ns};\n\n"
  marker mod ++ files ++ "declare(strict_types=1);\n\n" ++ ns ++ "use Conao3\\Leanfran\\Runtime as L;\n\n"
    ++ s!"final class {cls.name}\n\{\n"

def validNamespace (ns : String) : Bool :=
  let parts := ns.splitOn "\\"
  parts.all phpIdentifier && parts.head!.toLower != "namespace"

def moduleTypes (env : Environment) (mod : Name) : Array Name := Id.run do
  let some idx := env.getModuleIdx? mod | return #[]
  let mut types := #[]
  for c in env.header.moduleData[idx.toNat]!.constNames do
    if c.isInternalDetail && !isPrivateName c then continue
    if (declRangeExt.find? (level := .exported) env c).isNone && !isPrivateName c then continue
    match env.find? c with
    | some (.inductInfo info) =>
      if info.numParams == 0 || info.numIndices != 0 || isClass env c then
        types := types.push c
    | some (.defnInfo info) =>
      if info.type.isSort && info.value.getAppFn.constName? == some ``Subtype then
        types := types.push c
    | _ => pure ()
  return types

def publicHeader (mod : Name) (ns : String) : String :=
  marker mod ++ s!"declare(strict_types=1);\n\nnamespace {ns};\n\n"

def filesLine (files : Array String) : String :=
  s!"// Files: {", ".intercalate files.toList}\n\n"

structure GeneratedFile where
  path : System.FilePath
  header : Leanfran.Header
  files : List String

def generatedFiles (dir : System.FilePath) : IO (Array GeneratedFile) := do
  if !(← dir.pathExists) then return #[]
  unless (← dir.symlinkMetadata).type == .dir do
    throw (IO.userError s!"expected an output directory: {dir}")
  let mut out := #[]
  for e in ← dir.readDir do
    if e.path.extension == some "php" && (← e.path.symlinkMetadata).type == .file then
      let h ← IO.FS.Handle.mk e.path .read
      let some header := Leanfran.Header.find? ((← h.getLine) ++ (← h.getLine)) | continue
      unless header.lang == "php" do continue
      discard h.getLine
      let files := ((← h.getLine).trimAscii.toString.dropPrefix? "// Files: ").map (·.toString.splitOn ", ")
      out := out.push {path := e.path, header, files := files.getD []}
  return out

def writePublic (dir : System.FilePath) (mod : Name) (files : Array (String × String)) : IO Unit := do
  let internal ← generatedFiles (dir / "Internal")
  let generated := (← generatedFiles dir) ++ internal
  let label := moduleLabel mod
  let ours := internal.filter (·.header.module? == some label)
  let listed : Array System.FilePath := ours.flatMap fun g => g.files.toArray.map fun (file : String) => dir / file
  let old := generated.map (·.path)
  let removed := (generated.filter fun g => g.header.module? == some label && listed.contains g.path).map (·.path)
  let paths := files.map fun (f, _) => dir / f
  for path in paths do
    let metadata ← try some <$> path.symlinkMetadata catch
      | .noFileOrDirectory .. => pure none
      | e => throw e
    if metadata.isSome && !old.contains path then
      throw (IO.userError s!"refusing to overwrite a non-generated file: {path}")
  IO.FS.createDirAll (dir / "Internal")
  for ((_, src), path) in files.zip paths do
    IO.FS.writeFile path src
  for path in removed do
    unless paths.contains path do IO.FS.removeFile path

def functionsOf (out : Output) : Array Leanfran.Module.Function :=
  out.functions.map fun (f, method) => {lean := f.toString, name := method}

def facadeBase (job : Job Data) : String :=
  job.data.facade?.getD (phpIdent (sanitize (componentString job.module)))

def outputDir? (job : Job Data) : Option System.FilePath :=
  match job.output? with
  | some (.dir dir) => some dir
  | _ => none

def checkJob (job : Job Data) : Except String Unit := do
  if (outputDir? job).isNone then
    discard <| phpClass job.module job.data.class?
    return
  for ns in job.path?.toArray ++ job.typeModules.map (·.target) do
    unless validNamespace ns do throw s!"invalid PHP namespace: {ns}"
  unless phpIdentifier (facadeBase job) do throw s!"invalid PHP facade class name: {facadeBase job}"
  for cls in job.data.models do
    unless validNamespace cls do throw s!"invalid PHP model class name: {cls}"

def emitPublic (job : Job Data) (dir : System.FilePath) (ns : String) (roots : Array Name)
    (groups : IO.Ref (Std.HashMap String SharedTypes)) : CoreM Summary := do
  let env ← getEnv
  let failed (message : String) : Summary := .failure job.module Leanfran.Cli.Exit.content message
  let facade := phpIdent (facadeBase job)
  let kind := job.data.facadeKind
  let internalName := "Lean" ++ (if kind == .trait then (ns.splitOn "\\").getLast!
    else "_".intercalate (job.module.components.map fun n => sanitize (componentString n)))
  let cls : PhpClass := { ns := ns ++ "\\Internal", name := internalName }
  let internal := "\\" ++ cls.ns ++ "\\" ++ cls.name
  let models := job.data.models.foldl (fun out cls =>
    let name := (cls.splitOn "\\").foldl Name.str `LeanPhpModels
    out.insert name cls) ({} : Std.HashMap Name String)
  let shared ← job.typeGroup?.mapM fun group => do pure ((← groups.get).getD group {})
  let typeModules := job.typeModules.map fun t => (t.ns, t.target)
  let cfg : MarshalCfg := { strip := job.namespace?.getD job.module, typeModules, models, shared }
  let types := if job.roots.isEmpty then moduleTypes env job.module else #[]
  let (pub, env) ← inspectPublic env cfg types roots ns facade
  if let some clash := pub.skipped.find? (·.reason.startsWith collisionLabel) then
    return failed clash.reason
  let render : RenderCfg := { ns, internal, state := pub.state, env }
  let bridges := pub.replaced.map (bridge render)
  let out ← match generate env job.module (pub.functions.map (·.target.name)) none bridges pub.state.deciders with
    | .ok out => pure out
    | .error e => return failed e
  let render := { render with
    methods := out.methods, specs := out.specs
    bridges := bridges.foldl (fun m b => m.insert b.spec b.target) {} }
  let types ← match pub.state.types.mapM (emitType render) with
    | .ok types => pure types
    | .error e => return failed e
  let typeFiles := (types.flatMap (·.1)).map fun (path, src) => (path, publicHeader job.module ns ++ src)
  let descs := String.join (pub.state.types.toList.map (emitDescriptor render))
  let constructors := String.join (types.toList.map (·.2))
  let results := String.join (pub.functions.toList.map (emitResult render))
  let forwarders := (pub.replaced.filter fun r => r.host.isPrivate && r.host.function == s!"{ns}::{r.host.method}").map
    (emitForwarder render)
  let methods := "\n".intercalate ((pub.functions.map (emitPublicFn render job.data.blockKey?)) ++ forwarders).toList
  let specs := String.join ((pub.functions.filter fun f => out.specs.contains f.target.name).toList.map fun f =>
    "\n" ++ emitPublicFn render none f (spec := true))
  let facadeFile := (facade ++ ".php", publicHeader job.module ns ++
    s!"{kind.declaration} {facade}\n\{\n{methods}}\n")
  let internalPath := "Internal/" ++ cls.name ++ ".php"
  let paths := (typeFiles.map (·.1)).push facadeFile.1 |>.push internalPath
  let internalFile := (internalPath, header job.module cls (filesLine paths) ++ out.items ++ descs ++ constructors ++ results ++ specs ++ "}\n")
  let files := typeFiles ++ #[facadeFile, internalFile]
  writePublic dir job.module files
  if let some group := job.typeGroup? then
    groups.modify fun all => all.insert group (shareTypes ns pub.state (all.getD group {}))
  return {
    module := job.module.toString
    files := files.map fun (path, _) => (dir / path).toString
    functions := functionsOf out
    externs := out.externs
    skipped := pub.skipped.map fun s => {name := (privateToUserName s.name).toString, reason := s.reason}
    data := Json.mkObj [("class", toJson (ns ++ "\\" ++ facade)), ("public", toJson (pub.functions.map fun f =>
      ({lean := f.lean.toString, name := f.method} : Leanfran.Module.Function)))] }

def emit (groups : IO.Ref (Std.HashMap String SharedTypes)) (job : Job Data) : CoreM Summary := do
  let env ← getEnv
  let dir? := outputDir? job
  let failed (message : String) : Summary := .failure job.module Leanfran.Cli.Exit.content message
  let roots := if job.roots.isEmpty then defaultRoots env job.module dir?.isSome else job.roots
  if let some dir := dir? then return ← emitPublic job dir (job.path?.getD "") roots groups
  let cls ← ofExcept (phpClass job.module job.data.class?)
  match generate env job.module roots job.data.main? with
  | .error e => return failed e
  | .ok out =>
    let qualified := if cls.ns.isEmpty then cls.name else cls.ns ++ "\\" ++ cls.name
    let launch := if job.data.main?.isNone then "" else
      "\nif (\\PHP_SAPI === 'cli' && isset($_SERVER['SCRIPT_FILENAME']) && \\realpath($_SERVER['SCRIPT_FILENAME']) === __FILE__) {\n"
        ++ s!"    exit(\\{qualified}::runMain(\\array_slice($_SERVER['argv'], 1)));\n}\n"
    let files ← job.write (header job.module cls ++ out.items ++ "}\n" ++ launch)
    return {
      module := job.module.toString, files, functions := functionsOf out, externs := out.externs
      data := Json.mkObj [("class", toJson qualified)] }

def checkOutput (label : String → String) (dir : Bool) (present : String → Bool) : Except String Unit := do
  if dir then
    for name in ["internal_only", "class", "main"] do
      if present name then throw s!"{label "output_dir"} cannot be used with {label name}"
    unless present "path" do throw s!"{label "output_dir"} requires {label "path"}"
  else
    for name in ["path", "facade", "facade_kind", "block_key", "models", "type_modules", "type_group"] do
      if present name then throw s!"{label name} requires {label "output_dir"}"

def optionOf (name : String) : String :=
  match name with
  | "path" => "--php-namespace"
  | "type_modules" => "--type-module"
  | _ => "--" ++ name.replace "_" "-"

def optionData (parsed : Parsed) : Except String Data := do
  checkOutput (fun name => s!"'{optionOf name}'") (parsed.flag "--output-dir") fun name => parsed.flag (optionOf name)
  return {
    class? := parsed.get? "--class"
    main? := ← (parsed.get? "--main").mapM (Module.optionName "--main")
    facade? := parsed.get? "--facade"
    facadeKind := ← FacadeKind.parse (parsed.getD "--facade-kind" "class") }

def keyData (fields : Fields) : Except String Data := do
  checkOutput (fun name => s!"'{name}'") (fields.find? "output_dir").isSome fun name => (fields.find? name).isSome
  let main? ← (← fields.string? "main").mapM fun text => match Module.leanName text with
    | some name => pure name
    | none => throw s!"'main': '{text}' is not a Lean name"
  let facadeKind ← match FacadeKind.parse ((← fields.string? "facade_kind").getD "class") with
    | .ok kind => pure kind
    | .error _ => throw "'facade_kind' must be \"class\" or \"trait\""
  return {
    class? := ← fields.string? "class", main?, facade? := ← fields.string? "facade", facadeKind
    blockKey? := ← fields.string? "block_key"
    models := ← fields.strings "models" }

def moduleGenerate : Language Data := {
  lang := "php"
  summary := "Generate PHP for functions of a Lean module."
  shape := {outputDir := true}
  pathOption? := some {
    name := "--php-namespace", metavar := "<NS>"
    description := "PHP namespace of the public classes (required with --output-dir)."}
  target := "<NS>"
  jobOptions := #[
    {name := "--facade", metavar := "<Name>"
     description := "Public facade class (default: the last component of the module name)."},
    {name := "--facade-kind", choices := #["class", "trait"], description := "Declaration of the facade (default: class)."},
    {name := "--class", metavar := "<NS\\Name>"
     description := "Class of --output-file (default: Leanfran\\Generated\\Lean<Module>)."},
    {name := "--main", metavar := "<Name>", description := "Generate an entry point that runs this definition."},
    {name := "--internal-only", arity := .flag, description := "Generate only the runtime-facing class."}]
  details := "--output-dir writes public PSR-4 classes. Without it one runtime-facing class is generated.\n" ++
    "The keys of a --batch job are module, output_file or output_dir, roots, namespace, class and main (with\n" ++
    "output_file), and path (the PHP namespace), facade, facade_kind, type_modules ({\"namespace\", \"target\"}),\n" ++
    "block_key (the content of the #[Lean] block that the first call compares), models (PHP classes),\n" ++
    "and type_group (jobs that share types) (with output_dir)."
  keys := #["class", "main", "facade", "facade_kind", "block_key", "models"]
  read := fun _ fields => keyData fields
  parse := optionData
  check := checkJob
  loadExts := fun jobs => jobs.any fun job => (outputDir? job).isSome
  emit := fun _ => return emit (← IO.mkRef {}) }

def policy : Check.Policy := {library := #[`LeanPhpLib], models := #[`LeanPhpModel]}

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := Leanfran.Embed.commands (LeanPhp.Embed.backend generatorVersion) ++
    #[Leanfran.Module.command moduleGenerate, Check.command "php" policy, Check.theoremsCommand "php" policy] }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanPhp.Cli
