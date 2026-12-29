import LeanKotlin.EmitKotlin
import Leanfran.Marshal.Signature
import Leanfran.Marshal.Types
import Leanfran.Marshal.Invariant

open Lean Meta Lean.IR
open Leanfran (camelJoin capitalizeIdent componentString stripName)

namespace LeanKotlin

open Leanfran.Marshal

/-- The hard keywords, which name nothing without backquotes. -/
def kotlinKeywords : List String :=
  ("as break class continue do else false for fun if in interface is null object package return super this " ++
    "throw true try typealias typeof val var when while").splitOn " "

/-- Members that every object inherits on the JVM. -/
private def objectMembers : List String :=
  "clone equals finalize getClass hashCode notify notifyAll toString wait".splitOn " "

/-- Members of the generated types. -/
private def typeMembers : List String :=
  "toJson fromJson jsonSchema codec copy".splitOn " "

/-- A name without backquotes. The prefix `Lf_` belongs to the imports of the generated file. -/
def validIdentifier (name : String) : Bool :=
  let start (c : Char) := c.isAlpha || c == '_'
  name.toList.head?.any start && name.toList.all (fun c => start c || c.isDigit) &&
    name.toList.any (· != '_') && !name.startsWith "Lf_" && !kotlinKeywords.contains name

def validPackage (pkg : String) : Bool :=
  (pkg.splitOn ".").all validIdentifier

/-- A package and the object of another module. -/
def validBinding (path : String) : Bool :=
  path.contains '.' && validPackage path

private def legalStem (s : String) : String :=
  let s := String.ofList (s.toList.map fun c => if c.isAlphanum || c == '_' then c else '_')
  if s.toList.all (· == '_') || s.front.isDigit then "x" ++ s else s

/-- The object of a module, unless an option sets it. -/
def outputName (module : Name) : String :=
  legalStem (capitalizeIdent (componentString module))

private def publicType (strip n : Name) : String :=
  (legalStem (String.join ((stripName strip n).components.map (capitalizeIdent ∘ componentString)))).capitalize

private def publicFunction (strip n : Name) : String :=
  legalStem (camelJoin ("_".intercalate ((stripName strip n).components.map componentString)))

/-- A type name that is neither the object of every type nor a private object of the generated file. A number at the
    end would leave `Ir0` one of them. -/
private def typeName (name : String) : String :=
  let digits := (name.toList.reverse.takeWhile Char.isDigit).length
  let stem := (name.dropEnd digits).toString
  if ["Companion", "ConstLock"].contains name || (digits > 0 && ["Ir", "Const", "Codecs"].contains stem) then name ++ "_"
  else name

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
  | named (pkg ident : String)
  | refined (base : Desc) (id : Nat) (bounds : Array (String × Int))
  deriving Inhabited, BEq, ToJson, FromJson

private def Desc.slots : Desc → Nat
  | .usize | .isize | .float | .uint 64 | .sint 64 => 2
  | .fin n => if n > 2^31 && n <= 2^63 then 2 else 1
  | .refined base _ _ => base.slots
  | _ => 1

structure Field where
  ident : String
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
  ctor : Name
  ident : String
  /-- The name in JSON, which does not depend on the names that Kotlin reserves. -/
  json : String
  tag : Nat
  objCount : Nat
  scalarSize : Nat
  trivial? : Option Nat
  fields : Array Field
  proofs : Array Proof
  deriving Inhabited

inductive TypeKind where
  | record (variant : Variant)
  | enumeration (variants : Array Variant)
  | sum (variants : Array Variant)
  deriving Inhabited

structure TypeDef where
  lean : Name
  doc? : Option String
  /-- The qualified name of the object with the type. -/
  pkg : String
  ident : String
  kind : TypeKind
  external : Bool
  deriving Inhabited

structure Decider where
  invariant : Invariant
  args : Array Desc
  params : Array Param
  deriving Inhabited

structure SharedTypes where
  names : Std.HashMap Lean.Expr (String × String) := {}

structure MarshalCfg where
  module : Name
  strip : Name
  /-- The qualified name of the object of the module. -/
  pkg : String
  typeModules : Array (Name × String)
  shared : SharedTypes

structure MarshalState where
  types : Array TypeDef := #[]
  byType : Std.HashMap Lean.Expr Desc := {}
  classNames : Std.HashSet String := {}
  claims : Std.HashMap (String × String) Lean.Expr := {}
  deciders : Array Name := #[]
  proofBodies : Array Decider := #[]

abbrev MarshalM := StateRefT MarshalState (ReaderT MarshalCfg MetaM)

private def constructors : Constructors Desc := {
  nat := .nat, int := .int, bool := .bool, string := .string, char := .char
  uint := .uint, sint := .sint, usize := .usize, isize := .isize
  float := .float, float32 := .float32, unit := .unit
  list := .list, array := .array, prod := .prod, except := .except, fin := .fin
}

private def addProof (invariant : Invariant) (fields : Array Field) (external : Bool) :
    MarshalM Proof := do
  if external then return { invariant, id? := none }
  let env ← getEnv
  let some ir := IR.findEnvDecl env invariant.decider
    | throwError "no IR for decider {invariant.decider}"
  let args := invariant.args.map (fun i => fields[i]!.desc)
  unless ir.params.size == args.size do throwError "incompatible IR for decider {invariant.decider}"
  let id := (← get).proofBodies.size
  modify fun st => { st with
    deciders := st.deciders.push invariant.decider
    proofBodies := st.proofBodies.push { invariant, args, params := ir.params } }
  return { invariant, id? := some id }

private def readVariant (t : Lean.Expr) (args : Array Lean.Expr) (ctor : Name)
    (owner leanCtor variant json : String) (external subtype : Bool) (describe : Lean.Expr → MarshalM Desc) :
    MarshalM Variant := do
  let cfg ← read
  let (layout, ctorTy) ← constructor ctor args (some t.getAppFn.constLevels!)
  let trivial ← Compiler.LCNF.hasTrivialStructure? t.getAppFn.constName!
  forallTelescopeReducing ctorTy fun fs _ => do
    let mut fields : Array Field := #[]
    let mut valueFvars := #[]
    let mut proofs := #[]
    let mut trivial? := none
    let mut used : Std.HashSet String := {}
    for (f, i) in fs.zipIdx do
      let ty ← inferType f
      let n ← f.fvarId!.getUserName
      let raw := if n.hasMacroScopes then s!"a{i}" else componentString n.eraseMacroScopes
      if ← isProp ty then
        let proofName := if subtype then "value" else raw
        let (inv, bounds) ← readProof { root := .str `LeanKotlinGen cfg.module.toString, bounds := fixedBounds }
          cfg.strip owner leanCtor proofName valueFvars ty external
        for (index, bound) in bounds do
          fields := fields.modify index fun field => { field with bounds := field.bounds.push bound }
        proofs := proofs.push (← addProof inv fields external)
      else
        if (← whnf ty).isSort then throwError "constructor `{ctor}` has a type field"
        let d ← describe ty
        let base := if subtype then "value" else (legalStem (camelJoin raw)).decapitalize
        let ident := choose base (fun x => used.contains x || (kotlinKeywords ++ objectMembers ++ typeMembers).contains x)
        let (slot, pos) := slotOf (layout.fieldInfo[i]?.getD .erased)
        let pos := if slot == "usize" then (pos - layout.ctorInfo.size) * 8
          else if slot == "obj" || slot == "none" then pos else layout.ctorInfo.usize * 8 + pos
        if trivial.any (·.fieldIdx == i) then trivial? := some fields.size
        used := used.insert ident
        fields := fields.push { ident, path := if subtype then "value" else raw, desc := d, slot, pos }
        valueFvars := valueFvars.push f
    let info := layout.ctorInfo
    return {
      ctor, ident := variant, json, tag := info.cidx, objCount := info.size
      scalarSize := info.usize * 8 + info.ssize, trivial?, fields, proofs }

mutual

partial def descOf (ty : Lean.Expr) : MarshalM Desc := do
  let orig := (← instantiateMVars ty).consumeMData
  let t ← reduceType orig
  let args := t.getAppArgs
  let .const c _ := t.getAppFn | throwError "type variable `{t}`"
  if ← isProp t then throwError "proposition `{t}`"
  if isPrivateName c || orig.getAppFn.constName?.any isPrivateName then
    throwError "private type `{orig}`"
  if c == ``ByteArray then return .bytes
  if let some d ← builtin? constructors descOf (pure ∘ Desc.option) c args then return d
  if c == ``Subtype && orig.getAppFn.constName? != some ``Subtype then
    return ← namedDesc c t orig.getAppFn.constName?
  match ← resolveNamed c t with
  | .named name type alias? => namedDesc name type alias?
  | .unfold type => descOf type

private partial def namedDesc (c : Name) (t : Lean.Expr) (alias? : Option Name) :
    MarshalM Desc := do
  let key := alias?.map (fun n => mkApp (mkConst n) t) |>.getD t
  if let some d := (← get).byType[key]? then return d
  let cfg ← read
  let env ← getEnv
  let some (.inductInfo ind) := env.find? c | throwError "unsupported type `{t}`"
  if ind.numIndices != 0 then throwError "indexed type `{t}`"
  if isClass env c then throwError "type class `{t}`"
  let args := t.getAppArgs
  if args.size != ind.numParams then throwError "polymorphic type `{t}`"
  if c == ``Subtype && alias?.isNone then
    let v ← readVariant t args ind.ctors.head! s!"Anonymous{(← get).proofBodies.size}" "mk" "" "" false true descOf
    let some f := v.fields[0]? | throwError "subtype without a value: `{t}`"
    let some id := v.proofs[0]?.bind (·.id?) | throwError "subtype without a decider: `{t}`"
    let d := Desc.refined f.desc id f.bounds
    modify fun s => { s with byType := s.byType.insert key d }
    return d
  let source := alias?.getD c
  let ext := (cfg.typeModules.filter (fun (ns, _) => ns.isPrefixOf source && ns != source))
    |>.qsort (fun a b => a.1.components.length > b.1.components.length) |>.toList.head?
  let target := if ext.isSome then none else cfg.shared.names[key]?
  let external := match target, ext with
    | some (pkg, _), _ => pkg != cfg.pkg
    | _, some (_, pkg) => pkg != cfg.pkg
    | _, _ => false
  let package := (target.map Prod.fst).getD ((ext.map Prod.snd).getD cfg.pkg)
  let suffix ← if c == ``Subtype then pure "" else do
    let args ← args.filterM fun a => return !(← isProof a)
    let names ← args.mapM fun a => return capitalizeIdent (toString (← ppExpr a))
    pure (String.join names.toList)
  let base := typeName (legalStem (publicType ((ext.map Prod.fst).getD cfg.strip) source ++ suffix))
  let names := (← get).classNames
  let ident := (target.map Prod.snd).getD <|
    typeName <| choose base (fun n => n.toLower == ((package.splitOn ".").getLast!).toLower ||
      (!external && names.contains n.toLower))
  if let some old := (← get).claims[(package, ident.toLower)]? then
    if old != key then throwError "Kotlin class name collision: `{package}.{ident}`"
  let d := Desc.named package ident
  modify fun s => { s with
    byType := s.byType.insert key d, claims := s.claims.insert (package, ident.toLower) key,
    classNames := if external then s.classNames else s.classNames.insert ident.toLower }
  let mut vs := #[]
  let mut used : Std.HashSet String := {}
  let mut jsonNames : Std.HashSet String := {}
  for ctor in ind.ctors do
    let raw := componentString ctor
    let name := typeName <| choose (typeName (publicType .anonymous (Name.mkSimple raw))) fun n =>
      used.contains n.toLower || n.toLower == ident.toLower
    let json := choose (capitalizeIdent raw) jsonNames.contains
    used := used.insert name.toLower
    jsonNames := jsonNames.insert json
    vs := vs.push (← readVariant t args ctor ident raw name json external (c == ``Subtype) descOf)
  let kind := if isStructure env c || c == ``Subtype then .record vs[0]!
    else if vs.all (fun v => v.fields.isEmpty && v.proofs.isEmpty) && !vs.isEmpty then .enumeration vs else .sum vs
  if vs.isEmpty then throwError "unsupported type `{t}` without constructors"
  for v in vs do
    -- `copy` also takes the receiver, one mask for each 32 default arguments and a marker.
    let slots := v.fields.foldl (fun n f => n + f.desc.slots) 0
    if slots + (v.fields.size + 31) / 32 + 2 > 255 then
      throwError "Kotlin constructor parameter slot limit (255 with those of `copy`)"
  let doc? ← Lean.findDocString? env source
  modify fun s => { s with types := s.types.push { doc?, lean := source, pkg := package, ident, kind, external } }
  return d

end

structure PublicSig where
  params : Array (Parameter Desc)
  result : Desc
  est : Bool
  io : Bool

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
  let io ← withSignature source decl.params.size (m := MetaM) fun sig => do
    return sig.reduced.getAppFn.constName? == some `EST.Out &&
      sig.reduced.getAppArgs[0]!.constName? == some ``IO.Error
  let (params, result, est) ← valueSignature source decl.params.size
    { ident := fun s => legalStem (camelJoin s), separator := "",
      reserved := kotlinKeywords, anonymous := "_" } descOf (keepAliases := true) (allowBaseIO := true)
  let slots := params.foldl (fun count p => match p with | .value _ d => count + d.slots | _ => count) 0
  -- The receiver takes one of the 255 parameter slots of a JVM method.
  if slots > 254 then throwError "Kotlin parameter slot limit (254)"
  return { params, result, est, io }

private def readPublic (types roots : Array Name) : MarshalM PublicModule := do
  let cfg ← read
  let mut skipped := #[]
  let mut functions := #[]
  let mut methodNames : Std.HashSet String := {}
  for ty in types do
    let saved ← get
    let env ← getEnv
    try
      discard <| descOf (← mkConstWithLevelParams ty)
    catch e =>
      setEnv env
      set saved
      skipped := skipped.push (ty, ← e.toMessageData.toString)
  for source in roots do
    let saved ← get
    let env ← getEnv
    try
      if isPrivateName source then throwError "private definition `{source}`"
      let targetName := leanTarget env source
      let some target := IR.findEnvDecl env targetName | throwError "no IR"
      let sig ← publicSig source target
      let ident := choose (publicFunction cfg.strip source)
        (fun x => methodNames.contains x || (kotlinKeywords ++ objectMembers).contains x)
      methodNames := methodNames.insert ident
      let doc? ← Lean.findDocString? env source
      functions := functions.push { doc?, source, ident, target, sig }
    catch e =>
      setEnv env
      set saved
      skipped := skipped.push (source, ← e.toMessageData.toString)
  return {functions, skipped, state := ← get}

/-- The public functions and types of a module, whose object has the qualified name `owner`. -/
def collectPublic (module strip : Name) (types roots : Array Name) (owner : String)
    (typeModules : Array (Name × String) := #[]) (shared : SharedTypes := {}) : MetaM PublicModule :=
  (·.1) <$> ((readPublic types roots).run {}).run {module, strip, pkg := owner, typeModules, shared}

def shareTypes (pkg : String) (state : MarshalState) (shared : SharedTypes) : SharedTypes := Id.run do
  let mut names := shared.names
  for (key, d) in state.byType.toArray do
    if let .named p ident := d then
      if p == pkg then names := names.insert key (p, ident)
  return { names }

end LeanKotlin
