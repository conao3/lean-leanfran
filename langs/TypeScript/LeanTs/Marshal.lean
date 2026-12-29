import Leanfran.Marshal.Signature
import Leanfran.Marshal.Types
import Leanfran.Marshal.Bounds
import Leanfran.Marshal.Invariant
import Lean
import LeanTs.EmitTs
import Leanfran.Names

open Lean Meta Lean.IR
open Leanfran (camelJoin camelParts capitalizeIdent componentString sanitize stripName)

namespace LeanTs

open Leanfran.Marshal

def tsReserved : List String :=
  ["break", "case", "catch", "class", "const", "continue", "debugger", "default", "delete", "do",
   "else", "enum", "export", "extends", "false", "finally", "for", "function", "if", "import", "in",
   "instanceof", "new", "null", "return", "super", "switch", "this", "throw", "true", "try",
   "typeof", "var", "void", "while", "with", "yield", "let", "static", "implements", "interface",
   "package", "private", "protected", "public", "await", "arguments", "eval", "undefined", "NaN",
   "Infinity", "L"]

def tsIdent (s : String) : String :=
  if s.isEmpty then "_"
  else if s.front.isDigit then "_" ++ s
  else if tsReserved.contains s then s ++ "_"
  else s

def lowerCamel (s : String) : String := tsIdent (camelJoin s)

def memberIdent (s : String) : String :=
  let t := camelJoin s
  if t.isEmpty then "_" else if t.front.isDigit then "_" ++ t else t

def namespaceIdent (s : String) : String :=
  tsIdent <| match camelParts s with
    | [] => ""
    | p :: ps => p ++ String.join (ps.map String.capitalize)

def tsPath (strip n : Name) : Array String :=
  let cs := (stripName strip n).components.toArray.map componentString
  match cs.back? with
  | none => #[]
  | some last =>
    if cs.size == 1 then #[lowerCamel last] else cs.pop.map namespaceIdent |>.push (memberIdent last)

structure Settings where
  tagKey : String := "ctor"
  option : String := "null"
  deriving Inhabited

def isJsIdent (s : String) : Bool :=
  match s.toList with
  | [] => false
  | c :: cs =>
    let start (c : Char) := (c.isAlpha && c.toNat < 128) || c == '_' || c == '$'
    start c && cs.all fun c => start c || (c.isDigit && c.toNat < 128)

inductive Desc where
  | bytes | nat | int | bool | char | string | float | float32 | unit
  | uint (bits : Nat)
  | sint (bits : Nat)
  | usize | isize
  | list (d : Desc)
  | array (d : Desc)
  | option (d : Desc)
  | prod (a b : Desc)
  | except (e a : Desc)
  | fin (n : Nat)
  | named (ident : String)
  | foreign (alias ident : String)
  | model (ident key out inp : String)
  deriving Inhabited, BEq

def arrayElem (s : String) : String :=
  if s.contains '|' || s.contains '&' || s.startsWith "readonly " then s!"({s})" else s

partial def Desc.code (s : Settings) (lazy : Bool) : Desc → String
  | .bytes => "L.byteArrayDesc"
  | .nat => "L.natDesc"
  | .int => "L.intDesc"
  | .bool => "L.boolDesc"
  | .char => "L.charDesc"
  | .string => "L.stringDesc"
  | .float => "L.floatDesc"
  | .float32 => "L.float32Desc"
  | .unit => "L.unitDesc"
  | .uint b => s!"L.uintDesc({b})"
  | .sint b => s!"L.sintDesc({b})"
  | .usize => "L.usizeDesc"
  | .isize => "L.isizeDesc"
  | .list d => s!"L.listDesc({d.code s lazy})"
  | .array d => s!"L.arrayDesc({d.code s lazy})"
  | .option d => s!"L.optionDesc({d.code s lazy}, {quoteString s.option})"
  | .prod a b => s!"L.prodDesc({a.code s lazy}, {b.code s lazy})"
  | .except e a => s!"L.exceptDesc({e.code s lazy}, {a.code s lazy})"
  | .fin n => s!"L.finDesc({n}n)"
  | .named i => if lazy then s!"L.refDesc(() => $t{i})" else s!"$t{i}"
  | .foreign a i => s!"L.refDesc(() => {a}.{i}.desc)"
  | .model i key o _ =>
    let st := if lazy then s!"L.refDesc(() => $t{i})" else s!"$t{i}"
    s!"L.modelDesc<{o}>({quoteString key}, {quoteString i}, {st})"

def finIsNumber (n : Nat) : Bool := n ≤ 2 ^ 32

partial def Desc.outType (s : Settings) : Desc → String
  | .bytes => "Uint8Array"
  | .nat | .int | .usize | .isize => "bigint"
  | .uint b | .sint b => if b == 64 then "bigint" else "number"
  | .bool => "boolean"
  | .char | .string => "string"
  | .float | .float32 => "number"
  | .unit => "undefined"
  | .list d | .array d => s!"{arrayElem (d.outType s)}[]"
  | .option d => s!"{d.outType s} | {s.option}"
  | .prod a b => s!"readonly [{a.outType s}, {b.outType s}]"
  | .except e a => s!"L.Except<{e.outType s}, {a.outType s}>"
  | .fin n => if finIsNumber n then "number" else "bigint"
  | .named i => i
  | .foreign a i => s!"{a}.{i}"
  | .model _ _ o _ => o

partial def Desc.jsonType (s : Settings) : Desc → String
  | .bytes => "readonly number[]"
  | .nat | .int | .usize | .isize | .fin _ => "bigint | number | string"
  | .uint b | .sint b => if b == 64 then "bigint | number | string" else "number"
  | .bool => "boolean"
  | .char | .string => "string"
  | .float | .float32 => "number | string"
  | .unit => "L.UnitInput"
  | .list d | .array d => s!"readonly {arrayElem (d.jsonType s)}[]"
  | .option d => s!"{d.jsonType s} | null | undefined"
  | .prod a b => s!"readonly [{a.jsonType s}, {b.jsonType s}]"
  | .except e a => s!"L.ExceptInput<{e.jsonType s}, {a.jsonType s}>"
  | .named i => s!"{i}Input"
  | .foreign a i => s!"{a}.{i}Input"
  | .model _ _ _ inp => inp

partial def Desc.inType (s : Settings) : Desc → String
  | .nat | .int | .fin _ => "bigint | number"
  | .list d | .array d => s!"readonly {arrayElem (d.inType s)}[]"
  | .option d => s!"{d.inType s} | {s.option}"
  | .prod a b => s!"readonly [{a.inType s}, {b.inType s}]"
  | .except e a => s!"L.Except<{e.inType s}, {a.inType s}>"
  | d => d.outType s

def Desc.paramType (s : Settings) : Desc → String
  | .unit => "void"
  | d => d.inType s

def Desc.resultType (s : Settings) : Desc → String
  | .unit => "void"
  | d => d.outType s

structure FieldInfo where
  key : String
  slot : String
  pos : Nat
  desc : Desc
  omitNone : Bool := false
  flat : Bool := false
  bounds : Array (String × Int) := #[]
  deriving Inhabited

structure VariantInfo where
  name : String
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
  | enum (ctors : Array String)
  | sum (vs : Array VariantInfo) (trivial : Option Nat)
  | subtype (base : Desc) (inv : Invariant) (bounds : Array (String × Int))
  deriving Inhabited

structure TypeDef where
  ident : String
  lean : Name
  pretty : String
  kind : TypeKind
  exported : Bool := true
  doc? : Option String := none
  deriving Inhabited

structure ModelRef where
  ns : Name
  key : String
  module : String := ""
  exportName : String := ""
  deriving Inhabited

abbrev SharedTypes := Std.HashMap Lean.Expr (System.FilePath × String)

structure MarshalCfg where
  strip : Name
  typeModules : Array (Name × String) := #[]
  modelModules : Array ModelRef := #[]
  settings : Settings := {}
  shared : Option (System.FilePath × SharedTypes) := none

structure MarshalState where
  types : Array TypeDef := #[]
  byType : Std.HashMap Lean.Expr Desc := {}
  idents : Std.HashSet String := {}
  deciders : Array Name := #[]
  foreignImports : Array (String × String) := #[]
  modelImports : Array (String × String × String) := #[]
  subtypes : Nat := 0

abbrev MarshalM := StateRefT MarshalState (ReaderT MarshalCfg MetaM)

def tagKeyClash : String := "tagKey clash: "

def typeReserved : List String := ["Obj", "Object", "Uint8Array"]

def typeIdentOf (strip c : Name) (args : Array String) : String :=
  let comps := (stripName strip c).components.map fun n => (sanitize (componentString n)).capitalize
  let base := "_".intercalate (comps.filter (!·.isEmpty))
  let base := base ++ String.join (args.toList.map capitalizeIdent)
  let base := tsIdent base
  if typeReserved.contains base then base ++ "_" else base

def freshIdent (base : String) : MarshalM String := do
  let st ← get
  let mut nm := base
  let mut k := 2
  while st.idents.contains nm do
    nm := s!"{base}_{k}"; k := k + 1
  modify fun s => { s with idents := s.idents.insert nm }
  return nm

def foreignAlias (spec : String) : MarshalM String := do
  match (← get).foreignImports.find? (·.2 == spec) with
  | some (a, _) => return a
  | none =>
    let a := s!"$x{(← get).foreignImports.size}"
    modify fun s => { s with foreignImports := s.foreignImports.push (a, spec) }
    return a

private def pathComponents (path : System.FilePath) : List String :=
  (path.components.foldl (fun acc part =>
    match part, acc with
    | "", _ | ".", _ => acc
    | "..", prev :: rest => if prev == ".." then part :: acc else rest
    | _, _ => part :: acc) []).reverse

private def relativeModule (fromFile toFile : System.FilePath) : String :=
  let base := pathComponents (fromFile.parent.getD ".")
  let target := pathComponents toFile
  let common := ((base.zip target).takeWhile fun (a, b) => a == b).length
  let dirs := (base.drop common).map fun _ => ".."
  let path := "/".intercalate (dirs ++ target.drop common)
  if dirs.isEmpty then "./" ++ path else path

def modelTypes (m : ModelRef) : MarshalM (String × String) := do
  if m.module.isEmpty || m.exportName.isEmpty then return ("unknown", "unknown")
  let a ← match (← get).modelImports.find? (fun (_, s, e) => s == m.module && e == m.exportName) with
    | some (a, _, _) => pure a
    | none =>
      let a := s!"$m{(← get).modelImports.size}"
      modify fun s => { s with modelImports := s.modelImports.push (a, m.module, m.exportName) }
      pure a
  return (s!"L.InferOutput<typeof {a}>", s!"L.InferInput<typeof {a}>")

private def constructors : Constructors Desc := {
  nat := .nat, int := .int, bool := .bool, string := .string, char := .char
  uint := .uint, sint := .sint, usize := .usize, isize := .isize
  float := .float, float32 := .float32, unit := .unit
  list := .list, array := .array, prod := .prod, except := .except, fin := .fin
}

mutual

partial def descOf (t : Lean.Expr) : MarshalM Desc := do
  let t ← reduceType t
  let args := t.getAppArgs
  let .const c _ := t.getAppFn | throwError "type variable `{t}`"
  let option : Desc → MarshalM Desc
    | .option _ => do throwError "nested `Option` `{t}` (`none` and `some none` are both `{(← read).settings.option}`)"
    | d => pure (.option d)
  if c == ``ByteArray then return .bytes
  if let some d ← builtin? constructors descOf option c args then return d
  match ← resolveNamed c t with
  | .named name type alias? => namedDesc name type type.getAppArgs alias?
  | .unfold type => descOf type

partial def namedDesc (c : Name) (t : Lean.Expr) (args : Array Lean.Expr) (alias? : Option Name) :
    MarshalM Desc := do
  if let some d := (← get).byType[t]? then return d
  let env ← getEnv
  let cfg ← read
  let some (.inductInfo ind) := env.find? c | throwError "unsupported type `{t}`"
  if ind.numIndices != 0 then throwError "type family `{t}`"
  if isClass env c then throwError "type class `{t}`"
  if let some m := cfg.modelModules.find? (·.ns == c) then
    let (o, i) ← modelTypes m
    let ident ← freshIdent (typeIdentOf .anonymous c #[])
    let d := Desc.model ident m.key o i
    modify fun s => { s with byType := s.byType.insert t d }
    try
      let td ← typeDef c t args ident alias? false
      modify fun s => { s with types := s.types.push td }
    catch e =>
      modify fun s => { s with byType := s.byType.erase t }
      throw e
    return d
  let paramArgs ← args[:ind.numParams].toArray.filterM fun a => return !(← isProof a)
  let paramNames := paramArgs.mapM fun a => return toString (← ppExpr a)
  if let some (ns, spec) := cfg.typeModules.find? fun (ns, _) => ns.isPrefixOf c && (c != ns || cfg.shared.isSome) then
    if (paramArgs.isEmpty || cfg.shared.isSome) && c != ``Subtype then
      let ident := typeIdentOf ns c (← paramNames)
      let d := Desc.foreign (← foreignAlias spec) ident
      modify fun s => { s with byType := s.byType.insert t d }
      let saved ← get
      discard <| typeDef c t args ident alias? true
      set saved
      return d
  if let some (file, shared) := cfg.shared then
    if let some (owner, ident) := shared[t]? then
      return .foreign (← foreignAlias (relativeModule file owner)) ident
  let base ← if c == ``Subtype then
      match alias? with
      | some n => pure (typeIdentOf cfg.strip n #[])
      | none =>
        let k := (← get).subtypes
        modify fun s => { s with subtypes := k + 1 }
        pure s!"Subtype{k}"
    else
      pure (typeIdentOf cfg.strip c (← paramNames))
  let ident ← freshIdent base
  let d := Desc.named ident
  modify fun s => { s with byType := s.byType.insert t d }
  try
    let td ← typeDef c t args ident alias? false
    let doc? ← Lean.findDocString? env td.lean
    modify fun s => { s with types := s.types.push { td with doc? } }
  catch e =>
    modify fun s => { s with byType := s.byType.erase t, idents := s.idents.erase ident }
    throw e
  return d

partial def typeDef (c : Name) (t : Lean.Expr) (args : Array Lean.Expr) (ident : String) (alias? : Option Name)
    (external : Bool) : MarshalM TypeDef := do
  let env ← getEnv
  let cfg ← read
  let some (.inductInfo ind) := env.find? c | throwError "unsupported type `{t}`"
  let isStruct := isStructure env c
  let mut variants : Array VariantInfo := #[]
  let mut trivial : Option Nat := none
  for ctor in ind.ctors do
    let (layout, ctorTy) ← constructor ctor args
    let ctorName := componentString ctor
    let v ← forallTelescopeReducing ctorTy fun fs _ => do
      let names ← fs.mapM (·.fvarId!.getUserName)
      let named := names.all (!·.hasMacroScopes)
      let mut fields : Array FieldInfo := #[]
      let mut invs : Array Invariant := #[]
      let mut valueFvars : Array Lean.Expr := #[]
      let mut origIdx : Array Nat := #[]
      for h : i in [0:fs.size] do
        let f := fs[i]
        let ty ← inferType f
        let raw := componentString names[i]!.eraseMacroScopes
        if ← isProp ty then
          let fname := if named then raw else s!"h{i}"
          let (inv, bounds) ← readProof { root := `LeanTsGen, bounds := { fixedBounds with bytes := true } }
            cfg.strip ident ctorName fname valueFvars ty external
          for (j, b) in bounds do
            fields := fields.modify j fun fi => { fi with bounds := fi.bounds.push b }
          unless external do
            modify fun s => { s with deciders := s.deciders.push inv.decider }
          invs := invs.push inv
          continue
        if (← whnf ty).isSort then throwError "the constructor `{ctor}` has a type field `{raw}`"
        let d ← descOf ty
        let optKey := isStruct && raw.endsWith "?" && raw.length > 1
        let key := if !named then s!"a{fields.size}"
          else if isStruct then (raw.dropEndWhile (· == '?')).copy else raw
        let flat := isStruct && (isSubobjectField? env c names[i]!).isSome
        let isOpt := match d with | .option _ => true | _ => false
        let (slot, pos) := slotOf (layout.fieldInfo[i]?.getD .erased)
        if !isStruct && key == cfg.settings.tagKey then
          throwError "{tagKeyClash}the constructor `{ctor}` of `{t}` has a field `{key}`, which is the tagKey"
        fields := fields.push { key, slot, pos, desc := d, omitNone := optKey && isOpt, flat }
        valueFvars := valueFvars.push f
        origIdx := origIdx.push i
      let info := layout.ctorInfo
      return ({ name := ctorName, cidx := info.cidx, size := info.size, usize := info.usize, ssize := info.ssize,
                positional := !named, fields, invariants := invs : VariantInfo }, origIdx)
    variants := variants.push v.1
    -- The IR represents a type with one constructor and one relevant field by that field,
    -- declared with `structure` or with `inductive`.
    let info ← Compiler.LCNF.hasTrivialStructure? c
    trivial := info.bind fun ti => v.2.findIdx? (· == ti.fieldIdx)
    if isStruct then
      if c == ``Subtype then
        let some fi := v.1.fields[0]? | throwError "a subtype without a value: `{t}`"
        let some inv := v.1.invariants[0]? | throwError "a subtype without a property: `{t}`"
        return { ident, lean := alias?.getD c, pretty := ← ppType t, kind := .subtype fi.desc inv fi.bounds }
      return { ident, lean := c, pretty := ← ppType t, kind := .struct v.1 trivial,
               exported := !(cfg.modelModules.any (·.ns == c)) }
  let kind := if variants.all (fun v => v.fields.isEmpty && v.invariants.isEmpty) then
      TypeKind.enum (variants.map (·.name))
    else .sum variants trivial
  return { ident, lean := c, pretty := ← ppType t, kind }

end

structure PublicSig where
  params : Array (Parameter Desc)
  result : Desc
  io : Bool
  type : String
  doc? : Option String := none

def PublicSig.hasWorld (sig : PublicSig) : Bool :=
  sig.params.any (fun | .world => true | _ => false)

def publicSig (name : Name) (ps : Array Param) : MarshalM PublicSig := do
  let type ← signatureText name
  let (params, result, io) ← valueSignature name ps.size
    { ident := lowerCamel } descOf (allowBaseIO := true)
  return { params, result, io, type, doc? := ← Lean.findDocString? (← getEnv) name }

end LeanTs
