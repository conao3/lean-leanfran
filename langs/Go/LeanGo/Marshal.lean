import LeanGo.EmitGo

open Lean Meta Lean.IR
open Leanfran (componentString sanitize stripName)

namespace LeanGo

def camelParts (s : String) : List String :=
  ((sanitize s).splitOn "_").filter (!·.isEmpty)

def camelJoin (s : String) : String :=
  match camelParts s with
    | [] => ""
    | p :: ps => p.decapitalize ++ String.join (ps.map String.capitalize)

def goReserved : List String :=
  ("break default func interface select case defer go map struct chan else goto package switch " ++
    "const fallthrough if range type continue for import return var any append bool byte cap clear " ++
    "close comparable complex complex64 complex128 copy delete error false float32 float64 imag int " ++
    "int8 int16 int32 int64 iota len make max min new nil panic print println real recover rune string " ++
    "true uint uint8 uint16 uint32 uint64 uintptr").splitOn " "

def goIdent (s : String) : String :=
  if s.isEmpty || s.front.isDigit then "X" ++ s else s

def publicMethod (strip n : Name) : String :=
  goIdent (String.join ((stripName strip n).components.map ((·.capitalize) ∘ camelJoin ∘ componentString)))

def collisionLabel : String := "Go name collision: "

structure NameClaims where
  counts : Std.HashMap String Nat := {}
  used : Std.HashSet String := {}

def NameClaims.claim (claims : NameClaims) (base : String) : String × NameClaims := Id.run do
  let mut count := claims.counts.getD base (if goReserved.contains base then 1 else 0) + 1
  let mut name := if count == 1 then base else s!"{base}{count}"
  while claims.used.contains name do
    count := count + 1
    name := s!"{base}{count}"
  return (name, { counts := claims.counts.insert base count, used := claims.used.insert name })

inductive Desc where
  | nat | int | bool | char | string | float | float32 | unit | bytes
  | uint (bits : Nat)
  | sint (bits : Nat)
  | usize | isize
  | hostInt (signed : Bool)
  | list (d : Desc)
  | array (d : Desc)
  | option (d : Desc)
  | prod (a b : Desc)
  | except (e a : Desc)
  | fin (n : Nat)
  | named (ident : String)
  | foreign (ns ident : String)
  | opaque (ident : String)
  deriving Inhabited, BEq

structure FieldInfo where
  key : String
  property : String
  slot : String
  pos : Nat
  desc : Desc
  omitNone : Bool := false
  flat : Bool := false
  bounds : Array (String × Int) := #[]
  /-- The Lean type that `//leanfran:model` functions read, empty for a type that they cannot read. -/
  lean : String := ""
  deriving Inhabited

structure InvInfo where
  field : String
  prop : String
  decider : Name
  args : Array Nat
  deriving Inhabited

structure VariantInfo where
  name : String
  ident : String
  constructor : Option String := none
  cidx : Nat
  size : Nat
  usize : Nat
  ssize : Nat
  positional : Bool
  fields : Array FieldInfo
  invariants : Array InvInfo
  deriving Inhabited

inductive TypeKind where
  | struct (v : VariantInfo) (trivial : Option Nat)
  | enum (ctors : Array (String × String))
  | sum (vs : Array VariantInfo) (trivial : Option Nat)
  | subtype (base : Desc) (inv : InvInfo) (bounds : Array (String × Int))
  deriving Inhabited

structure ModelSpec where
  lean : String
  path : String
  name : String
  fields : Std.TreeMap String String := {}
  cases : Std.TreeMap String String := {}
  plain : Bool := false
  restricted : Bool := false
  deriving Inhabited

partial def Desc.modelField (d : Desc) (shape : String) : Desc :=
  if shape == "int" then .hostInt true
  else if shape == "uint" then .hostInt false
  else match d with
    | .array a => .array (a.modelField (shape.drop 2).toString)
    | .option a => .option (a.modelField (shape.drop 1).toString)
    | _ => d

structure TypeDef where
  ident : String
  kind : TypeKind
  anonymous : Bool := false
  constructor : Option String := none
  decoder : Option String := none
  model : Option ModelSpec := none
  deriving Inhabited

structure SharedTypes where
  names : Std.HashMap Lean.Expr (String × String) := {}
  defs : Std.HashMap (String × String) TypeDef := {}

structure MarshalCfg where
  strip : Name
  typeModules : Array (Name × String) := #[]
  models : Array ModelSpec := #[]
  shared : SharedTypes := {}
  module : Name := .anonymous
  goPath : String := ""
  hosts : Array String := #[]

structure MarshalState where
  types : Array TypeDef := #[]
  byType : Std.HashMap Lean.Expr Desc := {}
  idents : NameClaims := {}
  foreignTypes : Std.HashMap (String × String) TypeDef := {}
  deciders : Array Name := #[]
  subtypes : Nat := 0
  opaqueTypes : Array String := #[]
  opaqueByType : Std.HashMap Lean.Expr Desc := {}

abbrev MarshalM := StateRefT MarshalState (ReaderT MarshalCfg MetaM)

def capitalizeIdent (s : String) : String :=
  let parts := camelParts s
  String.join (parts.map String.capitalize)

def typeIdentOf (strip c : Name) (args : Array String) : String :=
  let comps := (stripName strip c).components.map componentString
  let base := String.join (comps.map capitalizeIdent)
  let base := base ++ String.join (args.toList.map capitalizeIdent)
  goIdent base.capitalize

partial def reservedWithLeanPrefix (reserved : List String) (name : String) : Bool :=
  reserved.contains name ||
    (name.startsWith "Lean" && reservedWithLeanPrefix reserved (name.drop 4).toString)

def reserveNames (reserved : List String) (name : String) : String :=
  if reservedWithLeanPrefix reserved name then "Lean" ++ name else name

def packagePublicName (base : String) : String :=
  reserveNames ["Handle", "Value"] base

def freshIdent (base : String) : MarshalM String := do
  let base := packagePublicName base
  let st ← get
  let (nm, claims) := st.idents.claim base
  modify fun s => { s with idents := claims }
  return nm

def deciderName (ident ctor field : String) : MetaM Name := do
  let n := Name.str (.str (.str (.str .anonymous "LeanGoGen") ident) ctor) (field ++ "_decide")
  let env ← getEnv
  if !env.contains n then return n
  let mut i := 2
  while env.contains (.num n i) do i := i + 1
  return .num n i

def compileDecider (name : Name) (args : Array Lean.Expr) (prop : Lean.Expr) : MetaM Unit := do
  let dec ← try mkDecide prop
    catch _ => throwError "no `Decidable` instance for the proposition `{prop}`"
  let value ← instantiateMVars (← mkLambdaFVars args dec)
  if value.hasFVar || value.hasMVar then throwError "the proposition `{prop}` depends on a proof field"
  let type ← inferType value
  addAndCompile (.defnDecl { name, levelParams := [], type, value, hints := .opaque, safety := .safe })

def literalInt? (e : Lean.Expr) : MetaM (Option Int) := do
  let e ← instantiateMVars e
  if let some i := e.int? then return some i
  if let some n ← (evalNat e).run then return some (Int.ofNat n)
  return none

/-- The value of an integer literal of type `t`, which wraps around in the types of fixed width. -/
def fixedLiteral (t : Lean.Expr) (c : Int) : MetaM (Option Int) := do
  match (← whnfR t).getAppFnArgs with
  | (``UInt8, _) => return some (c.emod (2 ^ 8))
  | (``UInt16, _) => return some (c.emod (2 ^ 16))
  | (``UInt32, _) => return some (c.emod (2 ^ 32))
  | (``UInt64, _) | (``USize, _) => return some (c.emod (2 ^ 64))
  | (``Int8, _) => return some (c.bmod (2 ^ 8))
  | (``Int16, _) => return some (c.bmod (2 ^ 16))
  | (``Int32, _) => return some (c.bmod (2 ^ 32))
  | (``Int64, _) | (``ISize, _) => return some (c.bmod (2 ^ 64))
  | (``Fin, #[n]) => return (← (evalNat n).run).map fun n => c.emod n
  | _ => return some c

def boundOf (v : Lean.Expr) (p : Lean.Expr) : MetaM (Option (String × Int)) := do
  let p := p.consumeMData
  let (op, a, b) ← match p.getAppFnArgs with
    | (``LT.lt, #[_, _, a, b]) => pure ("lt", a, b)
    | (``LE.le, #[_, _, a, b]) => pure ("le", a, b)
    | (``GT.gt, #[_, _, a, b]) => pure ("gt", a, b)
    | (``GE.ge, #[_, _, a, b]) => pure ("ge", a, b)
    | _ => return none
  let lenKind (e : Lean.Expr) : Option String := match e.getAppFnArgs with
    | (``String.length, #[x]) => if x == v then some "Length" else none
    | (``List.length, #[_, x]) => if x == v then some "Items" else none
    | (``ByteArray.size, #[x]) => if x == v then some "Items" else none
    | (``Array.size, #[_, x]) => if x == v then some "Items" else none
    | _ => none
  let flip : String → String
    | "lt" => "gt" | "le" => "ge" | "gt" => "lt" | _ => "le"
  let isNumericView (e : Lean.Expr) : Bool :=
    let e := match e.getAppFnArgs with | (``Int.ofNat, #[x]) => x | _ => e
    e == v || match e.getAppFnArgs with
      | (n, #[x]) =>
        ([``UInt8.toNat, ``UInt16.toNat, ``UInt32.toNat, ``UInt64.toNat,
          ``Int8.toInt, ``Int16.toInt, ``Int32.toInt, ``Int64.toInt].contains n) && x == v
      | _ => false
  let (op, target, lit) := if isNumericView a || (lenKind a).isSome then (op, a, b) else (flip op, b, a)
  let some c ← literalInt? lit | return none
  if let some k := lenKind target then
    return some <| match op with
      | "lt" => (s!"max{k}", c - 1)
      | "le" => (s!"max{k}", c)
      | "gt" => (s!"min{k}", c + 1)
      | _ => (s!"min{k}", c)
  unless isNumericView target do return none
  let some c ← if target == v then fixedLiteral (← inferType v) c else pure (some c) | return none
  return some <| match op with
    | "lt" => ("exclusiveMaximum", c)
    | "le" => ("maximum", c)
    | "gt" => ("exclusiveMinimum", c)
    | _ => ("minimum", c)

def slotOf : Compiler.LCNF.CtorFieldInfo → String × Nat
  | .object i _ => ("obj", i)
  | .usize i => ("usize", i)
  | .scalar sz off ty =>
    let s := match ty.constName?, sz with
      | some ``Float, _ => "f64"
      | some ``Float32, _ => "f32"
      | _, 1 => "u8"
      | _, 2 => "u16"
      | _, 4 => "u32"
      | _, _ => "u64"
    (s, off)
  | _ => ("none", 0)

def ppProp (strip : Name) (e : Lean.Expr) : MetaM String := do
  let f ← withTheReader Core.Context (fun c => { c with currNamespace := strip, openDecls := [] }) <|
    withOptions (fun o => o.setBool `pp.piBinderTypes false |>.setBool `pp.funBinderTypes false) (ppExpr e)
  return toString f

def modelTypes : List Name :=
  [``Bool, ``String, ``Float, ``UInt8, ``UInt16, ``UInt32, ``UInt64, ``Int8, ``Int16, ``Int32, ``Int64,
   ``Char, ``USize, ``ISize]

/-- A type of `modelTypes`, a type with constructors, or an array of one, with the definitions unfolded that `unfold`
    unfolds. -/
partial def modelTypeBy (unfold : Lean.Expr → MetaM Lean.Expr) (t : Lean.Expr) : MetaM String := do
  let t := (← unfold (← instantiateMVars t)).consumeMData
  match t.getAppFnArgs with
  | (``Array, #[a]) =>
    let item ← modelTypeBy unfold a
    return if item.isEmpty then "" else s!"Array {item}"
  | (``Fin, #[_]) => return "Fin"
  | (c, #[]) =>
    if modelTypes.contains c then return c.toString
    let some (.inductInfo _) := (← getEnv).find? c | return ""
    return c.toString
  | _ => return ""

/-- The type of a field as the model of a Go function writes it, after `=` for a definition that unfolds to it and has
    its own instances. -/
def modelType (t : Lean.Expr) : MetaM String := do
  let direct ← modelTypeBy whnfR t
  if !direct.isEmpty then return direct
  let unfolded ← modelTypeBy whnf t
  return if unfolded.isEmpty then "" else "=" ++ unfolded

def unsupportedTypes : List Name :=
  [``FloatArray, ``Thunk, ``Task, ``IO.Ref, ``Decidable, ``String.Pos.Raw, ``Substring,
   ``String.Slice]

def unsupportedRoots : List Name := [`Std, `Lean, `IO, `EStateM, `ST, `System]

mutual

partial def descOf (t : Lean.Expr) : MarshalM Desc := do
  let t ← instantiateMVars t
  let orig := t.consumeMData
  let t ← whnfR t
  let t := t.consumeMData
  if t.isForall then throwError "function type `{t}`"
  if t.isSort then throwError "type argument `{t}`"
  let args := t.getAppArgs
  let .const c _ := t.getAppFn | throwError "type variable `{t}`"
  if ← isProp t then throwError "proposition `{t}`"
  if isPrivateName c || (orig.getAppFn.constName?.any isPrivateName) then
    throwError "private type `{orig}`"
  match c, args with
  | ``Nat, #[] => return .nat
  | ``Int, #[] => return .int
  | ``Bool, #[] => return .bool
  | ``String, #[] => return .string
  | ``Char, #[] => return .char
  | ``UInt8, #[] => return .uint 8
  | ``UInt16, #[] => return .uint 16
  | ``UInt32, #[] => return .uint 32
  | ``UInt64, #[] => return .uint 64
  | ``USize, #[] => return .usize
  | ``Int8, #[] => return .sint 8
  | ``Int16, #[] => return .sint 16
  | ``Int32, #[] => return .sint 32
  | ``Int64, #[] => return .sint 64
  | ``ISize, #[] => return .isize
  | ``Float, #[] => return .float
  | ``Float32, #[] => return .float32
  | ``Unit, #[] | ``PUnit, #[] => return .unit
  | ``ByteArray, #[] => return .bytes
  | ``List, #[a] => return .list (← descOf a)
  | ``Array, #[a] => return .array (← descOf a)
  | ``Option, #[a] => return .option (← descOf a)
  | ``Prod, #[a, b] => return .prod (← descOf a) (← descOf b)
  | ``Except, #[e, a] => return .except (← descOf e) (← descOf a)
  | ``Fin, #[n] =>
    let some v ← (evalNat (← instantiateMVars n)).run
      | throwError "`Fin` with a bound that is not a literal: `{n}`"
    return .fin v
  | _, _ =>
    if c == ``Subtype && orig.getAppFn.constName? != some ``Subtype then
      return ← namedDesc c t args orig.getAppFn.constName?
    if t.hasFVar then throwError "type `{t}` of a type parameter"
    if unsupportedTypes.contains c || unsupportedRoots.contains c.getRoot then throwError "unsupported type `{t}`"
    match (← getEnv).find? c with
    | some (.defnInfo _) =>
      let some u ← unfoldDefinition? t | throwError "unsupported type `{t}`"
      let u ← whnfR u
      if u.getAppFn.constName? == some ``Subtype then namedDesc ``Subtype u u.getAppArgs (some c)
      else descOf u
    | some (.inductInfo _) => namedDesc c t args none
    | _ => throwError "unsupported type `{t}`"

partial def namedDesc (c : Name) (t : Lean.Expr) (args : Array Lean.Expr) (alias? : Option Name) :
    MarshalM Desc := do
  let key := alias?.map (fun n => mkApp (mkConst n) t) |>.getD t
  if let some d := (← get).byType[key]? then return d
  let env ← getEnv
  let cfg ← read
  let some (.inductInfo ind) := env.find? c | throwError "unsupported type `{t}`"
  if ind.numIndices != 0 then throwError "indexed type `{t}`"
  if isClass env c then throwError "type class `{t}`"
  if args.size != ind.numParams then throwError "polymorphic type `{t}`"
  let paramArgs ← args[:ind.numParams].toArray.filterM fun a => return !(← isProof a)
  let names ← if c == ``Subtype then pure #[] else paramArgs.mapM fun a => return toString (← ppExpr a)
  if let some model := cfg.models.find? (fun m => m.lean.toName == c) then
    let ident ← freshIdent ("Model" ++ typeIdentOf .anonymous c #[])
    let d := Desc.named ident
    modify fun s => { s with byType := s.byType.insert key d }
    let td ← typeDef c t args ident alias? false (some model)
    modify fun s => { s with types := s.types.push td }
    return d
  if c != ``Subtype || alias?.isSome then
    let source := alias?.getD c
    if let some (ns, spec) := cfg.typeModules.find? fun (ns, _) => ns.isPrefixOf source && source != ns then
      let ident := packagePublicName (typeIdentOf ns source names)
      let d := Desc.foreign spec ident
      modify fun s => { s with byType := s.byType.insert key d }
      let td ← typeDef c t args ident alias? true
      modify fun s => { s with foreignTypes := s.foreignTypes.insert (spec, ident) td }
      return d
  if let some (path, ident) := cfg.shared.names[key]? then
    return .foreign path ident
  let base ← if c == ``Subtype then
      match alias? with
      | some n => pure (typeIdentOf cfg.strip n #[])
      | none =>
        let k := (← get).subtypes
        modify fun s => { s with subtypes := k + 1 }
        pure s!"Subtype{k}"
    else
      pure (typeIdentOf cfg.strip c names)
  let ident ← freshIdent base
  let d := Desc.named ident
  modify fun s => { s with byType := s.byType.insert key d }
  let td ← typeDef c t args ident alias? false
  modify fun s => { s with types := s.types.push td }
  return d

partial def typeDef (c : Name) (t : Lean.Expr) (args : Array Lean.Expr) (ident : String) (alias? : Option Name)
    (external : Bool) (model : Option ModelSpec := none) : MarshalM TypeDef := do
  let env ← getEnv
  let cfg ← read
  let some (.inductInfo ind) := env.find? c | throwError "unsupported type `{t}`"
  let isStruct := isStructure env c
  let mut variants : Array VariantInfo := #[]
  let mut trivial := none
  for ctor in ind.ctors do
    let some (.ctorInfo ci) := env.find? ctor | throwError "unknown constructor {ctor}"
    let layout ← Compiler.LCNF.getCtorLayout ctor
    let levels := t.getAppFn.constLevels!
    let ctorTy ← instantiateForall (ci.type.instantiateLevelParams ci.levelParams levels) args[:ci.numParams]
    let ctorName := componentString ctor
    let v ← forallTelescopeReducing ctorTy fun fs _ => do
      let names ← fs.mapM (·.fvarId!.getUserName)
      let named := names.all (!·.hasMacroScopes)
      let mut fields : Array FieldInfo := #[]
      let reserved := ["Validate", "MarshalJSON", "UnmarshalJSON", "JSONSchema", "LeanfranDesc"]
      let mut props : NameClaims := { counts := reserved.foldl (fun m n => m.insert n 1) {} }
      let mut invs : Array InvInfo := #[]
      let mut valueFvars : Array Lean.Expr := #[]
      let mut origIdx : Array Nat := #[]
      for h : i in [0:fs.size] do
        let f := fs[i]
        let ty ← inferType f
        let raw := componentString names[i]!.eraseMacroScopes
        if ← isProp ty then
          let ty := ty.headBeta
          for h : j in [0:valueFvars.size] do
            if let some b ← boundOf valueFvars[j] ty then
              fields := fields.modify j fun fi => { fi with bounds := fi.bounds.push b }
          let fname := if named then raw else s!"h{i}"
          let dn ← deciderName ident ctorName (sanitize fname)
          unless external do
            compileDecider dn valueFvars ty
            modify fun s => { s with deciders := s.deciders.push dn }
          let prop ← ppProp cfg.strip ty
          invs := invs.push { field := fname, prop, decider := dn, args := (List.range valueFvars.size).toArray }
          continue
        if (← whnf ty).isSort then throwError "the constructor `{ctor}` has a type field `{raw}`"
        let d ← descOf ty
        let d := if let some m := model then d.modelField (m.fields.getD raw "") else d
        let optKey := isStruct && raw.endsWith "?" && raw.length > 1 && (match d with | .option _ => true | _ => false)
        let key := if !named then s!"a{fields.size}" else if optKey then (raw.dropEndWhile (· == '?')).copy else raw
        let (property, claims) := props.claim (goIdent (capitalizeIdent key))
        props := claims
        let property := if model.isSome then raw else property
        let flat := isStruct && (isSubobjectField? env c names[i]!).isSome
        let (slot, pos) := slotOf (layout.fieldInfo[i]?.getD .erased)
        fields := fields.push { key, property, slot, pos, desc := d, omitNone := optKey, flat, lean := ← modelType ty }
        valueFvars := valueFvars.push f
        origIdx := origIdx.push i
      let info := layout.ctorInfo
      return ({ name := ctorName, ident := "", cidx := info.cidx, size := info.size, usize := info.usize, ssize := info.ssize,
                positional := !named, fields, invariants := invs : VariantInfo }, origIdx)
    variants := variants.push v.1
    let info ← Compiler.LCNF.hasTrivialStructure? c
    trivial := info.bind fun ti => v.2.findIdx? (· == ti.fieldIdx)
    if isStruct then
      if c == ``Subtype then
        let some fi := v.1.fields[0]? | throwError "a subtype without a value: `{t}`"
        let some inv := v.1.invariants[0]? | throwError "a subtype without a property: `{t}`"
        let constructor ← if alias?.isNone || external then pure none else some <$> freshIdent ("New" ++ ident)
        return { ident, constructor,
                 anonymous := alias?.isNone, kind := .subtype fi.desc inv fi.bounds }
      let constructor ← if v.1.invariants.isEmpty || external || model.isSome then pure none else some <$> freshIdent ("New" ++ ident)
      return { ident, kind := .struct { v.1 with constructor } trivial, model }
  let kind ← if variants.size == 1 && model.isNone then do
      let v := variants[0]!
      let constructor ← if external || v.invariants.isEmpty then pure none else some <$> freshIdent ("New" ++ ident)
      pure (.sum #[{ v with ident, constructor }] trivial)
    else if variants.all (fun v => v.fields.isEmpty && v.invariants.isEmpty) then
      let ctors ← variants.mapM fun v => do
        let base := ident ++ capitalizeIdent v.name
        let ident ← if external || model.isSome then pure base else freshIdent base
        pure ((model.bind (fun m => m.cases.get? v.name)).getD v.name, ident)
      pure (TypeKind.enum ctors)
    else do
      let vs ← variants.mapM fun v => do
        let base := goIdent (ident ++ capitalizeIdent v.name)
        let ctor ← if external then pure base else freshIdent base
        let constructor ← if external || v.invariants.isEmpty then pure none else some <$> freshIdent ("New" ++ ctor)
        return { v with ident := ctor, constructor }
      pure (.sum vs trivial)
  let decoder ← match kind with
    | .sum vs _ => if external || vs.size == 1 then pure none else some <$> freshIdent ("Unmarshal" ++ ident)
    | _ => pure none
  return { ident, decoder, kind, model }

end

partial def handleDescOf (type : Lean.Expr) : MarshalM Desc := do
  let state ← get
  let env ← getEnv
  try return ← descOf type
  catch e =>
    if (← e.toMessageData.toString).startsWith collisionLabel then throw e
    setEnv env
    set state
  let t := (← whnfR (← instantiateMVars type)).consumeMData
  if let some desc := (← get).opaqueByType[t]? then return desc
  let .const c _ := t.getAppFn | throwError "unsupported handle type `{t}`"
  let args := t.getAppArgs
  match c, args with
  | ``List, #[a] => return .list (← handleDescOf a)
  | ``Array, #[a] => return .array (← handleDescOf a)
  | ``Option, #[a] => return .option (← handleDescOf a)
  | ``Prod, #[a, b] => return .prod (← handleDescOf a) (← handleDescOf b)
  | ``Except, #[e, a] => return .except (← handleDescOf e) (← handleDescOf a)
  | _, _ =>
    if t.hasFVar || (← isProp t) || isPrivateName c ||
        (type.getAppFn.constName?.any isPrivateName) then
      throwError "unsupported handle type `{t}`"
    let hashMap := c == `Std.HashMap || c == `Std.DHashMap
    unless hashMap do
      if unsupportedTypes.contains c || unsupportedRoots.contains c.getRoot then
        throwError "unsupported handle type `{t}`"
      let some (.inductInfo ind) := env.find? c | throwError "unsupported handle type `{t}`"
      unless ind.numIndices == 0 && ind.numParams == args.size && !isClass env c do
        throwError "unsupported handle type `{t}`"
    let names ← (if hashMap then args[:2].toArray else args).mapM fun arg => return toString (← ppExpr arg)
    let ident ← freshIdent (typeIdentOf (← read).strip c names)
    let desc := Desc.opaque ident
    modify fun s => { s with opaqueByType := s.opaqueByType.insert t desc, opaqueTypes := s.opaqueTypes.push ident }
    return desc

partial def Desc.convertible : Desc → Bool
  | .opaque _ => false
  | .list d | .array d | .option d => d.convertible
  | .prod a b | .except a b => a.convertible && b.convertible
  | _ => true

inductive ParamKind where
  | value (name : String) (d : Desc)
  | world
  deriving Inhabited

structure PublicSig where
  params : Array ParamKind
  result : Desc
  io : Bool

def publicSig (name : Name) (ps : Array Param) (describe : Lean.Expr → MarshalM Desc := descOf) :
    MarshalM PublicSig := do
  let some ci := (← getEnv).find? name | throwError "unknown constant {name}"
  forallBoundedTelescope ci.type ps.size fun xs body => do
    if xs.size != ps.size then
      throwError "the IR has {ps.size} parameters but the type has {xs.size} binders"
    let reduced ← whnfR body
    let io := reduced.getAppFn.constName? == some `EST.Out
    if io then
      let errTy := reduced.getAppArgs[0]!.constName?
      unless errTy == some ``IO.Error do throwError "`EIO` with an error type other than `IO.Error`"
    let mut params := #[]
    let mut used : Std.HashSet String := {}
    for h : i in [0:xs.size] do
      let x := xs[i]
      let ldecl ← x.fvarId!.getDecl
      if io && i + 1 == xs.size then params := params.push .world; continue
      if ← isProp ldecl.type then throwError "takes a proof argument `{ldecl.userName}`"
      if (← whnf ldecl.type).isSort then throwError "polymorphic (takes the type `{ldecl.userName}`)"
      if ldecl.binderInfo.isInstImplicit then throwError "takes an instance argument `{ldecl.type}`"
      let d ← describe ldecl.type
      let base := if ldecl.userName.hasMacroScopes then s!"arg{i}"
        else camelJoin (componentString ldecl.userName.eraseMacroScopes)
      let base := if base.isEmpty then s!"arg{i}" else base
      let mut nm := base
      let mut k := if goReserved.contains base then 2 else 1
      while used.contains nm || goReserved.contains nm do
        nm := s!"{base}{k}"; k := k + 1
      used := used.insert nm
      params := params.push (.value nm d)
    let result ← if io then describe reduced.getAppArgs[2]! else describe body
    return { params, result, io }

end LeanGo
