import Leanfran.Generate.Backend
import Leanfran.Header
import LeanTs
import LeanTs.Embed
import Leanfran.Check
import Leanfran.Module
import Leanfran.Version

open Lean LeanTs Leanfran
open Leanfran.Cli (Parsed)
open Leanfran.Module (Fields Job Language Summary)

namespace LeanTs.Cli

/-- Version of the generated code. Raise it when the emitted code changes, together with
    `GENERATOR_VERSION` of `src/embed.ts`; `sync` checks it and puts it into its keys. -/
def generatorVersion : String := "14"

structure Options where
  runtimePath : String
  internalOnly : Bool

structure BlockInfo where
  name : String
  module : String
  fnv : String

structure Data where
  main? : Option Name := none
  modelModules : Array ModelRef
  settings : Settings
  block? : Option BlockInfo := none

def moduleTypes (env : Environment) (mod : Name) : Array Name := Id.run do
  let some idx := env.getModuleIdx? mod | return #[]
  let mut out := #[]
  for c in env.header.moduleData[idx.toNat]!.constNames do
    if isPrivateName c || c.isInternalDetail then continue
    let some (.inductInfo ind) := env.find? c | continue
    if ind.numParams != 0 || ind.numIndices != 0 || ind.isUnsafe || isClass env c then continue
    if ind.type.isProp then continue
    if (declRangeExt.find? (level := .exported) env c).isNone then continue
    out := out.push c
  return out

def firstLine (mod : Name) : String :=
  s!"// {({lang := "typescript", generator := generatorVersion, module? := some mod.toString} : Leanfran.Header).text}\n"

private def isTsIdentChar (c : Char) : Bool :=
  c.isAlphanum || c == '_' || c == '$'

def usesObj (src : String) : Bool := Id.run do
  let cs := src.toList.toArray
  let n := cs.size
  let mut i := 0
  let mut afterDot := false
  while i < n do
    let c := cs[i]!
    if c == '/' && i + 1 < n && cs[i + 1]! == '/' then
      i := i + 2
      while i < n && cs[i]! != '\n' do i := i + 1
      afterDot := false
    else if c == '/' && i + 1 < n && cs[i + 1]! == '*' then
      i := i + 2
      while i + 1 < n && !(cs[i]! == '*' && cs[i + 1]! == '/') do i := i + 1
      i := i + 2
      afterDot := false
    else if c == '"' then
      i := i + 1
      while i < n && cs[i]! != '"' do
        if cs[i]! == '\\' then i := i + 2 else i := i + 1
      i := i + 1
      afterDot := false
    else if c.isWhitespace then
      i := i + 1
    else if isTsIdentChar c then
      let start := i
      while i < n && isTsIdentChar cs[i]! do i := i + 1
      if !afterDot && i - start == 3 && cs[start]! == 'O' && cs[start + 1]! == 'b' && cs[start + 2]! == 'j' then
        return true
      afterDot := false
    else
      afterDot := c == '.'
      i := i + 1
  return false

def header (runtimePath : String) (mod : Name) (imports body : String) : String :=
  let quoted := quoteString runtimePath
  let types := if usesObj body then s!"import type \{ Obj } from {quoted}\n" else ""
  firstLine mod ++ s!"import * as L from {quoted}\n{types}{imports}\n"

def registration (b : BlockInfo) : String :=
  s!"L.registerBlock(\{ name: {quoteString b.name}, module: {quoteString b.module}, fnv: {quoteString b.fnv}, url: import.meta.url })\n\n"

def bridges (r : Rendered) : MarshalM (Array Bridge) := r.tsExterns.mapM fun d => do
  let sym := (tsExternTarget (← getEnv) d.name).getD ""
  let some target := parseTsTarget sym | throwError "{d.name}: malformed TypeScript extern {sym}"
  let sig ← publicSig d.name d.params
  if sig.effectful then throwError "{d.name}: a TypeScript extern cannot be an IO action"
  let spec? := (r.subst.toList.find? (·.2 == d.name)).map (·.1) |>.filter r.specs.contains
  return { decl := d, sig, target, spec? := spec?.map Csimp.specName }

def generate (o : Options) (groups : IO.Ref (Std.HashMap String SharedTypes)) (job : Job Data) : CoreM (CoreM Summary) := do
  let env ← getEnv
  let settings := job.data.settings
  let file? := match job.output? with
    | some (.file path) => some path
    | _ => none
  let defaults := job.roots.isEmpty && job.data.main?.isNone
  let roots := if defaults then (Module.defaultRoots env job.module).filter (fun c => (tsExternTarget env c).isNone) else job.roots
  let group? := job.typeGroup?.bind fun group => file?.map (group, ·)
  let shared ← group?.mapM fun (group, file) => do pure (file, (← groups.get).getD group {})
  let cfg : MarshalCfg := {
    strip := job.namespace?.getD job.module, typeModules := job.typeModules.map fun t => (t.ns, t.target)
    modelModules := job.data.modelModules, settings, shared }
  let types := if defaults then moduleTypes env job.module else #[]
  let col : Collected ← if o.internalOnly then pure { publics := #[], skipped := #[], state := {} }
    else Prod.fst <$> (((collectPublics types roots).run {}).run cfg).run'
  unless col.fatal.isEmpty do throwError "{"; ".intercalate col.fatal.toList}"
  let env ← getEnv
  let publics := col.publics.map (·.lean)
  let deciders := col.state.deciders.filter (!publics.contains ·)
  let internalRoots := if o.internalOnly then roots else publics ++ deciders
  let r ← ofExcept (renderModule env internalRoots job.data.main? (exportRoots := o.internalOnly) (specOnly := deciders))
  let missing := r.externs.filter (!runtimeExterns.contains ·)
  unless missing.isEmpty do throwError "externs not in the runtime: {", ".intercalate missing.toList}"
  let (bs, state) ← (((bridges r).run col.state).run cfg).run'
  let pub ← ofExcept (renderPublic env settings col.publics state bs (job.path?.getD "./") r.subst r.specs
    (if o.internalOnly then roots.map fun root => r.subst.getD root root else #[]))
  let body := if pub.body.isEmpty then r.body else r.body ++ "\n" ++ pub.body
  let reg := job.data.block?.map registration |>.getD ""
  let companion? := if bs.isEmpty || job.data.block?.isNone then none else file?.map (·.withExtension "block.ts")
  let (inline, imports) := match companion? with
    | some c => ("", s!"import {quoteString ("./" ++ c.fileName.getD "")}\n" ++ pub.imports)
    | none => (reg, pub.imports)
  return do
    let mut files ← job.write (header o.runtimePath job.module imports (inline ++ body) ++ inline ++ body)
    if let some c := companion? then
      IO.FS.writeFile c (firstLine job.module ++ s!"import * as L from {quoteString o.runtimePath}\n\n{reg}")
      files := files.push c.toString
    if let some (group, file) := group? then
      groups.modify fun all => all.insert group (state.byType.fold (fun types ty desc =>
        match desc with
        | .named ident => types.insert ty (file, ident)
        | _ => types) (all.getD group {}))
    let names (entries : Array (Name × String)) := Json.arr (entries.map fun (lean, name) =>
      Json.mkObj [("lean", toString lean), ("name", name)])
    return {
      module := job.module.toString, files
      functions := r.functions.map fun (lean, name) => {lean := lean.toString, name}
      externs := r.externs
      skipped := col.skipped.map fun s => {name := s.name.toString, reason := s.reason}
      data := Json.mkObj [("public", names (col.publics.map fun f => (f.lean, f.dotted))),
        ("types", names (pub.types.map fun t => (t.lean, t.ident)))] }

def emit (o : Options) (groups : IO.Ref (Std.HashMap String SharedTypes)) (job : Job Data) : CoreM Summary := do
  let write ← try generate o groups job
    catch e => pure (return .failure job.module Leanfran.Cli.Exit.content (← e.toMessageData.toString))
  write

def tagKey (key text : String) : Except String String :=
  if isJsIdent text then pure text else throw s!"'{key}' must be a JavaScript identifier, got '{text}'"

def readModel (fields : Fields) : Except String ModelRef := do
  fields.known #["namespace", "key", "module", "export"]
  let text ← fields.string "namespace"
  let some ns := Module.leanName text | throw s!"'model_modules': '{text}' is not a Lean name"
  return {
    ns, key := ← fields.string "key", module := (← fields.string? "module").getD ""
    exportName := (← fields.string? "export").getD "" }

def readBlock (fields : Fields) : Except String BlockInfo := do
  fields.known #["name", "module", "fnv"]
  return { name := ← fields.string "name", module := ← fields.string "module", fnv := ← fields.string "fnv" }

def moduleGenerate : Language Data := {
  lang := "typescript"
  summary := "Generate a TypeScript module for functions of a Lean module."
  target := "<specifier>"
  csimp := " (their @[csimp] lemmas that name a `ts:` extern apply)"
  pathOption? := some {
    name := "--ts-root", metavar := "<specifier>"
    description := "Prefix of the TypeScript modules of `ts:` externs (default: ./)." }
  jobOptions := #[
    {name := "--main", metavar := "<Name>"
     description := "Also generate the program entry that runs <Name> after the init declarations of its module."},
    {name := "--model-module", arity := .many, metavar := "<Name>=<key>"
     description := "Types in the Lean namespace are the user schemas registered as the key."},
    {name := "--tag-key", metavar := "<key>"
     description := "Discriminant key of the inductive types (default: ctor)."},
    {name := "--option", choices := #["null", "undefined"]
     description := "TypeScript form of `Option α` (default: null)."}]
  runOptions := #[
    {name := "--runtime-path", metavar := "<specifier>", default? := some "leanfran/runtime"
     description := "Module the generated code imports the runtime from."},
    {name := "--internal-only", arity := .flag
     description := "Export the internal functions instead of the public wrappers."}]
  details := "The keys of a --batch job are module, output_file, roots, namespace, type_modules ({\"namespace\", \"target\"}),\n" ++
    "model_modules ({\"namespace\", \"key\", \"module\"?, \"export\"?}), tag_key, option, path (the prefix of --ts-root),\n" ++
    "block ({\"name\", \"module\", \"fnv\"}), and type_group (jobs that share types through their output files)."
  keys := #["model_modules", "tag_key", "option", "block"]
  read := fun _ fields => do
    let option := (← fields.string? "option").getD "null"
    unless option == "null" || option == "undefined" do
      throw s!"'option' must be 'null' or 'undefined', got '{option}'"
    return {
      modelModules := ← (← fields.objects "model_modules").mapM readModel
      settings := { tagKey := ← tagKey "tag_key" ((← fields.string? "tag_key").getD "ctor"), option }
      block? := ← (← fields.object? "block").mapM readBlock }
  parse := fun parsed => return {
    main? := ← (parsed.get? "--main").mapM (Module.optionName "--main")
    modelModules := ← (parsed.many "--model-module").mapM fun text => do
      let model ← Module.optionTypeModule "--model-module" text
      return { ns := model.ns, key := model.target }
    settings := {
      tagKey := ← tagKey "--tag-key" (parsed.getD "--tag-key" "ctor"), option := parsed.getD "--option" "null" } }
  emit := fun parsed => return emit {
    runtimePath := parsed.getD "--runtime-path" "", internalOnly := parsed.flag "--internal-only" } (← IO.mkRef {}) }

def policy : Check.Policy := {library := #[`LeanTsLib], models := #[`LeanTsModel]}

def backend : Leanfran.Embed.Backend := LeanTs.Embed.backend Leanfran.version generatorVersion

def generateBackend : Leanfran.Generate.Backend := {
  lang := "typescript"
  pathPolicy := .rejected "generated modules import each other by relative specifier"
  bindPolicy := .allowed
  allowTagKey := true
  caseInsensitiveOutput := false
  constant? := none
  validateEntry := fun _ => pure ()
  defaultOutput := fun module => "/".intercalate (module.components.map componentString)
  validateOutput := fun _ => pure ()
  outputOf := fun e m => .file (e.outDir / s!"{m.output}.ts")
  jobPath? := fun _ _ => none
  jobFields := fun e _ _ => (e.tagKey?.map fun key => ("tag_key", toJson key)).toList }

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := Leanfran.Embed.commands backend ++
    #[Leanfran.Module.command moduleGenerate, Check.command "typescript" policy, Check.theoremsCommand "typescript" policy]
  notes := "sync, check and status run the scan and translate commands of the package's npm package leanfran." }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanTs.Cli
