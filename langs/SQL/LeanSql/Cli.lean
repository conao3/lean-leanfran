import LeanSql.Emit
import Leanfran.Cli
import Leanfran.Generate.Backend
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

/-- The public definitions of the module, without types, instances and projections. A local instance is not registered in
the module, so a definition whose result is of a class counts as an instance. -/
def publicDefinitions (mod : Name) : CoreM (Array Name) := do
  let env ← getEnv
  let some idx := env.getModuleIdx? mod | return #[]
  let instances := Module.instanceNames env #[idx.toNat]
  let names := (Module.sourceDefinitions env mod).filter fun n =>
    !instances.contains n && !instances.contains n.getPrefix && !isAuxRecursor env n && !env.isProjectionFn n
  let names ← names.filterM fun n => do
    let type := (← getConstInfo n).type
    let skipped : MetaM Bool := Meta.isTypeFormerType type <||>
      Meta.forallTelescopeReducing type fun _ result => return (← Meta.isClass? result).isSome
    return !(← skipped.run')
  return names.qsort Name.lt

private def failure (job : Module.Job Options) (reason : String) : Module.Summary :=
  .failure job.module Cli.Exit.content reason

def generate (library : Library) (job : Module.Job Options) : CoreM Module.Summary := do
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

/-- The file that a path names, also if it does not exist yet. A link counts as its target. -/
private def resolve (path : System.FilePath) : IO System.FilePath := do
  let mut out : System.FilePath := (← IO.currentDir) / path
  let components := out.components
  out := components.headD ""
  if out.toString.isEmpty then out := "/"
  for component in components.drop 1 do
    if component.isEmpty || component == "." then continue
    if component == ".." then out := out.parent.getD out
    else
      out := out / component
      if ← out.pathExists then out ← IO.FS.realPath out
  return out

/-- Two jobs of a batch that write the same file, as an error message. A file that is no list of jobs has none; the
command itself reports it. -/
private def sameOutput? (file : String) : IO (Option String) := do
  let .ok text ← (IO.FS.readFile file).toBaseIO | return none
  let .ok jobs := Json.parse text >>= Json.getArr? | return none
  let mut seen : Std.HashMap String Nat := {}
  for job in jobs, i in [1:jobs.size + 1] do
    let .ok output := job.getObjValAs? String "output_file" | continue
    if output.isEmpty then continue
    let path := (← resolve output).toString
    if let some first := seen[path]? then
      return some s!"{file}: jobs {first} and {i} write the same output_file '{path}'"
    seen := seen.insert path i
  return none

/-- The command of the shared module, which writes no file of a batch if two jobs have the same one. -/
private def command : Leanfran.Cli.Command :=
  let command := Module.command moduleGenerate
  {command with run := fun parsed => do
    if let (some file, none) := (parsed.get? "--batch", Module.batchConflict? moduleGenerate parsed) then
      if let some message := ← sameOutput? file then return ← Cli.Exit.fail Cli.Exit.usage message
    command.run parsed}

def generateBackend : Generate.Backend := Generate.fileBackend moduleGenerate ".sql"

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := #[command] }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanSql.Cli
