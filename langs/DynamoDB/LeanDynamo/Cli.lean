import LeanDynamo.Emit
import Leanfran.Cli
import Leanfran.Generate.Backend
import Leanfran.Module
import Leanfran.Version

open Lean Leanfran

namespace LeanDynamo.Cli

def generatorVersion : String := "2"

structure Options where
  /-- The names of the parameters that are attributes of the stored item. -/
  attrs : Array String
  deriving BEq, Repr

/-- The public definitions of the module whose result is a `Bool`, without instances and projections. -/
def publicConditions (mod : Name) : CoreM (Array Name) := do
  let env ← getEnv
  let some idx := env.getModuleIdx? mod | return #[]
  let instances := Module.instanceNames env #[idx.toNat]
  let names := (Module.sourceDefinitions env mod).filter fun n =>
    !instances.contains n && !instances.contains n.getPrefix && !isAuxRecursor env n && !env.isProjectionFn n
  let names ← names.filterM fun n => do
    let type := (← getConstInfo n).type
    let isCondition : MetaM Bool := Meta.forallTelescopeReducing type fun _ result =>
      return (← Meta.whnf result).isConstOf ``Bool
    isCondition.run'
  return names.qsort Name.lt

private def failure (job : Module.Job Options) (reason : String) : Module.Summary :=
  .failure job.module Cli.Exit.content reason

def generate (library : Library) (job : Module.Job Options) : CoreM Module.Summary := do
  let attrs := job.data.attrs
  if let .error reason := checkAttributes attrs then return failure job reason
  let roots ← if job.roots.isEmpty then publicConditions job.module else pure job.roots
  if roots.isEmpty then return failure job "the module has no public definition whose result is a `Bool`"
  let known := (← getEnv).constants
  let parameters ← (roots.filter fun root => known.contains root).flatMapM fun root => (Analyze.parameterNames root).run'
  let mut errors := #[]
  let mut conditions : Array Emit.Condition := #[]
  for root in roots do
    match ← Emit.condition library attrs (job.namespace?.getD job.module) root with
    | .error reason => errors := errors.push s!"{root}: {reason}"
    | .ok condition =>
      if let some other := conditions.find? fun c => c.name == condition.name then
        errors := errors.push s!"{root}: {other.leanName} has the same name `{condition.name}`"
      conditions := conditions.push condition
  if errors.isEmpty then
    for attr in attrs do
      unless parameters.contains attr do errors := errors.push s!"no definition has a parameter '{attr}' for the item attribute"
  unless errors.isEmpty do return failure job ("\n".intercalate errors.toList)
  let files ← job.write (Emit.document generatorVersion job.module conditions)
  return {module := job.module.toString, files
          functions := conditions.map fun c => {lean := c.leanName, name := c.name}
          data := Json.mkObj [("generator", generatorVersion), ("attrs", toJson attrs),
            ("branches", toJson (conditions.map fun c => c.branches)),
            ("metrics", toJson (conditions.map fun c => c.metrics))]}

private def check (job : Module.Job Options) : Except String Unit := do
  for (name, i) in job.roots.zipIdx do
    if (job.roots.extract 0 i).contains name then throw s!"duplicate root '{name}'"
  if job.typeGroup?.isSome then throw "'type_group' has no meaning for DynamoDB"

def moduleGenerate : Module.Language Options := {
  lang := "dynamodb"
  summary := "Generate DynamoDB condition expressions."
  shape := {path := false, typeModules := false}
  jobOptions := #[
    {name := "--attrs", metavar := "<name>,<name>"
     description := "Parameters that are attributes of the stored item (required unless --batch)."}]
  csimp := ""
  details := "Each root is a definition whose result is Bool. The other parameters are values of the request. The output is a\n" ++
    "JSON document with the ConditionExpression for each case of the request. Without --roots, every public\n" ++
    "definition of the module with a Bool result is a root. A definition outside the subset exits with 254."
  keys := #["attrs"]
  read := fun _ fields => do
    if (fields.find? "attrs").isNone then throw "'attrs' is required"
    return {attrs := ← fields.strings "attrs"}
  parse := fun args => do
    let some attrs := args.get? "--attrs" | throw "--attrs is required"
    return {attrs := if attrs.isEmpty then #[] else (attrs.splitOn ",").toArray}
  check
  emit := fun args => do
    -- The jobs of a batch have one environment.
    let cache ← IO.mkRef (none : Option Library)
    return fun job => do
      let library ← match ← cache.get with
        | some library => pure library
        | none => Domain.library
      cache.set (some library)
      let summary ← generate library job
      if let some error := summary.error then
        -- The JSON summary of a job with an output file goes to the standard output.
        if job.output?.isSome && args.getD "--output" "json" == "json" then
          Cli.Exit.message s!"{summary.module}: {error.message}"
      return summary }

def generateBackend : Generate.Backend :=
  Generate.fileBackend moduleGenerate ".json" (moduleKeys := #["attrs"]) fun options => checkAttributes options.attrs

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := #[Module.command moduleGenerate] }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanDynamo.Cli
