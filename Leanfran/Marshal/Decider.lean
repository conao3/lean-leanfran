import Leanfran.Marshal.Invariant

open Lean

namespace Leanfran.Marshal

/-- Resolve a compiled proof's arguments in binder order and check its calling convention. -/
def deciderArgs (inv : Invariant) (fields : Array α) (describe : α → β)
    (ir : Option IR.Decl) : Except String (Array β × Array IR.Param) := do
  let some decl := ir | throw s!"no IR for decider {inv.decider}"
  unless decl.params.size == inv.args.size do
    throw s!"incompatible IR for decider {inv.decider}"
  let args ← inv.args.mapM fun i => do
    let some field := fields[i]? | throw s!"invalid field index {i} for decider {inv.decider}"
    return describe field
  return (args, decl.params)

def inspectDecider (inv : Invariant) (fields : Array α) (describe : α → β) :
    MetaM (Array β × Array IR.Param) := do
  let ir := IR.findEnvDecl (← getEnv) inv.decider
  match deciderArgs inv fields describe ir with
  | .ok result => return result
  | .error msg => throwError "{msg}"

end Leanfran.Marshal
