import LeanJava
import LeanJava.Embed
import Leanfran.Check
import Leanfran.Generate.Backend
import Leanfran.Version

open Lean Leanfran
open Leanfran.Module (Job Language)

namespace LeanJava.Cli

def generatorVersion : String := "3"

def checkJob (job : Job LeanJava.Options) : Except String Unit := do
  let some pkg := job.path? | throw "--java-package is required"
  unless validPackage pkg do throw s!"invalid Java package name: {pkg}"
  if !job.data.facade.isEmpty && !validIdentifier job.data.facade then
    throw s!"invalid Java facade name: {job.data.facade}"
  if let some (owner, hash) := job.data.block? then
    unless validPackage owner && owner.contains '.' do throw s!"invalid Java owner class: {owner}"
    unless hash.length == 64 && hash.toList.all (fun c => c.isDigit || ('a' ≤ c && c ≤ 'f')) do
      throw "invalid Java block hash"
  for t in job.typeModules do
    unless validPackage t.target do throw s!"invalid Java package name: {t.target}"

def moduleGenerate : Language LeanJava.Options := {
  lang := "java"
  summary := "Generate a Java 21 package for functions of a Lean module."
  shape := {outputDir := true, outputFile := false}
  target := "<package>"
  pathOption? := some {
    name := "--java-package", metavar := "<package>"
    description := "Fully qualified Java package (required)." }
  jobOptions := #[
    {name := "--facade", metavar := "<Class>"
     description := "Name of the public facade (default: last component of the module in PascalCase)."}]
  details := "--output-dir receives one .java file per public type, the facade and package-private IR classes.\n\n" ++
    "A --batch job has module, output_dir and path (the Java package), and optionally roots, namespace,\n" ++
    "facade, type_modules ({\"namespace\", \"target\"}) and type_group (jobs that share types)."
  keys := #["facade", "owner_class", "block_hash", "narrow"]
  read := fun _ fields => do
    let block? ← match ← fields.string? "owner_class", ← fields.string? "block_hash" with
      | some owner, some hash => pure (some (owner, hash))
      | none, none => pure none
      | _, _ => throw "'owner_class' and 'block_hash' must be supplied together"
    return {facade := (← fields.string? "facade").getD "", block?, narrow := ← fields.strings "narrow"}
  parse := fun parsed => pure {facade := parsed.getD "--facade" ""}
  check := checkJob
  emit := fun _ => return generate (← IO.mkRef {}) generatorVersion }

def policy : Check.Policy := {
  library := #[`LeanJavaLib], models := #[`LeanJavaModel], ok := #[``Except.ok]
  replaces := fun spec => do
    let env ← getEnv
    let some idx := env.getModuleIdxFor? spec | return false
    let mod := env.header.moduleNames[idx.toNat]!
    let api ← collectPublic mod mod #[] #[spec] "app" "Api"
    return api.functions.size == 1 && api.functions.all (!·.sig.effectful) && api.state.proofBodies.isEmpty }

/-- The package of a module of a table. -/
private def target (e : Leanfran.Generate.Entry) (m : Leanfran.Generate.Module) : String :=
  s!"{e.path}.{m.output}"

def generateBackend : Leanfran.Generate.Backend := {
  lang := "java"
  pathPolicy := .required
  bindPolicy := .allowed
  allowTagKey := false
  caseInsensitiveOutput := true
  constant? := none
  validateEntry := fun e => do
    unless validPackage e.path do Leanfran.Config.failAt e.pathRef s!"invalid Java package name: {e.path}"
    e.checkNames validIdentifier (s!"invalid Java package segment: {·}")
    e.checkBindings validPackage (s!"invalid Java package in 'bind': {·}")
  defaultOutput := fun
    | .str _ s => s.toLower
    | module => module.toString
  validateOutput := fun m => unless validIdentifier m.output do
    throw s!"'{m.output}' is not a Java package segment; supply one with 'as' for module '{m.name}'"
  outputOf := fun e m => .dir (e.outDir / (target e m).replace "." "/")
  jobPath? := fun e m => some (target e m)
  jobFields := fun _ _ _ => [] }

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := #[Module.command moduleGenerate, Check.command "java" policy, Check.theoremsCommand "java" policy] ++
    Leanfran.Embed.commands (LeanJava.Embed.backend generatorVersion) }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanJava.Cli
