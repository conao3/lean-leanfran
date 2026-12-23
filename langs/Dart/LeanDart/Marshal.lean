import Leanfran.Module.Declarations

/-! The public declarations of a module. -/

open Lean
open Leanfran.Module

namespace LeanDart

/-- The declared types and the definitions of a module, or only the functions that the job names. -/
def declarations (env : Environment) (mod : Name) (roots : Array Name) : Array Name × Array Name := Id.run do
  unless roots.isEmpty do return (#[], roots.qsort Name.lt)
  let some idx := env.getModuleIdx? mod | return (#[], #[])
  let instances := instanceNames env #[idx.toNat]
  let functions := (sourceDefinitions env mod).filter fun n =>
    !instances.contains n && !instances.contains n.getPrefix && !isAuxRecursor env n
  return ((declaredTypes env idx).qsort Name.lt, functions.qsort Name.lt)

end LeanDart
