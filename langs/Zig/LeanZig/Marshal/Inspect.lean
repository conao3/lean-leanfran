import LeanZig.EmitZig
import Leanfran.Marshal.Invariant
import Leanfran.Marshal.Signature
import Leanfran.Marshal.Types

/-! # The public types and functions of a Lean module

Reads the types of public definitions and the layouts of their constructors. A definition that has no typed function
in Zig is skipped with the reason. -/

open Lean Meta Lean.IR
open Leanfran (capitalizeIdent componentString sanitize snakeCase stripName)

namespace LeanZig

open Leanfran.Marshal

/-! ## Names -/

/-- Names of the declarations in every generated file, and of the variables in a public function. -/
private def fileNames : List String := [
  "std", "lf", "rt", "V", "raw", "generator_version", "leanfran_block", "static", "del", "stepClosure", "runMain",
  "StringLit", "NatLit", "h", "cx"]

/-- Names of parameters and variables in the other functions. -/
private def localNames : List String := [
  "r", "v", "i", "x", "p", "n", "c", "args_", "text_", "chars_", "limbs_", "step_", "arity_", "fixed_", "list_",
  "code_", "source_", "unit_"]

/-- The stems of the numbered names, such as `f12` and `x_3`. -/
private def numberedNames : List String :=
  ["f", "s", "str", "nat", "apply", "init_", "lazy_", "x_", "a_", "t_", "decide_", "desc_"]

/-- Whether a parameter of a public function cannot have the name. -/
def isFileName (s : String) : Bool :=
  fileNames.contains s || s.startsWith "lean_" || numberedNames.any fun stem =>
    s.startsWith stem && (s.drop stem.length).toString.toNat?.isSome

/-- Whether a public declaration cannot have the name: Zig rejects a local name that the file declares too. -/
def isModuleName (s : String) : Bool := isFileName s || localNames.contains s

/-- `base`, or the first free name of `base ++ sep`, `base ++ sep ++ "2"` and so on. -/
def choose (base sep : String) (used : String → Bool) : String := Id.run do
  if !used base then return base
  if !sep.isEmpty && !used (base ++ sep) then return base ++ sep
  let mut i := 2
  while used (base ++ sep ++ toString i) do i := i + 1
  return base ++ sep ++ toString i

/-- The name of a field or a tag. -/
def memberName (lean : String) : String :=
  let s := snakeCase (sanitize lean)
  if s.startsWith "leanfran_" then s ++ "_" else s

def typeName (strip n : Name) : String :=
  String.join ((stripName strip n).components.map (capitalizeIdent ∘ componentString))

/-- The Lean name. A name of several components becomes one word, such as `innerValue`. -/
def functionName (strip n : Name) : String :=
  match (stripName strip n).components.map (sanitize ∘ componentString) with
  | [] => ""
  | [s] => s
  | s :: rest => s.decapitalize ++ String.join (rest.map String.capitalize)

/-- The name of a type in a JSON Schema, where it is a part of a URI. An application keeps its arguments without
    parentheses, which their arities determine. -/
def schemaName (text : String) : String := Id.run do
  let mut out := ""
  for c in text.toList do
    if c.isAlphanum || c == '.' || c == '_' then out := out.push c
    else if c.isWhitespace then unless out.endsWith "-" do out := out.push '-'
    else if c != '(' && c != ')' then out := out ++ s!"_u{String.ofList (Nat.toDigits 16 c.toNat)}_"
  return out

/-! ## Descriptions -/

inductive Desc where
  | nat | int | bool | string | char | float | float32 | unit | bytes
  | uint (width : Nat)
  | sint (width : Nat)
  | list (d : Desc)
  | array (d : Desc)
  | option (d : Desc)
  | prod (a b : Desc)
  | except (e a : Desc)
  | fin (n : Nat)
  /-- A generated type. `file?` is the operand of `@import` unless this module defines it. -/
  | named (file? : Option String) (ident : String)
  /-- An anonymous subtype, whose Zig type is that of `base`. -/
  | refined (base : Desc) (decider : Nat) (bounds : Array (String × Int))
  deriving Inhabited, BEq

structure Field where
  lean : String
  ident : String
  desc : Desc
  bounds : Array (String × Int) := #[]
  /-- The kind of the slot and its index, or its offset in bytes after the start of the object fields. -/
  slot : String
  pos : Nat
  deriving Inhabited

structure Variant where
  lean : String
  ident : String
  tag : Nat
  objCount : Nat
  scalarSize : Nat
  trivial? : Option Nat
  fields : Array Field
  /-- Indices of `MarshalState.deciders`. -/
  deciders : Array Nat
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
  /-- The name in a JSON Schema. -/
  schema : String
  ident : String
  kind : TypeKind
  deriving Inhabited

/-- A compiled `Decidable` instance. -/
structure Decider where
  invariant : Invariant
  /-- Whether the proposition is that of an anonymous subtype. -/
  anonymous : Bool
  params : Array Param
  deriving Inhabited

/-- The types that the modules of a table define, each with its file. -/
structure SharedTypes where
  names : Std.HashMap Lean.Expr (String × String) := {}

structure MarshalCfg where
  module : Name
  strip : Name
  /-- The file of this module. -/
  file : String
  typeModules : Array (Name × String)
  shared : SharedTypes
  /-- Two names of one type that are the same in Zig. This stops the generation, and no definition is skipped. -/
  clash : IO.Ref (Option String)

structure MarshalState where
  types : Array TypeDef := #[]
  byType : Std.HashMap Lean.Expr Desc := {}
  typeNames : Std.HashSet String := {}
  deciders : Array Decider := #[]

abbrev MarshalM := StateRefT MarshalState (ReaderT MarshalCfg MetaM)

/-! ## Files -/

/-- The segments of a path without `.` and `..` where possible. -/
private def segments (path : String) : List String :=
  let step (acc : List String) (s : String) := match s, acc with
    | ".", _ => acc
    | "", _ :: _ => acc
    | "..", a :: rest => if a == ".." || a.isEmpty then s :: acc else rest
    | _, _ => s :: acc
  ((path.splitOn "/").foldl step []).reverse

/-- The operand of `@import` for `target` in `file`. -/
def relativeImport (file target : String) : String :=
  let rec go : List String → List String → List String
    | a :: as, b :: bs => if a == b && !bs.isEmpty then go as bs else (a :: as).map (fun _ => "..") ++ b :: bs
    | as, bs => as.map (fun _ => "..") ++ bs
  "/".intercalate (go (segments file).dropLast (segments target))

/-- Whether `target` in `@import` is `file` itself. -/
private def importsItself (file target : String) : Bool :=
  segments ("/".intercalate ((segments file).dropLast ++ [target])) == segments file

/-! ## Types -/

private def constructors : Constructors Desc := {
  nat := .nat, int := .int, bool := .bool, string := .string, char := .char
  uint := .uint, sint := .sint, usize := .uint 64, isize := .sint 64
  float := .float, float32 := .float32, unit := .unit
  list := .list, array := .array, prod := .prod, except := .except, fin := .fin }

private def addDecider (invariant : Invariant) (anonymous : Bool) : MarshalM Nat := do
  let some ir := IR.findEnvDecl (← getEnv) invariant.decider | throwError "no IR for decider {invariant.decider}"
  unless ir.params.size == invariant.args.size do throwError "incompatible IR for decider {invariant.decider}"
  let id := (← get).deciders.size
  modify fun st => {st with deciders := st.deciders.push {invariant, anonymous, params := ir.params}}
  return id

/-- Fails for the whole module if `ident` is already a name of the type, with the Lean names of both. -/
private def claim (used : Std.HashMap String Name) (ident : String) (lean : Name) :
    MarshalM (Std.HashMap String Name) := do
  if let some other := used[ident]? then
    let message := s!"'{other}' and '{lean}' have the same name in Zig: {ident}"
    (← read).clash.modify (·.or (some message))
    throwError message
  return used.insert ident lean

private def readVariant (t : Lean.Expr) (args : Array Lean.Expr) (ctor source : Name) (owner : String)
    (external subtype anonymous : Bool) (describe : Lean.Expr → MarshalM Desc) : MarshalM Variant := do
  let cfg ← read
  let (layout, ctorTy) ← constructor ctor args (some t.getAppFn.constLevels!)
  let trivial ← Compiler.LCNF.hasTrivialStructure? t.getAppFn.constName!
  let leanCtor := componentString ctor
  forallTelescopeReducing ctorTy fun fs _ => do
    let mut fields : Array Field := #[]
    let mut values := #[]
    let mut deciders := #[]
    let mut trivial? := none
    let mut used : Std.HashMap String Name := {}
    for (f, i) in fs.zipIdx do
      let ty ← inferType f
      let n ← f.fvarId!.getUserName
      let raw := if subtype then "value" else if n.hasMacroScopes then s!"a{i}" else componentString n.eraseMacroScopes
      if ← isProp ty then
        let (invariant, bounds) ← readProof {root := .str `LeanZigGen cfg.module.toString, bounds := fixedBounds}
          cfg.strip owner leanCtor raw values ty external
        for (index, bound) in bounds do
          fields := fields.modify index fun field => {field with bounds := field.bounds.push bound}
        unless external do deciders := deciders.push (← addDecider invariant anonymous)
      else
        if (← whnf ty).isSort then throwError "constructor `{ctor}` has a type field"
        let desc ← describe ty
        let ident := memberName raw
        used ← claim used ident (.str source raw)
        let info := layout.ctorInfo
        let (slot, pos) := match layout.fieldInfo[i]?.getD .erased with
          | .object i _ => ("object", i)
          | .usize i => ("scalar", 8 * i)
          | .scalar _ offset _ => ("scalar", 8 * (info.size + info.usize) + offset)
          | _ => ("", 0)
        if trivial.any (·.fieldIdx == i) then trivial? := some fields.size
        fields := fields.push {lean := raw, ident, desc, slot, pos}
        values := values.push f
    let info := layout.ctorInfo
    return {
      lean := leanCtor, ident := memberName leanCtor, tag := info.cidx, objCount := info.size
      scalarSize := info.usize * 8 + info.ssize, trivial?, fields, deciders }

mutual

partial def descOf (ty : Lean.Expr) : MarshalM Desc := do
  let orig := (← instantiateMVars ty).consumeMData
  let t ← reduceType orig
  let args := t.getAppArgs
  let .const c _ := t.getAppFn | throwError "type variable `{t}`"
  if ← isProp t then throwError "proposition `{t}`"
  if isPrivateName c || orig.getAppFn.constName?.any isPrivateName then throwError "private type `{orig}`"
  if c == ``ByteArray then return .bytes
  if let some d ← builtin? constructors descOf (pure ∘ Desc.option) c args then
    if let .fin n := d then unless n < 2 ^ 64 do throwError "`Fin` with a bound above 64 bits: `{n}`"
    return d
  if c == ``Subtype && orig.getAppFn.constName? != some ``Subtype then
    return ← namedDesc c t orig.getAppFn.constName?
  match ← resolveNamed c t with
  | .named name type alias? => namedDesc name type alias?
  | .unfold type => descOf type

private partial def namedDesc (c : Name) (t : Lean.Expr) (alias? : Option Name) : MarshalM Desc := do
  let key := (alias?.map fun n => mkApp (mkConst n) t).getD t
  if let some d := (← get).byType[key]? then return d
  let cfg ← read
  let env ← getEnv
  let some (.inductInfo ind) := env.find? c | throwError "unsupported type `{t}`"
  if ind.numIndices != 0 then throwError "indexed type `{t}`"
  if isClass env c then throwError "type class `{t}`"
  let args := t.getAppArgs
  if args.size != ind.numParams then throwError "polymorphic type `{t}`"
  if ind.ctors.isEmpty then throwError "unsupported type `{t}` without constructors"
  if c == ``Subtype && alias?.isNone then
    let v ← readVariant t args ind.ctors.head! c s!"Anonymous{(← get).deciders.size}" false true true descOf
    let some f := v.fields[0]? | throwError "subtype without a value: `{t}`"
    let some id := v.deciders[0]? | throwError "subtype without a decider: `{t}`"
    let d := Desc.refined f.desc id f.bounds
    modify fun s => {s with byType := s.byType.insert key d}
    return d
  let source := alias?.getD c
  let bound? := (cfg.typeModules.filter fun (ns, _) => ns.isPrefixOf source && ns != source)
    |>.qsort (fun a b => a.1.components.length > b.1.components.length) |>.toList.head?
  let shared? := if bound?.isSome then none else cfg.shared.names[key]?
  let file? := match bound?, shared? with
    | some (_, target), _ => if importsItself cfg.file target then none else some target
    | none, some (file, _) => if file == cfg.file then none else some (relativeImport cfg.file file)
    | none, none => none
  let suffix ← if c == ``Subtype then pure "" else do
    let args ← args.filterM fun a => return !(← isProof a)
    pure (String.join (← args.mapM fun a => return capitalizeIdent (toString (← ppExpr a))).toList)
  let base := typeName ((bound?.map (·.1)).getD cfg.strip) source ++ suffix
  let names := (← get).typeNames
  let ident := (shared?.map (·.2)).getD <|
    choose base "" fun s => isModuleName s || (file?.isNone && names.contains s)
  let d := Desc.named file? ident
  modify fun s => {s with
    byType := s.byType.insert key d
    typeNames := if file?.isSome then s.typeNames else s.typeNames.insert ident}
  let mut vs := #[]
  let mut used : Std.HashMap String Name := {}
  let record := isStructure env c || c == ``Subtype
  for ctor in ind.ctors do
    let v ← readVariant t args ctor (if record then source else ctor) ident file?.isSome (c == ``Subtype) false descOf
    unless record do used ← claim used v.ident ctor
    vs := vs.push v
  if file?.isSome then return d
  let kind := if record then .record vs[0]!
    else if vs.all fun v => v.fields.isEmpty && v.deciders.isEmpty then .enumeration vs else .sum vs
  let schema ← if alias?.isSome then pure (source.toString (escape := false)) else ppType t
  let schema := schemaName schema
  modify fun s => {s with types := s.types.push {lean := source, schema, ident, kind}}
  return d

end

/-! ## Functions -/

/-- What a public function runs. -/
inductive Effect where
  | pure
  /-- `BaseIO`, whose result is the value. -/
  | base
  /-- `EIO Empty`, whose result is the value of `EST.Out.ok`. -/
  | total
  /-- `IO`. -/
  | io
  deriving BEq

structure PublicFn where
  source : Name
  ident : String
  target : Decl
  /-- One for each parameter of the IR. -/
  params : Array (Parameter Desc)
  result : Desc
  effect : Effect

structure PublicModule where
  functions : Array PublicFn
  skipped : Array (Name × String)
  state : MarshalState

private def readFunction (source : Name) : MarshalM PublicFn := do
  if isPrivateName source then throwError "private definition `{source}`"
  let some target := IR.findEnvDecl (← getEnv) (leanTarget (← getEnv) source) | throwError "no IR"
  let throwing ← withSignature source target.params.size (m := MetaM) fun sig =>
    return sig.reduced.isAppOf `EST.Out && sig.reduced.getAppArgs[0]!.isConstOf ``IO.Error
  let (params, result, est) ← valueSignature source target.params.size {ident := id, separator := "_"} descOf
    (keepAliases := true) (allowBaseIO := true)
  let effect := if throwing then .io else if est then .total
    else if params.any (· matches .world) then .base else .pure
  return {source, ident := "", target, params, result, effect}

private def readPublic (types roots : Array Name) : MarshalM PublicModule := do
  let cfg ← read
  let mut skipped := #[]
  let mut functions := #[]
  for (name, isType) in types.map (·, true) ++ roots.map (·, false) do
    let saved ← get
    let env ← getEnv
    try
      if isType then discard <| descOf (← mkConstWithLevelParams name)
      else functions := functions.push (← readFunction name)
    catch e =>
      setEnv env
      set saved
      skipped := skipped.push (name, ← e.toMessageData.toString)
  let state ← get
  -- A declaration of the file has one name, so the functions avoid the types.
  let mut used := state.typeNames
  let mut named := #[]
  for f in functions do
    let taken := used
    let ident := choose (functionName cfg.strip f.source) "_" fun s => isModuleName s || taken.contains s
    used := used.insert ident
    named := named.push {f with ident}
  return {functions := named, state, skipped}

/-- The public types and functions, or the message about two names that are the same in Zig. -/
def collectPublic (module strip : Name) (types roots : Array Name) (file : String)
    (typeModules : Array (Name × String)) (shared : SharedTypes) : MetaM (Except String PublicModule) := do
  let clash ← IO.mkRef none
  let (result, _) ← ((readPublic types roots).run {}).run {module, strip, file, typeModules, shared, clash}
  return match ← clash.get with
    | some message => .error message
    | none => .ok result

/-- Adds the types that the module of `file` defines. -/
def shareTypes (file : String) (state : MarshalState) (shared : SharedTypes) : SharedTypes := Id.run do
  let mut names := shared.names
  for (key, d) in state.byType.toArray do
    if let .named none ident := d then names := names.insert key (file, ident)
  return {names}

end LeanZig
