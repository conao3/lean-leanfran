import Leanfran.Marshal.Signature
import Leanfran.Marshal.Types
import Leanfran.Marshal.Bounds
import Leanfran.Marshal.Invariant
import LeanPhp.EmitPhp

open Lean Meta Lean.IR
open Leanfran (camelJoin camelParts capitalizeIdent componentString sanitize stripName)

namespace LeanPhp

open Leanfran.Marshal

def phpIdentifier (s : String) : Bool :=
  let start := fun (c : Char) => c.isAlpha || c == '_' || c.toNat >= 128
  match s.toList with
  | [] => false
  | c :: cs => start c && cs.all (fun c => start c || c.isDigit)

def reservedClasses : List String :=
  ("__class__ __dir__ __file__ __function__ __halt_compiler __line__ __method__ __namespace__ " ++
    "__property__ __trait__ abstract and array as bool break callable case catch class clone const continue declare " ++
    "default die do echo else elseif empty enddeclare endfor endforeach endif endswitch endwhile eval exit " ++
    "extends false final finally float fn for foreach function global goto if implements include include_once " ++
    "instanceof insteadof int interface isset list match mixed namespace never new null object or parent print " ++
    "private protected public readonly require require_once return self static string switch throw " ++
    "trait true try unset use var void while xor yield iterable").splitOn " "

def publicReserved : List String :=
  reservedClasses ++ ("enum this __construct __destruct __call __callstatic __clone __get __set " ++
    "__isset __unset __invoke __tostring __debuginfo __serialize __unserialize __set_state").splitOn " "

def phpIdent (s : String) : String :=
  let s := if s.isEmpty || s.front.isDigit then "_" ++ s else s
  if publicReserved.contains s.toLower then s ++ "_" else s

def publicMethod (strip n : Name) : String :=
  phpIdent ("_".intercalate ((stripName strip n).components.map (camelJoin ∘ componentString)))

def collisionLabel : String := "PHP name collision: "

structure NameClaims where
  counts : Std.HashMap String Nat := {}
  used : Std.HashSet String := {}

def NameClaims.claim (claims : NameClaims) (base : String) : Except String (String × NameClaims) := do
  let key := base.toLower
  let count := claims.counts.getD key 0 + 1
  let name := if count == 1 then base else s!"{base}_{count}"
  if claims.used.contains name.toLower then throw (collisionLabel ++ name)
  return (name, { counts := claims.counts.insert key count, used := claims.used.insert name.toLower })

inductive Desc where
  | nat | int | bool | char | string | bytes | float | float32 | unit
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
  | foreign (ns ident : String)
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
  deriving Inhabited

structure VariantInfo where
  name : String
  ident : String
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
  doc : Option String
  pretty : String
  kind : TypeKind
  anonymous : Bool := false
  model : Option String := none
  deriving Inhabited

structure SharedTypes where
  names : Std.HashMap Lean.Expr (String × String) := {}
  defs : Std.HashMap (String × String) TypeDef := {}

structure MarshalCfg where
  strip : Name
  typeModules : Array (Name × String) := #[]
  models : Std.HashMap Name String := {}
  shared : Option SharedTypes := none

structure MarshalState where
  types : Array TypeDef := #[]
  byType : Std.HashMap Lean.Expr Desc := {}
  idents : NameClaims := {}
  foreignTypes : Std.HashMap (String × String) TypeDef := {}
  deciders : Array Name := #[]
  subtypes : Nat := 0

abbrev MarshalM := StateRefT MarshalState (ReaderT MarshalCfg MetaM)

def typeIdentOf (strip c : Name) (args : Array String) : String :=
  let comps := (stripName strip c).components.map fun n => (sanitize (componentString n)).capitalize
  let base := "_".intercalate (comps.filter (!·.isEmpty))
  let base := base ++ String.join (args.toList.map capitalizeIdent)
  phpIdent base.capitalize

def freshIdent (base : String) : MarshalM String := do
  let st ← get
  let (nm, claims) ← ofExcept (st.idents.claim base)
  modify fun s => { s with idents := claims }
  return nm

/-- Whether the literal `n` of the type has the value `n`: the literals of a bounded type wrap, and those of
    a float round. -/
def exactLiteral (type : Lean.Expr) (n : Int) : MetaM Bool := do
  let type ← whnfR type
  let signed (bits : Nat) := decide (-(2 ^ (bits - 1) : Int) ≤ n ∧ n < 2 ^ (bits - 1))
  let unsigned (bits : Nat) := decide (0 ≤ n ∧ n < 2 ^ bits)
  match type.getAppFnArgs with
  | (``Nat, #[]) | (``Int, #[]) => return true
  | (``UInt8, #[]) => return unsigned 8
  | (``UInt16, #[]) => return unsigned 16
  | (``UInt32, #[]) => return unsigned 32
  | (``UInt64, #[]) => return unsigned 64
  | (``USize, #[]) => return unsigned 32
  | (``Int8, #[]) => return signed 8
  | (``Int16, #[]) => return signed 16
  | (``Int32, #[]) => return signed 32
  | (``Int64, #[]) => return signed 64
  | (``ISize, #[]) => return signed 32
  | (``Fin, #[m]) => return (← (evalNat m).run).any fun m => decide (0 ≤ n ∧ n < m)
  | (``Float, #[]) => return n.natAbs < 2 ^ 53
  | (``Float32, #[]) => return n.natAbs < 2 ^ 24
  | _ => return false

def exactBounds : Bounds := {
  bytes := true
  adjust := fun target _ n => do
    return if ← exactLiteral (← inferType target) n then some n else none
}

partial def nullable (st : MarshalState) : Desc → Bool
  | .option _ | .unit => true
  | .named n =>
    match st.types.find? (·.ident == n) with
    | some { anonymous := true, kind := .subtype d .., .. } => nullable st d
    | _ => false
  | _ => false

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
  let option (d : Desc) : MarshalM Desc := do
    if nullable (← get) d then
      throwError "ambiguous `Option` `{t}` (`none` and `some` can both be null)"
    return .option d
  if c == ``ByteArray then return .bytes
  if let some d ← builtin? constructors descOf option c args then return d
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
  let paramArgs ← args[:ind.numParams].toArray.filterM fun a => return !(← isProof a)
  let names ← if c == ``Subtype then pure #[] else paramArgs.mapM fun a => return toString (← ppExpr a)
  if !cfg.models.contains c && (c != ``Subtype || alias?.isSome) then
    let source := alias?.getD c
    if let some (ns, spec) := cfg.typeModules.find? fun (ns, _) =>
        ns.isPrefixOf source && (source != ns || cfg.shared.isSome) then
      let ident := typeIdentOf ns source names
      let d := Desc.foreign spec ident
      modify fun s => { s with byType := s.byType.insert key d }
      let td ← typeDef c t args ident alias? true
      modify fun s => { s with foreignTypes := s.foreignTypes.insert (spec, ident) td }
      return d
    if let some (ns, ident) := cfg.shared.bind (·.names[key]?) then
      return .foreign ns ident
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
    (external : Bool) : MarshalM TypeDef := do
  let env ← getEnv
  let cfg ← read
  let some (.inductInfo ind) := env.find? c | throwError "unsupported type `{t}`"
  let doc ← if c == ``Subtype && alias?.isNone then pure none
    else Lean.findDocString? env (alias?.getD c)
  let model := cfg.models[c]?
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
      let mut props : NameClaims := {}
      let mut invs : Array Invariant := #[]
      let mut valueFvars : Array Lean.Expr := #[]
      let mut origIdx : Array Nat := #[]
      for h : i in [0:fs.size] do
        let f := fs[i]
        let ty ← inferType f
        let raw := componentString names[i]!.eraseMacroScopes
        if ← isProp ty then
          let fname := if named then raw else s!"h{i}"
          let (inv, bounds) ← readProof { root := `LeanPhpGen, bounds := exactBounds }
            cfg.strip ident ctorName fname valueFvars ty external
          for (j, b) in bounds do
            fields := fields.modify j fun fi => { fi with bounds := fi.bounds.push b }
          unless external do
            modify fun s => { s with deciders := s.deciders.push inv.decider }
          invs := invs.push inv
          continue
        if (← whnf ty).isSort then throwError "the constructor `{ctor}` has a type field `{raw}`"
        let d ← descOf ty
        let optKey := isStruct && raw.endsWith "?" && raw.length > 1 && (match d with | .option _ => true | _ => false)
        let key := if !named then s!"a{fields.size}" else if optKey then (raw.dropEndWhile (· == '?')).copy else raw
        let (property, claims) ← if model.isSome then pure (key, props)
          else ofExcept (props.claim (phpIdent (sanitize key)))
        props := claims
        let flat := isStruct && (isSubobjectField? env c names[i]!).isSome
        let (slot, pos) := slotOf (layout.fieldInfo[i]?.getD .erased)
        fields := fields.push { key, property, slot, pos, desc := d, omitNone := optKey, flat }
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
        return { ident, doc, pretty := ← ppType t,
                 anonymous := alias?.isNone, kind := .subtype fi.desc inv fi.bounds }
      return { ident, doc, pretty := ← ppType t, kind := .struct v.1 trivial, model }
  let kind ← if variants.all (fun v => v.fields.isEmpty && v.invariants.isEmpty) then
      pure (TypeKind.enum (variants.map (·.name)))
    else do
      let vs ← variants.mapM fun v => do
        let base := phpIdent (ident ++ (sanitize v.name).capitalize)
        let ctor ← if external then pure base else freshIdent base
        return { v with ident := ctor }
      pure (.sum vs trivial)
  return { ident, doc, pretty := ← ppType t, kind, model }

end

structure PublicSig where
  params : Array (Parameter Desc)
  result : Desc
  doc : Option String
  io : Bool
  type : String

def publicSig (name : Name) (ps : Array Param) : MarshalM PublicSig := do
  let type ← signatureText name
  let (params, result, io) ← valueSignature name ps.size
    { ident := phpIdent ∘ camelJoin } descOf (allowBaseIO := true)
  return { params, result, io, type, doc := ← Lean.findDocString? (← getEnv) name }

end LeanPhp
