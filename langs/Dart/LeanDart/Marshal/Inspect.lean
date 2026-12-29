import LeanDart.EmitDart
import LeanDart.Names
import Leanfran.Marshal.Invariant
import Leanfran.Marshal.Signature
import Leanfran.Marshal.Types

/-! The public types and signatures of a module, with the names that they have in Dart. -/

open Lean Meta Lean.IR
open Leanfran (camelJoin capitalizeIdent componentString sanitize stripName)

namespace LeanDart

open Leanfran.Marshal

/-- The members of the generated types. -/
private def typeMembers : List String := ["toJson", "fromJson", "jsonSchema", "copyWith"]

/-- The members of every enum. -/
private def enumMembers : List String := ["index", "values"]

/-- An identifier that does not start with a digit. A name without letters and digits becomes `x`. -/
private def legal (s : String) : String :=
  match s.toList with
  | [] => "x"
  | c :: _ => if c.isDigit then "x" ++ s else s

private def member (raw : String) : String := (legal (camelJoin raw)).decapitalize

private def typeName (strip n : Name) (suffix := "") : String :=
  legal (String.join ((stripName strip n).components.map (capitalizeIdent ∘ componentString)) ++ suffix) |>.capitalize

private def functionName (strip n : Name) : String :=
  member ("_".intercalate ((stripName strip n).components.map componentString))

/-- The first of `base`, `base2`, `base3` and so on that is free. -/
private def choose (base : String) (used : String → Bool) : String := Id.run do
  if !used base then return base
  let mut i := 2
  while used (base ++ toString i) do i := i + 1
  return base ++ toString i

inductive Desc where
  | nat | int | bool | string | char | float | float32 | unit | bytes
  | uint (width : Nat)
  | sint (width : Nat)
  | usize | isize
  | list (d : Desc)
  | array (d : Desc)
  | option (d : Desc)
  | prod (a b : Desc)
  | except (e a : Desc)
  | fin (n : Nat)
  /-- A type of the library with the URI, which is empty for the generated library itself. -/
  | named (uri ident : String)
  | refined (base : Desc) (id : Nat) (bounds : Array (String × Int))
  deriving Inhabited, BEq

structure Field where
  ident : String
  /-- The name in Lean and in JSON. -/
  path : String
  desc : Desc
  bounds : Array (String × Int) := #[]
  slot : String
  pos : Nat
  deriving Inhabited

structure Proof where
  invariant : Invariant
  id? : Option Nat
  deriving Inhabited

structure Variant where
  /-- The name of the class, or of the constant of an enum. -/
  ident : String
  /-- The name in JSON, which does not depend on the names that Dart reserves. -/
  json : String
  objCount : Nat
  scalarSize : Nat
  trivial? : Option Nat
  fields : Array Field
  proofs : Array Proof
  deriving Inhabited

inductive TypeKind where
  | record (variant : Variant)
  /-- A subtype with a name. -/
  | wrapper (variant : Variant)
  | enumeration (variants : Array Variant)
  | sum (variants : Array Variant)
  deriving Inhabited

structure TypeDef where
  lean : Name
  doc? : Option String
  uri : String
  ident : String
  kind : TypeKind
  deriving Inhabited

def TypeDef.external (t : TypeDef) : Bool := !t.uri.isEmpty

/-- The top-level names that the library declares for the type. -/
def TypeDef.names (t : TypeDef) : Array String :=
  match t.kind with
  | .sum vs => #[t.ident] ++ vs.map (·.ident)
  | _ => #[t.ident]

structure Decider where
  invariant : Invariant
  params : Array Param
  deriving Inhabited

/-- The file and the name of the types that the libraries of a table declare. -/
abbrev SharedTypes := Std.HashMap Lean.Expr (System.FilePath × String)

structure MarshalCfg where
  module : Name
  strip : Name
  /-- The URI of the library of each other module. -/
  typeModules : Array (Name × String)
  /-- The URI and the name of the types of other libraries. -/
  shared : Std.HashMap Lean.Expr (String × String)

structure MarshalState where
  types : Array TypeDef := #[]
  byType : Std.HashMap Lean.Expr Desc := {}
  deciders : Array Decider := #[]

abbrev MarshalM := StateRefT MarshalState (ReaderT MarshalCfg MetaM)

private def constructors : Constructors Desc := {
  nat := .nat, int := .int, bool := .bool, string := .string, char := .char
  uint := .uint, sint := .sint, usize := .usize, isize := .isize
  float := .float, float32 := .float32, unit := .unit
  list := .list, array := .array, prod := .prod, except := .except, fin := .fin }

private def addProof (invariant : Invariant) (arity : Nat) (external : Bool) : MarshalM Proof := do
  if external then return {invariant, id? := none}
  let some ir := IR.findEnvDecl (← getEnv) invariant.decider | throwError "no IR for decider {invariant.decider}"
  unless ir.params.size == arity do throwError "incompatible IR for decider {invariant.decider}"
  let id := (← get).deciders.size
  modify fun st => {st with deciders := st.deciders.push {invariant, params := ir.params}}
  return {invariant, id? := some id}

private def readVariant (t : Lean.Expr) (args : Array Lean.Expr) (ctor : Name) (owner ident json : String)
    (external subtype : Bool) (describe : Lean.Expr → MarshalM Desc) : MarshalM Variant := do
  let cfg ← read
  let (layout, ctorTy) ← constructor ctor args (some t.getAppFn.constLevels!)
  let trivial ← Compiler.LCNF.hasTrivialStructure? t.getAppFn.constName!
  forallTelescopeReducing ctorTy fun fs _ => do
    let mut fields : Array Field := #[]
    let mut values := #[]
    let mut proofs := #[]
    let mut trivial? := none
    for (f, i) in fs.zipIdx do
      let ty ← inferType f
      let n ← f.fvarId!.getUserName
      let raw := if n.hasMacroScopes then s!"a{i}" else componentString n.eraseMacroScopes
      if ← isProp ty then
        let (invariant, bounds) ← readProof {root := .str `LeanDartGen cfg.module.toString, bounds := fixedBounds}
          cfg.strip owner json (if subtype then "value" else raw) values ty external
        for (index, bound) in bounds do
          fields := fields.modify index fun field => {field with bounds := field.bounds.push bound}
        proofs := proofs.push (← addProof invariant fields.size external)
      else
        if (← whnf ty).isSort then throwError "constructor `{ctor}` has a type field"
        let desc ← describe ty
        let reserved := reservedWords ++ objectMembers ++ typeMembers ++ [owner, ident]
        let ident := choose (if subtype then "value" else member raw) fun x =>
          reserved.contains x || fields.any (·.ident == x)
        let (slot, pos) := slotOf (layout.fieldInfo[i]?.getD .erased)
        let pos := match slot with
          | "usize" => (pos - layout.ctorInfo.size) * 8
          | "obj" | "none" => pos
          | _ => layout.ctorInfo.usize * 8 + pos
        if trivial.any (·.fieldIdx == i) then trivial? := some fields.size
        fields := fields.push {ident, path := if subtype then "value" else raw, desc, slot, pos}
        values := values.push f
    let info := layout.ctorInfo
    return {ident, json, objCount := info.size, scalarSize := info.usize * 8 + info.ssize, trivial?, fields, proofs}

mutual

partial def descOf (ty : Lean.Expr) : MarshalM Desc := do
  let orig := (← instantiateMVars ty).consumeMData
  let t ← reduceType orig
  let args := t.getAppArgs
  let .const c _ := t.getAppFn | throwError "type variable `{t}`"
  if ← isProp t then throwError "proposition `{t}`"
  if isPrivateName c || orig.getAppFn.constName?.any isPrivateName then throwError "private type `{orig}`"
  if c == ``ByteArray then return .bytes
  if let some d ← builtin? constructors descOf (pure ∘ Desc.option) c args then return d
  if c == ``Subtype && orig.getAppFn.constName? != some ``Subtype then
    return ← namedDesc c t orig.getAppFn.constName?
  match ← resolveNamed c t with
  | .named name type alias? => namedDesc name type alias?
  | .unfold type => descOf type

private partial def namedDesc (c : Name) (t : Lean.Expr) (alias? : Option Name) : MarshalM Desc := do
  let key := alias?.map (fun n => mkApp (mkConst n) t) |>.getD t
  if let some d := (← get).byType[key]? then return d
  let cfg ← read
  let env ← getEnv
  let some (.inductInfo ind) := env.find? c | throwError "unsupported type `{t}`"
  if ind.numIndices != 0 then throwError "indexed type `{t}`"
  if isClass env c then throwError "type class `{t}`"
  if ind.ctors.isEmpty then throwError "unsupported type `{t}` without constructors"
  let args := t.getAppArgs
  if args.size != ind.numParams then throwError "polymorphic type `{t}`"
  let subtype := c == ``Subtype
  if subtype && alias?.isNone then
    let v ← readVariant t args ind.ctors.head! s!"Anonymous{(← get).deciders.size}" "" "mk" false true descOf
    let some f := v.fields[0]? | throwError "subtype without a value: `{t}`"
    let some id := v.proofs[0]?.bind (·.id?) | throwError "subtype without a decider: `{t}`"
    let d := Desc.refined f.desc id f.bounds
    modify fun s => {s with byType := s.byType.insert key d}
    return d
  let source := alias?.getD c
  -- The longest namespace comes first.
  let bound := (cfg.typeModules.filter fun (ns, _) => ns.isPrefixOf source && ns != source)
    |>.qsort (fun a b => a.1.components.length > b.1.components.length) |>.toList.head?
  let suffix ← if subtype then pure "" else do
    let args ← args.filterM fun a => return !(← isProof a)
    let names ← args.mapM fun a => return capitalizeIdent (toString (← ppExpr a))
    pure (String.join names.toList)
  let (uri, ident) := match bound, cfg.shared[key]? with
    | some (ns, uri), _ => (uri, typeName (if uri.isEmpty then cfg.strip else ns) source suffix)
    | none, some target => target
    | none, none => ("", typeName cfg.strip source suffix)
  let external := !uri.isEmpty
  let d := Desc.named uri ident
  modify fun s => {s with byType := s.byType.insert key d}
  let mut raws : Array (Name × String) := #[]
  for ctor in ind.ctors do
    let json := choose (capitalizeIdent (componentString ctor)) fun x => raws.any (·.2 == x)
    raws := raws.push (ctor, json)
  let read (ctor : Name) (name json : String) := readVariant t args ctor ident name json external subtype descOf
  let kind ← if subtype then pure (.wrapper (← read ind.ctors.head! ident ident))
    else if isStructure env c then pure (.record (← read ind.ctors.head! ident ident))
    else do
      let vs ← raws.mapM fun (ctor, json) => read ctor (ident ++ typeName .anonymous (.mkSimple (componentString ctor))) json
      if vs.all fun v => v.fields.isEmpty && v.proofs.isEmpty then
        let mut constants := #[]
        for ((ctor, _), v) in raws.zip vs do
          let reserved := reservedWords ++ objectMembers ++ typeMembers ++ enumMembers ++ [ident]
          let name := choose (member (componentString ctor)) fun x =>
            reserved.contains x || constants.any fun (v : Variant) => v.ident == x
          constants := constants.push {v with ident := name}
        pure (.enumeration constants)
      else pure (.sum vs)
  let doc? ← Lean.findDocString? env source
  modify fun s => {s with types := s.types.push {doc?, lean := source, uri, ident, kind}}
  return d

end

structure PublicSig where
  params : Array (Parameter Desc)
  result : Desc
  /-- Whether the result is one of `EIO`. -/
  est : Bool
  /-- Whether the error of the `EIO` is `IO.Error`. -/
  io : Bool

/-- Whether the function takes the state of the world. -/
def PublicSig.effectful (sig : PublicSig) : Bool :=
  sig.params.any fun | .world => true | _ => false

structure PublicFn where
  source : Name
  doc? : Option String
  ident : String
  target : Decl
  sig : PublicSig

structure PublicModule where
  functions : Array PublicFn
  skipped : Array (Name × String)
  state : MarshalState

private def publicSig (source : Name) (decl : Decl) : MarshalM PublicSig := do
  let io ← withSignature source decl.params.size (m := MetaM) fun sig =>
    return sig.reduced.getAppFn.constName? == some `EST.Out &&
      sig.reduced.getAppArgs[0]!.constName? == some ``IO.Error
  let (params, result, est) ← valueSignature source decl.params.size
    {ident := member, reserved := reservedWords} descOf (keepAliases := true) (allowBaseIO := true)
  return {params, result, est, io}

private def readPublic (facade : String) (types roots : Array Name) : MarshalM PublicModule := do
  let cfg ← read
  let mut skipped := #[]
  let mut functions : Array PublicFn := #[]
  for type in types do
    let saved ← get
    let env ← getEnv
    try discard <| descOf (← mkConstWithLevelParams type)
    catch e =>
      setEnv env
      set saved
      skipped := skipped.push (type, ← e.toMessageData.toString)
  for source in roots do
    let saved ← get
    let env ← getEnv
    try
      if isPrivateName source then throwError "private definition `{source}`"
      let some target := IR.findEnvDecl env (leanTarget env source) | throwError "no IR"
      let sig ← publicSig source target
      let ident := choose (functionName cfg.strip source) fun x =>
        (facade :: reservedWords ++ objectMembers).contains x || functions.any (·.ident == x)
      let doc? ← Lean.findDocString? env source
      functions := functions.push {doc?, source, ident, target, sig}
    catch e =>
      setEnv env
      set saved
      skipped := skipped.push (source, ← e.toMessageData.toString)
  return {functions, skipped, state := ← get}

/-- The public functions and types of a module. -/
def collectPublic (module strip : Name) (facade : String) (types roots : Array Name)
    (typeModules : Array (Name × String)) (shared : Std.HashMap Lean.Expr (String × String)) : MetaM PublicModule :=
  (·.1) <$> ((readPublic facade types roots).run {}).run {module, strip, typeModules, shared}

/-- The first problem of the top-level names. Dart has one namespace for the facade, the types and the variants of a
    library, and a renamed type would depend on the other declarations of the module. The message ends with `advice`. -/
def nameConflict? (facade advice : String) (types : Array TypeDef) : Option String := Id.run do
  let mut owners : Std.HashMap (String × String) String := Std.HashMap.ofList [(("", facade), "the facade")]
  for t in types do
    for name in t.names do
      if !t.external && isReserved name then
        return s!"the Dart name {name} of {t.lean} is reserved; {advice}"
      if let some other := owners[(t.uri, name)]? then
        return s!"the Dart name {name} belongs to both {other} and {t.lean}; {advice}"
      owners := owners.insert (t.uri, name) t.lean.toString
  return none

/-- Adds the types that the library `file` declares. -/
def shareTypes (file : System.FilePath) (state : MarshalState) (shared : SharedTypes) : SharedTypes :=
  state.byType.fold (init := shared) fun shared key d =>
    match d with
    | .named "" ident => shared.insert key (file, ident)
    | _ => shared

end LeanDart
