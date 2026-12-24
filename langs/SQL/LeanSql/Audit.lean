import LeanSql.Domain
import Lean.Compiler.LCNF.PhaseExt

/-! A static check of the definitions that a function uses, without an evaluation.

The machine is lazy: it does not see an argument that nothing uses, and Lean evaluates it. The machine also reads kernel
definitions, and the compiler can have another function in their place. This check reads every definition that the
function can reach, so both cases are errors. -/

open Lean Meta

namespace LeanSql.Audit

private structure Context where
  library : Library
  /-- Whether the definition is a matcher, or a function that a matcher uses. -/
  inMatcher : Bool

private structure State where
  visited : Std.HashSet Expr := {}
  /-- The definitions that the visited one uses. -/
  uses : Array Name := #[]
  /-- The functions of the library that the visited one uses. -/
  calls : Array Name := #[]

private abbrev AuditM := ReaderT Context (StateRefT State MetaM)

/-- A type or a proof, which compiled code does not have. -/
private def isErased (e : Expr) : MetaM Bool := do
  let type ← inferType e
  isTypeFormerType type <||> isProp type

private def constant (name : Name) : AuditM Unit := do
  let {library, inMatcher} ← read
  let env ← getEnv
  let shown := privateToUserName name
  if let some reason := library.replaced? name then throwError "uses `{shown}`, but {reason}"
  if (library.primitive? name).any fun p => inMatcher || !p.matcherOnly then return
  if let some reason := library.rejected? name then throwError "uses `{shown}`, but {reason}"
  if let .error reason := library.twin? name then throwError "uses `{shown}`, but {reason}"
  if !inMatcher && isCasesOnRecursor env name && library.isOpaque name.getPrefix then
    throwError "uses `{name.getPrefix}`, which reads the representation of `{name.getPrefix}`"
  match env.find? name with
  | some (.opaqueInfo _) => throwError "{opaqueReason env shown name}"
  | some (.axiomInfo _) => throwError "uses the axiom `{shown}`, which has no value"
  | some (.defnInfo _) =>
    -- An operator of a type is in the instance, so the instances of the library count too.
    if !library.isLibrary name || isInstanceCore env name then modify fun s => {s with uses := s.uses.push name}
    if library.isLibrary name && !inMatcher then modify fun s => {s with calls := s.calls.push name}
  | _ => pure ()

/-- Visits what compiled code evaluates. -/
private partial def visit (e : Expr) : AuditM Unit := do
  if (← get).visited.contains e then return
  modify fun s => {s with visited := s.visited.insert e}
  match e with
  | .mdata _ e => visit e
  | .lam .. => lambdaTelescope e fun _ body => argument body
  | .letE name type value body _ =>
    argument value
    withLetDecl name type value fun x => visit (body.instantiate1 x)
  | .app .. =>
    visit e.getAppFn
    e.getAppArgs.forM argument
  | .proj type _ s =>
    if !(← read).inMatcher && (← read).library.isOpaque type then
      throwError "uses `{type}`, which reads the representation of `{type}`"
    visit s
  | .const name _ => constant name
  | .lit (.strVal s) =>
    if s.contains '\x00' then throwError "a string constant with the character U+0000 has no SQL value"
  | .lit _ | .fvar _ | .bvar _ | .mvar _ | .sort _ | .forallE .. => pure ()
where
  argument (e : Expr) : AuditM Unit := do
    if e.isFVar || e.isSort || e.isForall then return
    unless ← isErased e do visit e

/-- Whether a function of the library can call `panic`, as `Option.get!` does. -/
private partial def panics (env : Environment) (library : Library) (work : List Name) (seen : NameSet := {}) : Bool :=
  match work with
  | [] => false
  | name :: work =>
    if name == ``panicCore then true
    else if seen.contains name || (library.primitive? name).isSome then panics env library work seen
    else
      let used := match env.find? name with
        | some (.defnInfo d) => d.value.getUsedConstants.toList
        | _ => []
      panics env library (used ++ work) (seen.insert name)

/-- Checks one definition and returns those that it uses. The code of a recursive one is that of the compiler. -/
private def definition (library : Library) (name : Name) (inMatcher : Bool) : MetaM (Array Name) := do
  let some (.defnInfo info) := (← getEnv).find? name | return #[]
  if ← isTypeFormerType info.type <||> isProp info.type then return #[]
  let value := match library.twin? name with
    | .ok (some twin) => twin.value
    | _ => info.value
  let ((), state) ← ((visit value).run {library, inMatcher}).run {}
  let env ← getEnv
  if panics env library state.calls.toList then
    if let some call := state.calls.find? fun call => panics env library [call] then
      throwError "uses `{privateToUserName call}`, but it may panic"
  return (state.uses ++ info.all).filterMap fun used => match Compiler.isUnsafeRecName? used with
    | some function => if function == name then none else some function
    | none => some used

private partial def calls (code : Compiler.LCNF.Code .pure) (out : Array Name) : Array Name :=
  match code with
  | .let decl k => calls k (match decl.value with
    | .const name .. => out.push name
    | _ => out)
  | .fun decl k _ | .jp decl k => calls k (calls decl.value out)
  | .cases c => c.alts.foldl (init := out) fun out alt => match alt with
    | .alt _ _ k _ | .default k => calls k out
  | _ => out

/-- Throws if the compiled code of a definition calls a function of the user that the definition does not reach. The
compiler applies `csimp` lemmas and `implemented_by` before it stores this code. A function without a constant is one
that the compiler made from this code, so its calls count. -/
private def compiled (library : Library) (name : Name) : CoreM Unit := do
  let env ← getEnv
  let own := Domain.reachable env library.isLibrary [name]
  let mut pending := #[name]
  let mut seen : NameSet := {}
  while h : pending.size > 0 do
    let current := pending[pending.size - 1]
    pending := pending.pop
    if seen.contains current then continue
    seen := seen.insert current
    let some decl ← Compiler.LCNF.getBaseDecl? current | continue
    let .code code := decl.value | continue
    for called in calls code #[] do
      if library.isLibrary called then continue
      if !env.contains called then pending := pending.push called
      else
        let shown := privateToUserName called
        unless own.contains called || (env.find? called matches some (.ctorInfo _)) do
          throwError "a csimp lemma or compiler replacement changes `{privateToUserName name}` in compiled code: \
            it calls `{shown}`"
        if let some reason := library.rejected? called then throwError "uses `{shown}`, but {reason}"

/-- Checks a definition and every definition that it can reach. -/
def check (library : Library) (root : Name) : MetaM Unit := do
  let mut pending := #[(root, library.isMatcher root)]
  let mut seen : Std.HashSet (Name × Bool) := {}
  while h : pending.size > 0 do
    let (name, inMatcher) := pending[pending.size - 1]
    pending := pending.pop
    if seen.contains (name, inMatcher) then continue
    seen := seen.insert (name, inMatcher)
    for used in ← definition library name inMatcher do
      pending := pending.push (used, library.isMatcher used || library.isLibrary used && inMatcher)
    unless library.isLibrary name do compiled library name

end LeanSql.Audit
