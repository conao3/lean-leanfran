import LeanDynamo.Machine

/-! The parameters of Lean definitions, and the graph of a definition. -/

open Lean Meta

namespace LeanDynamo

/-- The longest name of an attribute, in bytes. -/
def maxAttributeBytes : Nat := 255

/-- `IN` takes at most this number of values. -/
def maxConstructors : Nat := 100

/-- Checks the names of the item attributes by themselves. -/
def checkAttributes (attrs : Array String) : Except String Unit := do
  if attrs.isEmpty then throw "no item attributes; name at least one parameter that is an attribute of the stored item"
  for (attr, i) in attrs.zipIdx do
    if attr.isEmpty then throw "the name of an item attribute is empty"
    if attr.contains (Char.ofNat 0) then throw s!"the item attribute {attr.quote} has a NUL character"
    if attr.utf8ByteSize > maxAttributeBytes then
      throw s!"the name of an item attribute has {attr.utf8ByteSize} bytes; the limit is {maxAttributeBytes}: {attr}"
    if (attrs.extract 0 i).contains attr then throw s!"duplicate item attribute '{attr}'"

namespace Analyze

private def reject (type : Expr) (reason : String) : MetaM α :=
  throwError "the type `{type}` is not a parameter type: {reason}"

private def scalars : String := "`Bool`, `String`, `Nat`, `Int`, `Int8` to `Int64`, `UInt8` to `UInt64` and enumerations"

/-- Why a type is neither a scalar nor an `Option` of one. -/
private def unsupported (type : Expr) : MetaM α := do
  if type.isForall then reject type "functions have no attribute value"
  if type.isSort then reject type "types have no attribute value"
  let some name := type.getAppFn.constName? | reject type "it is not a concrete type"
  match name with
  | ``USize | ``ISize => reject type "its width depends on the platform"
  | ``Float | ``Float32 => reject type "floating point has no exact DynamoDB number"
  | ``Char => reject type "it has no attribute value; use `String`"
  | ``Array | ``List | ``Vector | ``ByteArray | ``FloatArray => reject type "its length is dynamic"
  | _ => reject type s!"use {scalars}"

/-- The reduced type. An abbreviation or a definition of a type stands for its value. -/
private def reduce (type : Expr) : MetaM Expr := do instantiateMVars (← whnf type)

/-- An inductive type whose constructors have no arguments. -/
private def enumeration? (type : Expr) : MetaM (Option Scalar) := do
  let .const name _ := type | return none
  let some (.inductInfo info) := (← getEnv).find? name | return none
  if info.isRec || info.numParams != 0 || info.numIndices != 0 || info.ctors.isEmpty then return none
  if isStructure (← getEnv) name || (← isProp type) then return none
  let ctors ← info.ctors.mapM getConstInfoCtor
  if ctors.any fun c => c.numFields != 0 then return none
  if ctors.length > maxConstructors then
    reject type s!"it has {ctors.length} constructors; the limit is {maxConstructors}"
  let names := info.ctors.map fun c => Leanfran.componentString (c.replacePrefix name .anonymous)
  unless names.eraseDups.length == names.length do reject type "two constructors have the same name"
  return some (.enumeration name names)

private def scalar? (type : Expr) : MetaM (Option Scalar) := do
  match type.constName? with
  | some ``Bool => return some .bool
  | some ``String => return some .string
  | some ``Nat => return some .nat
  | some ``Int => return some .int
  | some ``Int8 => return some (.fixed 8 true)
  | some ``Int16 => return some (.fixed 16 true)
  | some ``Int32 => return some (.fixed 32 true)
  | some ``Int64 => return some (.fixed 64 true)
  | some ``UInt8 => return some (.fixed 8 false)
  | some ``UInt16 => return some (.fixed 16 false)
  | some ``UInt32 => return some (.fixed 32 false)
  | some ``UInt64 => return some (.fixed 64 false)
  | _ => enumeration? type

private def scalarName : Scalar → String
  | .bool => "Bool"
  | .string => "String"
  | .nat => "Nat"
  | .int => "Int"
  | .fixed w signed => s!"{if signed then "Int" else "UInt"}{w}"
  | .enumeration type _ => type.toString

private def parameterType (source : Expr) : MetaM (Scalar × Bool) := do
  let type ← reduce source
  if let some scalar ← scalar? type then return (scalar, false)
  unless type.isAppOfArity ``Option 1 do unsupported type
  let some scalar ← scalar? (← reduce type.appArg!) | reject type s!"only {scalars} may be in an `Option`"
  return (scalar, true)

/-- The name of a parameter, which is that of its attribute or request value. -/
private def binderText (index : Nat) (name : Name) : MetaM String := do
  if name.isAnonymous || name.hasMacroScopes || name.isInternal then throwError "the parameter {index} has no name"
  match name with
  | .str .anonymous text => if text == "_" then throwError "the parameter {index} has no name" else return text
  | _ => throwError "the parameter {index} has the name `{name}`, which is not a single identifier"

/-- The names of the parameters of a definition, for the check of the attribute names. -/
def parameterNames (name : Name) : MetaM (Array String) := do
  forallTelescope (← getConstInfo name).type fun xs _ => xs.mapM fun x => do
    return match (← x.fvarId!.getUserName).eraseMacroScopes with
      | .str .anonymous text => text
      | other => other.toString

/-- A scalar leaf has a stable index in the graph. Keep the path components separate even for quoted names. -/
private partial def describe (source : Expr) (segments : Array String) (item : Bool) :
    StateT (Array Param) MetaM Eval.Input := do
  let type ← reduce source
  if let .const n _ := type then
    let env ← getEnv
    if isStructure env n && !Domain.isOpaque n && (← scalar? type).isNone then
      let info ← getConstInfoInduct n
      let fields := getStructureFields env n
      if info.isRec || fields.isEmpty || info.numParams != 0 || info.numIndices != 0 || (← isProp type) then
        unsupported type
      if item && segments.size > 32 then reject type "a document path has more than 32 dereferences"
      let mut inputs := #[]
      for field in fields do
        let text := Leanfran.componentString field
        if item then
          if let .error reason := checkAttributes #[text] then reject type reason
        let some proj := getProjFnForField? env n field | unsupported type
        let projection ← getConstInfo proj
        let .forallE _ _ result _ := projection.type | unsupported type
        if result.hasLooseBVars then reject type "a field depends on another value"
        inputs := inputs.push (← describe result (segments.push text) item)
      return .record inputs
  let (scalar, optional) ← parameterType type
  let name := if segments.size == 1 then segments[0]! else
    (segments.foldl Name.str Name.anonymous).toString
  let params ← get
  let leanType := (if optional then "Option " else "") ++ scalarName scalar
  set (params.push {name, segments, leanType, scalar, optional, item})
  return .leaf params.size

/-- The arguments and scalar parameters of a definition whose result is a `Bool`. -/
def parameters (attrs : Array String) (name : Name) : MetaM (Array Eval.Input × Array Param) := do
  let some info := (← getEnv).find? name | throwError "unknown definition"
  if isPrivateName name then throwError "the definition is private"
  match info with
  | .defnInfo _ | .opaqueInfo _ => pure ()
  | .thmInfo _ => throwError "it is a theorem, not a definition"
  | _ => throwError "it is not a definition"
  forallTelescope info.type fun xs result => do
    let mut names : Array String := #[]
    let mut inputs := #[]
    let mut params : Array Param := #[]
    for (x, i) in xs.zipIdx do
      let decl ← x.fvarId!.getDecl
      if (← whnf decl.type).isSort then throwError "polymorphic (takes the type `{decl.userName}`)"
      if ← isProp decl.type then
        throwError "the parameter {i + 1} `{decl.userName}` is a proof, which a condition cannot check"
      if decl.binderInfo.isInstImplicit || (← isClass? decl.type).isSome then
        throwError "the parameter {i + 1} is an instance argument of the type `{decl.type}`"
      if decl.type.hasFVar then
        throwError "the type of the parameter {i + 1} `{decl.userName}` depends on another value"
      let name ← binderText (i + 1) decl.userName
      if names.contains name then throwError "two parameters have the name `{name}`"
      names := names.push name
      let (input, leaves) ← (describe decl.type #[name] (attrs.contains name)).run params
      params := leaves
      inputs := inputs.push input
    let type ← reduce result
    unless type.isConstOf ``Bool do
      if type.isProp || (← isProp type) then
        throwError "the result is a proposition; use `decide` for a `Bool`"
      throwError "the result has the type `{type}`; a condition returns a `Bool`"
    -- Quote a literal dotted name if a projected field has the same spelling.
    let projected := Std.HashSet.ofArray ((params.filter fun p => p.segments.size > 1).map fun p => p.name)
    params := params.map fun p =>
      if p.segments.size == 1 && projected.contains p.name then
        {p with name := (Name.mkSimple p.name).toString}
      else p
    let mut seen : Std.HashSet String := {}
    for p in params do
      if seen.contains p.name then throwError "two parameters have the name `{p.name}`"
      seen := seen.insert p.name
    return (inputs, params)

/-- The value of a parameter. The conditions of the constructors of an enumeration compare the text of its name. -/
def input (idx : Nat) (p : Param) : Eval Value := do
  let node ← Build.param idx p
  let value : Value ← match p.scalar with
    | .bool => pure (.irBool node)
    | .string => pure (.irStr node)
    | .nat | .int | .fixed .. => pure (.irInt node)
    | .enumeration _ [_] => pure (.data #[(← Build.constBool true, 0, #[])])
    | .enumeration _ names =>
      .data <$> names.toArray.zipIdx.mapM fun (name, i) => do
        return (← Build.strEq node (← Build.constStr name), i, #[])
  unless p.optional do return value
  let present ← Build.present idx p
  return .data #[(← Build.not present, 0, #[]), (present, 1, #[value])]

end Analyze

/-- The graph of a definition and the node of its result. -/
structure Compiled where
  leanName : String
  params : Array Param
  graph : Graph
  result : NodeId

/-- The graph of a definition, or the reason why it has none. -/
def compile (library : Library) (attrs : Array String) (name : Name) : CoreM (Except String Compiled) := do
  try
    let (inputs, params) ← (Analyze.parameters attrs name).run'
    if let some reason := library.rejected? name then return .error s!"uses `{name}`, but {reason}"
    for ax in ← collectAxioms name do
      if ax == ``sorryAx then return .error s!"`{name}` depends on `sorry`"
      unless Domain.allowedAxioms.contains ax do return .error s!"`{name}` depends on the axiom `{ax}`"
    let body : Eval NodeId := do
      Eval.output (← Eval.call name (← inputs.mapM (Eval.Input.value fun i => Analyze.input i params[i]!)))
    let run := ((ReaderT.run body {env := ← getEnv, library}).run {}).run .empty
    let .ok ((result, _), graph) := run | return run.map fun _ => {leanName := "", params, graph := .empty, result := 0}
    -- The messages of the machine are more precise, so the static check comes last.
    (Leanfran.Synth.Audit.check library name).run'
    return .ok {leanName := name.toString, params, graph, result}
  catch error =>
    -- The printer breaks the lines of long types.
    let lines := (← error.toMessageData.toString).splitOn "\n"
    return .error (" ".intercalate (lines.map fun line => line.trimAscii.toString))

end LeanDynamo
