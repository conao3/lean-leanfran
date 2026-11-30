import Leanfran.Check
import Leanfran.Embed.Project
import Leanfran.Embed.Workspace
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
def generatorVersion : String := "2"

structure Options where
  formsOnly : Bool

structure Data where
  ns : String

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
    if ((LeanClj.externSymbol env n).bind LeanClj.cljVar).isSome then continue
    out := out.push n
  return out

/-- The definitions of `roots` that have a marshallable public signature, and the others. -/
def exportable (roots : Array Name) : MetaM (Array Name × Array Leanfran.Module.Skipped) := do
  let mut ok := #[]
  let mut skipped := #[]
  for r in roots do
    let some d := IR.findEnvDecl (← getEnv) r | continue
    try
      discard <| (publicSig r d.params).run {}
      ok := ok.push r
    catch e =>
      skipped := skipped.push {name := r.toString, reason := ← e.toMessageData.toString}
  return (ok, skipped)

def emit (o : Options) (job : Job Data) : CoreM Summary := do
  let strip := job.namespace?.getD job.module
  let generated : MetaM (Output × Array Leanfran.Module.Skipped) := do
    let (roots, skipped) ← if job.roots.isEmpty then exportable (defaultRoots (← getEnv) job.module strip)
      else pure (job.roots, #[])
    return (← generate roots strip, skipped)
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

def moduleGenerate : Language Data := {
  lang := "clojure"
  summary := "Generate a Clojure namespace for functions of a Lean module."
  shape := {typeModules := false}
  pathOption? := some namespaceOption
  runOptions := #[
    {name := "--forms-only", arity := .flag, description := "Omit the `ns` form (used by deflean)."}]
  details := "The keys of a --batch job are module, output_file, path (the Clojure namespace), roots, namespace,\n" ++
    "and type_group."
  read := fun _ fields => return {ns := ← fields.string "path"}
  parse := fun parsed => match parsed.get? namespaceOption.name with
    | some ns => pure {ns}
    | none => throw s!"{namespaceOption.name} is required"
  loadExts := fun _ => false
  emit := fun parsed => return emit {formsOnly := parsed.flag "--forms-only"} }

def namespacePath (ns : String) : System.FilePath :=
  System.mkFilePath ((ns.replace "-" "_").splitOn ".") |>.addExtension "clj"

def settingsText (root : System.FilePath) (settings : Embed.Settings) : String :=
  let string := fun (text : String) => (Json.str text).compress
  let dirs := (Embed.Workspace.packageDirs root settings.require).toList.map (string ·.toString)
  let text := string (Embed.Workspace.requirements root settings.require)
  s!"\{:proved {settings.proved}, :require {text}, :package-dirs [{" ".intercalate dirs}]}"

def runSettings (parsed : Parsed) : IO UInt32 := do
  let found : ExceptT Embed.Failure IO String := do
    let dir ← ExceptT.mk (Embed.Project.start (parsed.getD "--dir" "."))
    let root ← ExceptT.mk (Embed.Project.root moduleGenerate.lang (some "deps.edn") dir)
    return settingsText root (← ExceptT.mk (Embed.Project.loadSettings moduleGenerate.lang Config.languages root))
  match ← found.run with
  | .ok text => IO.println text; return Leanfran.Cli.Exit.ok
  | .error failure => failure.report; return failure.code

def settingsCommand : Leanfran.Cli.Command := {
  name := "settings"
  summary := "Print the settings of leanfran.toml that deflean uses."
  options := #[
    {name := "--dir", metavar := "<dir>", default? := some ".", description := "Directory in the project."}]
  details := "Prints an EDN map of :proved ([check] require), :require (the [[require]] tables of the lakefile of the\n" ++
    "workspace) and :package-dirs (the directories of the [[require]] tables with a path)."
  run := runSettings }

def policy : Check.Policy := {library := #[], models := #[]}

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := Embed.commands (LeanClj.Embed.backend generatorVersion) ++ #[Leanfran.Module.command moduleGenerate,
    Check.theoremsCommand moduleGenerate.lang policy, settingsCommand] }

def main (args : List String) : IO UInt32 := do
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanClj.Cli
