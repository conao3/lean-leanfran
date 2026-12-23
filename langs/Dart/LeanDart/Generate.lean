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

/-- The library has no declarations yet, so the summary reports each public declaration as skipped. -/
def generate (job : Job Options) : CoreM Summary := do
  let env ← getEnv
  if let some root := job.roots.find? (!env.contains ·) then
    return .failure job.module Leanfran.Cli.Exit.content s!"unknown definition: {root}"
  let (types, functions) := declarations env job.module job.roots
  let facade := job.data.facade?.getD (Leanfran.capitalizeIdent (Leanfran.componentString job.module))
  let files ← job.toCommon.write (Emit.library generatorVersion job.module "")
  return {
    module := job.module.toString, files
    skipped := (types ++ functions).map fun name =>
      {name := name.toString, reason := "the Dart backend does not generate declarations yet"}
    data := Json.mkObj [("facade", toJson facade), ("types", Json.arr #[]), ("public", Json.arr #[])] }

end LeanDart
