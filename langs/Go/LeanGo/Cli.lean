import LeanGo
import LeanGo.Embed
import Leanfran.Check
import Leanfran.Generate.Backend
import Leanfran.Module
import Leanfran.Version

open Lean LeanGo Leanfran
open Leanfran.Cli (Parsed)
open Leanfran.Module (Fields Job Language Summary)

namespace LeanGo.Cli

def generatorVersion : String := "16"

structure Data where
  package? : Option String := none
  main? : Option Name := none
  models : Array ModelSpec := #[]
  internalOnly : Bool := false
  block? : Option BlockCheck := none
  hosts : Array String := #[]
  shared : Bool := false
  specs : Array String := #[]
  exportedSpecs : Array String := #[]

def modelMap (fields : Fields) (key : String) : Except String (Std.TreeMap String String) := do
  let some object ← fields.object? key | return {}
  object.entries.foldlM (init := {}) fun map (name, value) => match value with
    | .str text => return map.insert name text
    | _ => throw s!"'{key}.{name}' must be a string"

def readModel (fields : Fields) : Except String ModelSpec := do
  fields.known #["lean", "path", "name", "fields", "cases", "plain", "restricted"]
  return {
    lean := ← fields.string "lean", path := ← fields.string "path", name := ← fields.string "name"
    fields := ← modelMap fields "fields", cases := ← modelMap fields "cases"
    plain := (← fields.bool? "plain").getD false, restricted := (← fields.bool? "restricted").getD false }

def readBlock (fields : Fields) : Except String (Option BlockCheck) := do
  let file? ← fields.string? "block_file"
  let some key ← fields.string? "block_key" | do
    if file?.isSome then throw "'block_file' requires 'block_key'"
    return none
  return some {key, file?}

def readData (parsed : Parsed) (fields : Fields) : Except String Data := do
  let main? ← (← fields.string? "main").mapM fun text => match Module.leanName text with
    | some name => pure name
    | none => throw s!"'main': '{text}' is not a Lean name"
  return {
    package? := ← fields.string? "package", main?
    models := ← ((← fields.objects "models").mapM readModel).mapError (s!"'models': {·}")
    internalOnly := (← fields.bool? "internal_only").getD (parsed.flag "--internal-only")
    block? := ← readBlock fields
    hosts := ← fields.strings "hosts", shared := (← fields.bool? "shared").getD false
    specs := ← fields.strings "specs", exportedSpecs := ← fields.strings "exported_specs" }

def parseData (parsed : Parsed) : Except String Data := do
  return {
    package? := parsed.get? "--go-package"
    main? := ← (parsed.get? "--main").mapM (Module.optionName "--main")
    internalOnly := parsed.flag "--internal-only" }

def goPackage (job : Job Data) : String :=
  if job.data.main?.isSome then "main" else job.data.package?.getD (componentString job.module).toLower

def checkPackage (pkg : String) : Except String Unit := do
  let letters (c : Char) := c.isAlpha || c == '_'
  let reserved := #["break", "default", "func", "interface", "select", "case", "defer", "go",
    "map", "struct", "chan", "else", "goto", "package", "switch", "const", "fallthrough",
    "if", "range", "type", "continue", "for", "import", "return", "var", "_"]
  unless (pkg.toList.head?.any letters) && pkg.toList.all (fun c => letters c || c.isDigit)
      && !reserved.contains pkg do
    throw s!"invalid Go package name: {pkg}"

def checkJob (job : Job Data) : Except String Unit := do
  checkPackage (goPackage job)
  match job.output? with
  | some (.dir _) =>
    if job.data.main?.isSome then throw "an output directory cannot be used with a main function"
    if job.data.internalOnly then throw "an output directory cannot be used with internal-only generation"
    if job.typeGroup?.isSome && job.path?.isNone then throw "'type_group' requires 'path'"
    if job.data.block?.isSome && job.path?.isNone then throw "'block_key' requires 'path'"
  | _ =>
    unless job.typeModules.isEmpty do throw "type modules require an output directory"
    if job.data.block?.isSome then throw "'block_key' requires 'output_dir'"
    if job.typeGroup?.isSome then throw "'type_group' requires 'output_dir'"

def defaultRoots (env : Environment) (job : Job Data) : Array Name := Id.run do
  let mut roots := #[]
  for c in Module.sourceDefinitions env job.module do
    if !job.namespace?.all (·.isPrefixOf c) then continue
    let target := leanTarget env c
    if (IR.findEnvDecl env target).isSome && !roots.contains target then
      roots := roots.push target
  return roots

def publicDecls (env : Environment) (job : Job Data) : Array Name × Array Name := Id.run do
  let some idx := env.getModuleIdx? job.module | return (#[], job.roots)
  let mut types := #[]
  let mut roots := #[]
  for c in env.header.moduleData[idx.toNat]!.constNames do
    let publicName := (privateToUserName? c).getD c
    if publicName.isInternalDetail then continue
    if (declRangeExt.find? (level := .exported) env c).isNone && !isPrivateName c then continue
    match env.find? c with
    | some (.inductInfo i) =>
      if job.typeGroup?.isNone || i.numParams == 0 then types := types.push c
    | some (.defnInfo d) =>
      if d.type.isSort then types := types.push c
      else if isPrivateName c || (IR.findEnvDecl env (csimpTarget env c)).isSome then roots := roots.push c
    | some (.opaqueInfo _) => roots := roots.push c
    | _ => pure ()
  return (types.qsort Name.lt, (if job.roots.isEmpty then roots else job.roots).qsort Name.lt)

def writePublic (dir : System.FilePath) (sources : Array (String × String)) : IO (Array String) := do
  let mut formatted := #[]
  for (name, source) in sources do
    let tmp ← IO.FS.createTempFile
    let (_, path) := tmp
    try
      IO.FS.writeFile path source
      let out ← IO.Process.output { cmd := "gofmt", args := #[path.toString] }
      unless out.exitCode == 0 do throw (IO.userError out.stderr)
      formatted := formatted.push (name, out.stdout)
    finally
      IO.FS.removeFile path
  IO.FS.createDirAll dir
  for (name, source) in formatted do
    IO.FS.writeFile (dir / name) source
  return sources.map (fun (name, _) => (dir / name).toString)

def rows (functions : Array (Name × String)) : Array Module.Function :=
  functions.map fun (lean, name) => {lean := lean.toString, name}

def publicData (pkg goPath : String) (m : PublicModule) : Json :=
  let functions (head : String) (fs : Array PublicFn) :=
    toJson (rows (fs.map fun f => (f.source, head ++ f.ident)))
  let conversions := (m.conversions.qsort (fun a b => a.newIdent < b.newIdent)).map fun c =>
    Json.mkObj [("type", toJson c.desc.valueStem), ("new", toJson ("Value." ++ c.newIdent)),
      ("read", toJson ("Value." ++ c.readIdent)), ("newIn", toJson ("Value.In(scope)." ++ c.newIdent)),
      ("readIn", toJson ("Value.In(scope)." ++ c.readIdent))]
  Json.mkObj [("package", toJson pkg), ("public", functions "" m.functions),
    ("valueFunctions", functions "Handle." m.handles),
    ("scopedValueFunctions", functions "Handle.In(scope)." m.handles),
    ("valueConversions", Json.arr conversions), ("types", verificationTypes m.state goPath),
    ("specs", toJson (rows (m.functions.filterMap fun f => if m.hasCopy f then some (f.source, f.ident) else none))),
    ("implementations", Json.arr (m.bridges.filterMap fun b => if b.form == .variable then some (Json.mkObj
      [("extern", toJson b.extern), ("name", toJson b.impl)]) else none))]

def emitPublic (groups : IO.Ref (Std.HashMap String SharedTypes)) (job : Job Data) (dir : System.FilePath) :
    CoreM Summary := do
  let pkg := goPackage job
  let goPath := job.path?.getD ""
  let (types, roots) := publicDecls (← getEnv) job
  let shared ← match job.typeGroup? with
    | some group => pure ((← groups.get).getD group {})
    | none => pure {}
  let cfg : MarshalCfg := {
    strip := job.namespace?.getD job.module, typeModules := job.typeModules.map fun t => (t.ns, t.target)
    models := job.data.models, shared, module := job.module, goPath, hosts := job.data.hosts }
  let tests : TestSpecs := {
    shared := job.data.shared, specs := job.data.specs, exported := job.data.exportedSpecs }
  let result ← try
      let (m, env) ← inspectPublic cfg types roots
      pure <| (publicSources env job.module pkg generatorVersion goPath job.data.block? tests m).map (m, ·)
    catch e => pure (.error (← e.toMessageData.toString))
  match result with
  | .error message => return .failure job.module Leanfran.Cli.Exit.content message
  | .ok (m, sources, lean) =>
    let files ← writePublic dir sources
    if let some group := job.typeGroup? then
      groups.modify (·.insert group (shareTypes goPath m.state shared))
    return {
      module := job.module.toString, files
      functions := rows lean.functions
      externs := lean.externs
      skipped := m.skipped.map fun s => {name := s.name.toString, reason := s.reason}
      data := publicData pkg goPath m }

def emit (groups : IO.Ref (Std.HashMap String SharedTypes)) (job : Job Data) : CoreM Summary := do
  if let some (.dir dir) := job.output? then return ← emitPublic groups job dir
  let env ← getEnv
  let roots := if job.roots.isEmpty then defaultRoots env job else job.roots.map (leanTarget env)
  match generate env job.module roots (goPackage job) job.data.main? generatorVersion job.data.internalOnly with
  | .error message => return .failure job.module Leanfran.Cli.Exit.content message
  | .ok out =>
    return {
      module := job.module.toString, files := ← job.write out.source
      functions := rows out.functions
      externs := out.externs
      data := Json.mkObj [("package", goPackage job)] }

def moduleGenerate : Language Data := {
  lang := "go"
  summary := "Generate a Go package for functions of a Lean module."
  shape := {outputDir := true}
  target := "<import path>"
  jobOptions := #[
    {name := "--go-package", metavar := "<name>"
     description := "Name of the generated Go package (default: the last component of the module in lowercase)."},
    {name := "--main", metavar := "<Name>"
     description := "Generate package main, which runs this definition (with --output-file or the standard output)."}]
  runOptions := #[
    {name := "--internal-only", arity := .flag
     description := "Generate runtime-facing functions (with --output-file or the standard output)."}]
  details := "--output-dir receives the public Go types and functions; --output-file receives the Lean functions.\n\n" ++
    "The keys of a --batch job are module, output_file or output_dir, roots, namespace, package, main,\n" ++
    "internal_only, type_modules ({\"namespace\", \"target\"}), path (the import path of the generated package),\n" ++
    "type_group (jobs that share types), models, block_key (the content of the leanfran.Lean block that the package\n" ++
    "compares when it initializes), block_file (the file of leanfran.LeanFile), hosts (the functions <import path>#<name>\n" ++
    "that the package can call instead of specs), shared (the packages of other jobs call them through this one), and\n" ++
    "specs and exported_specs (the specs whose Lean bodies the tests of this package and of other packages call)."
  keys := #["package", "main", "internal_only", "models", "block_key", "block_file", "hosts", "shared", "specs",
    "exported_specs"]
  read := readData
  parse := parseData
  check := checkJob
  loadExts := fun jobs => jobs.any fun job => job.output? matches some (.dir _)
  emit := fun _ => return emit (← IO.mkRef {}) }

def policy : Check.Policy := {library := #[`LeanGoLib], models := #[`LeanGoModel]}

def defaultPackage : Name → String
  | .str _ s => s.toLower
  | module => module.toString

def generateBackend : Leanfran.Generate.Backend := {
  lang := "go"
  pathPolicy := .required
  bindPolicy := .allowed
  allowTagKey := false
  caseInsensitiveOutput := false
  constant? := none
  validateEntry := fun e => do
    for spec in e.modules do
      if spec.glob.isNone then
        let pkg := spec.as?.getD (defaultPackage spec.name)
        if let .error msg := checkPackage pkg then Config.failAt spec.ref msg
  defaultOutput := defaultPackage
  validateOutput := fun m => checkPackage m.output
  outputOf := fun e m => .dir (e.outDir / m.output)
  jobPath? := fun e m => some s!"{e.path}/{m.output}"
  jobFields := fun _ _ m => [("package", toJson m.output)] }

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := Leanfran.Embed.commands (LeanGo.Embed.backend Leanfran.version generatorVersion) ++
    #[Leanfran.Module.command moduleGenerate, Check.command "go" policy, Check.theoremsCommand "go" policy]
  notes := "Run sync, check and status in a Go project with the leanfran-go module tool." }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanGo.Cli
