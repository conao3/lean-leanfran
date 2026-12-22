import LeanElixir.EmitElixir
import LeanElixir.RuntimeExterns
import Leanfran.Module

open Lean
open Leanfran.Module

namespace LeanElixir

def generatorVersion := "1"

def validPath (path : String) : Bool :=
  !path.startsWith "Elixir." && path != "Elixir" &&
    (path.splitOn ".").all fun s => !s.isEmpty && s.front.isUpper && s.toList.all (fun c => c.isAlphanum || c == '_')

def validOutput (s : String) : Bool :=
  s.front.isLower && (s.splitOn "_").all fun part =>
    !part.isEmpty && part.toList.all (fun c => c.isLower || c.isDigit)

structure Options where
  blockHash? : Option String := none
  alias? : Option String := none
  hidden : Array Name := #[]

/-- The definitions of the module that have IR, in the order of their names. -/
def defaultRoots (env : Environment) (mod : Name) : Array Name := Id.run do
  let some idx := env.getModuleIdx? mod | return #[]
  let instances := instanceNames env #[idx.toNat]
  let defs := (sourceDefinitions env mod).filter fun n =>
    !instances.contains n && !instances.contains n.getPrefix && !isAuxRecursor env n &&
      (IR.findEnvDecl env (leanTarget env n)).isSome
  return defs.qsort Name.lt

def generate (job : Job Options) : CoreM Summary := do
  let path := job.path?.getD ""
  let pkg := match job.data.alias? with
    | none => path
    | some stem => ".".intercalate ((path.splitOn ".").dropLast ++ [Leanfran.capitalizeIdent stem])
  let env ← getEnv
  let roots := if job.roots.isEmpty then defaultRoots env job.module else job.roots.qsort Name.lt
  let targets := (roots ++ job.data.hidden).map (leanTarget env)
  let ir ← match Emit.generate env targets runtimeExterns with
    | .ok ir => pure ir
    | .error message => return .failure job.module 254 message
  let mut source := generatedLine generatorVersion job.module
  if let some hash := job.data.blockHash? then
    source := source ++ s!"# leanfran block {hash} {pkg}\n"
  source := source ++ s!"\ndefmodule {pkg}.Internal do\n  @moduledoc false\n" ++
    "  require Leanfran.Gen\n  alias Leanfran.RT, warn: false\n\n  Leanfran.Gen.body do\n" ++
    ir.source ++ "  end\nend\n"
  let output := job.output?.map fun
    | .file path => path
    | .dir path =>
      let stem := job.data.alias?.getD (Leanfran.snakeCase (Leanfran.componentString job.module))
      path / (stem ++ ".ex")
  let files ← {job.toCommon with output? := output.map .file}.write source
  return {module := job.module.toString, files, externs := ir.externs
          functions := ir.names.map fun n => {lean := n.toString, name := ir.method n}
          data := Json.mkObj [("path", toJson pkg)]}

end LeanElixir
