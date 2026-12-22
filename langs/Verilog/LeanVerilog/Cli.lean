import LeanVerilog.EmitVerilog
import Leanfran.Cli
import Leanfran.Module
import Leanfran.Version

open Lean Leanfran

namespace LeanVerilog.Cli

def generatorVersion : String := "1"

structure Options where
  sequential : Array Name := #[]

/-- The public definitions of the module, without types, instances and projections. -/
def publicDefinitions (mod : Name) : CoreM (Array Name) := do
  let env ← getEnv
  let some idx := env.getModuleIdx? mod | return #[]
  let instances := Module.instanceNames env #[idx.toNat]
  let names := (Module.sourceDefinitions env mod).filter fun n =>
    !instances.contains n && !instances.contains n.getPrefix && !isAuxRecursor env n && !env.isProjectionFn n
  let names ← names.filterM fun n => return !(← (Meta.isTypeFormerType (← getConstInfo n).type).run')
  return names.qsort Name.lt

def generate (job : Module.Job Options) : CoreM Module.Summary := do
  let sequential := job.data.sequential
  let roots ← if job.roots.isEmpty && sequential.isEmpty then publicDefinitions job.module else pure job.roots
  if roots.isEmpty && sequential.isEmpty then
    return .failure job.module Cli.Exit.content "the module has no public definitions"
  let mut modules : Array VerilogModule := #[]
  let mut errors := #[]
  for (root, sequential) in roots.map (·, false) ++ sequential.map (·, true) do
    match ← generateModule (job.namespace?.getD job.module) root sequential with
    | .error reason => errors := errors.push s!"{root}: {reason}"
    | .ok m =>
      if let some other := modules.find? (·.name == m.name) then
        errors := errors.push s!"{root}: {other.lean} has the same module name `{m.name}`"
      modules := modules.push m
  unless errors.isEmpty do
    return .failure job.module Cli.Exit.content ("\n".intercalate errors.toList)
  let header : Header := {lang := "verilog", generator := generatorVersion, module? := some job.module.toString}
  let files ← job.write (s!"// {header.text}\n" ++ String.join (modules.toList.map (·.source)))
  return {module := job.module.toString, files
          functions := modules.map fun m => {lean := m.lean.toString, name := m.name}
          data := Json.mkObj [("modules", toJson modules)]}

def moduleGenerate : Module.Language Options := {
  lang := "verilog"
  summary := "Generate synthesizable Verilog-2001 modules."
  shape := {path := false, typeModules := false}
  jobOptions := #[
    {name := "--sequential", arity := .many, metavar := "<Name>"
     description := "Step functions `σ → ι → σ × ο` to generate as clocked modules."}]
  csimp := ""
  details := "--roots generates combinational modules. --sequential generates modules with the ports clk, rst_n,\n" ++
    "init_state, valid_in and out: a rising edge of clk loads init_state while rst_n is low, and otherwise\n" ++
    "stores the next state when valid_in is high. Without both options, every public definition is a root.\n" ++
    "A definition outside the synthesizable subset exits with 254."
  keys := #["sequential"]
  read := fun _ fields => return {sequential := ← (← fields.strings "sequential").mapM (Module.optionName "sequential")}
  parse := fun args => return {sequential := ← (args.many "--sequential").mapM (Module.optionName "--sequential")}
  check := fun job => do
    let names := job.roots ++ job.data.sequential
    for (name, i) in names.zipIdx do
      if (names.extract 0 i).contains name then throw s!"duplicate root '{name}'"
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

end LeanVerilog.Cli
