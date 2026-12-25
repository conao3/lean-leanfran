import LeanKotlin
import Leanfran.Check
import Leanfran.Generate.Backend
import Leanfran.Version

open Lean Leanfran
open Leanfran.Module (Job Language)

namespace LeanKotlin.Cli

def checkJob (job : Job LeanKotlin.Options) : Except String Unit := do
  let some pkg := job.path? | throw "--kotlin-package is required"
  unless validPackage pkg do throw s!"invalid Kotlin package name: {pkg}"
  if !job.data.facade.isEmpty && !validIdentifier job.data.facade then
    throw s!"invalid Kotlin facade name: {job.data.facade}"
  if let some b := job.data.block? then
    unless validBinding b.owner do throw s!"invalid Kotlin owner class: {b.owner}"
    -- The name of a block can be a keyword such as `object`, since Kotlin has it in a string only.
    unless b.id == s!"{pkg}.{b.name}" && !b.name.isEmpty &&
        b.name.toList.all (fun c => c.isDigit || ('a' ≤ c && c ≤ 'z') || c == '_') do
      throw s!"invalid name of a Lean block: {b.id}"
    unless b.hash.length == 64 && b.hash.toList.all (fun c => c.isDigit || ('a' ≤ c && c ≤ 'f')) do
      throw s!"invalid hash of a Lean block: {b.hash}"
  for t in job.typeModules do
    unless validBinding t.target do throw s!"invalid Kotlin object: {t.target}; expected <package>.<Object>"

def moduleGenerate : Language LeanKotlin.Options := {
  lang := "kotlin"
  summary := "Generate a Kotlin object for functions of a Lean module."
  shape := {outputDir := true, outputFile := false}
  target := "<package>"
  pathOption? := some {
    name := "--kotlin-package", metavar := "<package>"
    description := "Fully qualified Kotlin package (required)." }
  jobOptions := #[
    {name := "--facade", metavar := "<Object>"
     description := "Name of the public object and its file (default: last component of the module in PascalCase)."}]
  details := "--output-dir receives <Object>.kt with the public object.\n\n" ++
    "A --batch job has module, output_dir and path (the Kotlin package), and optionally roots, namespace,\n" ++
    "facade, type_modules ({\"namespace\", \"target\"}) and type_group (jobs that share types)."
  keys := #["facade", "owner_class", "block", "block_hash", "narrow"]
  read := fun _ fields => do
    let block? ← match ← fields.string? "owner_class", ← fields.string? "block", ← fields.string? "block_hash" with
      | some owner, some id, some hash => pure (some {owner, id, hash})
      | none, none, none => pure none
      | _, _, _ => throw "'owner_class', 'block' and 'block_hash' must be supplied together"
    return {facade := (← fields.string? "facade").getD "", block?, narrow := ← fields.strings "narrow"}
  parse := fun parsed => pure {facade := parsed.getD "--facade" ""}
  check := checkJob
  emit := fun _ => return generate (← IO.mkRef {}) }

/-- `translate` decides whether generated code can call the function. A bridge has no code for the checks of a proof. -/
def policy : Check.Policy := {
  library := #[`LeanKotlinLib], models := #[`LeanKotlinModel], ok := #[``Except.ok]
  replaces := fun spec => do
    let env ← getEnv
    let some idx := env.getModuleIdxFor? spec | return false
    let mod := env.header.moduleNames[idx.toNat]!
    let api ← collectPublic mod mod #[] #[spec] "app.Block"
    let some f := api.functions[0]? | return false
    return f.replaceable && api.state.proofBodies.isEmpty }

/-- The object of a module of a table. -/
private def target (e : Leanfran.Generate.Entry) (m : Leanfran.Generate.Module) : String :=
  s!"{e.path}.{m.output}"

def generateBackend : Leanfran.Generate.Backend := {
  lang := "kotlin"
  pathPolicy := .required
  bindPolicy := .allowed
  allowTagKey := false
  caseInsensitiveOutput := true
  constant? := some { kind := "Kotlin object", name := target }
  validateEntry := fun e => do
    unless validPackage e.path do Leanfran.Config.failAt e.pathRef s!"invalid Kotlin package name: {e.path}"
    e.checkNames validIdentifier (s!"invalid Kotlin object name: {·}")
    e.checkBindings validBinding (s!"invalid Kotlin binding: {·}")
  defaultOutput := outputName
  validateOutput := fun m => unless validIdentifier m.output do throw s!"invalid Kotlin object name: {m.output}"
  outputOf := fun e _ => .dir e.outDir
  ownedPaths := fun e modules => modules.map fun m => e.outDir / s!"{m.output}.kt"
  jobPath? := fun e _ => some e.path
  jobFields := fun _ _ m => [("facade", toJson m.output)] }

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := #[Module.command moduleGenerate, Check.command "kotlin" policy, Check.theoremsCommand "kotlin" policy] ++
    Leanfran.Embed.commands (LeanKotlin.Embed.backend generatorVersion) }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanKotlin.Cli
