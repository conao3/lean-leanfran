import Lean
import Leanfran.Names

open Lean Meta

namespace Leanfran.Marshal

/-- The original result preserves type aliases. The reduced result exposes EST.Out. -/
structure Signature where
  binders : Array Expr
  result : Expr
  reduced : Expr

def withSignature [Monad m] [MonadControlT MetaM m] (name : Name) (arity : Nat)
    (k : Signature → m α) (qualifyError := false) : m α :=
  map1MetaM (fun run => do
    let some ci := (← getEnv).find? name | throwError "unknown constant {name}"
    forallBoundedTelescope ci.type arity fun xs result => do
      if xs.size != arity then
        let msg := m!"the IR has {arity} parameters but the type has {xs.size} binders"
        if qualifyError then throwError "{name}: {msg}" else throwError msg
      run { binders := xs, result, reduced := ← whnfR result }) k

inductive Parameter (δ : Type) where
  | value (name : String) (d : δ)
  | world
  deriving Inhabited

structure ParamNames where
  ident : String → String
  separator : String := ""
  reserved : List String := []
  anonymous : String := "_"

private def valueType (decl : LocalDecl) : MetaM Expr := do
  if ← isProp decl.type then throwError "takes a proof argument `{decl.userName}`"
  if (← whnf decl.type).isSort then throwError "polymorphic (takes the type `{decl.userName}`)"
  if decl.binderInfo.isInstImplicit then throwError "takes an instance argument `{decl.type}`"
  return decl.type

/-- Public signatures with concrete value arguments and an optional IO world token. -/
def valueSignature [Monad m] [MonadControlT MetaM m] [MonadLiftT MetaM m] [MonadError m]
    (name : Name) (arity : Nat) (names : ParamNames) (describe : Expr → m δ)
    (keepAliases := false) (allowBaseIO := false) : m (Array (Parameter δ) × δ × Bool) :=
  withSignature name arity fun sig => do
    let io := sig.reduced.getAppFn.constName? == some `EST.Out
    let base := allowBaseIO && sig.reduced.getAppFn.constName? == some `ST.Out &&
      sig.reduced.getAppArgs[0]!.constName? == some ``IO.RealWorld
    let err := if io then sig.reduced.getAppArgs[0]!.constName? else none
    if io && err != some ``IO.Error && !(allowBaseIO && err == some ``Empty) then
      if allowBaseIO then throwError "unsupported EIO error type (expected IO.Error or Empty)"
      throwError "`EIO` with an error type other than `IO.Error`"
    let mut params := #[]
    let mut used : Std.HashSet String := {}
    for h : i in [:sig.binders.size] do
      if (io || base) && i + 1 == sig.binders.size then params := params.push .world; continue
      let decl ← (sig.binders[i].fvarId!.getDecl : MetaM LocalDecl)
      let d ← describe (← valueType decl)
      let base := if decl.userName.hasMacroScopes then s!"arg{i}"
        else names.ident (componentString decl.userName.eraseMacroScopes)
      let base := if base == names.anonymous then s!"arg{i}" else base
      let mut nm := base
      let mut k := if names.reserved.contains base then 2 else 1
      while used.contains nm || names.reserved.contains nm do
        nm := s!"{base}{names.separator}{k}"
        k := k + 1
      used := used.insert nm
      params := params.push (.value nm d)
    let result := if io then sig.reduced.getAppArgs[2]! else if base then sig.reduced.getAppArgs[1]!
      else if keepAliases then sig.result else sig.reduced
    return (params, ← describe result, io)

def signatureText (name : Name) : MetaM String := do
  let some ci := (← getEnv).find? name | throwError "unknown constant {name}"
  return toString (← ppExpr ci.type)

end Leanfran.Marshal
