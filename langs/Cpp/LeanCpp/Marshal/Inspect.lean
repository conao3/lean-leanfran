import LeanCpp.Marshal.Names
import Leanfran.Csimp
import Leanfran.Marshal.Signature
import Leanfran.Marshal.Types
import Leanfran.Marshal.Invariant

/-! The public C++ types and functions of a Lean module. -/

open Lean Meta Lean.IR
open Leanfran (componentString stripName)

namespace LeanCpp.Marshal

open Leanfran.Marshal

/-- The function that runs `c`: its `@[csimp]` replacement, unless a C++ function replaces it. -/
def leanTarget (env : Environment) (c : Name) : Name :=
  let target := Leanfran.csimpTarget env c
  if (Leanfran.Csimp.target? env "cpp" target).isSome then c else target

/-- The members of every generated class. -/
def recordMembers : List String := ["to_json", "from_json", "json_schema", "validate"]

def sumMembers : List String := recordMembers ++ ["visit", "is", "get_if", "valueless_by_exception"]

/-- The namespace of the functions that only one `.cpp` file sees. -/
def implNamespace : String := "leanfran_impl"

/-- The functions that other generated files call for a type, and the namespace of the others. -/
def hookNames : List String :=
  implNamespace :: ["box", "unbox", "check", "write", "read", "schema"].map ("leanfran_" ++ ·)

/-- The generated file of a type: its namespace, and its header in an `#include` line. -/
structure Origin where
  ns : String
  header : String
  deriving Inhabited, BEq

/-- `<header>#<namespace>` -/
def Origin.ofBinding (s : String) : Origin :=
  match s.splitOn "#" with
  | [header, ns] => { ns, header }
  | _ => { ns := s, header := "" }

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
  | named (ns ident : String)
  /-- A named type in a field of a type that it contains. -/
  | boxed (ns ident : String)
  | refined (base : Desc) (id : Nat) (bounds : Array (String × Int))
  deriving Inhabited, BEq

structure Field where
  ident : String
  /-- The name in Lean, which is the key in JSON. -/
  path : String
  desc : Desc
  bounds : Array (String × Int) := #[]
  slot : String
  pos : Nat
  deriving Inhabited

structure Proof where
  invariant : Invariant
  /-- The index in `MarshalState.proofBodies`, for a type of this file. -/
  id? : Option Nat
  deriving Inhabited

structure Variant where
  /-- The name in JSON. -/
  name : String
  /-- The nested struct, and the factory or the enumerator. Both are empty for a structure. -/
  type : String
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

def TypeKind.variants : TypeKind → Array Variant
  | .record v => #[v]
  | .enumeration vs | .sum vs => vs

structure TypeDef where
  lean : Name
  origin : Origin
  ident : String
  kind : TypeKind
  external : Bool
  deriving Inhabited

structure Decider where
  invariant : Invariant
  params : Array Param
  deriving Inhabited

/-- The types that the modules of a `[[generate]]` table share. -/
structure SharedTypes where
  names : Std.HashMap Lean.Expr (Origin × String) := {}
  deriving Inhabited

structure MarshalCfg where
  module : Name
  strip : Name
  origin : Origin
  typeModules : Array (Name × Origin)
  shared : SharedTypes

structure MarshalState where
  types : Array TypeDef := #[]
  byType : Std.HashMap Lean.Expr Desc := {}
  /-- The files of the types, by the namespace and the name: files can share a namespace. -/
  origins : Std.HashMap (String × String) Origin := {}
  typeNames : Std.HashSet String := {}
  claims : Std.HashMap (String × String) Lean.Expr := {}
  proofBodies : Array Decider := #[]

abbrev MarshalM := StateRefT MarshalState (ReaderT MarshalCfg MetaM)

private def constructors : Constructors Desc := {
  nat := .nat, int := .int, bool := .bool, string := .string, char := .char
  uint := .uint, sint := .sint, usize := .usize, isize := .isize
  float := .float, float32 := .float32, unit := .unit
  list := .list, array := .array, prod := .prod, except := .except, fin := .fin
}

private def addProof (invariant : Invariant) (arity : Nat) (external : Bool) : MarshalM Proof := do
  if external then return { invariant, id? := none }
  let some ir := IR.findEnvDecl (← getEnv) invariant.decider
    | throwError "no IR for decider {invariant.decider}"
  unless ir.params.size == arity do throwError "incompatible IR for decider {invariant.decider}"
  let id := (← get).proofBodies.size
  modify fun st => { st with proofBodies := st.proofBodies.push { invariant, params := ir.params } }
  return { invariant, id? := some id }

private def readVariant (t : Lean.Expr) (args : Array Lean.Expr) (ctor : Name)
    (owner type ident : String) (external subtype : Bool) (describe : Lean.Expr → MarshalM Desc) :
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
        let (inv, bounds) ← readProof { root := .str `LeanCppGen cfg.module.toString, bounds := fixedBounds }
          cfg.strip owner (componentString ctor) (if subtype then "value" else raw) valueFvars ty external
        for (index, bound) in bounds do
          fields := fields.modify index fun field => { field with bounds := field.bounds.push bound }
        proofs := proofs.push (← addProof inv valueFvars.size external)
      else
        if (← whnf ty).isSort then throwError "constructor `{ctor}` has a type field"
        let desc ← describe ty
        let base := if subtype then "value" else snakeIdent raw
        let ident := choose base fun x => used.contains x || recordMembers.contains x
        let (slot, pos) := slotOf (layout.fieldInfo[i]?.getD .erased)
        let pos := if slot == "usize" then pos * 8
          else if slot == "obj" || slot == "none" then pos else (layout.ctorInfo.size + layout.ctorInfo.usize) * 8 + pos
        if trivial.any (·.fieldIdx == i) then trivial? := some fields.size
        used := used.insert ident
        fields := fields.push { ident, path := if subtype then "value" else raw, desc, slot, pos }
        valueFvars := valueFvars.push f
    let info := layout.ctorInfo
    return {
      name := componentString ctor, type, ident, tag := info.cidx, objCount := info.size
      scalarSize := info.usize * 8 + info.ssize, trivial?, fields, proofs }

/-- The names of the parts of `n`, with a capital first letter each. -/
def publicType (strip n : Name) : String :=
  camelIdent ("_".intercalate ((stripName strip n).components.map componentString))

def publicFunction (strip n : Name) : String :=
  snakeIdent ("_".intercalate ((stripName strip n).components.map componentString))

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
  if let some d ← builtin? constructors descOf (pure ∘ Desc.option) c args (reduceFin := true) then return d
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
  if ind.ctors.isEmpty then throwError "unsupported type `{t}` without constructors"
  let args := t.getAppArgs
  if args.size != ind.numParams then throwError "polymorphic type `{t}`"
  if c == ``Subtype && alias?.isNone then
    let v ← readVariant t args ind.ctors.head! s!"Anonymous{(← get).proofBodies.size}" "" "" false true descOf
    let some f := v.fields[0]? | throwError "subtype without a value: `{t}`"
    let some id := v.proofs[0]?.bind (·.id?) | throwError "subtype without a decider: `{t}`"
    let d := Desc.refined f.desc id f.bounds
    modify fun s => { s with byType := s.byType.insert key d }
    return d
  let source := alias?.getD c
  let bound? := (cfg.typeModules.filter fun (ns, _) => ns.isPrefixOf source && ns != source)
    |>.qsort (fun a b => a.1.components.length > b.1.components.length) |>.toList.head?
  let shared? := if bound?.isSome then none else cfg.shared.names[key]?
  let origin := ((shared?.map Prod.fst).orElse fun _ => bound?.map Prod.snd).getD cfg.origin
  -- A type of another module can be bound to another header in the namespace of this one.
  let imported := env.getModuleIdxFor? source != env.getModuleIdx? cfg.module
  let external := origin.ns != cfg.origin.ns ||
    (bound?.isSome && imported && origin.header != cfg.origin.header)
  let suffix ← if c == ``Subtype then pure "" else do
    let args ← args.filterM fun a => return !(← isProof a)
    let names ← args.mapM fun a => return Leanfran.capitalizeIdent (toString (← ppExpr a))
    pure (String.join names.toList)
  let base := publicType ((bound?.map Prod.fst).getD cfg.strip) source ++ suffix
  let names := (← get).typeNames
  let ident := (shared?.map Prod.snd).getD <|
    choose base (fun n => !external && names.contains n) (separator := "")
  if let some old := (← get).claims[(origin.ns, ident)]? then
    if old != key then throwError "C++ type name collision: `{origin.ns}::{ident}`"
  let d := Desc.named origin.ns ident
  modify fun s => { s with
    byType := s.byType.insert key d, claims := s.claims.insert (origin.ns, ident) key
    origins := s.origins.insert (origin.ns, ident) origin
    typeNames := if external then s.typeNames else s.typeNames.insert ident }
  let record := isStructure env c || c == ``Subtype
  let mut vs := #[]
  let mut used : Std.HashSet String := {}
  for ctor in ind.ctors do
    let raw := componentString ctor
    let known := used
    -- The structs `<Name>` and the factories `<name>` of two constructors can only collide together.
    let name := choose (snakeIdent raw) fun n =>
      known.contains n || sumMembers.contains n || known.contains (camelIdent n)
    let type := choose (camelIdent name) (fun n => known.contains n || n == ident) (separator := "")
    used := (used.insert name).insert type
    vs := vs.push (← readVariant t args ctor ident (if record then "" else type) (if record then "" else name)
      external (c == ``Subtype) descOf)
  let kind := if record then .record vs[0]!
    else if vs.all (fun v => v.fields.isEmpty && v.proofs.isEmpty) then .enumeration vs else .sum vs
  modify fun s => { s with types := s.types.push { lean := source, origin, ident, kind, external } }
  return d

end

/-- The named types in a type. -/
partial def Desc.names : Desc → Array (String × String)
  | .named ns ident | .boxed ns ident => #[(ns, ident)]
  | .list a | .array a | .option a | .refined a .. => a.names
  | .prod a b | .except a b => a.names ++ b.names
  | _ => #[]

/-- Whether a field of this type is in a cycle of types. -/
partial def Desc.hasBox : Desc → Bool
  | .boxed .. => true
  | .list a | .array a | .option a | .refined a .. => a.hasBox
  | .prod a b | .except a b => a.hasBox || b.hasBox
  | _ => false

private partial def Desc.box (recursive : String × String → Bool) (d : Desc) : Desc :=
  match d with
  | .named ns ident => if recursive (ns, ident) then .boxed ns ident else d
  | .list a => .list (a.box recursive)
  | .array a => .array (a.box recursive)
  | .option a => .option (a.box recursive)
  | .prod a b => .prod (a.box recursive) (b.box recursive)
  | .except a b => .except (a.box recursive) (b.box recursive)
  | .refined a id bounds => .refined (a.box recursive) id bounds
  | d => d

private def TypeKind.mapFields (f : Desc → Desc) (kind : TypeKind) : TypeKind :=
  let variant (v : Variant) := { v with fields := v.fields.map fun x => { x with desc := f x.desc } }
  match kind with
  | .record v => .record (variant v)
  | .enumeration vs => .enumeration vs
  | .sum vs => .sum (vs.map variant)

/-- Boxes the fields inside a cycle of types. `types` has every other type after those of its fields. -/
private def boxCycles (types : Array TypeDef) : Array TypeDef := Id.run do
  let fields (t : TypeDef) := t.kind.variants.flatMap fun v => v.fields.flatMap (·.desc.names)
  let edges : Std.HashMap (String × String) (Array (String × String)) :=
    types.foldl (fun m t => m.insert (t.origin.ns, t.ident) (fields t)) {}
  let mut component : Std.HashMap (String × String) Nat := {}
  for (names, i) in (SCC.scc (edges.toList.map (·.1)) fun n => (edges.getD n #[]).toList).zipIdx do
    for n in names do component := component.insert n i
  let components := component
  return types.map fun t => { t with
    kind := t.kind.mapFields (Desc.box fun n => components[n]? == components[(t.origin.ns, t.ident)]?) }

structure PublicSig where
  params : Array (Parameter Desc)
  result : Desc
  /-- The function returns an `EST.Out`. -/
  est : Bool
  /-- The error of the `EST.Out` is an `IO.Error`. -/
  io : Bool

structure PublicFn where
  source : Name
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
    { ident := snakeIdent, separator := "_", reserved := cppKeywords.toList } descOf
    (keepAliases := true) (allowBaseIO := true)
  return { params, result, est, io }

private def readPublic (types roots : Array Name) : MarshalM PublicModule := do
  let cfg ← read
  let mut skipped := #[]
  let mut functions := #[]
  let mut used : Std.HashSet String := Std.HashSet.ofList hookNames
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
      let some target := IR.findEnvDecl env (leanTarget env source) | throwError "no IR"
      let sig ← publicSig source target
      let ident := choose (publicFunction cfg.strip source) used.contains
      used := used.insert ident
      functions := functions.push { source, ident, target, sig }
    catch e =>
      setEnv env
      set saved
      skipped := skipped.push (source, ← e.toMessageData.toString)
  modify fun s => { s with types := boxCycles s.types }
  return { functions, state := ← get, skipped }

def collectPublic (module strip : Name) (types roots : Array Name) (origin : Origin)
    (typeModules : Array (Name × Origin) := #[]) (shared : SharedTypes := {}) : MetaM PublicModule := do
  let (result, _) ← (((readPublic types roots).run {}).run
    { module, strip, origin, typeModules, shared }).run'
  return result

def shareTypes (origin : Origin) (state : MarshalState) (shared : SharedTypes) : SharedTypes := Id.run do
  let mut names := shared.names
  for (key, d) in state.byType.toArray do
    if let .named ns ident := d then
      if state.origins[(ns, ident)]? == some origin then names := names.insert key (origin, ident)
  return { names }

end LeanCpp.Marshal
