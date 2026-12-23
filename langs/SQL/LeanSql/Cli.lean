import LeanSql.Emit
import Leanfran.Cli
import Leanfran.Module
import Leanfran.Version

open Lean Leanfran

namespace LeanSql.Cli

def generatorVersion : String := "1"

structure Options where
  dialect : Dialect
  mode : Mode
  deriving BEq, Repr

private def dialects : Array Dialect := #[.postgresql, .sqlite]
private def modes : Array Mode := #[.function, .check, .expr]

private def defaultMode : Dialect → Mode
  | .postgresql => .function
  | .sqlite => .expr

private def choice (what : String) (values : Array α) (name : α → String) (text : String) : Except String α :=
  match values.find? (name · == text) with
  | some value => pure value
  | none => throw s!"expected {what} {"|".intercalate (values.map name).toList}, got '{text}'"

private def options (dialectKey modeKey dialect : String) (mode? : Option String) : Except String Options := do
  let dialect ← choice dialectKey dialects Dialect.name dialect
  let mode? ← mode?.mapM (choice modeKey modes Mode.name)
  return {dialect, mode := mode?.getD (defaultMode dialect)}

/-- The public definitions of the module, without types, instances and projections. -/
def publicDefinitions (mod : Name) : CoreM (Array Name) := do
  let env ← getEnv
  let some idx := env.getModuleIdx? mod | return #[]
  let instances := Module.instanceNames env #[idx.toNat]
  let names := (Module.sourceDefinitions env mod).filter fun n =>
    !instances.contains n && !instances.contains n.getPrefix && !isAuxRecursor env n && !env.isProjectionFn n
  let names ← names.filterM fun n => return !(← (Meta.isTypeFormerType (← getConstInfo n).type).run')
  return names.qsort Name.lt

private def failure (job : Module.Job Options) (reason : String) : Module.Summary :=
  .failure job.module Cli.Exit.content reason

def generate (job : Module.Job Options) : CoreM Module.Summary := do
  let {dialect, mode} := job.data
  let strip := job.namespace?.getD job.module
  if let .error reason := Emit.checkNames (#[job.module] ++ job.namespace?.toArray) then return failure job reason
  let mut roots := job.roots
  if roots.isEmpty then
    roots ← publicDefinitions job.module
    if roots.isEmpty then return failure job "the module has no public definitions"
    if mode != .function && roots.size > 1 then
      return failure job <| s!"the mode {mode.name} generates one definition, and the module has {roots.size}: " ++
        s!"{", ".intercalate (roots.map Name.toString).toList}; select one with --roots, or several with --batch"
  let library := Domain.library (← getEnv)
  let mut functions : Array Emit.Function := #[]
  let mut errors := #[]
  for root in roots do
    match ← Emit.lower library strip root dialect mode with
    | .error reason => errors := errors.push s!"{root}: {reason}"
    | .ok f =>
      if let some other := functions.find? (·.lowered.sqlName == f.lowered.sqlName) then
        errors := errors.push s!"{root}: {other.lowered.leanName} has the same SQL name `{f.lowered.sqlName}`"
      functions := functions.push f
  unless errors.isEmpty do return failure job ("\n".intercalate errors.toList)
  match Emit.document generatorVersion job.module dialect mode functions with
  | .error reason => return failure job reason
  | .ok text =>
    let files ← job.write text
    return {module := job.module.toString, files
            functions := functions.map fun f => {lean := f.lowered.leanName, name := f.lowered.sqlName.raw}
            data := Json.mkObj [("dialect", dialect.name), ("mode", mode.name), ("generator", generatorVersion),
              ("functions", .arr (functions.map Emit.Function.json))]}

private def check (job : Module.Job Options) : Except String Unit := do
  let {dialect, mode} := job.data
  match dialect, mode with
  | .postgresql, .function | .sqlite, .expr | .sqlite, .check => pure ()
  | _, _ => throw s!"the dialect {dialect.name} has no mode {mode.name}"
  for (name, i) in job.roots.zipIdx do
    if (job.roots.extract 0 i).contains name then throw s!"duplicate root '{name}'"
  if mode != .function && job.roots.size > 1 then
    throw s!"the mode {mode.name} generates one definition, got {job.roots.size} roots; use a job of --batch for each"
  if job.typeGroup?.isSome then throw "'type_group' has no meaning for SQL"

def moduleGenerate : Module.Language Options := {
  lang := "sql"
  summary := "Generate SQL functions and expressions."
  shape := {path := false, typeModules := false}
  jobOptions := #[
    {name := "--dialect", choices := dialects.map Dialect.name
     description := "The database of the output (required unless --batch)."},
    {name := "--mode", choices := modes.map Mode.name
     description := "The kind of the output (default: function for postgresql, expr for sqlite)."}]
  csimp := ""
  details := "function writes CREATE OR REPLACE FUNCTION statements for PostgreSQL. For SQLite, expr writes one expression\n" ++
    "on columns with the names of the parameters, and check writes a CHECK constraint of a definition whose result\n" ++
    "is Bool. A job of expr or check has one root. A definition outside the subset exits with 254."
  keys := #["dialect", "mode"]
  read := fun _ fields => do options "'dialect'" "'mode'" (← fields.string "dialect") (← fields.string? "mode")
  parse := fun args => do
    let some dialect := args.get? "--dialect" | throw "--dialect is required"
    options "--dialect" "--mode" dialect (args.get? "--mode")
  check
  emit := fun args => return fun job => do
    let summary ← generate job
    if let some error := summary.error then
      -- The JSON summary of a job with an output file goes to the standard output.
      if job.output?.isSome && args.getD "--output" "json" == "json" then
        Cli.Exit.message s!"{summary.module}: {error.message}"
    return summary }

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

end LeanSql.Cli
