import Clj.Attr

/-!
# The bodies of the models

`clj_body` elaborates the body of the model of a Clojure function, and checks what
Lean made of it: coercions, instances, default values, numerals and names of the
namespaces that are open can give a term that Clojure does not compute.
-/

namespace Clj.Model

open Lean Meta Elab Term

/-- The types that `Clj` and Lean define and that have Clojure values. -/
def builtin : List Name :=
  [``Nat, ``Int, ``Bool, ``String, ``Char, ``Float, ``Unit, ``PUnit, ``UInt8, ``UInt16, ``UInt32, ``UInt64, ``USize,
    ``Int8, ``Int16, ``Int32, ``Int64, ``ISize, ``Fin,
    ``List, ``Array, ``Option, ``Prod, ``Subtype, `Clj.Map, `Clj.Set, `Clj.Rest]

def moduleOf (c : Name) : MetaM Name := do
  let env ← getEnv
  return match env.getModuleIdxFor? c with
    | some i => env.header.moduleNames[i.toNat]!
    | none => env.mainModule

def isLean (module : Name) : Bool :=
  [`Init, `Std, `Lean].contains module.getRoot

/-- The inductive type that `t` is, without those of `builtin` and the others of Lean,
    some of which have values of their own in the runtime. -/
def dataType? (t : Expr) : MetaM (Option InductiveVal) := do
  let .const c _ := (← whnfR (← instantiateMVars t)).consumeMData.getAppFn | return none
  if builtin.contains c then return none
  let some (.inductInfo info) := (← getEnv).find? c | return none
  if info.numIndices != 0 then return none
  if isLean (← moduleOf c) && ![``Ordering, ``Except, ``Sum].contains c then return none
  return some info

/-- The constructors of `info`, when it is an enumeration. -/
def enum? (info : InductiveVal) : MetaM (Option (List Name)) := do
  for c in info.ctors do
    let some (.ctorInfo ctor) := (← getEnv).find? c | return none
    if ctor.numFields != 0 then return none
  return some info.ctors

def fail (text : MessageData) : MetaM α := throwError "the model of a Clojure function {text}"

/-- Whether a value of `t` can be Clojure's `nil`, given that `t` has Clojure values. -/
partial def nilable (t : Expr) : MetaM Bool := do
  let t ← whnfR (← instantiateMVars t)
  match t.consumeMData.getAppFn, t.getAppArgs with
  | .const ``Option _, _ | .const ``Unit _, _ | .const ``PUnit _, _ | .const `Clj.Rest _, _ => return true
  | .const ``Subtype _, #[a, _] => nilable a
  | .fvar _, _ =>
    for d in ← getLCtx do
      if (← instantiateMVars d.type).isAppOfArity `Clj.NonNil 1 && (← instantiateMVars d.type).appArg! == t then return false
    return true
  | _, _ => return false

/-- The constructors of `info` and the names of their fields with the types, given its
    arguments `args`. -/
def constructors (info : InductiveVal) (levels : List Level) (args : Array Expr) (f : Name → Array Expr → MetaM Unit) : MetaM Unit := do
  for c in info.ctors do
    let some (.ctorInfo ctor) := (← getEnv).find? c | return
    let t ← instantiateForall (ctor.type.instantiateLevelParams ctor.levelParams levels) args[:info.numParams]
    forallTelescopeReducing t fun xs _ => f c xs

/-- Whether the keywords of the constructors and of the fields of `info` differ from
    each other, and from `:tag` for a type of several constructors. -/
def distinctKeys (info : InductiveVal) : MetaM Bool := do
  let key (n : Name) := ((n.toString (escape := false)).toLower.toList.filter (· != '-'))
  let distinct (ns : List Name) := (ns.map key).eraseDups.length == ns.length
  let env ← getEnv
  let mut ok := distinct (info.ctors.map fun c => .mkSimple c.getString!)
  for c in info.ctors do
    let some (.ctorInfo ctor) := env.find? c | return false
    let names ← forallTelescopeReducing ctor.type fun xs _ => do
      return (← (xs.toList.drop info.numParams).mapM fun x => x.fvarId!.getUserName).filter (!·.hasMacroScopes)
    let names := if isStructure env info.name then (getStructureFields env info.name).toList else names
    ok := ok && distinct names && (isStructure env info.name || names.all (key · != key `tag))
  return ok

/-- Stop when a value of `t` has no Clojure value, or one that Clojure does not tell
    from that of another. -/
partial def checkType (t : Expr) (seen : List Name := []) (inside : Bool := false) : MetaM Unit := do
  let t := (← whnfR (← instantiateMVars t)).consumeMData
  let no : MetaM Unit := fail m!"has a value of the type {t}, which has no Clojure value"
  match t with
  | .forallE n d b bi =>
    if inside then no
    unless d.isSort || (← isProp d) || bi.isInstImplicit do checkType d seen
    withLocalDecl n bi d fun x => checkType (b.instantiate1 x) seen
  | .fvar _ => return
  | _ =>
    if ← isProp t then return
    let .const c _ := t.getAppFn | no
    match c, t.getAppArgs with
    | ``Option, #[a] =>
      if ← nilable a then fail m!"has a value of the type {t}: Clojure does not tell its two kinds of nil"
      checkType a seen true
    | ``List, #[a] | ``Array, #[a] | `Clj.Set, #[a] | `Clj.Rest, #[a] => checkType a seen true
    | ``Prod, #[a, b] | `Clj.Map, #[a, b] => checkType a seen true; checkType b seen true
    | ``Subtype, #[a, _] => checkType a seen true
    | _, args =>
      if builtin.contains c then return
      let some info ← dataType? t | no
      if seen.contains c then return
      unless ← distinctKeys info do no
      constructors info t.getAppFn.constLevels! args fun _ xs => do
        for x in xs do
          let d ← x.fvarId!.getType
          unless (← isProp d) || d.isSort do checkType d (c :: seen) true

/-- Whether a value of `t` holds one of a type of `names`. -/
partial def holds (names : List Name) (t : Expr) (seen : List Name := []) : MetaM Bool := do
  let t := (← whnfR (← instantiateMVars t)).consumeMData
  let .const c _ := t.getAppFn | return false
  if names.contains c then return true
  if seen.contains c then return false
  match ← dataType? t with
  | some info =>
    let found ← IO.mkRef false
    constructors info t.getAppFn.constLevels! t.getAppArgs fun _ xs => do
      for x in xs do
        if ← holds names (← x.fvarId!.getType) (c :: seen) then found.set true
    found.get
  | none => t.getAppArgs.anyM fun a => do return (← isType a) && (← holds names a seen)

/-- The fields that the Clojure map of the structure `s` has: the ones that are no
    proofs. -/
def fields (info : InductiveVal) : MetaM (List Name) := do
  let env ← getEnv
  let some (.ctorInfo ctor) := env.find? info.ctors.head! | return []
  forallTelescopeReducing ctor.type fun xs _ => do
    let fs := (getStructureFields env info.name).toList.zip (xs.toList.drop info.numParams)
    return (← fs.filterM fun (_, x) => return !(← isProp (← x.fvarId!.getType))).map (·.1)

def structure? (t : Expr) : MetaM (Option InductiveVal) := do
  let some info ← dataType? t | return none
  let env ← getEnv
  if !isStructure env info.name || (getStructureFields env info.name).any (isSubobjectField? env info.name · |>.isSome) then return none
  return some info

def structureOf (t : Expr) : MetaM InductiveVal := do
  checkType t
  let some info ← structure? t | fail m!"takes a value of the type {t} as a map with keyword keys"
  return info

/-- The type of `e`, which Lean elaborates later when it does not know the type yet. -/
def typeOf (e : Expr) : TermElabM Expr := do
  synthesizeSyntheticMVars (postpone := .yes)
  let t ← whnfR (← instantiateMVars (← inferType e))
  tryPostponeIfMVar t
  unless t.getAppFn.isMVar do return t
  synthesizeSyntheticMVarsNoPostponing
  whnfR (← instantiateMVars (← inferType e))

/-- `(:key x)`: a field of a structure. -/
elab "clj_field" x:term:max key:ident : term => do
  let e ← elabTerm x none
  let t ← typeOf e
  let info ← structureOf t
  unless (← fields info).contains key.getId do fail m!"takes {key.getId} of a value of the type {t}, which has no such field"
  mkProjection e key.getId

/-- A map literal with keyword keys: a structure with these fields and no others. -/
elab "clj_struct" "[" keys:ident,* "]" x:term:max : term <= expected => do
  tryPostponeIfMVar (← whnfR expected)
  let t ← whnfR (← instantiateMVars expected)
  let t := if t.isAppOfArity ``Option 1 then t.appArg! else t
  tryPostponeIfMVar (← whnfR t)
  let info ← structureOf t
  let keys := keys.getElems.toList.map (·.getId)
  for f in ← fields info do
    unless keys.contains f do fail m!"makes a value of the type {t} without its field {f}"
  for k in keys do
    unless (← fields info).contains k do fail m!"makes a value of the type {t}, which has no field {k}"
  elabTermEnsuringType x t

/-- `assoc` and `update` with keyword keys: a structure with other values of fields. -/
elab "clj_with" "[" keys:ident,* "]" x:term:max : term <= expected => do
  let e ← elabTerm x expected
  let t ← typeOf e
  let info ← structureOf t
  for k in keys.getElems do
    unless (← fields info).contains k.getId do fail m!"takes {k.getId} of a value of the type {t}, which has no such field"
  return e

/-- A function, whose result is none: Clojure does not take a function apart into
    ones of fewer parameters. -/
syntax (name := cljFn) "clj_fn" term:max : term

@[term_elab cljFn] def elabFn : TermElab := fun stx expected? => do
  return mkAnnotation `clj_fn (← elabTerm stx[1] expected?)

/-- `e` without the annotations of `clj_fn`. -/
partial def withoutAnnotations (e : Expr) : Expr :=
  e.replace fun e => (annotation? `clj_fn e).map withoutAnnotations

def enumOf (t : Expr) (key : Name) : MetaM Expr := do
  checkType t
  let some info ← dataType? t | fail m!"takes a keyword as a value of the type {t}"
  let some ctors ← enum? info | fail m!"takes a keyword as a value of the type {t}"
  unless ctors.contains (info.name ++ key) do fail m!"takes the keyword {key} as a value of the type {t}"
  return mkAppN (mkConst (info.name ++ key) t.getAppFn.constLevels!) t.getAppArgs

/-- A keyword: a constructor of an enumeration. -/
elab "clj_keyword" key:ident : term <= expected => do
  let t ← whnfR (← instantiateMVars expected)
  tryPostponeIfMVar t
  if t.isAppOfArity ``Option 1 then
    let a ← whnfR (← instantiateMVars t.appArg!)
    tryPostponeIfMVar a
    mkAppM ``Option.some #[← enumOf a key.getId]
  else enumOf t key.getId

/-- The value that `case` compares with keywords, or with literals of the type `T`. -/
elab "clj_case" "[" keys:ident,* "]" x:term:max : term => do
  let e ← elabTerm x none
  let t ← typeOf e
  if let [key] := keys.getElems.toList then
    if key.getId == `Integer then
      unless t.isConstOf ``Nat || t.isConstOf ``Int do fail m!"compares a value of the type {t} with an integer"
      return e
    if [`String, `Char, `Bool].contains key.getId then
      unless t.isConstOf key.getId do fail m!"compares a value of the type {t} with one of the type {key.getId}"
      return e
  for key in keys.getElems do discard <| enumOf t key.getId
  return e

/-- Lean's functions that the translation writes and those that Lean adds. -/
def allowed : List Name :=
  [``Bool.true, ``Bool.false, ``Option.none, ``Option.some, ``List.nil, ``List.cons, ``List.toArray, ``and, ``or, ``not,
    ``HAppend.hAppend, ``Append.append, ``Option.getD, ``Int.ofNat, ``Nat.cast, ``IntCast.intCast, ``id, ``Char.ofNat, ``Neg.neg,
    ``OfScientific.ofScientific, ``OfNat.ofNat, ``Array.mk]

def isLiteral (e : Expr) : Bool :=
  let e := e.consumeMData
  let e := if e.isAppOfArity ``Neg.neg 3 then e.appArg!.consumeMData else e
  e.isRawNatLit || e.isAppOfArity ``OfNat.ofNat 3

/-- The integer literal `e`, when a double has its value. -/
def literalOf (e : Expr) : Option Nat :=
  let e := e.consumeMData
  let e := if e.isAppOfArity ``Neg.neg 3 then e.appArg!.consumeMData else e
  if e.isAppOfArity ``OfNat.ofNat 3 then e.appFn!.appArg!.rawNatLit? else none

/-- The operations that take numbers of Clojure's two kinds: an integer literal next to
    a double stands for the double, and other integers are no doubles. -/
def arithmetic : List Name :=
  [`Clj.Arith.add, `Clj.Arith.mul, `Clj.Sub.sub, `Clj.Arith.lt, `Clj.Arith.le, `Clj.Arith.numEq, `Clj.gt, `Clj.ge]

/-- The arguments of `c` that are integer literals next to a double. -/
def besideDouble (c : Name) (args : Array Expr) : List Nat :=
  if h : arithmetic.contains c ∧ args.size = 4 then
    let small (x : Expr) := (literalOf x).any (· ≤ 2 ^ 53)
    if !(args[0]'(by omega)).consumeMData.isConstOf ``Float then []
    else if small (args[2]'(by omega)) && !isLiteral (args[3]'(by omega)) then [2]
    else if small (args[3]'(by omega)) && !isLiteral (args[2]'(by omega)) then [3]
    else []
  else []

def isClj (n : Name) : Bool := (`Clj).isPrefixOf n

structure Context where
  names : List Name

/-- The instances that Lean found: those of `Clj` are of its own, and `truthyData` and
    `nonNilData` hold of the types without `nil` and `false`. -/
partial def checkInstance (t inst : Expr) : MetaM Unit := do
  let t ← whnfR (← instantiateMVars t)
  let cls := t.getAppFn.constName?.getD .anonymous
  let clj := isClj cls
  if cls == ``BEq && (← holds [``Float] t.appArg!) then
    fail m!"compares values of the type {t.appArg!}: = of two ##NaN depends on whether they are one object"
  if !clj && [``BEq, ``DecidableEq, ``LawfulBEq, ``Decidable, ``SizeOf].contains cls then return
  let inst ← instantiateMVars inst
  let inst := inst.consumeMData
  let .const c _ := inst.getAppFn
    | if inst.getAppFn.isFVar then return else fail m!"uses the instance {inst} of {t}"
  let m ← moduleOf c
  unless m == `Clj || isLean m do
    fail m!"uses the instance {.ofConstName c} of {t}, which is not one of Clj"
  if c == `Clj.truthyData || c == `Clj.nonNilData then
    let a ← whnfR inst.getAppArgs[0]!
    let ok ← do
      match a.getAppFn with
      | .const d _ =>
        if [``Option, ``Unit, ``PUnit, ``Bool, ``Subtype, `Clj.Rest].contains d then pure false
        else pure (builtin.contains d || (← dataType? a).isSome)
      | _ => pure (a.isForall)
    let ok := ok || (c == `Clj.nonNilData && a.isConstOf ``Bool)
    unless ok do fail m!"takes a value of the type {a}, which can be nil or false, as one that cannot"
  let info ← getFunInfoNArgs inst.getAppFn inst.getAppNumArgs
  for (a, p) in inst.getAppArgs.toList.zip info.paramInfo.toList do
    if p.isInstImplicit || (← isClass? (← inferType a)).isSome then checkInstance (← inferType a) a

mutual

partial def check (ctx : Context) (e : Expr) : MetaM Unit := do
  let e ← instantiateMVars e
  if let some f := annotation? `clj_fn e then
    lambdaTelescope f fun _ body => do
      if (← whnf (← inferType body)).isForall then fail m!"has a function whose result is a function"
  let e := e.consumeMData
  match e with
  | .lam n d b bi =>
    unless d.isSort || (← isProp d) do checkType d
    withLocalDecl n bi d fun x => check ctx (b.instantiate1 x)
  | .letE n t v b _ =>
    unless ← isProp t do
      checkType t
      check ctx v
    withLetDecl n t v fun x => check ctx (b.instantiate1 x)
  | .lit _ | .fvar _ | .mvar _ => return
  | .proj _ _ b => check ctx b
  | _ => checkApp ctx e

partial def checkProp (ctx : Context) (p : Expr) : MetaM Unit := do
  let p := p.consumeMData
  unless p.isAppOfArity ``Eq 3 && p.appFn!.appFn!.appArg!.isConstOf ``Bool do fail m!"tests {p}"
  check ctx p.appFn!.appArg!
  check ctx p.appArg!

partial def checkApp (ctx : Context) (e : Expr) : MetaM Unit := do
  if ← isProof e then return
  let fn := e.getAppFn.consumeMData
  let args := e.getAppArgs
  let t ← whnfR (← inferType e)
  unless t.isForall || (← isProp t) do checkType t
  match fn with
  | .const c _ =>
    if (c == ``ite || c == ``dite) && args.size ≥ 5 then
      checkProp ctx args[1]!
      for a in args[3:] do check ctx a
      return
    checkConst ctx c e
    let info ← getFunInfoNArgs fn args.size
    let literals := besideDouble c args
    for h : i in [0:args.size] do
      let a := args[i]
      if literals.contains i then continue
      if info.paramInfo[i]?.any (·.isInstImplicit) || (← isClass? (← inferType a)).isSome then
        checkInstance (← inferType a) a
      else unless ← isTypeFormer a do
        check ctx a
      if ctx.names.contains c then
        if (← inferType a).isSort then checkType a
  | .lam .. =>
    if t.isForall then fail m!"calls a function with too few arguments"
    check ctx fn
    for a in args do check ctx a
  | _ =>
    if fn.isMVar || fn.isFVar then
      if fn.isFVar && t.isForall then fail m!"calls a function with too few arguments"
      for a in args do
        unless (← isTypeFormer a) do check ctx a
    else fail m!"uses {fn}"

partial def checkConst (ctx : Context) (c : Name) (e : Expr) : MetaM Unit := do
  if ctx.names.contains c then
    let rest ← instantiateForall (← inferType (mkConst c e.getAppFn.constLevels!)) e.getAppArgs
    forallTelescope rest fun xs _ => do
      for x in xs do
        let d ← inferType x
        if d.isOptParam || d.isAutoParam then fail m!"takes {.ofConstName c}, which has default arguments, as a value"
    return
  let env ← getEnv
  if ← isMatcher c then return
  let args := e.getAppArgs
  if c == ``OfNat.ofNat && args.size == 3 then
    let t ← whnfR args[0]!
    let some n := args[1]!.rawNatLit? | fail m!"uses the number {e}"
    let max? : Option Nat ← match t.getAppFn, t.getAppArgs with
      | .const ``UInt8 _, _ => pure (some (2 ^ 8))
      | .const ``UInt16 _, _ => pure (some (2 ^ 16))
      | .const ``UInt32 _, _ | .const ``USize _, _ => pure (some (2 ^ 32))
      | .const ``UInt64 _, _ => pure (some (2 ^ 64))
      | .const ``Fin _, #[m] => pure (some (((← whnf m).rawNatLit?.orElse fun _ => literalOf m).getD 0))
      | .const ``Nat _, _ | .const ``Int _, _ => return
      | _, _ => pure none
    let some m := max? | fail m!"takes the integer {n} as a value of the type {t}"
    unless n < m do fail m!"takes the integer {n} as a value of the type {t}"
    return
  if c == ``Nat.cast || c == ``IntCast.intCast then
    unless (← whnfR (← inferType e)).isConstOf ``Int do fail m!"uses {e}"
    return
  if c == ``Neg.neg then
    let t ← whnfR args[0]!
    unless (t.isConstOf ``Int || t.isConstOf ``Float) && args.size == 3 do fail m!"uses {e}"
    return
  if allowed.contains c then return
  let m ← moduleOf c
  if m == `Clj then
    if (`Clj.Map).isPrefixOf c && c != `Clj.Map.empty || (`Clj.Set).isPrefixOf c || c == `Clj.Rest.list then fail m!"uses {.ofConstName c}"
    return
  match env.find? c with
  | some (.ctorInfo info) =>
    if (← dataType? (← inferType e)).any (·.name == info.induct) then return
  | _ =>
    if let some p ← getProjectionFnInfo? c then
      if !p.fromClass && isStructure env p.ctorName.getPrefix && !builtin.contains p.ctorName.getPrefix then return
  fail m!"uses {.ofConstName c}, which is not one of Clj"

end

/-! ## `count` of lists

`count` of a seq is an `int`, which wraps at 2^31. A list in the memory is shorter, and
so is each seq that is no longer than such a list. The other seqs are lazy: they come
from `producers`. `checkCounts` follows them to the `count` of a list. -/

def producers : List Name :=
  [`Clj.range, `Clj.range2, `Clj.mapcat, `Clj.concat, `Clj.interleave, `Clj.interpose]

/-- The functions whose results are in the memory. -/
def realized : List Name :=
  [`Clj.vec, `Clj.mapv, `Clj.filterv, `Clj.reverse, `Clj.sort, `Clj.sortBy, `Clj.distinct, `Clj.toSet, `Clj.frequencies, `Clj.groupBy]

def isModel (c : Name) : Bool :=
  [`LeanCljModel, `LeanCljCheck].contains c.getRoot

/-- Whether `e` is `count`, applied or not, of a list. -/
def countsList (e : Expr) : Bool :=
  e.isAppOf `Clj.count && e.getAppNumArgs ≥ 1 &&
    ![``Array, ``String, `Clj.Map, `Clj.Set].any fun c => (e.getArg! 0).consumeMData.getAppFn.isConstOf c

/-- Whether `p` holds of a term in the model `c`, or in one that it calls. -/
partial def anywhere (p : Expr → Bool) (c : Name) : MetaM Bool := do
  let env ← getEnv
  let mut todo := [c]
  let mut seen : NameSet := {}
  while let n :: rest := todo do
    todo := rest
    if seen.contains n then continue
    seen := seen.insert n
    let some value := (env.find? n).bind (·.value? (allowOpaque := true)) | continue
    if (value.find? p).isSome then return true
    todo := value.getUsedConstants.toList.filter isModel ++ todo
  return false

def produces (e : Expr) : Bool := e.isConst && producers.contains e.constName!

structure Lists where
  names : List Name
  /-- The variables whose lists can be lazy. -/
  lazyVars : FVarIdSet := {}
  self : Option Name
  body : Expr
  /-- The local functions of the body. -/
  locals : List (MVarId × Expr)

/-- `e`, where the variable of a local function is the metavariable that Lean keeps for
    it until it lifts the function. -/
def withLocals (e : Expr) : MetaM Expr := do
  let e := e.consumeMData
  if e.getAppFn.isLambda then
    if e.getAppArgs.any (·.getAppFn.isMVar) then return e.headBeta.consumeMData
  return e

def holdsList (e : Expr) : MetaM Bool := do
  let t ← whnfR (← inferType e)
  if t.isForall then return false
  holds [``List, `Clj.Rest] t

/-- Whether a list in the value of `e` can be lazy. -/
partial def isLazy (ctx : Lists) (e : Expr) : MetaM Bool := do
  let e ← withLocals e
  match e with
  | .lam n d b bi => withLocalDecl n bi d fun x => isLazy ctx (b.instantiate1 x)
  | .letE n t v b _ => withLetDecl n t v fun x => isLazy ctx (b.instantiate1 x)
  | _ =>
    if ← isProof e <||> isTypeFormer e then return false
    unless ← (do return (← whnfR (← inferType e)).isForall) <||> holdsList e do return false
    let fn := e.getAppFn.consumeMData
    let args := e.getAppArgs
    if fn.isMVar then return (ctx.body :: ctx.locals.map (·.2)).any fun part => (part.find? produces).isSome
    if let .fvar id := fn then
      if args.isEmpty then
        if ctx.lazyVars.contains id then return true
        match ← id.getValue? with
        | some v => return ← isLazy ctx v
        | none => return false
      let d ← id.getDecl
      if d.isAuxDecl then return (ctx.body :: ctx.locals.map (·.2)).any fun part => (part.find? produces).isSome
      if let some v := d.value? then
        if ← isLazy ctx v then return true
    if let .const c _ := fn then
      if realized.contains c then return false
      if producers.contains c then return true
      if c == `Clj.into && args.size == 7 then return ← isLazy ctx args[5]!
      if ctx.names.contains c then
        unless isModel c do return false
        if ← anywhere produces c then return true
    if let .lam .. := fn then
      if ← isLazy ctx fn then return true
    args.anyM (isLazy ctx)

/-- Stop where a list that can be lazy comes to the `count` of a list. -/
partial def checkCounts (ctx : Lists) (e : Expr) : MetaM Unit := do
  let e ← withLocals e
  let no : MetaM Unit :=
    fail m!"counts a list that can be longer than the collections that it comes from, whose count is not an int; count a vector"
  match e with
  | .lam n d b bi => withLocalDecl n bi d fun x => checkCounts ctx (b.instantiate1 x)
  | .letE n t v b _ => checkCounts ctx v; withLetDecl n t v fun x => checkCounts ctx (b.instantiate1 x)
  | .proj _ _ b => checkCounts ctx b
  | .app .. =>
    if ← isProof e <||> isTypeFormer e then return
    let fn := e.getAppFn.consumeMData
    let args := e.getAppArgs
    let lazyArg ← args.anyM (isLazy ctx)
    let counts (e : Expr) : MetaM Bool := do
      if (e.find? countsList).isSome then return true
      (e.getUsedConstants.filter fun c => ctx.names.contains c && isModel c).anyM (anywhere countsList)
    if lazyArg then
      if countsList e then no
      match fn with
      | .const c _ =>
        if ctx.names.contains c && isModel c && (← anywhere countsList c) then no
        for a in args do
          let a := a.consumeMData
          unless a.isLambda do
            if (← whnfR (← inferType a)).isForall then
              if let .fvar id := a then
                match ← id.getValue? with
                | some v => if ← counts v then no
                | none => no
              else if ← counts a then no
      | .fvar id =>
        let d ← id.getDecl
        if d.isAuxDecl then
          unless ctx.self.isSome && (← getLCtx).auxDeclToFullName.get? id == ctx.self do no
          if ← (ctx.body :: ctx.locals.map (·.2)).anyM counts then no
        else match d.value? with
          | some v => if ← counts v then no
          | none => no
      | _ => pure ()
    if let .mvar id := fn then
      let part? := ctx.locals.lookup id
      if lazyArg || !ctx.lazyVars.isEmpty then
        if ← part?.toList.anyM counts then no
        if part?.isNone then no
    for a in fn :: args.toList do
      let a := a.consumeMData
      if a.isLambda && lazyArg then
        lambdaTelescope a fun xs b => do
          let vars ← xs.foldlM (init := ctx.lazyVars) fun vars x => do
            return if ← holdsList x then vars.insert x.fvarId! else vars
          checkCounts {ctx with lazyVars := vars} b
      else unless ← isTypeFormer a do checkCounts ctx a
  | _ => return

/-- Elaborates without the coercions that Lean and `Clj` do not define: Lean unfolds a
    coercion, so that `check` would not see it. -/
def withoutCoercions (x : TermElabM α) : TermElabM α := do
  let classes := [``Coe, ``CoeTC, ``CoeOut, ``CoeOTC, ``CoeHead, ``CoeHTC, ``CoeTail, ``CoeHTCT, ``CoeDep, ``CoeT, ``CoeFun, ``CoeSort,
    ``MonadLift, ``MonadLiftT]
  let before := instanceExtension.getState (← getEnv)
  let mut found := #[]
  for cls in classes do
    let c ← mkConstWithFreshMVarLevels cls
    let (xs, _, _) ← forallMetaTelescopeReducing (← inferType c)
    for entry in ← before.discrTree.getUnify (mkAppN c xs) do
      let some n := entry.globalName? | continue
      let m ← moduleOf n
      unless isLean m || m == `Clj do found := found.push n
  if found.isEmpty then return ← x
  modifyEnv fun env => instanceExtension.modifyState env fun s => found.foldl (init := s) fun s n => s.eraseCore n
  resetSynthInstanceCache
  try x finally
    modifyEnv fun env => instanceExtension.modifyState env fun _ => before
    resetSynthInstanceCache

/-- `@[extern]` of a model to the Clojure function, unless a parameter or the result
    holds a value that Clojure does not give back as it is: a hash map and a hash set
    have an order of their own, and a `Char` above U+FFFF is no character. Compiled
    Lean runs the body of such a model. -/
syntax (name := cljExtern) "clj_extern" str : attr

initialize registerBuiltinAttribute {
  name := `cljExtern
  descr := "the Clojure function that a model stands for"
  applicationTime := .afterTypeChecking
  add := fun decl stx kind => do
    let hidden ← MetaM.run' do
      forallTelescope (← getConstInfo decl).type fun xs t => do
        let ts ← xs.mapM inferType
        (ts.push t).anyM (holds [``Char, `Clj.Map, `Clj.Set])
    unless hidden do Attribute.add decl `extern (← `(attr| extern $(⟨stx[1]⟩):str)) kind
}

/-- Derive `LawfulBEq` for the data types whose `BEq` instance `deriving` made. -/
elab "clj_same" : command => do
  let todo ← Command.liftTermElabM do
    let c ← mkConstWithFreshMVarLevels ``BEq
    let (xs, _, _) ← forallMetaTelescopeReducing (← inferType c)
    let entries ← (instanceExtension.getState (← getEnv)).discrTree.getUnify (mkAppN c xs)
    entries.filterMapM fun entry => do
      let some n := entry.globalName? | return none
      let m ← moduleOf n
      if isLean m || m == `Clj then return none
      let some info := (← getEnv).find? n | return none
      unless info.type.isAppOfArity ``BEq 1 do return none
      let .const t _ := info.type.appArg! | return none
      return if (← dataType? info.type.appArg!).isSome then some t else none
  for _ in todo do
    for t in todo do
      let lawful ← Command.liftTermElabM do
        let inst ← synthInstance (← mkAppM ``BEq #[mkConst t])
        return (← synthInstance? (← mkAppOptM ``LawfulBEq #[mkConst t, inst])).isSome
      unless lawful do
        let before ← get
        try
          Command.elabCommand (← `(deriving instance ReflBEq, LawfulBEq for $(mkIdent t)))
        catch _ => set before
        if (← get).messages.hasErrors && !before.messages.hasErrors then set before

/-- The body of a model that calls the functions `names` besides those of `Clj`. -/
elab "clj_body" "[" names:ident,* "]" x:term : term <= expected => do
  let e ← withoutCoercions do
    let e ← elabTermEnsuringType x expected
    synthesizeSyntheticMVarsNoPostponing
    instantiateMVars e
  if e.hasSorry then return withoutAnnotations e
  let names ← names.getElems.toList.filterMapM fun (n : TSyntax `ident) => do
    try return some (← realizeGlobalConstNoOverload n) catch _ => return none
  for d in ← getLCtx do
    unless d.isAuxDecl || d.type.isSort || (← isClass? d.type).isSome || (← isProp d.type) do checkType d.type
  checkType expected
  if (← whnf expected).isForall then fail m!"returns a function"
  check { names } e
  let e := withoutAnnotations e
  let locals := (← get).letRecsToLift.map fun l => (l.mvarId, withoutAnnotations l.val)
  checkCounts { names, self := ← getDeclName?, body := e, locals } e
  return e

end Clj.Model
