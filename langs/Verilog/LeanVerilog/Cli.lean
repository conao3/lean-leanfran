import LeanVerilog.EmitVerilog
import Leanfran.Cli
import Leanfran.Generate.Backend
import Leanfran.Module
import Leanfran.Version

open Lean Leanfran

namespace LeanVerilog.Cli

def generatorVersion : String := "1"

structure Options where
  sequential : Array Name := #[]
  /-- The initial states of the step functions, in their order. -/
  init : Array Name := #[]
  allowDividers : Bool := false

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
  let library ← Eval.library
  let mut modules : Array VerilogModule := #[]
  let mut errors := #[]
  let steps := (sequential.zip job.data.init).map fun (step, init) => (step, some init)
  for (root, init?) in roots.map (fun root => (root, none)) ++ steps do
    match ← generateModule library (job.namespace?.getD job.module) root init? job.data.allowDividers with
    | .error reason => errors := errors.push s!"{root}: {reason}"
    | .ok m =>
      if let some other := modules.find? fun other => other.name == m.name then
        errors := errors.push s!"{root}: {other.lean} has the same module name `{m.name}`"
      modules := modules.push m
  unless errors.isEmpty do
    return .failure job.module Cli.Exit.content ("\n".intercalate errors.toList)
  let header : Header := {lang := "verilog", generator := generatorVersion, module? := some job.module.toString}
  let files ← job.write (s!"// {header.text}\n" ++ String.join (modules.toList.map fun m => m.source))
  return {module := job.module.toString, files
          functions := modules.map fun m => {lean := m.lean.toString, name := m.name}
          data := Json.mkObj [("modules", toJson modules)]}

def moduleGenerate : Module.Language Options := {
  lang := "verilog"
  summary := "Generate synthesizable Verilog-2001 modules."
  shape := {path := false, typeModules := false}
  jobOptions := #[
    {name := "--sequential", arity := .many, metavar := "<Name>"
     description := "Step functions `σ → ι → σ × ο` to generate as clocked modules."},
    {name := "--init", arity := .many, metavar := "<Name>"
     description := "The initial states of the step functions, in the same order."},
    {name := "--allow-comb-div", arity := .flag
     description := s!"Accept variable divisors of more than {maxDivider} bits."}]
  csimp := ""
  details := "--roots generates combinational modules. --sequential generates modules with the ports clk, rst_n, en,\n" ++
    "out and valid_out. At a rising edge of clk, a low rst_n stores the constant of --init and clears out and\n" ++
    "valid_out, a high en stores the next state and the output, and a low en clears valid_out only. Without both\n" ++
    "options, every public definition is a root. A definition outside the synthesizable subset exits with 254."
  keys := #["sequential", "init", "allow_comb_div"]
  read := fun _ fields => return {
    sequential := ← (← fields.strings "sequential").mapM (Module.optionName "sequential")
    init := ← (← fields.strings "init").mapM (Module.optionName "init")
    allowDividers := (← fields.bool? "allow_comb_div").getD false}
  parse := fun args => return {
    sequential := ← (args.many "--sequential").mapM (Module.optionName "--sequential")
    init := ← (args.many "--init").mapM (Module.optionName "--init")
    allowDividers := args.flag "--allow-comb-div"}
  check := fun job => do
    let names := job.roots ++ job.data.sequential
    for (name, i) in names.zipIdx do
      if (names.extract 0 i).contains name then throw s!"duplicate root '{name}'"
    unless job.data.sequential.size == job.data.init.size do
      throw s!"expected one initial state for each step function, got {job.data.init.size} for {job.data.sequential.size}"
  emit := fun args => return fun job => do
    let summary ← generate job
    if let some error := summary.error then
      -- The JSON summary of a job with an output file goes to the standard output.
      if job.output?.isSome && args.getD "--output" "json" == "json" then
        Cli.Exit.message s!"{summary.module}: {error.message}"
    return summary }

def generateBackend : Generate.Backend := Generate.fileBackend moduleGenerate ".v"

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
