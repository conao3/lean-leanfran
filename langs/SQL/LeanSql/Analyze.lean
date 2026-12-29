import LeanSql.Audit
import LeanSql.Lower

/-! The boundary types of Lean definitions, and the graph of a definition. -/

open Lean Meta

namespace LeanSql

/-- Where the value of a parameter comes from: one SQL parameter, or those of the fields of a structure. -/
inductive Shape where
  | leaf (idx : Nat) (type : BoundaryType)
  | struct (fields : Array Shape)
  deriving Inhabited

structure Signature where
  params : Array Param
  shapes : Array Shape
  result : BoundaryType
  deriving Inhabited

namespace Analyze

private def scalar? : Name → Option BoundaryScalar
  | ``Bool => some .bool
  | ``Int16 => some .int16
  | ``Int32 => some .int32
  | ``Int64 => some .int64
  | ``String => some .string
  | _ => none

private def reject (type : Expr) (reason : String) : MetaM α :=
  throwError "the type `{type}` is not a boundary type: {reason}"

private def scalars : String := "`Bool`, `Int16`, `Int32`, `Int64`, `String` and enumerations"

/-- Why a type is neither a scalar, an `Option` of one nor a structure of them. -/
private def unsupported (type : Expr) : MetaM α := do
  if type.isForall then
    let effect ← forallTelescopeReducing type fun _ result => return (← whnfR result).getAppFn.constName?
    if effect == some ``EST.Out || effect == some ``ST.Out then throwError "`IO` has side effects"
    reject type "functions have no SQL value"
  if type.isSort then reject type "types have no SQL value"
  let some name := type.getAppFn.constName? | reject type "it is not a concrete type"
  match name with
  | ``Nat | ``Int => reject type "it has arbitrary precision; use `Int32` or `Int64`"
  | ``Int8 | ``UInt8 | ``UInt16 | ``UInt32 => reject type "it has no SQL type of the same range; use `Int16`, `Int32` or `Int64`"
  | ``UInt64 => reject type "no SQL integer type holds its values"
  | ``USize | ``ISize => reject type "its width depends on the platform"
  | ``Float | ``Float32 => reject type "floating point has no exact SQL translation"
  | ``Char => reject type "it has no SQL type; use `String`"
  | ``BitVec => reject type "it has no SQL type"
  | ``Unit | ``PUnit => reject type "it has no SQL value"
  | ``Array | ``List | ``Vector | ``ByteArray | ``FloatArray => reject type "its length is dynamic"
  | _ => pure ()
  let some (.inductInfo info) := (← getEnv).find? name | reject type "it is not an inductive type"
  if info.isRec || info.isNested then reject type "it is recursive"
  if info.ctors.length != 1 then reject type s!"it is an inductive type with {info.ctors.length} constructors; use {scalars}"
  reject type s!"use {scalars}"

/-- The reduced type. An abbreviation or a definition of a type stands for its value. -/
private def reduce (type : Expr) : MetaM Expr := do instantiateMVars (← whnf type)

private def enumeration? (type : Expr) : MetaM (Option BoundaryScalar) := do
  let .const name _ := type | return none
  if name == ``Unit || name == ``PUnit then return none
  let some (.inductInfo info) := (← getEnv).find? name | return none
  if info.isRec || info.numParams != 0 || info.numIndices != 0 || info.ctors.isEmpty then return none
  if isStructure (← getEnv) name || (← isProp type) then return none
  let ctors ← info.ctors.mapM getConstInfoCtor
  if ctors.any fun c => c.numFields != 0 then return none
  if ctors.length > 100 then
    reject type s!"it has {ctors.length} constructors; the limit is 100"
  let names := info.ctors.map fun c => Leanfran.componentString (c.replacePrefix name .anonymous)
  unless names.eraseDups.length == names.length do reject type "two constructors have the same name"
  if name.toString.contains '\x00' || names.any (fun n => n.contains '\x00') then
    reject type "an enumeration name contains U+0000"
  return some (.enumeration name.toString names)

private def boundaryScalar? (type : Expr) : MetaM (Option BoundaryScalar) := do
  if let some scalar := type.constName?.bind scalar? then return some scalar
  enumeration? type

private def boundary? (type : Expr) : MetaM (Option BoundaryType) := do
  if let some scalar ← boundaryScalar? type then return some {scalar}
  unless type.isAppOfArity ``Option 1 do return none
  let inner ← reduce type.appArg!
  let some scalar ← boundaryScalar? inner | reject type s!"only {scalars} may be in an `Option`"
  return some {scalar, nullable := true}

/-- The text of a binder's name, which becomes a part of an SQL identifier. -/
private def binderText (what : String) (name : Name) : MetaM String := do
  if name.isAnonymous || name.hasMacroScopes || name.isInternal then throwError "{what} has no name"
  match name with
  | .str .anonymous text => if text == "_" then throwError "{what} has no name" else return text
  | _ => throwError "{what} has the name `{name}`, which is not a single identifier"

private def checkValueBinder (what : String) (decl : LocalDecl) : MetaM Unit := do
  if (← whnf decl.type).isSort then throwError "polymorphic (takes the type `{decl.userName}`)"
  if ← isProp decl.type then throwError "{what} `{decl.userName}` is a proof, which SQL cannot check"
  if (← whnf decl.type).isForall && (← isTypeFormerType decl.type) then
    throwError "polymorphic (takes the type family `{decl.userName}`)"
  if decl.binderInfo.isInstImplicit || (← isClass? decl.type).isSome then
    throwError "{what} is an instance argument of the type `{decl.type}`"
  if decl.type.hasFVar then throwError "the type of {what} `{decl.userName}` depends on another value"

abbrev Leaves := StateT (Array Param) MetaM

private def leaf (path leanName : String) (type : BoundaryType) : Leaves Shape := do
  let params ← get
  if params.size ≥ maxParams then throwError "has more than {maxParams} SQL parameters"
  let ident ← match Ident.fromLean path with
    | .ok ident => pure ident
    | .error reason => throwError "the parameter `{leanName}`: {reason}"
  if let some other := params.find? (·.ident == ident) then
    throwError "the parameters `{other.leanName}` and `{leanName}` have the same SQL name `{ident}`"
  set (params.push {ident, ty := type, leanName})
  return .leaf params.size type

/-- Flattens a parameter. `path` is the SQL name before its conversion to snake case. -/
private partial def flatten (library : Library) (path leanName : String) (source : Expr) : Leaves Shape := do
  let type ← reduce source
  if let some boundary ← boundary? type then return ← leaf path leanName boundary
  let some name := type.getAppFn.constName? | unsupported type
  let env ← getEnv
  unless isStructure env name do unsupported type
  if library.isLibrary name && (scalar? name).isNone then unsupported type
  let info ← getConstInfoInduct name
  if info.isRec || info.isNested then reject type "it is recursive"
  if info.numParams != 0 || info.numIndices != 0 then reject type "it is a structure with type parameters"
  if isClass env name then reject type "it is a class"
  let ctor ← getConstInfoCtor info.ctors.head!
  if ctor.numFields == 0 then reject type "it is a structure without fields"
  let fields ← forallBoundedTelescope ctor.type ctor.numFields fun fields _ => fields.mapM fun field => do
    let decl ← field.fvarId!.getDecl
    if ← isProp decl.type then reject type s!"the field `{decl.userName}` is a proof, which SQL cannot check"
    if (← whnf decl.type).isSort then reject type s!"the field `{decl.userName}` is a type"
    if decl.type.hasFVar then reject type s!"the type of the field `{decl.userName}` depends on another field"
    return (← binderText s!"a field of `{type}`" decl.userName, decl.type)
  return .struct (← fields.mapM fun (field, source) => flatten library s!"{path}_{field}" s!"{leanName}.{field}" source)

/-- The parameters and the result of a definition. -/
def signature (library : Library) (name : Name) : MetaM Signature := do
  let some info := (← getEnv).find? name | throwError "unknown definition"
  if isPrivateName name then throwError "the definition is private"
  match info with
  | .defnInfo _ | .opaqueInfo _ => pure ()
  | .thmInfo _ => throwError "it is a theorem, not a definition"
  | _ => throwError "it is not a definition"
  forallTelescope info.type fun xs result => do
    let (shapes, params) ← (xs.zipIdx.mapM fun (x, i) => do
      let decl ← (x.fvarId!.getDecl : MetaM LocalDecl)
      checkValueBinder s!"the parameter {i + 1}" decl
      let text ← binderText s!"the parameter {i + 1}" decl.userName
      flatten library text text decl.type : Leaves (Array Shape)).run #[]
    let type ← reduce result
    if type.hasFVar then throwError "the type of the result depends on a parameter"
    if let some result ← boundary? type then return {params, shapes, result}
    if (← isProp type) || type.isProp then throwError "the result is a proposition; use `decide` for a `Bool`"
    if let some name := type.getAppFn.constName? then
      if isStructure (← getEnv) name && !library.isLibrary name then
        reject type "a result cannot be a structure; define one function for each field"
    unsupported type

/-- The value of the parameters that a shape covers. -/
partial def input : Shape → Eval Value
  | .struct fields => do return .data #[(← Build.constBool true, 0, ← fields.mapM input)]
  | .leaf idx type => do
    let node ← Build.param idx type
    let value : Value ← match type.scalar with
      | .enumeration _ names =>
        .data <$> names.toArray.zipIdx.mapM fun (name, i) => do
          return (← Build.strEq node (← Build.constStr name), i, #[])
      | .bool => pure (.irBool node)
      | .string => pure (.irStr node)
      | _ => pure (.irInt node)
    unless type.nullable do return value
    let valid ← Build.paramValid idx
    return .data #[(← Build.not valid, 0, #[]), (valid, 1, #[value])]

/-- The SQL name of a definition. -/
def sqlName (strip name : Name) : Except String Ident :=
  Ident.fromLean ("_".intercalate ((Leanfran.stripName strip name).components.map Leanfran.componentString))

end Analyze

/-- The graph of a definition, or the reason why it has none. -/
def compile (library : Library) (strip name : Name) : CoreM (Except String IrFunc) := do
  try
    let sig ← (Analyze.signature library name).run'
    let sqlName ← match Analyze.sqlName strip name with
      | .ok ident => pure ident
      | .error reason => return .error s!"the name of the function: {reason}"
    if let some reason := library.rejected? name then return .error s!"uses `{name}`, but {reason}"
    for ax in ← collectAxioms name do
      if ax == ``sorryAx then return .error s!"`{name}` depends on `sorry`"
      unless Domain.allowedAxioms.contains ax do return .error s!"`{name}` depends on the axiom `{ax}`"
    let body : Eval (NodeId × Option NodeId) := do
      Eval.output sig.result (← Eval.call name (← sig.shapes.mapM Analyze.input))
    let result := ((ReaderT.run body {env := ← getEnv, library}).run {}).run .empty
    let .ok (((payload, valid?), _), graph) := result | return result.map fun _ => default
    -- The messages of the machine are more precise, so the static check comes last.
    (Audit.check library name).run'
    return .ok {leanName := name.toString, sqlName, params := sig.params, result := sig.result, graph, payload, valid?}
  catch error =>
    -- The printer breaks the lines of long types.
    let lines := (← error.toMessageData.toString).splitOn "\n"
    return .error (" ".intercalate (lines.map (·.trimAscii.toString)))

end LeanSql
