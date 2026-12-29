import Leanfran.Marshal.Invariant
import Leanfran.Marshal.Signature
import Leanfran.Marshal.Types
import Lean
import LeanRust.EmitRs

/-! # Public functions

The marshalling descriptor (`Desc`) of a Lean type is built from its declaration in the
environment. Constructor layouts come from `Compiler.LCNF.getCtorLayout`, structures with one
relevant field are represented by that field (`Compiler.LCNF.hasTrivialStructure?`), and
inductive types are registered once as generated Rust structs and enums. The public functions
are safe Rust functions that convert their arguments with `ToLean`, call the internal function
and convert the result with `FromLean`. -/

open Lean Lean.IR Meta
open Leanfran (componentString csimpTarget sanitize snakeCase stripName)

namespace LeanRust

open Leanfran.Marshal

/-! ## Rust names -/

def rustKeywords : List String :=
  ["as", "async", "await", "break", "const", "continue", "dyn", "else", "enum", "extern", "false",
   "fn", "for", "gen", "if", "impl", "in", "let", "loop", "match", "mod", "move", "mut", "pub",
   "ref", "return", "static", "struct", "trait", "true", "try", "type", "unsafe", "use", "where",
   "while", "abstract", "become", "box", "do", "final", "macro", "override", "priv", "typeof",
   "unsized", "virtual", "yield"]

/-- A Rust identifier for `s`: keywords get `r#`, names that cannot be raw get `_`. -/
def rustIdent (s : String) : String :=
  if ["self", "Self", "super", "crate", "_", ""].contains s then s ++ "_"
  else if rustKeywords.contains s then "r#" ++ s
  else if s.front.isDigit then "_" ++ s
  else s

def camelCase (s : String) : String :=
  String.join ((sanitize s).splitOn "_" |>.map String.capitalize)

def rustFnName (strip n : Name) : String :=
  rustIdent ("_".intercalate ((stripName strip n).components.map fun c => sanitize (snakeCase (componentString c))))

def rustTypeName (strip n : Name) : String :=
  rustIdent (String.join ((stripName strip n).components.map fun c => camelCase (componentString c)))

def rustFieldName (s : String) : String := rustIdent (sanitize (snakeCase s))

/-! ## Descriptors -/

/-- How a value crosses between Rust and Lean. -/
inductive Desc where
  /-- A type converted by the runtime's `ToLean`/`FromLean` (`bool`, `u8`, …, `rt::Nat`). -/
  | prim (rust : String)
  | list (d : Desc)
  | array (d : Desc)
  | option (d : Desc)
  | except (e a : Desc)
  | prod (a b : Desc)
  /-- `Fin n`: a `usize` checked against `n` on the way to Lean. -/
  | fin (n : Nat)
  /-- A generated struct or enum. -/
  | named (rust : String)
  /-- `Box<T>`, for recursive fields. -/
  | boxed (d : Desc)
  /-- A type of Aeneas's model of Rust converted by the runtime's `Model` (`Std.U32` as `u32`,
      `Str` as `String`, the structs and enums of the crate). -/
  | model (rust : String)
  /-- Aeneas's `Slice α` and `alloc.vec.Vec α`: `Vec<T>`. -/
  | slice (d : Desc)
  /-- Aeneas's `Result α`: the value, a Rust panic when the result is not `ok`. -/
  | result (d : Desc)
  /-- Aeneas's `Std.Array α n` (a `ListN` at run time): `[T; n]`. -/
  | arrayN (d : Desc) (n : Nat)
  /-- The `i`-th type parameter of a polymorphic function instantiated by `rust_instances`. -/
  | tyVar (i : Nat)
  deriving Inhabited, BEq

/-- Where a constructor field lives in the object. -/
inductive FieldLoc where
  | obj (i : Nat)
  | usize (i : Nat)
  | scalar (off : Nat) (ty : IRType)
  deriving Inhabited

def docLines (env : Environment) (n : Name) : MetaM String := do
  let some text ← Lean.findDocString? env n | return ""
  return String.join ((text.trimAscii.toString.replace "\r" "").splitOn "\n" |>.map fun line => "/// " ++ line ++ "\n")

structure Field where
  key : String
  doc : String
  bounds : Array (String × Int) := #[]
  /-- Rust field name, or empty for a tuple field. -/
  name : String
  loc : FieldLoc
  desc : Desc
  deriving Inhabited

structure Variant where
  key : String
  doc : String
  invariants : Array Invariant
  name : String
  info : CtorInfo
  fields : Array Field
  deriving Inhabited

inductive TypeKind where
  /-- A structure with one constructor (fields in the object). -/
  | struct (v : Variant)
  /-- A structure represented by its one relevant field. -/
  | newtype (field : String) (d : Desc)
  /-- Nullary constructors only: a scalar tag. -/
  | enum (ctors : Array String)
  | sum (variants : Array Variant)
  deriving Inhabited

structure TypeDef where
  rust : String
  lean : String
  module : String
  kind : TypeKind
  eqHash : Bool
  variants : Array Variant
  doc : String
  subtype : Bool
  trivial : Bool
  record : Bool
  hasProof : Bool
  /-- Defined by another generated module (a type path), not emitted here. -/
  external : Bool := false
  deriving Inhabited

structure SharedTypes where
  names : Std.HashMap Lean.Expr String := {}
  defs : Std.HashMap String TypeDef := {}

partial def Desc.rustType : Desc → String
  | .prim r | .named r => r
  | .list d | .array d => s!"Vec<{d.rustType}>"
  | .option d => s!"Option<{d.rustType}>"
  | .except e a => s!"Result<{a.rustType}, {e.rustType}>"
  | .prod a b => s!"({a.rustType}, {b.rustType})"
  | .fin _ => "usize"
  | .boxed d => s!"Box<{d.rustType}>"
  | .model r => r
  | .slice d => s!"Vec<{d.rustType}>"
  | .result d => d.rustType
  | .arrayN d n => s!"[{d.rustType}; {n}]"
  | .tyVar i => s!"T{i}"

/-- The Rust type naming the Lean type of `d` in a handle (`rt::Lean<L>`); `none` for the
    types of Aeneas's model and type parameters. -/
partial def Desc.leanType? : Desc → Option String
  | .prim r | .named r => some r
  | .list d => d.leanType?.map (s!"rt::List<{·}>")
  | .array d => d.leanType?.map (s!"rt::Array<{·}>")
  | .option d => d.leanType?.map (s!"Option<{·}>")
  | .except e a => do return s!"Result<{← a.leanType?}, {← e.leanType?}>"
  | .prod a b => do return s!"({← a.leanType?}, {← b.leanType?})"
  | .fin n => some s!"rt::Fin<{n}>"
  | .boxed d => d.leanType?
  | _ => none

partial def Desc.named? : Desc → Array String
  | .named r => #[r]
  | .list d | .array d | .option d | .boxed d | .slice d | .result d | .arrayN d _ => d.named?
  | .except a b | .prod a b => a.named? ++ b.named?
  | _ => #[]

/-- A Rust type converted by the runtime's `Model` as a whole: the argument of a generic type
    of the crate's model. -/
partial def Desc.isModel : Desc → Bool
  | .model _ | .prim "bool" | .prim "char" | .prim "String" | .prim "()" => true
  | .slice d | .arrayN d _ | .option d | .boxed d => d.isModel
  | .prod a b => a.isModel && b.isModel
  | _ => false

/-- `d` with the type parameters replaced by `f`. -/
partial def Desc.subst (f : Nat → Desc) : Desc → Desc
  | .tyVar i => f i
  | .list d => .list (d.subst f)
  | .array d => .array (d.subst f)
  | .option d => .option (d.subst f)
  | .except e a => .except (e.subst f) (a.subst f)
  | .prod a b => .prod (a.subst f) (b.subst f)
  | .boxed d => .boxed (d.subst f)
  | .slice d => .slice (d.subst f)
  | .result d => .result (d.subst f)
  | .arrayN d n => .arrayN (d.subst f) n
  | d => d

structure MarshalState where
  subtypes : Std.HashMap Lean.Expr String := {}
  types : Array TypeDef := #[]
  index : Std.HashMap String Nat := {}
  inProgress : Std.HashSet String := {}
  /-- Lean type of each registered Rust type name, to detect collisions. -/
  leanOf : Std.HashMap String String := {}
  defined : Std.HashMap Lean.Expr String := {}

structure MarshalConfig where
  /-- Namespace removed from the Rust names. -/
  strip : Name
  /-- Types of these namespaces are defined by other generated modules at these Rust paths. -/
  typePaths : Array (Name × String) := #[]
  /-- The namespace of the crate's Aeneas model: its types are the crate's Rust types. -/
  modelNs : Option Name := none
  /-- The type parameters of a polymorphic function, as `Desc.tyVar` by position. -/
  typeVars : Array FVarId := #[]
  rustPath : Option String := none
  shared : SharedTypes := {}

abbrev MarshalM := ReaderT MarshalConfig (StateRefT MarshalState MetaM)

def moduleOf (env : Environment) (c : Name) : String :=
  match env.getModuleIdxFor? c with
  | some idx => toString env.header.moduleNames[idx.toNat]!
  | none => toString env.header.mainModule

def toIRCtorInfo (i : Compiler.LCNF.CtorInfo) : CtorInfo :=
  { name := i.name, cidx := i.cidx, size := i.size, usize := i.usize, ssize := i.ssize }

def scalarIRType (sz : Nat) (ty : Lean.Expr) : IRType :=
  match ty.constName? with
  | some ``Float => .float
  | some ``Float32 => .float32
  | _ => match sz with
    | 1 => .uint8
    | 2 => .uint16
    | 4 => .uint32
    | _ => .uint64

/-- Inside a type being registered, a direct reference to it (not through `Vec`) is boxed. -/
partial def boxRec (inProgress : Std.HashSet String) : Desc → Desc
  | .named r => if inProgress.contains r then .boxed (.named r) else .named r
  | .option d => .option (boxRec inProgress d)
  | .except e a => .except (boxRec inProgress e) (boxRec inProgress a)
  | .prod a b => .prod (boxRec inProgress a) (boxRec inProgress b)
  | d => d

def unsupportedTypes : List Name := [``FloatArray, ``Thunk, ``Task]

/-- The Rust types of Aeneas's integer types, by the constructor of `UScalarTy` or `IScalarTy`. -/
def aeneasScalars : List (Name × String) :=
  [(`Aeneas.Std.UScalarTy.U8, "u8"), (`Aeneas.Std.UScalarTy.U16, "u16"), (`Aeneas.Std.UScalarTy.U32, "u32"),
   (`Aeneas.Std.UScalarTy.U64, "u64"), (`Aeneas.Std.UScalarTy.U128, "u128"), (`Aeneas.Std.UScalarTy.Usize, "usize"),
   (`Aeneas.Std.IScalarTy.I8, "i8"), (`Aeneas.Std.IScalarTy.I16, "i16"), (`Aeneas.Std.IScalarTy.I32, "i32"),
   (`Aeneas.Std.IScalarTy.I64, "i64"), (`Aeneas.Std.IScalarTy.I128, "i128"), (`Aeneas.Std.IScalarTy.Isize, "isize")]

/-- The Rust path of a type of the crate's model: `my_crate.inv.Item` → `crate::inv::Item`. -/
def modelRustPath (ns c : Name) : String :=
  "::".intercalate ("crate" :: (c.replacePrefix ns .anonymous).components.map componentString)

private def constructors : Constructors Desc := {
  nat := .prim "rt::Nat", int := .prim "rt::Int", bool := .prim "bool", string := .prim "String", char := .prim "char"
  uint := fun bits => .prim s!"u{bits}"
  sint := fun bits => .prim s!"i{bits}"
  usize := .prim "usize", isize := .prim "isize", float := .prim "f64", float32 := .prim "f32", unit := .prim "()"
  list := .list, array := .array, prod := .prod, except := .except
  fin := fun n => if n ≥ 2 ^ 64 then .prim "rt::Nat" else .fin n
}

mutual

partial def descOf (t : Lean.Expr) : MarshalM Desc := do
  let original := t
  let t ← reduceType t
  let args := t.getAppArgs
  if let .fvar id := t then
    if let some i := (← read).typeVars.idxOf? id then return .tyVar i
  let .const c _ := t.getAppFn | throwError "type variable `{t}`"
  if let some d ← builtin? constructors descOf (pure ∘ Desc.option) c args (reduceFin := true) then return d
  match c, args with
  | ``ByteArray, #[] => return .prim "Vec<u8>"
  | ``Decidable, #[_] => return .prim "bool"
  | `Aeneas.Std.UScalar, #[ty] | `Aeneas.Std.IScalar, #[ty] =>
    let some k := ty.constName? | throwError "scalar type `{t}`"
    match aeneasScalars.lookup k with
    | some r => return .model r
    | none => throwError "scalar type `{t}`"
  | `Aeneas.Std.Slice, #[a] | `Aeneas.Std.alloc.vec.Vec, #[a] => return .slice (← descOf a)
  | `Aeneas.Std.Str, #[] => return .model "String"
  | `Aeneas.Std.Array, #[a, n] =>
    let len ← reduce (← mkAppM `Aeneas.Std.UScalar.val #[n])
    let some v ← (evalNat len).run | throwError "`Std.Array` with a length that is not a literal: `{n}`"
    return .arrayN (← descOf a) v
  | `Aeneas.Std.Result, #[a] => return .result (← descOf a)
  | `Aeneas.Std.core.result.Result, #[a, e] =>
    let ds ← #[a, e].mapM descOf
    unless ds.all Desc.isModel do throwError "`core.result.Result` of types that are not Rust types of the model `{t}`"
    return .model s!"::core::result::Result<{", ".intercalate (ds.toList.map (·.rustType))}>"
  | _, _ =>
    if unsupportedTypes.contains c then throwError "unsupported type `{c}`"
    if c.getRoot == `Aeneas then throwError "unsupported type of Aeneas's model `{t}`"
    if let some ns := (← read).modelNs then
      if ns.isPrefixOf c && (moduleOf (← getEnv) c).startsWith s!"LeanRustGen.Model.{ns}." then
        if args.isEmpty then return .model (modelRustPath ns c)
        let ds ← args.mapM descOf
        unless ds.all Desc.isModel do throwError "generic type of the model `{t}` with an argument that is not a Rust type of the model"
        return .model s!"{modelRustPath ns c}<{", ".intercalate (ds.toList.map (·.rustType))}>"
    namedDesc c t args original

partial def namedDesc (c : Name) (t : Lean.Expr) (args : Array Lean.Expr) (original : Lean.Expr) : MarshalM Desc := do
  let env ← getEnv
  if t.hasFVar then throwError "type `{t}` of a type parameter"
  let some (.inductInfo ind) := env.find? c | throwError "unsupported type `{t}`"
  if ind.numIndices != 0 then throwError "type family `{t}`"
  let cfg ← read
  let ext := cfg.typePaths.find? fun (ns, _) => ns.isPrefixOf c
  if ext.isNone then
    if let some rust := cfg.shared.names[t]? then return .named rust
  let mut rust := match ext with
    | some (ns, path) => path ++ "::" ++ rustTypeName ns c
    | none => rustTypeName cfg.strip c
  if c == ``Subtype then
    if let some name := (← get).subtypes[t]? then return .named name
    let idx := (← get).subtypes.size
    rust := match original.getAppFn.constName? with
      | some alias => if alias != c then rustTypeName cfg.strip alias else s!"Subtype{idx}"
      | none => s!"Subtype{idx}"
    modify fun st => { st with subtypes := st.subtypes.insert t rust }
  for a in args[:ind.numParams] do
    if c == ``Subtype then break
    unless ← isProof a do
      rust := rust ++ camelCase (toString (← ppExpr a))
  let leanStr := toString (← ppExpr t)
  match (← get).leanOf[rust]? with
  | some l => if l != leanStr then throwError "Rust type name `{rust}` is used by `{l}` and `{leanStr}`"
  | none => pure ()
  if (← get).index.contains rust || (← get).inProgress.contains rust then return .named rust
  modify fun s => { s with inProgress := s.inProgress.insert rust, leanOf := s.leanOf.insert rust leanStr }
  let mut variants : Array Variant := #[]
  let mut hasProof := false
  for ctor in ind.ctors do
    let (layout, ctorTy) ← constructor ctor args (some t.getAppFn.constLevels!)
    let key := componentString ctor
    let v ← forallTelescopeReducing ctorTy fun fs _ => do
      let names ← fs.mapM fun x => x.fvarId!.getUserName
      let named := names.all fun n => !n.hasMacroScopes
      let mut fields : Array Field := #[]
      let mut invariants := #[]
      let mut values := #[]
      for h : i in [:fs.size] do
        let ty ← inferType fs[i]
        let raw := componentString names[i]!.eraseMacroScopes
        if ← isProp ty then
          let (inv, bounds) ← readProof { root := `LeanRustGen, bounds := fixedBounds }
            cfg.strip rust key raw values ty ext.isSome
          invariants := invariants.push inv
          for (j, bound) in bounds do
            fields := fields.modify j fun field => { field with bounds := field.bounds.push bound }
          continue
        let loc ← match layout.fieldInfo[i]! with
          | .object j _ => pure (FieldLoc.obj j)
          | .usize j => pure (FieldLoc.usize j)
          | .scalar sz off t => pure (FieldLoc.scalar off (scalarIRType sz t))
          | _ => throwError "unsupported erased field {raw} of {ctor}"
        let d ← descOf ty
        let name := if named then rustFieldName raw else ""
        let doc ← if isStructure env c then docLines env (.str c raw) else pure ""
        fields := fields.push { name, key := raw, doc, loc, desc := boxRec (← get).inProgress d }
        values := values.push fs[i]
      return { name := rustTypeName .anonymous (Name.mkSimple key), key, doc := ← docLines env ctor,
               info := toIRCtorInfo layout.ctorInfo, fields, invariants : Variant }
    hasProof := hasProof || !v.invariants.isEmpty
    variants := variants.push v
  let trivial := (← Compiler.LCNF.hasTrivialStructure? c).isSome
  let kind ← do
    if variants.size == 1 && (!hasProof || isStructure env c) then
      if trivial then
        let v := variants[0]!
        let some f := v.fields[0]? | throwError "trivial structure without a field: {c}"
        pure (TypeKind.newtype f.name f.desc)
      else pure (TypeKind.struct variants[0]!)
    else if !hasProof && variants.all (fun v => v.fields.isEmpty) then pure (TypeKind.enum (variants.map Variant.name))
    else pure (TypeKind.sum variants)
  let eqHash ← try
      let inst ← mkAppM ``DecidableEq #[t]
      pure (← synthInstance? inst).isSome
    catch _ => pure false
  let floats := variants.any fun v => v.fields.any fun f => f.desc == .prim "f64" || f.desc == .prim "f32"
  let td : TypeDef := {
    rust, lean := leanStr, module := moduleOf env c, kind, eqHash := eqHash && !floats, hasProof,
    doc := ← docLines env (if c == ``Subtype then original.getAppFn.constName?.getD c else c),
    trivial, record := isStructure env c, subtype := c == ``Subtype, variants, external := ext.isSome }
  modify fun s => { s with
    types := s.types.push td
    index := s.index.insert rust s.types.size
    inProgress := s.inProgress.erase rust
    defined := if cfg.rustPath.isSome && !td.external then s.defined.insert t rust else s.defined }
  return .named rust

end

/-! ## Conversions -/

/-- Rust expression turning the Rust value `x` into an owned boxed `Obj`. -/
partial def toObj (d : Desc) (x : String) (k : Nat := 0) : String :=
  let v := s!"v{k}"
  match d with
  | .prim _ | .named _ => s!"rt::ToLean::to_lean({x})"
  | .list d => s!"rt::list_to_lean({x}, |{v}| {toObj d v (k + 1)})"
  | .array d => s!"rt::array_to_lean({x}, |{v}| {toObj d v (k + 1)})"
  | .option d => s!"rt::option_to_lean({x}, |{v}| {toObj d v (k + 1)})"
  | .except e a => s!"rt::except_to_lean({x}, |{v}| {toObj e v (k + 1)}, |{v}| {toObj a v (k + 1)})"
  | .prod a b => s!"rt::prod_to_lean({x}, |{v}| {toObj a v (k + 1)}, |{v}| {toObj b v (k + 1)})"
  | .fin n => s!"rt::fin_to_lean({x}, {n})"
  | .boxed d => toObj d s!"(*{x})" k
  | .model _ => s!"rt::Model::to_model({x})"
  | .slice d => s!"rt::slice_to_model({x}, |{v}| {toObj d v (k + 1)})"
  | .result d => s!"__lr_result_ok({toObj d x k})"
  | .arrayN d _ => s!"rt::list_n_to_model(Vec::from({x}), |{v}| {toObj d v (k + 1)})"
  | .tyVar _ => "rt::lean_internal_panic_unreachable()"

/-- Rust expression reading a Rust value from the borrowed boxed `Obj` `x`. -/
partial def fromObj (d : Desc) (x : String) (k : Nat := 0) : String :=
  let v := s!"v{k}"
  match d with
  | .prim r | .named r => s!"<{r} as rt::FromLean>::from_lean({x})"
  | .list d => s!"rt::list_from_lean({x}, |{v}| {fromObj d v (k + 1)})"
  | .array d => s!"rt::array_from_lean({x}, |{v}| {fromObj d v (k + 1)})"
  | .option d => s!"rt::option_from_lean({x}, |{v}| {fromObj d v (k + 1)})"
  | .except e a => s!"rt::except_from_lean({x}, |{v}| {fromObj e v (k + 1)}, |{v}| {fromObj a v (k + 1)})"
  | .prod a b => s!"rt::prod_from_lean({x}, |{v}| {fromObj a v (k + 1)}, |{v}| {fromObj b v (k + 1)})"
  | .fin _ => s!"rt::fin_from_lean({x})"
  | .boxed d => s!"Box::new({fromObj d x k})"
  | .model r => s!"<{r} as rt::Model>::from_model({x})"
  | .slice d => s!"rt::slice_from_model({x}, |{v}| {fromObj d v (k + 1)})"
  | .result d => s!"rt::result_value(__lr_result_match({x}), |{v}| {fromObj d v (k + 1)})"
  | .arrayN d _ => s!"rt::array_n_from_model({x}, |{v}| {fromObj d v (k + 1)})"
  | .tyVar _ => "rt::lean_internal_panic_unreachable()"

def signedOf : String → Option String
  | "i8" => some "u8"
  | "i16" => some "u16"
  | "i32" => some "u32"
  | "i64" => some "u64"
  | "isize" => some "usize"
  | _ => none

/-- Rust expression of IR type `ty` (a scalar) for the borrowed boxed object `o`. -/
def unboxExpr (ty : IRType) (o : String) : String :=
  match ty with
  | .usize => s!"rt::lean_unbox_usize({o})"
  | .uint32 => s!"rt::lean_unbox_uint32({o})"
  | .uint64 => s!"rt::lean_unbox_uint64({o})"
  | .float => s!"rt::lean_unbox_float({o})"
  | .float32 => s!"rt::lean_unbox_float32({o})"
  | t => s!"rt::lean_unbox({o}) as {rsType t}"

/-- Rust expression of IR type `ty` for the Rust value `x` (an owned `Obj` for object types). -/
partial def toIR (types : Std.HashMap String TypeDef) (d : Desc) (ty : IRType) (x : String) : String :=
  if !ty.isScalar then toObj d x else
  match d with
  | .prim "bool" => s!"({x}) as u8"
  | .prim "char" => s!"({x}) as u32"
  | .prim r => match signedOf r with
    | some u => s!"({x}) as {u}"
    | none => x
  | .model _ => s!"rt::lean_unbox(rt::Model::to_model({x})) as {rsType ty}"
  | .named r =>
    if types[r]?.any TypeDef.hasProof then
      s!"\{ let o = {toObj d x}; let value = {unboxExpr ty "o"}; rt::lean_dec(o); value }"
    else match types[r]?.map TypeDef.kind with
    | some (.newtype f inner) => toIR types inner ty s!"({x}).{if f.isEmpty then "0" else f}"
    | _ => s!"({x}) as {rsType ty}"
  | _ => x

/-- Rust expression reading a Rust value from `x` of IR type `ty` (borrowed for objects). -/
partial def fromIR (types : Std.HashMap String TypeDef) (d : Desc) (ty : IRType) (x : String) : String :=
  if !ty.isScalar then fromObj d x else
  match d with
  | .prim "bool" => s!"({x}) != 0"
  | .prim "char" => s!"rt::char_of_u32({x})"
  | .prim r => match signedOf r with
    | some _ => s!"({x}) as {r}"
    | none => x
  | .model r => s!"<{r} as rt::Model>::from_model(rt::lean_box(({x}) as usize))"
  | .named r =>
    if types[r]?.any TypeDef.hasProof then
      let boxed := if boxFn ty == "lean_box" then s!"rt::lean_box(({x}) as usize)" else s!"rt::{boxFn ty}({x})"
      s!"\{ let o = {boxed}; let value = {fromObj d "o"}; rt::lean_dec(o); value }"
    else match types[r]?.map TypeDef.kind with
    | some (.newtype f inner) =>
      if f.isEmpty then s!"{r}({fromIR types inner ty x})" else s!"{r} \{ {f}: {fromIR types inner ty x} }"
    | _ => s!"{r}::from_lean_tag(({x}) as u32)"
  | _ => x

/-! ## Generated types -/

def fieldBinder (i : Nat) : String := s!"f{i}"

def fieldSet (types : Std.HashMap String TypeDef) (v : Variant) (f : Field) (x : String) : String :=
  let n := v.info.size + v.info.usize
  match f.loc with
  | .obj i => s!"rt::lean_ctor_set(o, {i}, {toObj f.desc x});"
  | .usize i => s!"rt::lean_ctor_set_usize(o, {i}, {toIR types f.desc .usize x});"
  | .scalar off ty =>
    match ssetFn ty with
    | .ok fn => s!"rt::{fn}(o, {offsetStr n off}, {toIR types f.desc ty x});"
    | .error _ => "rt::lean_internal_panic_unreachable();"

def fieldGet (types : Std.HashMap String TypeDef) (v : Variant) (f : Field) : String :=
  let n := v.info.size + v.info.usize
  match f.loc with
  | .obj i => fromObj f.desc s!"rt::lean_ctor_get(o, {i})"
  | .usize i => fromIR types f.desc .usize s!"rt::lean_ctor_get_usize(o, {i})"
  | .scalar off ty =>
    match sprojFn ty with
    | .ok fn => fromIR types f.desc ty s!"rt::{fn}(o, {offsetStr n off})"
    | .error _ => "rt::lean_internal_panic_unreachable()"

def isUnitCtor (v : Variant) : Bool := v.info.size == 0 && v.info.usize == 0 && v.info.ssize == 0

/-- Statements building the object of `v` from the bindings `f0`, `f1`, … into `o`. -/
def buildCtor (types : Std.HashMap String TypeDef) (v : Variant) : String := Id.run do
  if isUnitCtor v then return s!"rt::lean_box({v.info.cidx})"
  let mut s := s!"let o = {ctorAlloc v.info}; "
  for h : i in [0:v.fields.size] do
    s := s ++ fieldSet types v v.fields[i] (fieldBinder i) ++ " "
  return "{ " ++ s ++ "o }"

def readCtor (types : Std.HashMap String TypeDef) (path : String) (v : Variant) : String :=
  if v.fields.isEmpty then path
  else if v.fields.all (!·.name.isEmpty) then
    path ++ " { " ++ ", ".intercalate (v.fields.toList.map fun f => s!"{f.name}: {fieldGet types v f}") ++ " }"
  else path ++ "(" ++ ", ".intercalate (v.fields.toList.map (fieldGet types v)) ++ ")"

def fieldPattern (path : String) (v : Variant) : String :=
  if v.fields.isEmpty then path
  else if v.fields.all (!·.name.isEmpty) then
    path ++ " { " ++ ", ".intercalate ((v.fields.toList.zipIdx).map fun (f, i) => s!"{f.name}: {fieldBinder i}") ++ " }"
  else path ++ "(" ++ ", ".intercalate ((List.range v.fields.size).map fieldBinder) ++ ")"

def fieldDecls (v : Variant) (pub : Bool) : String :=
  let p := if pub then "pub " else ""
  if v.fields.all (!·.name.isEmpty) then
    "{ " ++ ", ".intercalate (v.fields.toList.map fun f => f.doc ++ s!"{p}{f.name}: {f.desc.rustType}") ++ " }"
  else "(" ++ ", ".intercalate (v.fields.toList.map fun f => f.doc ++ s!"{p}{f.desc.rustType}") ++ ")"

def derives (td : TypeDef) (copy : Bool) : String :=
  let base := if copy then ["Debug", "Clone", "Copy", "PartialEq"] else ["Debug", "Clone", "PartialEq"]
  let all := if td.eqHash then base ++ ["Eq", "Hash"] else base
  s!"#[derive({", ".intercalate all})]"

def emitTypeDef (types : Std.HashMap String TypeDef) (td : TypeDef) : String :=
  let doc := td.doc ++ s!"#[doc = {quoteString s!"Lean type `{td.lean}` (module `{td.module}`)."}]\n"
  let r := td.rust
  let impls (toBody fromBody : String) :=
    s!"impl rt::ToLean for {r} \{\n    unsafe fn to_lean(self) -> Obj \{\n        {toBody}\n    }\n}\n" ++
    s!"impl rt::FromLean for {r} \{\n    unsafe fn from_lean(o: Obj) -> Self \{\n        {fromBody}\n    }\n}\n"
  match td.kind with
  | .struct v =>
    let decl := if v.fields.isEmpty && td.hasProof then s!"pub struct {r}(());\n"
      else if v.fields.isEmpty then s!"pub struct {r} \{}\n"
      else if v.fields.all (fun f => !f.name.isEmpty) then s!"pub struct {r} {fieldDecls v (!td.hasProof)}\n"
      else s!"pub struct {r}{fieldDecls v (!td.hasProof)};\n"
    let bind := if v.fields.isEmpty then s!"let _ = self;" else s!"let {fieldPattern r v} = self;"
    let fromBody := if v.fields.isEmpty && td.hasProof then "let _ = o; Self(())"
      else if v.fields.isEmpty then s!"let _ = o; {r} \{}" else readCtor types r v
    doc ++ derives td false ++ "\n" ++ decl ++
      impls s!"{bind} {buildCtor types v}" fromBody
  | .newtype f inner =>
    let fields := fieldDecls td.variants[0]! (!td.hasProof)
    let decl := if f.isEmpty then s!"pub struct {r}{fields};\n" else s!"pub struct {r} {fields}\n"
    let acc := if f.isEmpty then "0" else f
    let mk := if f.isEmpty then s!"{r}({fromObj inner "o"})" else s!"{r} \{ {f}: {fromObj inner "o"} }"
    doc ++ derives td false ++ "\n" ++ decl ++ impls (toObj inner s!"self.{acc}") mk
  | .enum ctors =>
    let variants := ctors.toList.zipIdx.map fun (c, i) => td.variants[i]!.doc ++ s!"    {c} = {i},\n"
    let arms := ctors.toList.zipIdx.map fun (c, i) => s!"            {i} => {r}::{c},\n"
    doc ++ derives td true ++ "\n" ++ s!"pub enum {r} \{\n" ++ String.join variants ++ "}\n" ++
      s!"impl {r} \{\n    #[doc(hidden)]\n    pub fn from_lean_tag(tag: u32) -> Self \{\n        match tag \{\n" ++ String.join arms ++
      "            _ => unreachable!(),\n        }\n    }\n}\n" ++
      impls "rt::lean_box(self as usize)" s!"{r}::from_lean_tag(rt::lean_unbox(o) as u32)"
  | .sum vs =>
    let view := if td.hasProof then r ++ "View" else r
    let variants := vs.toList.map fun v => v.doc ++
      if v.fields.isEmpty then s!"    {v.name},\n" else s!"    {v.name}{fieldDecls v false},\n"
    let toArms := vs.toList.map fun v =>
      let value := if td.trivial then toObj v.fields[0]!.desc "f0" else buildCtor types v
      s!"            {fieldPattern s!"{view}::{v.name}" v} => {value},\n"
    let fromArms := vs.toList.map fun v => s!"            {v.info.cidx} => {readCtor types s!"{view}::{v.name}" v},\n"
    let read := "match rt::lean_obj_tag(o) {\n" ++ String.join fromArms ++ "            _ => unreachable!(),\n        }"
    let read := if td.trivial then
        let v := vs[0]!
        let f := v.fields[0]!
        let x := fromObj f.desc "o"
        if f.name.isEmpty then s!"{view}::{v.name}({x})" else s!"{view}::{v.name} \{ {f.name}: {x} }"
      else read
    let wrapper := if td.hasProof then
      s!"{derives td false}\npub struct {r}({view});\nimpl {r} \{ pub fn view(&self) -> &{view} \{ &self.0 } }\n"
      else ""
    doc ++ wrapper ++ derives td false ++ "\n" ++ s!"pub enum {view} \{\n" ++ String.join variants ++ "}\n" ++
      impls ((if td.hasProof then "match self.0 {\n" else "match self {\n") ++ String.join toArms ++ "        }")
        (if td.hasProof then s!"Self({read})" else read)

/-! ## Signatures -/

/-- Code of an instance argument: a call of compiled functions on erased arguments. -/
inductive InstCode where
  | call (fn : Name) (args : Array (Option InstCode))

inductive ParamKind where
  /-- An irrelevant parameter: `lean_box(0)`. -/
  | erased
  /-- The `IO` world: not passed. -/
  | world
  | value (rust : String) (d : Desc)
  | inst (code : InstCode)

partial def InstCode.rename (f : Name → Name) : InstCode → InstCode
  | .call fn args => .call (f fn) (args.map (·.map (·.rename f)))

structure PublicSig where
  /-- Per IR parameter. -/
  params : Array ParamKind
  result : Desc
  /-- Only EST.Out wraps a value in a success or error constructor. -/
  est : Bool
  io : Bool
  /-- Functions instance arguments call. -/
  instFns : Array Name
  deriving Inhabited

partial def instCode (e : Lean.Expr) : MarshalM (InstCode × Array Name) := do
  let e ← instantiateMVars e
  let .const c _ := e.getAppFn | throwError "instance `{e}` is not a constant application"
  let some d := findEnvDecl (← getEnv) c | throwError "instance `{c}` has no IR"
  let args := e.getAppArgs
  if d.params.size != args.size then throwError "instance `{c}` is partially applied"
  let mut out : Array (Option InstCode) := #[]
  let mut fns := #[c]
  for h : i in [0:args.size] do
    let p := d.params[i]!
    if p.ty.isErased then out := out.push none
    else if p.ty.isScalar then throwError "instance `{c}` takes a scalar argument"
    else
      let (code, fs) ← instCode args[i]
      out := out.push (some code)
      fns := fns ++ fs
  return (.call c out, fns)

def publicSig (name : Name) (ps : Array Param) : MarshalM PublicSig := do
  Leanfran.Marshal.withSignature name ps.size fun sig => do
    let xs := sig.binders
    let body := sig.reduced
    let baseIO := body.getAppFn.constName? == some `ST.Out && body.getAppArgs[0]!.constName? == some ``IO.RealWorld
    let est := body.getAppFn.constName? == some `EST.Out
    let errTy := if est then body.getAppArgs[0]!.constName? else none
    if est && errTy != some ``IO.Error && errTy != some ``Empty then
      throwError "`EIO` with an error type other than `IO.Error`"
    let mut params := #[]
    let mut instFns := #[]
    let mut used : Std.HashSet String := {}
    for h : i in [0:xs.size] do
      let x := xs[i]
      let p := ps[i]!
      let ldecl ← x.fvarId!.getDecl
      if (est || baseIO) && i + 1 == xs.size then params := params.push .world; continue
      if ← isProp ldecl.type then throwError "takes a proof argument `{ldecl.userName}`"
      if p.ty.isErased then params := params.push .erased; continue
      if ldecl.binderInfo.isInstImplicit then
        if ldecl.type.hasFVar then throwError "instance argument over a type variable"
        let some inst ← withLCtx {} #[] (synthInstance? ldecl.type) | throwError "cannot synthesize the instance `{ldecl.type}`"
        let (code, fs) ← instCode inst
        params := params.push (.inst code)
        instFns := instFns ++ fs
        continue
      let d ← descOf ldecl.type
      let base := if ldecl.userName.hasMacroScopes then s!"arg{i}" else rustFieldName (componentString ldecl.userName.eraseMacroScopes)
      let base := if base == "_" || base == "_" ++ "_" then s!"arg{i}" else base
      let mut nm := base
      let mut k := 1
      while used.contains nm do
        nm := s!"{base}_{k}"; k := k + 1
      used := used.insert nm
      params := params.push (.value nm d)
    let result ← if est then descOf body.getAppArgs[2]! else if baseIO then descOf body.getAppArgs[1]! else descOf sig.result
    return { params, result, est, io := errTy == some ``IO.Error, instFns }

/-! ## Public functions -/

structure PublicFn where
  lean : Name
  rust : String
  target : Name
  sig : PublicSig
  doc : String

partial def instExpr (decls : Std.HashMap Name Decl) : InstCode → String
  | .call c args =>
    match decls[c]? with
    | none => "rt::lean_internal_panic_unreachable()"
    | some d =>
    if isConst d then s!"\{ let i = {fnName c}(); rt::lean_inc(i); i }"
    else
      let vals := args.map fun a => match a with
        | none => "rt::lean_box(0)"
        | some code => instExpr decls code
      let binds := String.join (vals.toList.zipIdx.map fun (v, i) =>
        s!"let i{i} = {v}; " ++ if isObjType d.params[i]!.ty then s!"__inst.own(i{i}, 1); " else "")
      let call := s!"{fnName c}({", ".intercalate ((List.range vals.size).map (s!"i{·}")) })"
      let transfers := String.join ((d.params.toList.zipIdx).filterMap fun (p, i) =>
        if !p.borrow && isObjType p.ty then some s!"__inst.transfer(i{i}); " else none)
      let decs := String.join ((d.params.toList.zipIdx).filterMap fun (p, i) =>
        if p.borrow && isObjType p.ty then some s!" __inst.transfer(i{i}); rt::lean_dec(i{i});" else none)
      "{ let mut __inst = rt::PanicFrame::new(); " ++ binds ++ transfers ++ s!"let r = {call};" ++ decs ++ " r }"

def trackArg (i : Nat) : String :=
  s!"__frame.own(__a{i}, 1);"

def transferArg (i : Nat) : String :=
  s!"__frame.transfer(__a{i});"

def releaseArg (i : Nat) : String :=
  transferArg i ++ s!" rt::lean_dec(__a{i});"

def emitPublic (types : Std.HashMap String TypeDef) (decls : Std.HashMap Name Decl) (facade : String)
    (f : PublicFn) (internal := false) : Except String String := do
  let some d := decls[f.target]? | throw s!"function was not collected: {f.target}"
  let ps := d.params
  let mut sigParams := #[]
  let mut stmts := #["let mut __frame = rt::PanicFrame::new();"]
  let mut args := #[]
  let mut transfers := #[]
  let mut decs := #[]
  for h : i in [0:f.sig.params.size] do
    let p := ps[i]!
    match f.sig.params[i] with
    | .world => pure ()
    | .erased => args := args.push "rt::lean_box(0)"
    | .inst code =>
      stmts := stmts.push s!"let __a{i}: Obj = {instExpr decls code};"
      args := args.push s!"__a{i}"
      stmts := stmts.push (trackArg i)
      if p.borrow then decs := decs.push (releaseArg i)
      else transfers := transfers.push (transferArg i)
    | .value nm desc =>
      if desc == .prim "String" then
        sigParams := sigParams.push s!"{nm}: impl AsRef<str>"
        stmts := stmts.push s!"let __a{i}: Obj = rt::ToLean::to_lean({nm}.as_ref());"
      else
        sigParams := sigParams.push s!"{nm}: {desc.rustType}"
        stmts := stmts.push s!"let __a{i}: {rsType p.ty} = {toIR types desc p.ty nm};"
      args := args.push s!"__a{i}"
      unless p.ty.isScalar do
        stmts := stmts.push (trackArg i)
        if p.borrow then decs := decs.push (releaseArg i)
        else transfers := transfers.push (transferArg i)
  let resTy := f.sig.result.rustType
  let retTy := if f.sig.io then s!"std::io::Result<{resTy}>" else resTy
  let call := if isConst d then s!"{fnName f.target}()" else s!"{fnName f.target}({", ".intercalate args.toList})"
  let errorFn := fnName ``IO.Error.toString
  let errorCall := match decls[``IO.Error.toString]? with
    | some ed => if ed.params[0]!.borrow then s!"{errorFn}(__e)" else s!"\{ rt::lean_inc(__e); {errorFn}(__e) }"
    | none => "rt::lean_internal_panic_unreachable()"
  let body :=
    if f.sig.est then
      let value := fromObj f.sig.result "rt::lean_io_result_get_value(__r)"
      let res := if f.sig.io then
          s!"if rt::lean_io_result_is_ok(__r) \{ Ok({value}) } else \{ let __e = rt::lean_io_result_get_error(__r); Err(rt::io_error_to_std(__e, {errorCall})) }"
        else value
      s!"let __r: Obj = {call};\n        __frame.own(__r, 1);\n        {String.join (decs.toList.map (· ++ " "))}let __v = {res};\n        __frame.transfer(__r);\n        rt::lean_dec(__r);\n        __v"
    else if d.resultType.isScalar then
      s!"let __r: {rsType d.resultType} = {call};\n        {String.join (decs.toList.map (· ++ " "))}{fromIR types f.sig.result d.resultType "__r"}"
    else if isConst d then
      s!"let __r: Obj = {call};\n        {fromObj f.sig.result "__r"}"
    else
      s!"let __r: Obj = {call};\n        __frame.own(__r, 1);\n        {String.join (decs.toList.map (· ++ " "))}let __v = {fromObj f.sig.result "__r"};\n        __frame.transfer(__r);\n        rt::lean_dec(__r);\n        __v"
  let stmtStr := String.join ((stmts ++ transfers).toList.map (s!"        " ++ · ++ "\n"))
  let visibility := if internal then "" else s!"#[doc = {quoteString f.doc}]\n#[{facade}::exported({quoteString (toString f.lean)})]\npub "
  return s!"{visibility}fn {f.rust}({", ".intercalate sigParams.toList}) -> {retTy} \{\n    unsafe \{\n{stmtStr}        {body}\n    }\n}\n"

def construct (path : String) (v : Variant) (args : List String) : String :=
  if v.fields.isEmpty then path
  else if v.fields[0]!.name.isEmpty then path ++ "(" ++ ", ".intercalate args ++ ")"
  else path ++ " { " ++ ", ".intercalate ((v.fields.toList.zip args).map fun (f, a) => s!"{f.name}: {a}") ++ " }"

private def constructorMethod (td : TypeDef) (v : Variant) : String :=
  if td.record then "new" else if rustFieldName v.key == "view" then "new_view" else rustFieldName v.key

def validator (types : Std.HashMap String TypeDef) (decls : Std.HashMap Name Decl)
    (td : TypeDef) : Except String String := do
  let r := td.rust
  let mut code := ""
  let mut methods := ""
  for v in td.variants do
    let fields := v.fields.toList.zipIdx
    let args := fields.map fun (_, i) => fieldBinder i
    let params := fields.map fun (f, i) => s!"f{i}: {f.desc.rustType}"
    let mut checks := ""
    for (field, i) in fields do
      if let .fin n := field.desc then
        checks := checks ++ s!"        if f{i} >= {n} \{ return Err(rt::ValidationError(\"Fin out of range\")); }\n"
    for inv in v.invariants do
      let name := "__check_" ++ fnName inv.decider
      let ps := inv.args.map fun i => ParamKind.value (fieldBinder i) v.fields[i]!.desc
      let sig : PublicSig := { params := ps, result := .prim "bool", est := false, io := false, instFns := #[] }
      let f : PublicFn := { lean := inv.decider, target := inv.decider, rust := name, sig, doc := "" }
      code := code ++ (← emitPublic types decls "" f true)
      let vals := inv.args.toList.map fun i => s!"f{i}.clone()"
      let error := quoteString s!"{td.lean}.{inv.field}: {inv.prop}"
      checks := checks ++ s!"        if !{name}({", ".intercalate vals}) \{ return Err(rt::ValidationError({error})); }\n"
    let method := constructorMethod td v
    let value := if td.record && v.fields.isEmpty then "Self(())" else if td.record then construct "Self" v args else s!"Self({construct (r ++ "View::" ++ v.name) v args})"
    methods := methods ++ s!"    pub fn {method}({", ".intercalate params}) -> Result<Self, rt::ValidationError> \{\n{checks}        Ok({value})\n    }\n"
    if td.record then
      for (f, i) in fields do
        let acc := if f.name.isEmpty then toString i else f.name
        let getter := if f.name.isEmpty then s!"field_{i}" else if f.name == "new" then "get_new" else f.name
        methods := methods ++ f.doc ++ s!"    pub fn {getter}(&self) -> &{f.desc.rustType} \{ &self.{acc} }\n"
      if v.fields.size == 1 then
        let t := v.fields[0]!.desc.rustType
        code := code ++ s!"impl std::convert::TryFrom<{t}> for {r} \{ type Error = rt::ValidationError; fn try_from(value: {t}) -> Result<Self, Self::Error> \{ Self::new(value) } }\n"
  return code ++ s!"impl {r} \{\n{methods}}\n"

private def fieldSchema (f : Field) : String := Id.run do
  let mut schema := s!"<{f.desc.rustType} as rt::LeanJson>::schema(defs)"
  if let .fin n := f.desc then
    schema := s!"rt::json::bounded({schema}, \"exclusiveMaximum\", \"{n}\")"
  for (key, n) in f.bounds do
    schema := s!"rt::json::bounded({schema}, {quoteString key}, \"{n}\")"
  return schema

private def decodeField (f : Field) (x : String) : String :=
  let val := s!"<{f.desc.rustType} as rt::LeanJson>::decode({x})?"
  match f.desc with
  | .fin n => s!"\{ let i = {val}; if i >= {n} \{ return Err(rt::JsonError(\"Fin out of range\")); } i }"
  | _ => val

def emitJson (td : TypeDef) : String := Id.run do
  let r := td.rust
  let mut enc := ""
  let mut dec := ""
  let mut schemas := #[]
  let wrapped := td.hasProof && !td.record
  let view := if wrapped then r ++ "View" else "Self"
  for v in td.variants do
    let path := match td.kind with
      | .enum _ | .sum _ => view ++ "::" ++ v.name
      | _ => "Self"
    let fields := v.fields.toList.zipIdx
    let tag := quoteString v.key
    let positional := td.subtype || v.fields.any fun f => f.name.isEmpty
    let single := positional && fields.length == 1
    let nullary := !td.record && fields.isEmpty
    let payload (schema : Bool) := Id.run do
      let values := fields.map fun (f, i) =>
        let x := if schema then fieldSchema f else s!"rt::LeanJson::encode(f{i})"
        if positional then x else s!"({quoteString f.key}, {x})"
      let args := ", ".intercalate values
      if single then return args
      if positional then return if schema then s!"rt::json::tuple(vec![{args}])" else s!"J::Array(vec![{args}])"
      return if schema then s!"rt::json::record([{args}])" else s!"J::object([{args}])"
    let value := if td.record then payload false else if nullary then s!"J::Text({tag}.into())"
      else s!"J::object([({tag}, {payload false})])"
    let schema := if td.record then payload true else if nullary then s!"J::object([(\"const\", J::Text({tag}.into()))])"
      else s!"rt::json::record([({tag}, {payload true})])"
    schemas := schemas.push schema
    let pattern := if v.fields.isEmpty && path == "Self" then "Self { .. }" else fieldPattern path v
    enc := enc ++ s!"            {pattern} => {value},\n"
    let keys := ", ".intercalate (fields.map fun (f, _) => quoteString f.key)
    let names := ", ".intercalate (fields.map fun (_, i) => fieldBinder i)
    let unpack := if nullary then "" else if single then "let f0 = v; "
      else if positional then s!"let [{names}] = v.tuple()?; " else s!"let [{names}] = v.fields([{keys}])?; "
    let args := fields.map fun (f, i) => decodeField f (fieldBinder i)
    let method := constructorMethod td v
    let make := if td.hasProof then s!"Self::{method}({", ".intercalate args})?"
      else if path == "Self" && fields.isEmpty then "Self {}" else construct path v args
    let body := unpack ++ s!"Ok({make})"
    dec := dec ++ if td.record then body else s!"            ({tag}, {if nullary then "None" else "Some(v)"}) => \{ {body} },\n"
  if !td.record then
    dec := "match v.tag()? {\n" ++ dec ++ "            _ => Err(rt::JsonError(\"unknown constructor\")),\n        }"
  let schema := if td.record then schemas[0]! else s!"J::object([(\"oneOf\", J::Array(vec![{", ".intercalate schemas.toList}]))])"
  let target := if wrapped then "self.view()" else "self"
  return s!"impl rt::LeanJson for {r} \{
    fn encode(&self) -> rt::json::Value \{
        #[allow(unused_imports)] use rt::json::Value as J;
        match {target} \{
{enc}        }
    }
    fn decode(v: &rt::json::Value) -> Result<Self, rt::JsonError> \{
        {dec}
    }
    fn schema(defs: &mut rt::json::Definitions) -> rt::json::Value \{
        #[allow(unused_imports)] use rt::json::Value as J;
        rt::json::reference::<Self>(defs, |defs| \{ let _ = &defs; {schema} })
    }
}\n"

/-! ## Functions on handles -/

/-- The trait implementations that let a handle (`rt::Lean`) hold the generated type `td`. -/
def emitReprImpl (td : TypeDef) : String :=
  let r := td.rust
  s!"unsafe impl rt::LeanRepr for {r} \{\n    type Value = {r};\n    unsafe fn to_obj(value: {r}) -> Obj \{\n        rt::ToLean::to_lean(value)\n    }\n    unsafe fn from_obj(o: Obj) -> {r} \{\n        <{r} as rt::FromLean>::from_lean(o)\n    }\n}\n" ++
  s!"unsafe impl rt::IntoLean<{r}> for {r} \{\n    unsafe fn into_obj(self) -> Obj \{\n        rt::ToLean::to_lean(self)\n    }\n}\n"

/-- The public function `f` on handles: arguments are Rust values or handles, the result is a
    handle. `none` when `f` is an `IO` action or uses a type a handle cannot hold. -/
def emitHandle (decls : Std.HashMap Name Decl) (f : PublicFn)
    (handle : String := "Lean") : Except String (Option String) := do
  let some d := decls[f.target]? | throw s!"function was not collected: {f.target}"
  if f.sig.params.any (fun p => match p with | .world => true | _ => false) then return none
  let some resTy := f.sig.result.leanType? | return none
  let ps := d.params
  let mut sigParams := #[]
  let mut stmts := #["let mut __frame = rt::PanicFrame::new();"]
  let mut args := #[]
  let mut transfers := #[]
  let mut decs := #[]
  for h : i in [0:f.sig.params.size] do
    let p := ps[i]!
    match f.sig.params[i] with
    | .world => pure ()
    | .erased => args := args.push "rt::lean_box(0)"
    | .inst code =>
      stmts := stmts.push s!"let __a{i}: Obj = {instExpr decls code};"
      args := args.push s!"__a{i}"
      stmts := stmts.push (trackArg i)
      if p.borrow then decs := decs.push (releaseArg i)
      else transfers := transfers.push (transferArg i)
    | .value nm desc =>
      let some ty := desc.leanType? | return none
      sigParams := sigParams.push s!"{nm}: impl rt::IntoLean<{ty}>"
      let obj := s!"rt::IntoLean::<{ty}>::into_obj({nm})"
      if p.ty.isScalar then
        stmts := stmts.push s!"let __a{i}: {rsType p.ty} = \{ let o = {obj}; let v = {unboxExpr p.ty "o"}; rt::lean_dec(o); v };"
      else
        stmts := stmts.push s!"let __a{i}: Obj = {obj};"
        stmts := stmts.push (trackArg i)
        if p.borrow then decs := decs.push (releaseArg i)
        else transfers := transfers.push (transferArg i)
      args := args.push s!"__a{i}"
  let call := if isConst d then s!"{fnName f.target}()" else s!"{fnName f.target}({", ".intercalate args.toList})"
  let decStr := String.join (decs.toList.map (· ++ " "))
  let body :=
    if d.resultType.isScalar then
      let boxed := if boxFn d.resultType == "lean_box" then "rt::lean_box(__r as usize)" else s!"rt::{boxFn d.resultType}(__r)"
      s!"let __r: {rsType d.resultType} = {call};\n            {decStr}rt::{handle}::from_owned({boxed})"
    else if isConst d then
      s!"let __r: Obj = {call};\n            rt::lean_inc(__r);\n            rt::{handle}::from_owned(__r)"
    else
      s!"let __r: Obj = {call};\n            {decStr}rt::{handle}::from_owned(__r)"
  let stmtStr := String.join ((stmts ++ transfers).toList.map (s!"            " ++ · ++ "\n"))
  let doc := s!"`{f.rust}` on handles. {f.doc}"
  return some s!"    #[doc = {quoteString doc}]\n    pub fn {f.rust}({", ".intercalate sigParams.toList}) -> rt::{handle}<{resTy}> \{\n        unsafe \{\n{stmtStr}            {body}\n        }\n    }\n"

/-! ## Rust functions -/

/-- A Rust function of the crate named by `@[extern "rs:<path>(<modes>)"]`, with `->()` after the
    modes when it returns `()`. A mode is `_` (by value), `&` or `&mut` per argument; the values
    of the `&mut` arguments after the call follow the result, as in Aeneas's model. -/
structure RustCallee where
  path : String
  modes : Array String
  unitRet : Bool
  /-- The crate, `in <crate>`: `crate` in `path` is its root. -/
  crate? : Option String := none
  deriving Inhabited

def parseRustExtern (sym : String) : Except String RustCallee := do
  let cs := sym.toList.drop 3
  let (pathCs, rest) := cs.span (· != '(')
  let some (args, after) := (match rest with
      | '(' :: r => let (a, b) := r.span (· != ')'); some (a, b.drop 1)
      | _ => none) | throw s!"invalid Rust extern `{sym}`: expected `rs:<path>(<modes>)`"
  let modes := ((String.ofList args).splitOn ",").map (fun m => (String.ofList (m.toList.filter (!·.isWhitespace))))
    |>.filter (!·.isEmpty) |>.toArray
  for m in modes do
    unless m == "_" || m == "&" || m == "&mut" do throw s!"invalid mode `{m}` in the Rust extern `{sym}`"
  let (ret, crate?) ← match (String.ofList after).splitOn " in " with
    | [ret] => pure (ret, none)
    | [ret, crate] => pure (ret, some crate.trimAscii.toString)
    | _ => throw s!"invalid Rust extern `{sym}`"
  let ret := ret.trimAscii.toString
  unless ret.isEmpty || ret == "->()" do throw s!"invalid Rust extern `{sym}`"
  return { path := String.ofList pathCs, modes, unitRet := ret == "->()", crate? }

/-- A Rust value from the Rust values `xs`: `()`, `x` or nested pairs `(a, (b, c))`. -/
def rustTuple : List String → String
  | [] => "()"
  | [a] => a
  | a :: rest => s!"({a}, {rustTuple rest})"

/-- A block calling the Rust function with the variables `args`, whose value is the result of
    the model (the result, then the `&mut` arguments). -/
def rustCall (c : RustCallee) (args : Array String) : String :=
  let actual := (args.zip c.modes).map fun (a, m) =>
    if m == "&" then s!"&{a}" else if m == "&mut" then s!"&mut {a}" else a
  let call := s!"{c.path}({", ".intercalate actual.toList})"
  let muts := (args.zip c.modes).filterMap fun (a, m) => if m == "&mut" then some a else none
  let value := rustTuple ((if c.unitRet then [] else ["__v"]) ++ muts.toList)
  if c.unitRet then s!"\{ {call}; {value} }" else s!"\{ let __v = {call}; {value} }"

/-- The function of an `rs:` extern: it converts the Lean arguments to Rust values, calls the
    Rust function and converts the result. A `Result` is `ok` of the value, or `fail panic`
    when the Rust function panics. -/
def emitRustExtern (types : Std.HashMap String TypeDef) (name : Name) (ps : Array Param) (ty : IRType)
    (sig : PublicSig) (c : RustCallee) : Except String String := do
  let mut stmts := #[]
  let mut args := #[]
  for h : i in [0:sig.params.size] do
    let p := ps[i]!
    match sig.params[i] with
    | .value nm d =>
      let m := c.modes[args.size]?.getD "_"
      let mutKw := if m == "&mut" then "mut " else ""
      stmts := stmts.push s!"let {mutKw}{nm}: {d.rustType} = {fromIR types d p.ty (varName p.x)};"
      if !p.borrow && !p.ty.isScalar then
        stmts := stmts.push s!"__frame.transfer({varName p.x}); rt::lean_dec({varName p.x});"
      args := args.push nm
    | .erased => pure ()
    | _ => throw s!"{name}: the Rust extern takes an argument that is not a value"
  if args.size != c.modes.size then
    throw s!"{name}: the Rust function {c.path} takes {c.modes.size} arguments, the Lean function {args.size}"
  let call := rustCall c args
  let body := match sig.result with
    | .result inner =>
      s!"match ::std::panic::catch_unwind(::std::panic::AssertUnwindSafe(move || {call})) \{\n        Ok(__v) => __lr_result_ok({toObj inner "__v"}),\n        Err(_) => __lr_result_fail_panic(),\n    }"
    | d => s!"let __v: {d.rustType} = {call};\n    {toIR types d ty "__v"}"
  let stmtStr := String.join (stmts.toList.map (s!"    " ++ · ++ "\n"))
  let allow := "#[allow(dead_code, non_snake_case, unused_mut, clippy::all)]\n"
  if ps.isEmpty then
    return s!"{allow}unsafe fn {fnName name}_init() -> {rsType ty} \{\n    {body}\n}\n{constantFn name ty}"
  return s!"{allow}pub(crate) unsafe fn {fnName name}({paramList ps}) -> {rsType ty} \{\nlet mut __frame = rt::PanicFrame::new();\n{ownedParams ps}{stmtStr}    {body}\n}\n"

/-- The specs whose calls the module of the crate `modelNs` replaces, with the externs that replace
    them: those of the functions of the crate whose arguments and result cross to Rust and back. -/
def rustReplacements (modelNs : Option Name) : MarshalM (Std.HashMap Name Name) := do
  let env ← getEnv
  let mut found := {}
  for (spec, target) in Leanfran.Csimp.replacements env "rs" do
    let some d := findEnvDecl env spec | continue
    let some sym := Leanfran.IRAnalysis.externSymbol env target | continue
    let c ← ofExcept (parseRustExtern sym)
    if c.crate?.any fun crate => modelNs.all (·.toString (escape := false) != crate) then continue
    let saved ← get
    let sig? ← try pure (some (← publicSig target d.params)) catch _ => pure none
    set saved
    let some sig := sig? | continue
    let values := sig.params.filter (· matches .value ..)
    if sig.est || sig.params.any (fun p => !(p matches .value .. | .erased)) || values.size != c.modes.size then continue
    found := found.insert spec target
  return found

/-- A public function that a Rust function replaces: it calls the Rust function with its Rust arguments. -/
def emitPublicRust (facade : String) (f : PublicFn) (c : RustCallee) : Except String String := do
  let vals := f.sig.params.filterMap fun | .value nm d => some (nm, d) | _ => none
  if vals.size != c.modes.size then
    throw s!"{f.lean}: the Rust function {c.path} takes {c.modes.size} arguments, the Lean function {vals.size}"
  let sigParams := vals.map fun (nm, d) => if d == .prim "String" then s!"{nm}: impl AsRef<str>" else s!"{nm}: {d.rustType}"
  let stmts := (vals.zip c.modes).filterMap fun ((nm, d), m) =>
    let mutKw := if m == "&mut" then "mut " else ""
    if d == .prim "String" then some s!"let {mutKw}{nm}: String = {nm}.as_ref().to_string();"
    else if m == "&mut" then some s!"let mut {nm} = {nm};" else none
  let stmtStr := String.join (stmts.toList.map (s!"    " ++ · ++ "\n"))
  let visibility := s!"#[doc = {quoteString f.doc}]\n#[{facade}::exported({quoteString (toString f.lean)})]\npub "
  return s!"{visibility}fn {f.rust}({", ".intercalate sigParams.toList}) -> {f.sig.result.rustType} \{\n{stmtStr}    {rustCall c (vals.map Prod.fst)}\n}\n"

/-- A call of the compiled function `d` with the values `vals` for its relevant parameters, an
    owned result. Owned values passed to a borrowed parameter are released after the call. -/
def helperCall (d : Decl) (vals : List String) : String := Id.run do
  let mut args := #[]
  let mut binds := ""
  let mut decs := ""
  let mut rest := vals
  let mut k := 0
  for p in d.params do
    if p.ty.isVoid then continue
    if p.ty.isErased then args := args.push "rt::lean_box(0)"; continue
    binds := binds ++ s!"let __h{k} = {rest.headD "rt::lean_box(0)"}; "
    rest := rest.tail
    args := args.push s!"__h{k}"
    if p.borrow && !p.ty.isScalar then
      binds := binds ++ s!"__helper.own(__h{k}, 1); "
      decs := decs ++ s!" __helper.transfer(__h{k}); rt::lean_dec(__h{k});"
    k := k + 1
  return "{ let mut __helper = rt::PanicFrame::new(); " ++ binds ++ s!"let __r = {fnName d.name}({", ".intercalate args.toList});" ++ decs ++ " __r }"

def resultOk : Name := `Aeneas.Std.Result.ok
def resultMatch : Name := `Aeneas.Std.Result.match
def resultFail : Name := `Aeneas.Std.Result.fail

/-- `__lr_result_ok`, `__lr_result_match` and `__lr_result_fail_panic`: Aeneas's `Result` from
    and to Rust. -/
def emitResultHelpers (decls : Std.HashMap Name Decl) : String := Id.run do
  let (some ok, some mt, some fl) := (decls[resultOk]?, decls[resultMatch]?, decls[resultFail]?) | return ""
  let allow := "#[allow(dead_code, non_snake_case, clippy::all)]\n"
  return allow ++ s!"unsafe fn __lr_result_ok(v: Obj) -> Obj \{\n    {helperCall ok ["v"]}\n}\n" ++
    allow ++ s!"unsafe fn __lr_result_match(r: Obj) -> Obj \{\n    rt::lean_inc(r);\n    {helperCall mt ["r"]}\n}\n" ++
    allow ++ s!"unsafe fn __lr_result_fail_panic() -> Obj \{\n    {helperCall fl ["5u8"]}\n}\n"

/-! ## Polymorphic functions -/

unsafe def rustInstanceEntriesUnsafe (env : Environment) : Array (Name × Name × Array (Name × Lean.Expr)) := Id.run do
  let mut out := #[]
  for md in env.header.moduleData do
    for (n, es) in md.entries do
      if n == `LeanRust.rustInstancesExt then
        for e in es do out := out.push (unsafeCast e)
  return out

/-- The instantiations recorded by `rust_instances` (`LeanRust/Instances.lean`) in the imported
    modules: the polymorphic function, the instantiation and the type arguments. -/
@[implemented_by rustInstanceEntriesUnsafe]
opaque rustInstanceEntries (env : Environment) : Array (Name × Name × Array (Name × Lean.Expr))

structure GenericInst where
  /-- The instantiation (`f.inst_Nat`) and its public Rust function. -/
  lean : Name
  rust : String
  /-- The Rust types of the type arguments. -/
  types : Array Desc

structure GenericFn where
  lean : Name
  rust : String
  /-- The sealed trait in `__leanfran_inst`. -/
  traitName : String
  typeParams : Array Name
  params : Array (String × Desc)
  result : Desc
  io : Bool
  insts : Array GenericInst
  doc : String

/-- The type parameters, the parameters and the result of a polymorphic function, with its type
    parameters as `Desc.tyVar`, and whether it is in `IO`. Instance parameters are left out. -/
def genericSig (name : Name) : MarshalM (Array Name × Array Desc × Desc × Bool) := do
  let some ci := (← getEnv).find? name | throwError "unknown constant {name}"
  forallTelescope ci.type fun xs body => do
    let mut vars := #[]
    let mut names := #[]
    for x in xs do
      if (← whnf (← inferType x)).isSort then
        vars := vars.push x.fvarId!
        names := names.push (← x.fvarId!.getUserName)
    withReader (fun c => { c with typeVars := vars }) do
      let body ← whnfR body
      let baseIO := body.getAppFn.constName? == some `ST.Out && body.getAppArgs[0]!.constName? == some ``IO.RealWorld
      let est := body.getAppFn.constName? == some `EST.Out
      let errTy := if est then body.getAppArgs[0]!.constName? else none
      let mut params := #[]
      for h : i in [0:xs.size] do
        let x := xs[i]
        if (est || baseIO) && i + 1 == xs.size then continue
        let ldecl ← x.fvarId!.getDecl
        if vars.contains x.fvarId! || ldecl.binderInfo.isInstImplicit then continue
        if ← isProp ldecl.type then throwError "takes a proof argument `{ldecl.userName}`"
        params := params.push (← descOf ldecl.type)
      let result ← if est then descOf body.getAppArgs[2]! else if baseIO then descOf body.getAppArgs[1]! else descOf body
      return (names, params, result, errTy == some ``IO.Error)

def GenericInst.typesString (i : GenericInst) : String :=
  match i.types.toList with
  | [t] => t.rustType
  | ts => "(" ++ ", ".intercalate (ts.map (·.rustType)) ++ ")"

/-- The Rust type of the type parameter `i` seen from `self`: `T`, `T::T1`. -/
def tyVarDesc (self : String) (i : Nat) : Desc :=
  .prim (if i == 0 then self else s!"{self}::T{i}")

def GenericFn.signature (g : GenericFn) (f : Nat → Desc) : String × String :=
  let ty (d : Desc) := (d.subst f).rustType
  let params := ", ".intercalate (g.params.toList.map fun (n, d) => s!"{n}: {ty d}")
  let res := ty g.result
  (params, if g.io then s!"std::io::Result<{res}>" else res)

/-- The generic public function: it dispatches through its trait. -/
def emitGenericFn (facade : String) (g : GenericFn) : String :=
  let (params, ret) := g.signature (tyVarDesc "T")
  let args := ", ".intercalate (g.params.toList.map (·.1))
  let insts := ", ".intercalate (g.insts.toList.map fun i => s!"({quoteString i.typesString}, {quoteString (toString i.lean)})")
  let tps := ", ".intercalate (g.typeParams.toList.map fun n => quoteString (toString n))
  s!"#[doc = {quoteString g.doc}]\n#[{facade}::exported({quoteString (toString g.lean)}, type_params = [{tps}], instances = [{insts}])]\n" ++
    s!"pub fn {g.rust}<T: __leanfran_inst::{g.traitName}>({params}) -> {ret} \{\n    <T as __leanfran_inst::{g.traitName}>::{g.rust}({args})\n}\n"

/-- The module of the sealed traits of the generic functions, implemented for the types of
    their instantiations by calling the public functions of the instantiations. -/
def emitInstModule (gs : Array GenericFn) : String := Id.run do
  let mut s := "#[doc(hidden)]\npub mod __leanfran_inst {\n    #[allow(unused_imports)]\n    use super::*;\n    mod sealed {\n        pub trait Sealed {}\n    }\n"
  let mut sealed : Std.HashSet String := {}
  for g in gs do
    for i in g.insts do
      let t := i.types[0]!.rustType
      unless sealed.contains t do
        sealed := sealed.insert t
        s := s ++ s!"    impl sealed::Sealed for {t} \{}\n"
    let assoc := String.join ((List.range (g.typeParams.size - 1)).map fun k => s!"        type T{k + 1};\n")
    let (params, ret) := g.signature (tyVarDesc "Self")
    s := s ++ s!"    pub trait {g.traitName}: Sized + sealed::Sealed \{\n{assoc}        fn {g.rust}({params}) -> {ret};\n    }\n"
    let args := ", ".intercalate (g.params.toList.map (·.1))
    for i in g.insts do
      let defs := String.join ((List.range (g.typeParams.size - 1)).map fun k => s!"        type T{k + 1} = {(i.types[k + 1]!).rustType};\n")
      let (params, ret) := g.signature fun k => i.types[k]!
      s := s ++ s!"    impl {g.traitName} for {i.types[0]!.rustType} \{\n{defs}        fn {g.rust}({params}) -> {ret} \{\n            super::{i.rust}({args})\n        }\n    }\n"
  return s ++ "}\n"

/-! ## Generation -/

structure Skipped where
  name : Name
  reason : String

structure GenResult where
  items : String
  externs : Array String
  decls : Array Decl
  publics : Array (Name × String)
  skipped : Array Skipped
  shared : SharedTypes := {}

private partial def qualifyDesc (qualify : String → String) : Desc → Desc
  | .named name => .named (qualify name)
  | .list d => .list (qualifyDesc qualify d)
  | .array d => .array (qualifyDesc qualify d)
  | .option d => .option (qualifyDesc qualify d)
  | .except e a => .except (qualifyDesc qualify e) (qualifyDesc qualify a)
  | .prod a b => .prod (qualifyDesc qualify a) (qualifyDesc qualify b)
  | .boxed d => .boxed (qualifyDesc qualify d)
  | .slice d => .slice (qualifyDesc qualify d)
  | .result d => .result (qualifyDesc qualify d)
  | .arrayN d n => .arrayN (qualifyDesc qualify d) n
  | d => d

private def shareTypes (path : String) (st : MarshalState) (shared : SharedTypes) : SharedTypes := Id.run do
  let localNames : Std.HashSet String := st.types.foldl (fun names td =>
    if td.external then names else names.insert td.rust) {}
  let qualify name := if localNames.contains name then path ++ "::" ++ name else name
  let qualifyVariant (v : Variant) := { v with fields := v.fields.map fun f =>
    { f with desc := qualifyDesc qualify f.desc } }
  let defs := st.types.foldl (fun defs td =>
    let rust := qualify td.rust
    let kind := match td.kind with
      | .newtype name inner => .newtype name (qualifyDesc qualify inner)
      | .struct v => .struct (qualifyVariant v)
      | .sum vs => .sum (vs.map qualifyVariant)
      | .enum cs => .enum cs
    defs.insert rust { td with rust, kind, external := true }) shared.defs
  let names := st.defined.fold (fun names ty name => names.insert ty (qualify name)) shared.names
  return { names, defs }

/-- Generates the module for `roots`: the internal functions they need, the generated types
    and a public function per root that can be marshalled (the others are `skipped`). A root
    that a `@[csimp]` lemma replaces, or that reaches a definition that a Rust function replaces, also
    has its Lean definition, without the replacements, as a public function of the module
    `__leanfran_spec`, which re-exports the other public functions. `modelNs` is the
    namespace of the crate's Aeneas model, whose types are the crate's Rust types. -/
def generate (roots : Array Name) (strip : Name) (typePaths : Array (Name × String)) (facade : String) (internalOnly : Bool)
    (modelNs : Option Name := none) (declaredTypes : Array Name := #[])
    (rustPath : Option String := none) (shared : SharedTypes := {}) :
    MetaM (Except String GenResult) := do
  let env ← getEnv
  let cfg : MarshalConfig := { strip, typePaths, modelNs, rustPath, shared }
  if internalOnly then
    return (generateInternal env {} roots).map fun o =>
      { items := o.items, externs := o.externs, decls := o.decls, publics := #[], skipped := #[] }
  let subst ← (rustReplacements modelNs).run cfg |>.run' {}
  let mut instsOf : Std.HashMap Name (Array (Name × Array (Name × Lean.Expr))) := {}
  for (f, i, args) in rustInstanceEntries env do
    instsOf := instsOf.insert f ((instsOf.getD f #[]).push (i, args))
  let roots := roots ++ (roots.flatMap fun r => (instsOf.getD r #[]).map (·.1)).filter (!roots.contains ·)
  let ((fns, gens, skipped), st) ← (do
      let mut fns : Array (Except Skipped PublicFn) := #[]
      let mut gens : Array (Except Skipped (Name × (Array Name × Array Desc × Desc × Bool) × Array (Name × Array Desc))) := #[]
      let mut skipped : Array Skipped := #[]
      for name in declaredTypes do
        let saved ← get
        try
          let ty ← mkConstWithLevelParams name
          if ← isProp ty then throwError "proposition `{ty}`"
          if isClass env name then throwError "type class `{ty}`"
          discard <| descOf ty
        catch e =>
          set saved
          skipped := skipped.push { name, reason := ← e.toMessageData.toString }
      for r in roots do
        if let some insts := instsOf[r]? then
          let saved ← get
          try
            let sig ← genericSig r
            let tys ← insts.mapM fun (i, args) => return (i, ← args.mapM fun (_, t) => descOf t)
            gens := gens.push (.ok (r, sig, tys))
          catch e =>
            set saved
            gens := gens.push (.error { name := r, reason := ← e.toMessageData.toString })
          continue
        let t := replacement env subst r
        let some d := findEnvDecl env (if subst.contains r then r else t)
          | fns := fns.push (.error { name := r, reason := "no IR (is it noncomputable?)" }); continue
        let saved ← get
        try
          let sig ← publicSig r d.params
          let some ci := env.find? r | throwError "unknown constant"
          let doc := s!"Lean: `{r} : {← ppExpr ci.type}` (module `{moduleOf env r}`)."
          let f : PublicFn := { lean := r, rust := rustFnName strip r, target := t, sig, doc }
          fns := fns.push (.ok f)
        catch e =>
          set saved
          fns := fns.push (.error { name := r, reason := ← e.toMessageData.toString })
      return (fns, gens, skipped) : MarshalM _).run cfg |>.run {}
  let mut publics : Array PublicFn := #[]
  let mut skipped := skipped
  for f in fns do
    match f with
    | .error s => skipped := skipped.push s
    | .ok f =>
      publics := publics.push f
  let mut generics : Array GenericFn := #[]
  for g in gens do
    match g with
    | .error s => skipped := skipped.push s
    | .ok (r, (typeParams, descs, result, io), tys) =>
      let mut insts : Array GenericInst := #[]
      let mut names : Option (Array String) := none
      let mut reason : Option String := none
      for (i, types) in tys do
        match publics.find? (·.lean == i) with
        | none =>
          reason := some s!"the instantiation {i} is not public: {(skipped.find? (·.name == i)).map (·.reason) |>.getD "not exported"}"
        | some f =>
          let ns := f.sig.params.filterMap fun | .value nm _ => some nm | _ => none
          if ns.size != descs.size then
            reason := some s!"the instantiation {i} takes {ns.size} arguments, {r} {descs.size}"
          names := names <|> some ns
          insts := insts.push { lean := i, rust := f.rust, types }
      if let some why := reason then
        skipped := skipped.push { name := r, reason := why }
        continue
      let mut seen : Std.HashMap String Name := {}
      for i in insts do
        let t := i.types[0]!.rustType
        if let some o := seen[t]? then
          return .error s!"{r}: the instantiations {o} and {i.lean} have the same Rust type `{t}`"
        seen := seen.insert t i.lean
      let some ci := env.find? r | return .error s!"unknown constant {r}"
      let rust := rustFnName strip r
      let doc := s!"Lean: `{r} : {← ppExpr ci.type}` (module `{moduleOf env r}`), instantiated for {", ".intercalate (insts.toList.map fun i => s!"`{i.typesString}`")}."
      let g : GenericFn := { lean := r, rust := rust, traitName := rustTypeName strip r, typeParams := typeParams, params := (names.getD #[]).zip descs, result := result, io := io, insts := insts, doc := doc }
      generics := generics.push g
  let mut names : Std.HashMap String Name := {}
  for (lean, rust) in publics.map (fun f => (f.lean, f.rust)) ++ generics.map (fun g => (g.lean, g.rust)) do
    if let some o := names[rust]? then
      return .error s!"Rust name `{rust}` is used by both {o} and {lean}"
    names := names.insert rust lean
  let deciders := st.types.flatMap fun td =>
    if td.external then #[] else td.variants.flatMap fun v => v.invariants.map Invariant.decider
  let env ← getEnv
  let aeneas := if env.contains resultOk then #[resultOk, resultMatch, resultFail] else #[]
  let extra := publics.foldl (fun acc f => acc ++ f.sig.instFns) #[] ++
    (if publics.any (fun f => f.sig.io) then #[``IO.Error.toString] else #[]) ++ aeneas ++ deciders
  match generateInternal env subst (publics.map (·.lean) ++ extra) with
  | .error e => return .error e
  | .ok o =>
    let declMap := o.decls.foldl (fun m d => m.insert d.name d) ({} : Std.HashMap Name Decl)
    let mut rustFns : Array (Name × Array Param × IRType × RustCallee) := #[]
    for d in o.decls do
      if let .extern f ps ty _ := d then
        if let some sym := Leanfran.IRAnalysis.externSymbol env f then
          if isRustExtern sym then
            match parseRustExtern sym with
            | .ok c => rustFns := rustFns.push (f, ps, ty, c)
            | .error e => return .error e
    let ((rustSigs, copies), st) ← (do
        let mut out := #[]
        for (f, ps, _, _) in rustFns do
          try out := out.push (← publicSig f ps)
          catch e => throwError "the Rust extern {f}: {e.toMessageData}"
        let mut copies : Array PublicFn := #[]
        let copyOf (n : Name) := if o.specs.contains n then Leanfran.Csimp.specName n else n
        for f in publics do
          let target := copyOf f.lean
          if target == f.target && !f.sig.instFns.any o.specs.contains then continue
          let some d := declMap[target]? | continue
          let sig ← publicSig f.lean d.params
          let params := sig.params.map fun
            | .inst code => .inst (code.rename copyOf)
            | p => p
          copies := copies.push { f with target, sig := { sig with params } }
        return (out, copies) : MarshalM _).run cfg |>.run st
    let types := st.types.foldl (fun m td => m.insert td.rust td) shared.defs
    let callees : Std.HashMap Name RustCallee := rustFns.foldl (fun m (f, _, _, c) => m.insert f c) {}
    let mut items := o.items ++ emitResultHelpers declMap ++ "\n"
    for h : i in [0:rustFns.size] do
      let (f, ps, ty, c) := rustFns[i]
      match emitRustExtern types f ps ty rustSigs[i]! c with
      | .ok s => items := items ++ s ++ "\n"
      | .error e => return .error e
    for td in st.types do
      unless td.external do
        items := items ++ emitTypeDef types td
        if td.hasProof then
          match validator types declMap td with
          | .ok code => items := items ++ code
          | .error e => return .error e
        items := items ++ emitReprImpl td ++ emitJson td
        items := items ++ "\n"
    let mut handles := ""
    let mut locals := ""
    for f in publics do
      let res := match callees[f.target]? with
        | some c => emitPublicRust facade f c
        | none => emitPublic types declMap facade f
      match res with
      | .ok s => items := items ++ (← docLines env f.lean) ++ s ++ "\n"
      | .error e => return .error e
      match emitHandle declMap f with
      | .ok (some s) => handles := handles ++ s
      | .ok none => pure ()
      | .error e => return .error e
      match emitHandle declMap f "Local" with
      | .ok (some s) => locals := locals ++ s
      | .ok none => pure ()
      | .error e => return .error e
    unless handles.isEmpty do
      items := items ++ "#[doc = \"The public functions on handles: an argument is a Rust value or a handle (`&Lean<L>`, `Lean<L>`, `&Local<L>`, `Local<L>`), and the result is a `Lean<L>` that keeps the Lean value without converting it and can be shared between threads.\"]\n#[allow(unused_imports, clippy::all)]\npub mod lean {\n    use super::*;\n" ++ handles ++ "}\n\n"
      items := items ++ "#[doc = \"The public functions on handles of one thread: like the module `lean`, with a `Local<L>` as the result. A value whose only handle is passed by value is updated in place.\"]\n#[allow(unused_imports, clippy::all)]\npub mod local {\n    use super::*;\n" ++ locals ++ "}\n\n"
    let documented ← generics.toList.mapM fun g => return (← docLines env g.lean) ++ emitGenericFn facade g ++ "\n"
    let genericItems := if generics.isEmpty then "" else
      String.join documented ++ emitInstModule generics ++ "\n"
    items := items ++ genericItems
    let mut specMod := "#[doc(hidden)]\n#[allow(unused_imports)]\npub mod __leanfran_spec {\n    pub use super::*;\n"
    for f in copies do
      match emitPublic types declMap facade f with
      | .ok s => specMod := specMod ++ s
      | .error e => return .error e
    unless copies.isEmpty do specMod := specMod ++ genericItems
    items := items ++ specMod ++ "}\n"
    return .ok { items, externs := o.externs, decls := o.decls,
                 publics := publics.map (fun f => (f.lean, f.rust)) ++ generics.map (fun g => (g.lean, g.rust)), skipped,
                 shared := rustPath.map (fun path => shareTypes path st shared) |>.getD shared }

end LeanRust
