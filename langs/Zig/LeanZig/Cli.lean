import LeanZig.EmitZig
import Leanfran.Check
import Leanfran.Module
import Leanfran.Version

open Lean Leanfran

namespace LeanZig.Cli

def generatorVersion : String := "1"

structure Options where
  alias? : Option String := none
  hidden : Array Name := #[]
  /-- The key of the embedded block that the module was made from. -/
  key? : Option String := none

/-- The default name of the generated file, without its extension. -/
def outputName (mod : Name) : String := snakeCase (sanitize (componentString mod))

def validModule (s : String) : Bool := isPlainIdent s && !isReserved s

/-- Generates the IR entries of a module. -/
def generate (job : Module.Job Options) : CoreM Module.Summary := do
  let env ← getEnv
  let roots := if job.roots.isEmpty then Module.defaultRoots env job.module else job.roots
  let roots := (Module.distinct (roots ++ job.data.hidden)).qsort Name.lt
  let options : Emit.Options := {ns := job.namespace?.getD job.module, generator := generatorVersion}
  let ir ← match Emit.generate env roots options with
    | .ok ir => pure ir
    | .error message => return .failure job.module Cli.Exit.content message
  let source := headerLines generatorVersion job.module job.data.key? ++ ir.source
  let output? := job.output?.map fun
    | .file path => path
    | .dir path => path / ((job.data.alias?.getD (outputName job.module)) ++ ".zig")
  let files ← {job.toCommon with output? := output?.map .file}.write source
  let entries := ir.entries.map fun (n, name) => ({lean := n.toString, name} : Module.Function)
  return {
    module := job.module.toString, files, externs := ir.externs
    functions := ir.names.map fun n => {lean := n.toString, name := ir.method n}
    data := Json.mkObj [("raw", toJson entries)]}

def moduleGenerate : Module.Language Options := {
  lang := "zig"
  summary := "Generate a Zig module with the functions of the Lean IR."
  shape := {path := false, outputDir := true, typeModules := false}
  jobOptions := #[
    {name := "--as", metavar := "<name>"
     description := "Name of the file in --output-dir, without its extension."},
    {name := "--hidden-roots", arity := .many, metavar := "<Name>"
     description := "More definitions to generate."}]
  keys := #["as", "hidden_roots", "key"]
  read := fun _ fields => do
    let hidden ← (← fields.strings "hidden_roots").mapM (Module.optionName "hidden_roots")
    return {alias? := ← fields.string? "as", hidden, key? := ← fields.string? "key"}
  parse := fun args => do
    let hidden ← (args.many "--hidden-roots").mapM (Module.optionName "--hidden-roots")
    return {alias? := args.get? "--as", hidden}
  check := fun job => do
    let name := job.data.alias?.getD (outputName job.module)
    if job.data.alias?.isSome || job.output? matches some (.dir _) then
      unless validModule name do throw s!"invalid Zig module name: {name}"
    if let some key := job.data.key? then
      unless key.toList.all (·.isAlphanum) do throw s!"invalid key: {key}"
  emit := fun _ => return generate }

def policy : Check.Policy := {
  library := #[`LeanZigLib], models := #[`LeanZigModel], ok := #[``Except.ok] }

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := #[Module.command moduleGenerate,
    Check.command "zig" policy, Check.theoremsCommand "zig" policy] }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanZig.Cli
