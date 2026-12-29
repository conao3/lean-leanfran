import Leanfran.Marshal.Signature
import Leanfran.Marshal.Types
import Leanfran.Marshal.Bounds
import Leanfran.Marshal.Invariant
import LeanGo.EmitGo

open Lean Meta Lean.IR
open Leanfran (camelJoin camelParts capitalizeIdent componentString sanitize stripName)

namespace LeanGo

open Leanfran.Marshal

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
  invariants : Array Invariant
  deriving Inhabited

inductive TypeKind where
  | struct (v : VariantInfo) (trivial : Option Nat)
  | enum (ctors : Array (String × String))
  | sum (vs : Array VariantInfo) (trivial : Option Nat)
  | subtype (base : Desc) (inv : Invariant) (bounds : Array (String × Int))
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
  doc? : Option String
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

def modelTypes : List Name :=
  [``Bool, ``String, ``Float, ``UInt8, ``UInt16, ``UInt32, ``UInt64, ``Int8, ``Int16, ``Int32, ``Int64,
   ``Char, ``USize, ``ISize]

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

private def constructors : Constructors Desc := {
  nat := .nat, int := .int, bool := .bool, string := .string, char := .char
  uint := .uint, sint := .sint, usize := .usize, isize := .isize
  float := .float, float32 := .float32, unit := .unit
  list := .list, array := .array, prod := .prod, except := .except, fin := .fin
}

mutual

partial def descOf (t : Lean.Expr) : MarshalM Desc := do
  let orig := (← instantiateMVars t).consumeMData
  let t ← reduceType t
  let args := t.getAppArgs
  let .const c _ := t.getAppFn | throwError "type variable `{t}`"
  if ← isProp t then throwError "proposition `{t}`"
  if isPrivateName c || (orig.getAppFn.constName?.any isPrivateName) then
    throwError "private type `{orig}`"
  if let some d ← builtin? constructors descOf (pure ∘ Desc.option) c args then return d
  if c == ``ByteArray && args.isEmpty then return .bytes
  if c == ``Subtype && orig.getAppFn.constName? != some ``Subtype then
    return ← namedDesc c t args orig.getAppFn.constName?
  match ← resolveNamed c t with
  | .named name type alias? => namedDesc name type type.getAppArgs alias?
  | .unfold type => descOf type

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
  let doc? ← Lean.findDocString? env (alias?.getD c)
  let isStruct := isStructure env c
  let mut variants : Array VariantInfo := #[]
  let mut trivial := none
  for ctor in ind.ctors do
    let (layout, ctorTy) ← constructor ctor args (some t.getAppFn.constLevels!)
    let ctorName := componentString ctor
    let v ← forallTelescopeReducing ctorTy fun fs _ => do
      let names ← fs.mapM (·.fvarId!.getUserName)
      let named := names.all (!·.hasMacroScopes)
      let mut fields : Array FieldInfo := #[]
      let reserved := ["Validate", "MarshalJSON", "UnmarshalJSON", "JSONSchema", "LeanfranDesc"]
      let mut props : NameClaims := { counts := reserved.foldl (fun m n => m.insert n 1) {} }
      let mut invs : Array Invariant := #[]
      let mut valueFvars : Array Lean.Expr := #[]
      let mut origIdx : Array Nat := #[]
      for h : i in [0:fs.size] do
        let f := fs[i]
        let ty ← inferType f
        let raw := componentString names[i]!.eraseMacroScopes
        if ← isProp ty then
          let fname := if named then raw else s!"h{i}"
          let (inv, bounds) ← readProof { root := `LeanGoGen, bounds := { fixedBounds with bytes := true } }
            cfg.strip ident ctorName fname valueFvars ty external
          for (j, b) in bounds do
            fields := fields.modify j fun fi => { fi with bounds := fi.bounds.push b }
          unless external do
            modify fun s => { s with deciders := s.deciders.push inv.decider }
          invs := invs.push inv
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
        return { doc?, ident, constructor,
                 anonymous := alias?.isNone, kind := .subtype fi.desc inv fi.bounds }
      let constructor ← if v.1.invariants.isEmpty || external || model.isSome then pure none else some <$> freshIdent ("New" ++ ident)
      return { doc?, ident, kind := .struct { v.1 with constructor } trivial, model }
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
  return { doc?, ident, decoder, kind, model }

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
      if unsupportedNamed c then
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

structure PublicSig where
  doc? : Option String
  params : Array (Parameter Desc)
  result : Desc
  io : Bool

def publicSig (name : Name) (ps : Array Param) (describe : Lean.Expr → MarshalM Desc := descOf) :
    MarshalM PublicSig := do
  let (params, result, io) ← valueSignature name ps.size
    { ident := camelJoin, reserved := goReserved, anonymous := "" } describe (keepAliases := true) (allowBaseIO := true)
  let doc? ← Lean.findDocString? (← getEnv) name
  return { doc?, params, result, io }

end LeanGo
