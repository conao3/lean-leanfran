import LeanDart
import Leanfran.Check
import Leanfran.Generate.Backend
import Leanfran.Version

open Lean Leanfran
open Leanfran.Module (Job Language)

namespace LeanDart.Cli

private def isDigit (c : Char) : Bool := '0' ≤ c && c ≤ '9'

private def isLetter (c : Char) : Bool := 'a' ≤ c && c ≤ 'z' || 'A' ≤ c && c ≤ 'Z'

/-- The generated code has the parts of a block, so each must have the form that the scan gives it. -/
def checkBlock (b : BlockSource) : Except String Unit := do
  unless b.name.toList.head?.any (fun c => 'a' ≤ c && c ≤ 'z') &&
      b.name.toList.all (fun c => 'a' ≤ c && c ≤ 'z' || isDigit c || c == '_') do
    throw s!"invalid name of a Lean block: {b.name}"
  unless b.hash.length == 64 && b.hash.toList.all (fun c => isDigit c || 'a' ≤ c && c ≤ 'f') do
    throw s!"invalid hash of a Lean block: {b.hash}"
  unless b.constant.toList.head?.any (fun c => isLetter c || c == '$') && !reservedWords.contains b.constant &&
      b.constant.toList.all (fun c => isLetter c || isDigit c || c == '_' || c == '$') do
    throw s!"invalid constant of a Lean block: {b.constant}"
  unless b.source.endsWith ".dart" && (b.source.splitOn "/").all (fun p => !p.isEmpty && p != "." && p != "..") do
    throw s!"invalid library of a Lean block: {b.source}; expected a path from the root of the project"

private def readUsed (fields : Module.Fields) : Except String UsedBlock := do
  fields.known #["block", "block_hash", "const_name", "module", "source_rel"]
  let module ← fields.string "module"
  let some module := Module.leanName module | throw s!"'{module}' is not a Lean name"
  return {name := ← fields.string "block", hash := ← fields.string "block_hash", constant := ← fields.string "const_name"
          source := ← fields.string "source_rel", module}

private def readOptions (fields : Module.Fields) : Except String LeanDart.Options := do
  let facade? ← fields.string? "facade"
  let uses ← (← fields.objects "uses_sources").mapM fun used => (readUsed used).mapError (s!"'uses_sources': {·}")
  let narrow ← fields.strings "narrow"
  match ← fields.string? "block", ← fields.string? "block_hash", ← fields.string? "const_name",
      ← fields.string? "source_rel" with
  | some name, some hash, some constant, some source =>
    return {facade?, block? := some {name, hash, constant, source}, uses, narrow}
  | none, none, none, none =>
    unless uses.isEmpty do throw "'uses_sources' needs 'block'"
    return {facade?, narrow}
  | _, _, _, _ => throw "'block', 'block_hash', 'const_name' and 'source_rel' must be supplied together"

def checkJob (job : Job LeanDart.Options) : Except String Unit := do
  if let some facade := job.data.facade? then
    unless validFacade facade do throw s!"invalid Dart facade name: {facade}"
  if let some block := job.data.block? then checkBlock block
  for used in job.data.uses do checkBlock used.toBlockSource
  for t in job.typeModules do
    unless validBinding t.target do
      throw s!"invalid Dart library: {t.target}; expected package:<package>/<path>.dart or a relative URI"

def moduleGenerate : Language LeanDart.Options := {
  lang := "dart"
  summary := "Generate a Dart library for functions of a Lean module."
  shape := {path := false}
  target := "<URI>"
  jobOptions := #[
    {name := "--facade", metavar := "<Class>"
     description := "Name of the public class (default: last component of the module in PascalCase)."}]
  details := "<URI> is package:<package>/<path>.dart or a relative URI.\n\n" ++
    "A --batch job has module and output_file, and optionally roots, namespace, facade,\n" ++
    "type_modules ({\"namespace\", \"target\"}) and type_group (jobs that share types)."
  keys := #["facade", "block", "block_hash", "const_name", "source_rel", "uses_sources", "narrow"]
  read := fun _ => readOptions
  parse := fun parsed => pure {facade? := parsed.get? "--facade"}
  check := checkJob
  emit := fun _ => pure generate }

/-- `translate` decides whether generated code can call the function. A bridge has no code for the checks of a proof. -/
def policy : Check.Policy := {
  library := #[`LeanDartLib], models := #[`LeanDartModel], ok := #[``Except.ok]
  replaces := fun spec => do
    let env ← getEnv
    let some idx := env.getModuleIdxFor? spec | return false
    let mod := env.header.moduleNames[idx.toNat]!
    let api ← collectPublic mod mod "Block" #[] #[spec] #[] {}
    return api.functions[0]?.any (·.replaceable) && api.state.deciders.isEmpty }

def generateBackend : Leanfran.Generate.Backend := {
  lang := "dart"
  pathPolicy := .rejected "generated libraries import each other by relative URI"
  bindPolicy := .allowed
  allowTagKey := false
  caseInsensitiveOutput := true
  constant? := none
  validateEntry := fun e => do
    e.checkNames validOutput (s!"invalid Dart output name: {·}; supply a snake_case name with 'as'")
    e.checkBindings validBinding (s!"invalid Dart library in 'bind': {·}")
  defaultOutput := fun module => snakeCase (componentString module)
  validateOutput := fun m => unless validOutput m.output do
    throw s!"invalid Dart output name: {m.output}; supply a snake_case name with 'as'"
  outputOf := fun e m => .file (e.outDir / s!"{m.output}.dart")
  jobPath? := fun _ _ => none
  jobFields := fun _ _ m => [("facade", toJson (capitalizeIdent m.output))] }

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := #[Module.command moduleGenerate, Check.command "dart" policy, Check.theoremsCommand "dart" policy] ++
    Leanfran.Embed.commands (LeanDart.Embed.backend generatorVersion) }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanDart.Cli
