import LeanDart.EmitDart
import LeanDart.Marshal
import LeanDart.Names
import LeanDart.RuntimeExterns
import Leanfran.Module
import Leanfran.Names

/-! The Dart library of a Lean module. -/

open Lean
open Leanfran.Module

namespace LeanDart

def generatorVersion : String := "1"

structure Options where
  facade? : Option String := none
  deriving Inhabited

/-- The functions of `roots`, or every definition of the module that has IR. The entries of the facade have the types
    of the IR. A declaration without a public Dart type is reported as skipped. -/
def generate (job : Job Options) : CoreM Summary := do
  let env ← getEnv
  if let some root := job.roots.find? (!env.contains ·) then
    return .failure job.module Leanfran.Cli.Exit.content s!"unknown definition: {root}"
  let (types, functions) := declarations env job.module job.roots
  let functions := if job.roots.isEmpty then
    functions.filter fun n => (IR.findEnvDecl env (leanTarget env n)).isSome else functions
  let targets := functions.map (leanTarget env)
  let ir ← match Emit.generate env targets runtimeExterns with
    | .ok ir => pure ir
    | .error message => return .failure job.module Leanfran.Cli.Exit.content message
  let facade := job.data.facade?.getD (Leanfran.capitalizeIdent (Leanfran.componentString job.module))
  -- Two definitions can have one target.
  let roots := targets.foldl (fun (out : Array Name) n => if out.contains n then out else out.push n) #[]
  let entries := String.join (roots.map (Emit.entry ir.plan)).toList
  let source := s!"abstract final class {facade} \{\n{entries}}\n\n{ir.code}"
  let files ← job.toCommon.write (Emit.library generatorVersion job.module source)
  return {
    module := job.module.toString, files, externs := ir.externs
    functions := (functions.zip targets).map fun (n, target) =>
      {lean := n.toString, name := s!"f{ir.plan.index[target]!}"}
    skipped := (types ++ functions).map fun name =>
      {name := name.toString, reason := "the Dart backend does not generate a public type yet"}
    data := Json.mkObj [("facade", toJson facade), ("types", Json.arr #[]), ("public", Json.arr #[])] }

end LeanDart
