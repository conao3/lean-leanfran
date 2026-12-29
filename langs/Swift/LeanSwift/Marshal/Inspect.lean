import LeanSwift.EmitSwift
import Leanfran.Marshal.Signature
import Leanfran.Marshal.Types
import Leanfran.Marshal.Invariant

open Lean Meta Lean.IR
open Leanfran (camelJoin capitalizeIdent componentString stripName)

namespace LeanSwift

open Leanfran.Marshal

def swiftKeywords : List String :=
  ("_ associatedtype class deinit enum extension fileprivate func import init inout internal let " ++
    "open operator private precedencegroup protocol public rethrows static struct subscript typealias " ++
    "var break case catch continue default defer do else fallthrough for guard if in repeat return " ++
    "throw switch where while as Any false is nil self Self super throws true try Type Protocol " ++
    "actor async await borrowing consuming distributed isolated macro nonisolated package some any " ++
    "each sending ownership convenience dynamic final lazy mutating override required weak unowned").splitOn " "

def reservedNames : List String :=
  swiftKeywords ++ ("Swift Leanfran RT LeanVal LeanObj TailCall LeanCodec LeanShape LeanField LeanVariant LeanProof LeanJsonValue " ++
    "LeanNat LeanInt LeanUnit LeanBytes LeanPair LeanExcept LeanIOError ValidationError StaleError " ++
    "Bool Int UInt String Double Float Unicode Optional Array UInt8 UInt16 UInt32 UInt64 Int8 Int16 " ++
    "Int32 Int64 Hashable Sendable Equatable Error Never").splitOn " "

private def recordAccessors : List String :=
  ["toJson", "fromJson", "jsonSchema", "hash", "hashValue", "description", "_codec", "_shape"]

def validIdentifier (s : String) : Bool :=
  !s.isEmpty && (s.front.isAlpha || s.front == '_') &&
    s.toList.all (fun c => c.isAlphanum || c == '_') && !reservedNames.contains s

def validBinding (s : String) : Bool :=
  (s.splitOn ".").length == 2 && (s.splitOn ".").all validIdentifier

private def legalStem (s : String) : String :=
  let s := String.ofList (s.toList.map fun c => if c.isAlphanum || c == '_' then c else '_')
  if s.isEmpty || !s.front.isAlpha then "x" ++ s else s

def publicClass (strip n : Name) : String :=
  (legalStem (String.join ((stripName strip n).components.map (capitalizeIdent ∘ componentString)))).capitalize

def publicMethod (strip n : Name) : String :=
  (publicClass strip n).decapitalize

private def safeClass (name : String) : Bool :=
  !reservedNames.contains name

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
  deriving Inhabited, BEq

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
    (owner leanCtor variant : String) (external subtype : Bool) (describe : Lean.Expr → MarshalM Desc) :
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
        let (inv, bounds) ← readProof { root := .str `LeanSwiftGen cfg.module.toString, bounds := fixedBounds }
          cfg.strip owner leanCtor proofName valueFvars ty external
        for (index, bound) in bounds do
          fields := fields.modify index fun field => { field with bounds := field.bounds.push bound }
        proofs := proofs.push (← addProof inv fields external)
      else
        if (← whnf ty).isSort then throwError "constructor `{ctor}` has a type field"
        let d ← describe ty
        let base := if subtype then "value" else legalStem (camelJoin raw)
        let ident := choose base (fun x => used.contains x || (reservedNames ++ recordAccessors).contains x)
        let (slot, pos) := slotOf (layout.fieldInfo[i]?.getD .erased)
        let pos := if slot == "usize" then pos * 8
          else if slot == "obj" || slot == "none" then pos else (layout.ctorInfo.size + layout.ctorInfo.usize) * 8 + pos
        if trivial.any (·.fieldIdx == i) then trivial? := some fields.size
        used := used.insert ident
        fields := fields.push { ident, path := if subtype then "value" else raw, desc := d, slot, pos }
        valueFvars := valueFvars.push f
    let info := layout.ctorInfo
    return {
      ctor, ident := variant, tag := info.cidx, objCount := info.size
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
    let v ← readVariant t args ind.ctors.head! s!"Anonymous{(← get).proofBodies.size}" "mk" "" false true descOf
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
  let base := legalStem <| publicClass ((ext.map Prod.fst).getD cfg.strip) source ++ suffix
  let names := (← get).classNames
  let ident := (target.map Prod.snd).getD <|
    choose base (fun n => !safeClass n || n == (package.splitOn ".").getLast! || (!external && names.contains n.toLower))
  if let some old := (← get).claims[(package, ident.toLower)]? then
    if old != key then throwError "Swift class name collision: `{package}.{ident}`"
  let d := Desc.named package ident
  modify fun s => { s with
    byType := s.byType.insert key d, claims := s.claims.insert (package, ident.toLower) key,
    classNames := if external then s.classNames else s.classNames.insert ident.toLower }
  let mut vs := #[]
  let mut used : Std.HashSet String := {}
  for ctor in ind.ctors do
    let raw := componentString ctor
    let name := choose (publicMethod .anonymous (Name.mkSimple raw)) (fun n =>
      !safeClass n || recordAccessors.contains n || used.contains n.toLower)
    used := used.insert name.toLower
    vs := vs.push (← readVariant t args ctor ident raw name external (c == ``Subtype) descOf)
  let kind := if isStructure env c || c == ``Subtype then .record vs[0]!
    else if vs.all (fun v => v.fields.isEmpty && v.proofs.isEmpty) && !vs.isEmpty then .enumeration vs else .sum vs
  if vs.isEmpty then throwError "unsupported type `{t}` without constructors"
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
      reserved := reservedNames ++ recordAccessors, anonymous := "_" } descOf (keepAliases := true) (allowBaseIO := true)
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
      let base := publicMethod cfg.strip source
      let internalName := ["f", "core", "apply", "bridge", "init", "v"].any fun stem =>
        base.startsWith stem && (base.drop stem.length).toString.toNat?.isSome
      let ident := choose (if internalName then base ++ "_" else base)
        (fun x => methodNames.contains x || (reservedNames ++ recordAccessors).contains x)
      methodNames := methodNames.insert ident
      let doc? ← Lean.findDocString? env source
      functions := functions.push { doc?, source, ident, target, sig }
    catch e =>
      setEnv env
      set saved
      skipped := skipped.push (source, ← e.toMessageData.toString)
  let state ← get
  return { functions, state, skipped }

def collectPublic (module strip : Name) (types roots : Array Name) (packageName : String)
    (typeModules : Array (Name × String) := #[]) (shared : SharedTypes := {}) : MetaM PublicModule := do
  let (result, _) ← (((readPublic types roots).run {}).run
    { module, strip, pkg := packageName, typeModules, shared }).run'
  return result

def shareTypes (pkg : String) (state : MarshalState) (shared : SharedTypes) : SharedTypes := Id.run do
  let mut names := shared.names
  for (key, d) in state.byType.toArray do
    if let .named p ident := d then
      if p == pkg then names := names.insert key (p, ident)
  return { names }

end LeanSwift
