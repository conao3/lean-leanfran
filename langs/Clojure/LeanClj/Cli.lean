import Leanfran.Check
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
def generatorVersion : String := "3"

structure Options where
  formsOnly : Bool

structure Data where
  ns : String
  tagKey : String := "tag"

def header (mod : Name) : String :=
  s!";; {({lang := "clojure", generator := generatorVersion, module? := some mod.toString} : Leanfran.Header).text}\n"

/-- Definitions of `mod` worth exporting by default. -/
def defaultRoots (env : Environment) (mod strip : Name) : Array Name := Id.run do
  let some idx := env.getModuleIdx? mod | return #[]
  let insts : Std.HashSet Name := (Meta.instanceExtension.ext.getModuleEntries env idx).foldl
    (fun s e => match e with
      | .global i | .scoped _ i => match i.globalName? with | some n => s.insert n | none => s) {}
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

/-- The definitions of `roots` that have a marshallable public signature, and the others. -/
def exportable (roots : Array Name) (strip : Name) (tagKey : String := "tag") : MetaM (Array Name × Array Leanfran.Module.Skipped) := do
  let mut ok := #[]
  let mut skipped := #[]
  for r in roots do
    let some d := IR.findEnvDecl (← getEnv) r | continue
    try
      discard <| (publicSig r d.params).run { strip, tagKey, compileDeciders := false }
      ok := ok.push r
    catch e =>
      skipped := skipped.push {name := r.toString, reason := ← e.toMessageData.toString}
  return (ok, skipped)

def emit (o : Options) (job : Job Data) : CoreM Summary := do
  let strip := job.namespace?.getD job.module
  let generated : MetaM (Output × Array Leanfran.Module.Skipped) := do
    let (roots, skipped) ← if job.roots.isEmpty then exportable (defaultRoots (← getEnv) job.module strip) strip job.data.tagKey
      else pure (job.roots, #[])
    return (← generate roots strip job.data.tagKey, skipped)
  let result ← try Except.ok <$> generated.run' catch e => Except.error <$> e.toMessageData.toString
  match result with
  | .error e => return .failure job.module Leanfran.Cli.Exit.content e
  | .ok (out, skipped) =>
    let body := renderForms out.forms
    let files ← job.write <| header job.module ++ if o.formsOnly then body
      else (nsForm job.data.ns (out.publics.map (·.2))).render 0 ++ "\n\n" ++ body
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

def moduleGenerate : Language Data := {
  lang := "clojure"
  summary := "Generate a Clojure namespace for functions of a Lean module."
  shape := {typeModules := false}
  pathOption? := some namespaceOption
  jobOptions := #[
    {name := "--tag-key", metavar := "<key>"
     description := "Discriminant keyword of sum types (default: tag)."}]
  runOptions := #[
    {name := "--forms-only", arity := .flag, description := "Omit the `ns` form (used by deflean)."}]
  details := "The keys of a --batch job are module, output_file, path (the Clojure namespace), roots, namespace,\n" ++
    "tag_key, and type_group."
  keys := #["tag_key"]
  read := fun _ fields => return {
    ns := ← fields.string "path"
    tagKey := ← parseTagKey "tag_key" ((← fields.string? "tag_key").getD "tag") }
  parse := fun parsed => match parsed.get? namespaceOption.name with
    | some ns => return { ns, tagKey := ← parseTagKey "--tag-key" (parsed.getD "--tag-key" "tag") }
    | none => throw s!"{namespaceOption.name} is required"
  emit := fun parsed => return emit {formsOnly := parsed.flag "--forms-only"} }

def namespacePath (ns : String) : System.FilePath :=
  System.mkFilePath ((ns.replace "-" "_").splitOn ".") |>.addExtension "clj"

def policy : Check.Policy := {library := #[`Clj], models := #[`LeanCljModel], replaces := LeanClj.replaces}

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
