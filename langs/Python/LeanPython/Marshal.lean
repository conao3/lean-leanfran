import Leanfran.Marshal.Signature
import Leanfran.Marshal.Types
import Leanfran.Marshal.Bounds
import Leanfran.Marshal.Invariant
import Leanfran.Names
import Lean
import LeanPython.EmitPy

/-! # Public Python types and functions

The Lean types of the public functions are mapped to Python types: scalars to `int`, `bool`,
`str`, `float`; `List`/`Array` to `list`, `Option` to `T | None`, `Prod` to `tuple`, `Except` to `Ok[T] | Err[E]`; structures
to pydantic models; inductive types to a `StrEnum` (nullary constructors only) or to a pydantic
model per constructor under a common base class. Constructor layouts come from
`Compiler.LCNF.getCtorLayout`. Proof fields become validators that run a decision procedure
compiled from the proposition (`decide`). -/

open Lean Meta Lean.IR

namespace LeanPython

open Leanfran.Marshal

def pythonKeywords : List String :=
  ["False", "None", "True", "and", "as", "assert", "async", "await", "break", "class", "continue",
   "def", "del", "elif", "else", "except", "finally", "for", "from", "global", "if", "import", "in",
   "is", "lambda", "nonlocal", "not", "or", "pass", "raise", "return", "try", "while", "with", "yield",
   "match", "case", "type"]

open Leanfran (componentString stripName)

def sanitize (s : String) : String := Id.run do
  let mut out := Leanfran.sanitize s
  if out.isEmpty then return "_"
  if out.front.isDigit then out := "_" ++ out
  if pythonKeywords.contains out then out := out ++ "_"
  return out

/-- Python path (dotted) of a Lean name under the stripped namespace. -/
def pyPath (strip n : Name) : Array String :=
  ((stripName strip n).components.map (sanitize ∘ componentString)).toArray

/-- How a value crosses between Python and Lean. -/
inductive Desc where
  | nat | int | bool | char | string | bytes | float | float32 | unit
  | uint (bits : Nat)
  | sint (bits : Nat)
  | list (d : Desc)
  | array (d : Desc)
  | option (d : Desc)
  | prod (a b : Desc)
  | except (e a : Desc)
  | fin (n : Nat)
  /-- A generated type (by its Python name). -/
  | named (py : String)
  /-- The user's pydantic model `qualname` of `module`, found when a value crosses. -/
  | model (module qualname : String)
  deriving Inhabited, BEq

partial def Desc.renderType (byteType : String) : Desc → String
  | .nat => "Nat"
  | .int => "int"
  | .bool => "bool"
  | .char => "Char"
  | .string => "str"
  | .bytes => byteType
  | .float | .float32 => "float"
  | .unit => "None"
  | .uint b => s!"UInt{b}"
  | .sint b => s!"Int{b}"
  | .list d | .array d => s!"list[{d.renderType byteType}]"
  | .option d => s!"{d.renderType byteType} | None"
  | .prod a b => s!"tuple[{a.renderType byteType}, {b.renderType byteType}]"
  | .except e a => s!"Ok[{a.renderType byteType}] | Err[{e.renderType byteType}]"
  | .fin n => s!"Annotated[int, Ge(0), Lt({n})]"
  | .named py => py
  | .model _ qualname => qualname

def Desc.pyType (d : Desc) : String := d.renderType "bytes"

/-- Extern results must have the declared Python shapes, without public input coercions. -/
partial def Desc.code (d : Desc) (strict : Bool) : String :=
  let check := if strict then ", strict=True" else ""
  match d with
  | .nat => "_m.NAT"
  | .int => "_m.INT"
  | .bool => "_m.BOOL"
  | .char => "_m.CHAR"
  | .string => "_m.STRING"
  | .bytes => "_m.BYTES"
  | .float => "_m.FLOAT"
  | .float32 => "_m.FLOAT32"
  | .unit => "_m.UNIT"
  | .uint b => s!"_m.UIntD({b})"
  | .sint b => s!"_m.SIntD({b})"
  | .list d => s!"_m.ListD({d.code strict}{check})"
  | .array d => s!"_m.ArrayD({d.code strict}{check})"
  | .option d => s!"_m.OptionD({d.code strict})"
  | .prod a b => s!"_m.ProdD({a.code strict}, {b.code strict}{check})"
  | .except e a => s!"_m.ExceptD(globals(), {e.code strict}, {a.code strict}, {quoteString e.pyType}, {quoteString a.pyType}{check})"
  | .fin n => s!"_m.FinD({n})"
  | .named py => s!"_m.NamedD(globals(), {quoteString py})"
  | .model module qualname => s!"_m.ModelD({quoteString module}, {quoteString qualname}{check})"

def Desc.pyDesc (d : Desc) : String := d.code false

/-- Where a constructor field lives in the object. -/
inductive FieldLoc where
  | obj (i : Nat)
  | scalar (key : Nat)
  | erased
  deriving Inhabited

structure Field where
  /-- Python attribute name. -/
  name : String
  loc : FieldLoc
  desc : Desc
  /-- JSON key (Lean's `ToJson`), when it differs from `name`. -/
  alias : Option String := none
  /-- A field named `x?`: the key is omitted when the value is `none`. -/
  omitNone : Bool := false
  /-- annotated-types constraints (`Le(100)`) implied by proof fields comparing the field with a constant. -/
  annotations : Array String := #[]
  deriving Inhabited

structure Variant where
  doc : String
  /-- Constructor name (last component). -/
  name : String
  /-- Python class name. -/
  py : String
  cidx : Nat
  size : Nat
  unit : Bool
  fields : Array Field
  /-- The constructor's arguments are unnamed (JSON: a value or an array). -/
  positional : Bool
  invariants : Array Invariant
  deriving Inhabited

inductive TypeKind where
  | struct (v : Variant)
  /-- A structure represented by its one relevant field. -/
  | trivial (v : Variant)
  /-- `{x : α // p x}`: the value, checked by the invariant. -/
  | subtype (f : Field) (inv : Invariant)
  | enum (ctors : Array String)
  | sum (variants : Array Variant)
  /-- `LeanPythonUnions.*`: a union of the user's models, by constructor index. -/
  | modelUnion (variants : Array Variant)
  deriving Inhabited

structure TypeDef where
  py : String
  doc : String
  kind : TypeKind
  /-- Defined by another Python module: `some adopt`, where `adopt` attaches the Lean layout to
      that module's class (a user's pydantic model). -/
  external : Option Bool := none
  deriving Inhabited

def Variant.mapDeciders (f : Name → Name) (v : Variant) : Variant :=
  { v with invariants := v.invariants.map fun inv => { inv with decider := f inv.decider } }

def TypeDef.mapDeciders (f : Name → Name) (td : TypeDef) : TypeDef :=
  { td with kind := match td.kind with
    | .struct v => .struct (v.mapDeciders f)
    | .trivial v => .trivial (v.mapDeciders f)
    | .subtype field inv => .subtype field { inv with decider := f inv.decider }
    | .enum ctors => .enum ctors
    | .sum vs => .sum (vs.map (·.mapDeciders f))
    | .modelUnion vs => .modelUnion (vs.map (·.mapDeciders f)) }

structure MarshalState where
  types : Array TypeDef := #[]
  index : Std.HashSet String := {}
  inProgress : Std.HashSet String := {}
  deciders : Array Name := #[]
  subtypes : Std.HashMap String String := {}
  /-- `import <module> as <alias>` lines of the external types. -/
  extImports : Array (String × String) := #[]
  defined : Std.HashMap String Lean.Expr := {}

abbrev SharedTypes := Std.HashMap Lean.Expr (String × String)

structure MarshalCfg where
  strip : Name
  /-- Types in namespace `ns` are classes of the Python module `module` (named by their path
      under `ns`); `adopt` marks a module of the user's pydantic models. -/
  typeModules : Array (Name × String × Bool) := #[]
  pythonPath : Option String := none
  shared : SharedTypes := {}
  /-- For the bridge of a `py:` extern, which defines no types. -/
  bridge : Bool := false

abbrev MarshalM := StateRefT MarshalState (ReaderT MarshalCfg MetaM)

def unsupportedTypes : List Name := [``FloatArray, ``Thunk, ``Task, ``IO.Ref]

private partial def annotationsOf (v p : Lean.Expr) : MetaM (Array String) := do
  let p := p.consumeMData.headBeta
  if let (``And, #[a, b]) := p.getAppFnArgs then
    return (← annotationsOf v a) ++ (← annotationsOf v b)
  let some (key, n) ← schemaBound { fixedBounds with bytes := true } v p | return #[]
  let name ← match key with
    | "minimum" => pure "Ge"
    | "maximum" => pure "Le"
    | "exclusiveMinimum" => pure "Gt"
    | "exclusiveMaximum" => pure "Lt"
    | "minLength" | "minItems" => pure "MinLen"
    | "maxLength" | "maxItems" => pure "MaxLen"
    | _ => return #[]
  return #[s!"{name}({n})"]

private def importAlias (pymod : String) : MarshalM String := do
  if let some (alias, _) := (← get).extImports.find? (·.2 == pymod) then return alias
  let alias := s!"_ext{(← get).extImports.size}"
  modify fun s => { s with extImports := s.extImports.push (alias, pymod) }
  return alias

private def constructors : Constructors Desc := {
  nat := .nat, int := .int, bool := .bool, string := .string, char := .char
  uint := .uint, sint := .sint, usize := .uint 64, isize := .sint 64
  float := .float, float32 := .float32, unit := .unit
  list := .list, array := .array, prod := .prod, except := .except, fin := .fin
}

/-- Subtype validators preserve the Python representation of the underlying value. -/
private partial def admitsNone (t : Lean.Expr) : MetaM Bool := do
  let t ← reduceType t
  match t.getAppFn.constName?, t.getAppArgs with
  | some ``Subtype, #[base, _] => admitsNone base
  | some ``Option, _ | some ``Unit, _ | some ``PUnit, _ => return true
  | _, _ => return false

def docLine (env : Environment) (name : Name) : CoreM String := do
  let some doc ← Lean.findDocString? env name | return ""
  return "    \"\"" ++ quoteString doc.trimAscii.toString ++ "\"\"\n"

mutual

partial def descOf (t : Lean.Expr) : MarshalM Desc := do
  let t ← reduceType t
  let args := t.getAppArgs
  let .const c _ := t.getAppFn | throwError "type variable `{t}`"
  if c == ``Option then
    if ← admitsNone args[0]! then
      throwError "ambiguous `Option` type `{t}`: Python `None` can also represent the payload"
  if let some d ← builtin? constructors descOf (pure ∘ Desc.option) c args then return d
  match c, args with
  | ``ByteArray, #[] => return .bytes
  | ``Decidable, #[_] => return .bool
  | _, _ =>
    if unsupportedTypes.contains c then throwError "unsupported type `{c}`"
    if (← read).bridge then
      match c.components.map componentString with
      | "LeanPythonModels" :: rest@(_ :: _ :: _) => return .model (".".intercalate rest.dropLast) rest.getLast!
      | _ => throwError "a `py:` extern with a value of type `{t}`"
    namedDesc c t args

partial def namedDesc (c : Name) (t : Lean.Expr) (args : Array Lean.Expr) : MarshalM Desc := do
  let env ← getEnv
  if t.hasFVar then throwError "type `{t}` of a type parameter"
  let some (.inductInfo ind) := env.find? c | throwError "unsupported type `{t}`"
  if ind.numIndices != 0 then throwError "type family `{t}`"
  if ind.isRec && ind.ctors.length == 1 then throwError "recursive structure `{t}`"
  let cfg ← read
  let strip := cfg.strip
  let typeStrip := if cfg.pythonPath.isSome && c == strip then .anonymous else strip
  let mut py := "_".intercalate (pyPath typeStrip c).toList
  let ext := cfg.typeModules.find? fun (ns, _, _) => ns.isPrefixOf c && c != ns
  if let some (ns, pymod, _) := ext then
    py := (← importAlias pymod) ++ "." ++ ".".intercalate (pyPath ns c).toList
  else if let some (pymod, name) := cfg.shared[t]? then
    return .named ((← importAlias pymod) ++ "." ++ name)
  if c == ``Subtype then
    let key := toString (← ppExpr t)
    match (← get).subtypes[key]? with
    | some n => return .named n
    | none =>
      py := s!"_Subtype{(← get).subtypes.size}"
      modify fun s => { s with subtypes := s.subtypes.insert key py }
  else
    for a in args[:ind.numParams] do
      unless ← isProof a do
        py := py ++ "_" ++ sanitize (toString (← ppExpr a))
  if cfg.pythonPath.isSome && ext.isNone then
    if let some previous := (← get).defined[py]? then
      if previous != t then throwError "Python type name `{py}` is used by `{previous}` and `{t}`"
    modify fun s => { s with defined := s.defined.insert py t }
  if (← get).index.contains py || (← get).inProgress.contains py then return .named py
  modify fun s => { s with inProgress := s.inProgress.insert py }
  let doc ← docLine env c
  let mut variants : Array Variant := #[]
  for ctor in ind.ctors do
    let (layout, ctorTy) ← constructor ctor args
    let v ← forallTelescopeReducing ctorTy fun fs _ => do
      let names ← fs.mapM (·.fvarId!.getUserName)
      let named := names.all (!·.hasMacroScopes)
      let mut fields : Array Field := #[]
      let mut invs : Array Invariant := #[]
      let mut valueFvars : Array Lean.Expr := #[]
      let mut valueIdx : Array Nat := #[]
      for h : i in [0:fs.size] do
        let f := fs[i]
        let ty ← inferType f
        let userName ← f.fvarId!.getUserName
        let raw := componentString userName.eraseMacroScopes
        let optKey := named && raw.endsWith "?" && raw.length > 1
        let key := if optKey then (raw.dropEnd 1).toString else raw
        let fname := if named then sanitize key else s!"a{i}"
        if ← isProp ty then
          let ty := ty.headBeta
          for h : j in [0:valueFvars.size] do
            let anns ← annotationsOf valueFvars[j] ty
            unless anns.isEmpty do
              let k := valueIdx[j]!
              fields := fields.modify k fun f => { f with annotations := f.annotations ++ anns }
          let dn := deciderName `LeanPythonGen py (componentString ctor) fname
          unless (← getEnv).contains dn do compileDecider dn valueFvars ty "proof field"
          modify fun s => { s with deciders := s.deciders.push dn }
          let prop ← ppProp strip ty
          invs := invs.push { field := fname, prop, decider := dn, args := valueIdx }
          continue
        if (← whnf ty).isSort then throwError "constructor `{ctor}` has a type field"
        let loc := match layout.fieldInfo[i]? with
          | some (.object j _) => FieldLoc.obj j
          | some (.usize j) => FieldLoc.scalar (scalarKey j 0)
          | some (.scalar _ off _) => FieldLoc.scalar (scalarKey (layout.ctorInfo.size + layout.ctorInfo.usize) off)
          | _ => FieldLoc.erased
        let d ← descOf ty
        valueIdx := valueIdx.push fields.size
        valueFvars := valueFvars.push f
        let alias := if named && fname != key then some key else none
        fields := fields.push { name := fname, loc, desc := d, alias, omitNone := optKey }
      let i := layout.ctorInfo
      return { doc := ← docLine env ctor, name := componentString ctor, py := py ++ "_" ++ sanitize (componentString ctor), cidx := i.cidx,
               size := i.size, unit := i.size == 0 && i.usize == 0 && i.ssize == 0, fields,
               positional := !named, invariants := invs : Variant }
    variants := variants.push v
  let kind ← do
    if c == ``Subtype then
      let v := variants[0]!
      let some f := v.fields[0]? | throwError "subtype without a value: {t}"
      let some inv := v.invariants[0]? | throwError "subtype without a property: {t}"
      pure (TypeKind.subtype f inv)
    else if variants.size == 1 then
      if (← Compiler.LCNF.hasTrivialStructure? c).isSome then pure (TypeKind.trivial variants[0]!)
      else pure (TypeKind.struct variants[0]!)
    else if c.getRoot == `LeanPythonUnions then pure (TypeKind.modelUnion variants)
    else if variants.all (·.fields.isEmpty) && variants.all (·.invariants.isEmpty) then
      pure (TypeKind.enum (variants.map (·.name)))
    else pure (TypeKind.sum variants)
  modify fun s => { s with
    types := s.types.push { py, doc, kind, external := ext.map (fun entry => entry.2.2) }
    index := s.index.insert py
    inProgress := s.inProgress.erase py }
  return .named py

end

/-! ## Signatures -/

structure PublicSig where
  params : Array (Parameter Desc)
  result : Desc
  /-- Returns `EST.Out` (an `IO`/`EIO` action). -/
  est : Bool

def publicSig (name : Name) (ps : Array Param) : MarshalM PublicSig := do
  let (params, result, io) ← valueSignature name ps.size
    { ident := sanitize, separator := "_" } descOf (allowBaseIO := true)
  return { params, result, est := io }

/-! ## Python code -/

/-- Hoists descriptor expressions into module-level names. -/
structure DescTable where
  tag : String := "_D"
  names : Std.HashMap String String := {}
  defs : Array String := #[]

def DescTable.get (t : DescTable) (code : String) : String × DescTable :=
  match t.names[code]? with
  | some n => (n, t)
  | none =>
    let n := s!"{t.tag}{t.defs.size}"
    (n, { t with names := t.names.insert code n, defs := t.defs.push s!"{n} = {code}" })

/-- The bridge of the `py:` extern `d`: it calls the Python function on converted values, or the copy of
    the replaced spec when there is no such function. -/
def bridge (p : Plan) (d : Decl) (tbl : DescTable) : MarshalM (String × DescTable) := do
  let sym := (Leanfran.IRAnalysis.externSymbol (← getEnv) d.name).getD ""
  let some (module, qualname) := parsePyExtern sym | throwError "{d.name}: malformed Python extern {sym}"
  let spec? := p.replaced? d.name
  let sig ← publicSig (spec?.getD d.name) d.params
  if sig.est then throwError "{d.name}: a Python extern cannot be an IO action"
  let mut tbl := tbl
  let mut args := #[]
  let mut owned := #[]
  for (kind, param) in sig.params.zip d.params do
    let .value _ desc := kind | continue
    let (dn, t) := tbl.get desc.pyDesc
    tbl := t
    let x := if param.ty.isVoid then "0" else varName param.x
    args := args.push s!"_m.to_py({dn}, {x})"
    unless param.ty.isVoid || param.borrow || !isObjType param.ty do owned := owned.push s!"    lean_dec({x})\n"
  let (rn, t) := tbl.get (sig.result.code true)
  let params := paramList d.params
  let persistent (call : String) := if d.params.isEmpty then s!"lean_mark_persistent({call})" else call
  let fallback := match spec? with
    | some spec => s!"return {fnName (p.spec spec)}({params})"
    | none => s!"raise AttributeError({quoteString s!"no function {qualname} in the module {module}"})"
  let converted := args.mapIdx fun i a => s!"    __a{i} = {a}\n"
  let call := s!"__f({joinArgs (args.mapIdx fun i _ => s!"__a{i}")})"
  return (s!"def {fnName d.name}({params}):\n" ++
    s!"    __f = lean_py_extern({quoteString module}, {quoteString qualname})\n" ++
    s!"    if __f is None:\n        {fallback}\n" ++ String.join (converted ++ owned).toList ++
    s!"    return {persistent s!"_m.to_lean({rn}, {call}, {quoteString (sym ++ " return")})"}\n", t)

def fieldDescs (fs : Array Field) : String :=
  ", ".intercalate (fs.toList.map fun f =>
    let loc := match f.loc with
      | .obj i => s!"_m.Obj({i})"
      | .scalar k => s!"_m.Scalar({k})"
      | .erased => "_m.ERASED"
    s!"_m.FieldInfo({quoteString f.name}, {loc}, {f.desc.pyDesc})")

def invariantDescs (vs : Array Invariant) : String :=
  ", ".intercalate (vs.toList.map fun inv =>
    s!"_m.Invariant({quoteString inv.field}, {quoteString inv.prop}, {fnName inv.decider}, ({String.join (inv.args.toList.map (s!"{·}, "))}))")

def variantInfo (v : Variant) : String :=
  s!"_m.CtorInfo({quoteString v.name}, {v.cidx}, {v.size}, {if v.unit then "True" else "False"}, [{fieldDescs v.fields}], [{invariantDescs v.invariants}], {if v.positional then "True" else "False"})"

def Field.pyType (f : Field) (byteType := "bytes") : String :=
  let ty := f.desc.renderType byteType
  if f.annotations.isEmpty then ty
  else s!"Annotated[{ty}, {", ".intercalate f.annotations.toList}]"

def fieldLines (v : Variant) : String :=
  String.join (v.fields.toList.map fun f =>
    let isOpt := match f.desc with | .option _ => true | _ => false
    let parts := (if isOpt then #["default=None"] else #[]) ++
      (match f.alias with | some a => #[s!"alias={quoteString a}"] | none => #[]) ++
      (if f.omitNone then #["exclude_if=_m.is_none"] else #[])
    let dflt := if parts.isEmpty then "" else
      if parts == #["default=None"] then " = None" else s!" = _m.Field({", ".intercalate parts.toList})"
    s!"    {f.name}: {quoteString (f.pyType "_m.ByteArray")}{dflt}\n")

def emitTypeDef (td : TypeDef) : String :=
  match td.external with
  | some true =>
    match td.kind with
    | .struct v => s!"_m.adopt({td.py}, {variantInfo v}, trivial=False)\n"
    | .trivial v => s!"_m.adopt({td.py}, {variantInfo v}, trivial=True)\n"
    | .enum _ => s!"_m.adopt_enum({td.py})\n"
    | _ => ""
  | some false => ""
  | none =>
  match td.kind with
  | .struct v | .trivial v =>
    let trivial := match td.kind with | .trivial _ => "True" | _ => "False"
    let body := td.doc ++ fieldLines v
    s!"class {td.py}(_m.LeanModel):\n{if body.isEmpty then "    pass\n" else body}\n\n{td.py}.__lean__ = _m.StructInfo({td.py}, {variantInfo v}, trivial={trivial})\n"
  | .subtype f inv =>
    s!"{td.py} = _m.subtype({f.desc.renderType "_m.ByteArray"}, {f.desc.pyDesc}, {invariantDescs #[inv]}, [{", ".intercalate f.annotations.toList}])\n"
  | .enum ctors =>
    let members := String.join (ctors.toList.map fun c => s!"    {sanitize c} = {quoteString c}\n")
    let plain := if td.py.startsWith "LeanPythonLiterals" then "True" else "False"
    s!"class {td.py}(_m.LeanEnum):\n{td.doc}{members}\n\n{td.py}.__lean__ = _m.EnumInfo({td.py}, plain={plain})\n"
  | .modelUnion vs =>
    let alts := ", ".intercalate (vs.toList.map fun v => s!"({v.cidx}, {(v.fields[0]!).desc.pyDesc})")
    s!"{td.py} = _m.ModelUnion([{alts}])\n"
  | .sum vs =>
    let base := s!"class {td.py}(_m.LeanInductive):\n{if td.doc.isEmpty then "    pass\n" else td.doc}\n"
    let subs := String.join (vs.toList.map fun v =>
      let body := v.doc ++ fieldLines v
      s!"class {v.py}(_m.LeanModel, {td.py}):\n{if body.isEmpty then "    pass\n" else body}\n\n")
    let infos := ", ".intercalate (vs.toList.map fun v => s!"({v.py}, {variantInfo v})")
    base ++ subs ++ s!"_m.register_inductive({td.py}, [{infos}])\n"

def typeNames (td : TypeDef) : Array String :=
  #[td.py]

end LeanPython
