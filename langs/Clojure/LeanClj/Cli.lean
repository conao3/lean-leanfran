import Leanfran.Check
import Leanfran.Generate.Backend
import Leanfran.Header
import LeanClj
import LeanClj.Embed
import Leanfran.Module
import Leanfran.Version

open Lean LeanClj Leanfran
open Leanfran.Cli (Parsed)
open Leanfran.Module (Job Language Summary)

namespace LeanClj.Cli

/-- Version of the generated code. Raise it when the emitted code changes, together with
    `leanfran.core/generator-version`, which the library checks and puts into its cache keys. -/
def generatorVersion : String := "5"

structure Options where
  formsOnly : Bool

structure Data where
  portable : Bool := false
  ns : String
  tagKey : String := "tag"

def header (mod : Name) : String :=
  s!";; {({lang := "clojure", generator := generatorVersion, module? := some mod.toString} : Leanfran.Header).text}\n"

/-- Definitions of `mod` worth exporting by default. -/
def defaultRoots (env : Environment) (mod strip : Name) : Array Name := Id.run do
  let some idx := env.getModuleIdx? mod | return #[]
  let insts := Module.instanceNames env #[idx.toNat]
  let underInstance (n : Name) : Bool := Id.run do
    let mut p := n
    while !p.isAnonymous do
      if insts.contains p then return true
      p := p.getPrefix
    return false
  let mut out := #[]
  for n in env.header.moduleData[idx.toNat]!.constNames do
    if n.isInternal || isPrivateName n || underInstance n then continue
    if n.getPrefix == strip then
      if n.isInternalDetail then continue
    else if let some (.defnInfo _) := env.find? n.getPrefix then continue
    let some (.defnInfo _) := env.find? n | continue
    if (IR.findEnvDecl env n).isNone then continue
    if (LeanClj.cljVarOf env n).isSome then continue
    out := out.push n
  return out

/-- The declared types and definitions of `roots` that have a marshallable public signature, and the others. -/
def exportable (mod : Name) (roots : Array Name) (strip : Name) (tagKey : String := "tag") :
    MetaM (Array Name × Array Name × Array Leanfran.Module.Skipped) := do
  let env ← getEnv
  let mut types := #[]
  let mut skipped := #[]
  if let some idx := env.getModuleIdx? mod then
    for t in Module.declaredTypes env idx do
      try
        discard <| withoutModifyingEnv <| (descOf (.const t [])).run { strip, tagKey }
        types := types.push t
      catch e =>
        skipped := skipped.push {name := t.toString, reason := ← e.toMessageData.toString}
  let mut ok := #[]
  for r in roots do
    let some d := IR.findEnvDecl env r | continue
    try
      discard <| withoutModifyingEnv <| (publicSig r d.params).run { strip, tagKey }
      ok := ok.push r
    catch e =>
      skipped := skipped.push {name := r.toString, reason := ← e.toMessageData.toString}
  return (types, ok, skipped)

/-- Dot-separated segments that start with a letter and continue with letters, digits, `-` and `_`. -/
private def validNamespace (s : String) : Bool :=
  (s.splitOn ".").all fun seg => match seg.toList with
    | c :: cs => c.isAlpha && cs.all fun c => c.isAlphanum || c == '-' || c == '_'
    | [] => false

def emit (o : Options) (job : Job Data) : CoreM Summary := do
  let strip := job.namespace?.getD job.module
  let generated : MetaM (Output × Array Leanfran.Module.Skipped) := do
    let (declared, roots, skipped) ← if job.roots.isEmpty then
        exportable job.module (defaultRoots (← getEnv) job.module strip) strip job.data.tagKey
      else pure (#[], job.roots, #[])
    let bindings := (Module.sortTypeModules job.typeModules).map fun t => (t.ns, t.target)
    for (_, ns) in bindings do
      unless validNamespace ns do throwError "invalid Clojure namespace: {ns}"
    return (← generate roots strip job.data.tagKey job.data.portable bindings declared, skipped)
  let result ← try Except.ok <$> generated.run' catch e => Except.error <$> e.toMessageData.toString
  match result with
  | .error e => return .failure job.module Leanfran.Cli.Exit.content e
  | .ok (out, skipped) =>
    let body := renderForms out.forms
    let files ← job.write <| header job.module ++ if o.formsOnly then body
      else (nsForm job.data.ns (out.publics.map (·.2)) out.hostNamespaces).render 0 ++ "\n\n" ++ body
    return {
      module := job.module.toString, files
      functions := out.functions.map fun f => {lean := f.toString, name := internalName f}
      externs := out.externs
      skipped
      data := Json.mkObj [("namespace", job.data.ns), ("public", Json.arr (out.publics.map fun (l, c) =>
        Json.mkObj [("lean", toString l), ("name", c)]))] }

def namespaceOption : Leanfran.Cli.Opt :=
  {name := "--clojure-namespace", metavar := "<ns>"
   description := "Clojure namespace of the generated code (required unless --batch)."}

def parseTagKey (opt text : String) : Except String String :=
  if validTagKey text then pure text
  else throw s!"'{opt}' must be a Clojure keyword name (ASCII letters, digits, '-', '_', '?', '!'), got '{text}'"

def parseTarget (s : String) : Except String Bool :=
  match s with
  | "clj" => pure false
  | "cljc" => pure true
  | _ => throw s!"expected target 'clj' or 'cljc', got '{s}'"

def moduleGenerate : Language Data := {
  lang := "clojure"
  summary := "Generate a Clojure namespace for functions of a Lean module."
  pathOption? := some namespaceOption
  jobOptions := #[
    {name := "--target", metavar := "<clj|cljc>", description := "Output dialect (default: clj)."},
    {name := "--tag-key", metavar := "<key>"
     description := "Discriminant keyword of sum types (default: tag)."}]
  runOptions := #[
    {name := "--forms-only", arity := .flag, description := "Omit the `ns` form (used by deflean)."}]
  details := "The keys of a --batch job are module, output_file, path (the Clojure namespace), roots, namespace,\n" ++
    "tag_key, target, type_modules, and type_group."
  keys := #["tag_key", "target"]
  read := fun _ fields => return {
    portable := ← parseTarget ((← fields.string? "target").getD "clj")
    ns := ← fields.string "path"
    tagKey := ← parseTagKey "tag_key" ((← fields.string? "tag_key").getD "tag") }
  parse := fun parsed => match parsed.get? namespaceOption.name with
    | some ns => return {
        ns, portable := ← parseTarget (parsed.getD "--target" "clj")
        tagKey := ← parseTagKey "--tag-key" (parsed.getD "--tag-key" "tag") }
    | none => throw s!"{namespaceOption.name} is required"
  emit := fun parsed => return emit {formsOnly := parsed.flag "--forms-only"} }

def namespacePath (ns : String) (ext : String := "clj") : System.FilePath :=
  System.mkFilePath ((ns.replace "-" "_").splitOn ".") |>.addExtension ext

def policy : Check.Policy := {library := #[`Clj], models := #[`LeanCljModel], replaces := LeanClj.replaces}

/-- The namespace of a module of a table. -/
private def target (e : Leanfran.Generate.Entry) (m : Leanfran.Generate.Module) : String :=
  s!"{e.path}.{m.output}"

private def entryPortable (e : Leanfran.Generate.Entry) : Except String Bool := do
  let fields ← Leanfran.Module.Fields.ofJson (Json.mkObj e.fields)
  parseTarget ((← fields.string? "target").getD "clj")

def generateBackend : Leanfran.Generate.Backend := {
  lang := "clojure"
  pathPolicy := .required
  bindPolicy := .allowed
  fieldKeys := #["target"]
  allowTagKey := true
  caseInsensitiveOutput := false
  constant? := none
  validateEntry := fun e => do
    if let .error message := entryPortable e then Leanfran.Config.failAt e.ref message
    for (_, ns) in e.bind ++ e.modules.flatMap (fun m => m.bind) do
      unless validNamespace ns do Leanfran.Config.failAt e.ref s!"invalid Clojure namespace: {ns}"
  defaultOutput := fun module => ".".intercalate (module.components.map fun c => kebab (c.toString (escape := false)))
  validateOutput := fun m => unless validNamespace m.output do
    throw s!"'{m.output}' is not a Clojure namespace; supply one with 'as' for module '{m.name}'"
  outputOf := fun e m =>
    let ext := if (entryPortable e).toOption == some true then "cljc" else "clj"
    .file (e.outDir / namespacePath (target e m) ext)
  jobPath? := fun e m => some (target e m)
  jobFields := fun e _ _ => e.fields ++ (e.tagKey?.map fun key => ("tag_key", toJson key)).toList }

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := Embed.commands (LeanClj.Embed.backend generatorVersion) ++ #[Leanfran.Module.command moduleGenerate,
    Check.command moduleGenerate.lang policy, Check.theoremsCommand moduleGenerate.lang policy] }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanClj.Cli
