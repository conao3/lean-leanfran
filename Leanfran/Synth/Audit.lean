import Leanfran.Names
import Lean
import Lean.Compiler.LCNF.PhaseExt

/-! A static check of the definitions that a function uses, without an evaluation.

The machine is lazy: it does not see an argument that nothing uses, and Lean evaluates it. The machine also reads kernel
definitions, and the compiler can have another function in their place. This check reads every definition that the
function can reach, so both cases are errors. -/

open Lean Meta

namespace Leanfran.Synth

/-- What the machine needs to know about constants. -/
structure Library where
  target : String
  primitive : Name → Bool → Bool
  checkString : String → Option String
  /-- Why a constant is outside the subset, although it may have a value. -/
  rejected? : Name → Option String
  /-- Why the compiled code may have another function instead of the constant, which can be a primitive. -/
  replaced? : Name → Option String
  /-- The definition that the compiler made for the recursion of a function, or the reason to reject the function. -/
  twin? : Name → Except String (Option DefinitionVal)
  /-- Whether the constant is one of Lean's own library. -/
  isLibrary : Name → Bool
  /-- Whether the name is no useful name in a message, as that of an instance. -/
  isGlue : Name → Bool
  /-- Whether a rejected constant only reads the representation of its argument. -/
  isProjection : Name → Bool
  /-- Whether Lean made the constant for a `match`. -/
  isMatcher : Name → Bool
  /-- Types whose constructors and fields are not values of the graph. -/
  isOpaque : Name → Bool

/-- Why a definition without a visible value has no translation. `shown` is the name for the message. -/
def opaqueReason (target : String) (env : Environment) (shown name : Name) : String :=
  if env.contains (Compiler.mkUnsafeRecName name) then
    s!"the recursion of `{shown}` is not bounded by constants, because the function is `partial`"
  else if (getInitFnNameFor? env name).isSome then s!"uses `{shown}`, which `IO` initializes"
  else s!"uses `{shown}`, which has no {target} translation"

def isProposition (type : Expr) : Bool := type.getForallBody == .sort .zero

/-- Whether a proof with this constructor has data. A proposition with one constructor can be eliminated to data only if
each of its fields is a proof or an index of the result type, which is the rule of the kernel. A field that is an index
counts as data. -/
def hasDataFields (ctor : ConstructorVal) : Bool := Id.run do
  let mut type := ctor.type
  for _ in [0:ctor.numParams + ctor.numFields] do
    let .forallE _ _ body _ := type.consumeMData | return true
    type := body
  return type.consumeMData.getAppArgs.any fun arg => match arg.consumeMData with
    | .bvar i => i < ctor.numFields
    | _ => false

namespace Audit

/-- The modules of Lean's own library: those with the root `Init`, `Std` or `Lean` whose file is in the toolchain. A
package can have a module with such a name too, and its definitions are the user's. -/
private def libraryModules (env : Environment) : IO (Std.HashSet Nat) := do
  let dir ← IO.FS.realPath (← getLibDir (← findSysroot))
  let path ← searchPathRef.get
  let mut modules := {}
  for mod in env.header.moduleNames, idx in [0:env.header.moduleNames.size] do
    unless [`Init, `Std, `Lean].contains mod.getRoot do continue
    let some file ← path.findModuleWithExt "olean" mod | continue
    if dir.components.isPrefixOf (← IO.FS.realPath file).components then modules := modules.insert idx
  return modules

/-- The definition that the compiler made for the recursion of a function. Compiled code uses any definition with this
name, so one that somebody wrote is a reason to reject the function. Only a written one has a position in a file. -/
def twin? (env : Environment) (name : Name) : Except String (Option DefinitionVal) := do
  let twin := Compiler.mkUnsafeRecName name
  let some info := env.find? twin | return none
  if let .defnInfo d := info then
    let written := (declRangeExt.find? (level := .exported) env twin).isSome ||
      (declRangeExt.find? (level := .server) env twin).isSome
    if d.safety == .partial && !written && env.getModuleIdxFor? twin == env.getModuleIdxFor? name &&
        (Compiler.getImplementedBy? env twin).isNone && (getExternAttrData? env twin).isNone then
      return some d
  throw "it uses a hand-written _unsafe_rec definition"

/-- The definitions outside the library that the values of `roots` contain, with those of their values, and `roots`. -/
partial def reachable (env : Environment) (isLibrary : Name → Bool) (roots : List Name) (seen : NameSet := {}) : NameSet :=
  match roots with
  | [] => seen
  | name :: roots =>
    if seen.contains name || isLibrary name then reachable env isLibrary roots seen
    else
      let value (name : Name) : List Name := match env.find? name with
        -- The value of a mutual structural recursion does not name the other functions of its block.
        | some (.defnInfo d) => d.all ++ d.value.getUsedConstants.toList
        | _ => []
      reachable env isLibrary (value name ++ value (Compiler.mkUnsafeRecName name) ++ roots) (seen.insert name)

/-- Whether `impl` is the function that Lean made for `T.ctorIdx`: it reads the number of the constructor from the value. -/
private def readsConstructor (env : Environment) (name impl : Name) : Bool :=
  isCtorIdxCore? env name |>.any fun _ =>
    impl == .str name "_impl" && match env.find? impl with
      | some (.defnInfo d) => d.value.getForallBody.getLambdaBody.getAppFn.isConstOf ``getObjTagNat
      | _ => false

/-- Why the compiled code of a function of the user is not its definition. -/
private def substituted? (env : Environment) (name : Name) : Option String :=
  if let some impl := Compiler.getImplementedBy? env name then
    if readsConstructor env name impl then none else some "`implemented_by` replaces it in compiled code"
  else if (getExternAttrData? env name).isSome then some "it is an `extern` function"
  else none

/-- The axioms that proofs of Lean's library use. They have no part in the evaluation. -/
def allowedAxioms : List Name := [``propext, ``Quot.sound, ``Classical.choice]

/-- The constants that a `csimp` lemma outside Lean's library replaces in compiled code, with the reason to reject them.

Lean does not store a `local csimp` lemma, so every equation of two constants may be one. It is no problem while the
compiled code of the other constant is its definition, because the two are equal then. -/
private def replacedByCSimp (env : Environment) (isLibrary : Name → Bool) (modules : Std.HashSet Nat) :
    CoreM (NameMap String) := do
  let mut out : NameMap String := {}
  let mut equations : Array (Name × Name × Name) := #[]
  for data in env.header.moduleData, idx in [0:env.header.moduleData.size] do
    if modules.contains idx then continue
    for entry in Compiler.CSimp.ext.ext.getModuleEntries env idx do
      match entry with
      | .global e | .scoped _ e => out := out.insert e.fromDeclName "a `csimp` lemma replaces it in compiled code"
    for name in data.constNames do
      let some info := env.find? name | continue
      if let some (_, .const a _, .const b _) := info.type.eq? then equations := equations.push (name, a, b)
  let mut pending := equations
  repeat
    let mut rest := #[]
    for (lemma, a, b) in pending do
      if out.contains a then continue
      let trusted (n : Name) : Bool := (substituted? env n).isNone && !out.contains n &&
        (twin? env n matches .ok _) && !((env.find? n).any fun info => info.isUnsafe || info matches .opaqueInfo _)
      let sound := (← collectAxioms lemma).all allowedAxioms.contains
      if sound && (reachable env isLibrary [b]).toList.all trusted && !out.contains b then rest := rest.push (lemma, a, b)
      else out := out.insert a s!"the lemma `{privateToUserName lemma}` may replace it in compiled code as a `csimp` lemma"
    if rest.size == pending.size then break
    pending := rest
  return out

/-- The knowledge about constants for the machine. A user's function whose compiled code is not its definition is
rejected, because the tests and the theorems would be about different functions. The search path of Lean must be set. -/
def library (target : String) (primitive : Name → Bool → Bool)
    (reason? : Name → Option String := fun _ => none) (isOpaque : Name → Bool := fun _ => false)
    (checkString : String → Option String := fun _ => none) : CoreM Library := do
  let env ← getEnv
  let modules ← libraryModules env
  let isLibrary (name : Name) : Bool := (env.getModuleIdxFor? name).any fun idx => modules.contains idx.toNat
  let replaced ← replacedByCSimp env isLibrary modules
  let isInstance := Meta.isInstanceCore env
  let isMatcher (name : Name) : Bool := (Meta.Match.Extension.getMatcherInfo? env name).isSome
  return {
    target, primitive, checkString
    isOpaque
    isLibrary
    isMatcher
    isGlue := fun name => isInstance name || env.isProjectionFn name || name.isInternalDetail || isMatcher name
    isProjection := fun name =>
      env.isProjectionFn name || ["toNat", "toBitVec", "toFin", "val"].contains (Leanfran.componentString name)
    replaced? := replaced.find?
    twin? := twin? env
    rejected? := fun name =>
      if let some reason := replaced.find? name then some reason
      else if (env.find? name).any (·.isUnsafe) then some "it is `unsafe`"
      else if isLibrary name then if isInstance name then none else reason? name
      else substituted? env name }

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

/-- Detect eliminators even in an argument that the machine never forces. -/
private def erasedData? (env : Environment) (name : Name) : Option Name := do
  let major ← if isCasesOnRecursor env name then some name.getPrefix else
    match env.find? name with
    | some (.recInfo r) => some r.getMajorInduct
    | _ => none
  let some (.inductInfo info) := env.find? major | none
  guard (isProposition info.type)
  let [ctor] := info.ctors | none
  let some (.ctorInfo ctor) := env.find? ctor | none
  guard (hasDataFields ctor)
  return major

private def constant (name : Name) : AuditM Unit := do
  let {library, inMatcher} ← read
  let env ← getEnv
  let shown := privateToUserName name
  if let some reason := library.replaced? name then throwError "uses `{shown}`, but {reason}"
  if library.isLibrary name && library.primitive name inMatcher then return
  if let some reason := library.rejected? name then throwError "uses `{shown}`, but {reason}"
  if let .error reason := library.twin? name then throwError "uses `{shown}`, but {reason}"
  if !inMatcher && isCasesOnRecursor env name && library.isOpaque name.getPrefix then
    throwError "uses `{name.getPrefix}`, which reads the representation of `{name.getPrefix}`"
  if let some major := erasedData? env name then
    throwError "eliminating a proposition with data fields is not supported: `{major}`"
  match env.find? name with
  | some (.opaqueInfo _) => throwError "{opaqueReason library.target env shown name}"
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
    if let some reason := (← read).library.checkString s then throwError "{reason}"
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
    else if seen.contains name || library.primitive name true then panics env library work seen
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
  let own := reachable env library.isLibrary [name]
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
    -- Roots and mutual siblings need not occur as constants in the visited expressions.
    if let some reason := library.rejected? name then throwError "uses `{privateToUserName name}`, but {reason}"
    if let .error reason := library.twin? name then throwError "uses `{privateToUserName name}`, but {reason}"
    for used in ← definition library name inMatcher do
      pending := pending.push (used, library.isMatcher used || library.isLibrary used && inMatcher)
    unless library.isLibrary name do compiled library name

end Audit

end Leanfran.Synth
