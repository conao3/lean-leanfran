import LeanC.Desc
import LeanC.Verify.Flags

open Lean System
open LeanC.ClangAst

namespace LeanC.Verify

inductive Ty where
  | int (lean : String) (signed : Bool) (width : Nat)
  | bool
  | double
  | unit
  | record (key : String)
  | status
  | enum (key : String)
  | variant (key : String)
  | members (key : String)
  | payload (key : String) (member : String)
  deriving BEq, Inhabited

structure Field where
  lean : String
  ty : Option Ty
  boundary : String
  deriving Inhabited

structure Record where
  lean : String
  fields : Std.HashMap String Field
  deriving Inhabited

structure Enum where
  lean : String
  ctors : Array String
  count : Nat
  underlying : Ty
  deriving Inhabited

structure Member where
  ctor : String
  fields : Std.HashMap String Field
  deriving Inhabited

structure Variant where
  lean : String
  ctors : Nat
  members : Std.HashMap String Member
  tag : Option Ty := none
  deriving Inhabited

structure Problem where
  location : Location
  reason : String
  /-- The function without a translation that the function calls. -/
  callee? : Option String := none
  deriving Inhabited

inductive ParamKind where
  | value
  | array (elem : Ty) (boundary : String) (length : String)
  | length (array : String)
  | out
  deriving Inhabited

structure Param where
  name : String
  id : String
  lean : String
  ty : Ty
  boundary : String
  kind : ParamKind
  cType : String := ""
  deriving Inhabited

inductive Result where
  | value (ty : Ty) (boundary : String)
  | status (ty : Ty) (boundary : String)
  deriving Inhabited

structure Signature where
  params : Array Param
  result : Result
  resultType : String := ""
  deriving Inhabited

structure Function extends Signature where
  name : String
  lean : String
  fallible : Bool
  source : String
  deriving Inhabited

structure Env where
  records : Std.HashMap String Record := {}
  enums : Std.HashMap String Enum := {}
  enumerators : Std.HashMap String Int := {}
  variants : Std.HashMap String Variant := {}
  names : Std.HashMap String String := {}
  typedefs : Std.HashMap String (Array String) := {}
  canonical : Std.HashMap String String := {}
  flags : Flags := {}
  functions : Std.HashMap String Function := {}
  defined : Std.HashSet String := {}
  deriving Inhabited

def leanIdent (name : String) : String := s!"«{name}»"

private def strip (ty : String) : String :=
  let ty := ty.trimAscii.toString
  if ty.startsWith "const " then (ty.drop 6).trimAscii.toString else ty

private def intTy (lean : String) : Ty :=
  let signed := lean.startsWith "Int"
  let width := (lean.dropWhile (!·.isDigit)).toString.toNat!
  .int lean signed width

private def sugarTypes : List (String × Ty) :=
  [("int8_t", intTy "Int8"), ("uint8_t", intTy "UInt8"), ("int16_t", intTy "Int16"),
    ("uint16_t", intTy "UInt16"), ("int32_t", intTy "Int32"), ("uint32_t", intTy "UInt32"),
    ("int64_t", intTy "Int64"), ("uint64_t", intTy "UInt64"), ("size_t", intTy "UInt64"),
    ("bool", .bool), ("_Bool", .bool), ("double", .double), ("void", .unit),
    ("signed char", intTy "Int8"), ("unsigned char", intTy "UInt8"), ("short", intTy "Int16"),
    ("unsigned short", intTy "UInt16"), ("int", intTy "Int32"), ("unsigned int", intTy "UInt32"),
    ("long", intTy "Int64"), ("unsigned long", intTy "UInt64"), ("long long", intTy "Int64"),
    ("unsigned long long", intTy "UInt64")]

private partial def Env.expand (env : Env) (qual : String) : List String :=
  let name := strip qual
  if ((standardType env.canonical name).bind fun n => sugarTypes.lookup n).isSome then [qual]
  else qual :: ((env.typedefs[name]?.getD #[]).toList.flatMap env.expand)

private def Env.isStatus (env : Env) (qual : String) : Bool :=
  (env.expand qual).any (strip · == "lf_status")

def Env.resolve (env : Env) (qual : String) (desugared : String := "") : Option Ty := do
  let types := if desugared.isEmpty then env.expand qual else [qual, desugared]
  if types.any (·.contains "volatile") then none
  types.findSome? fun type =>
    let name := strip type
    ((standardType env.canonical name).bind fun n => sugarTypes.lookup n) <|> (env.names[name]? >>= fun id =>
      if env.records.contains id then some (Ty.record id)
      else if env.variants.contains id then some (Ty.variant id)
      else env.enums[id]?.map fun e => if e.lean.isEmpty then e.underlying else Ty.enum id)

def Env.lean (env : Env) : Ty → String
  | .int lean _ _ => lean
  | .bool => "Bool"
  | .double => "Float"
  | .unit => "Unit"
  | .status => "_root_.C.Status"
  | .record key => (env.records[key]?.map (·.lean)).getD "Unit"
  | .enum key => (env.enums[key]?.map (·.lean)).getD "Unit"
  | .variant key => (env.variants[key]?.map (·.lean)).getD "Unit"
  | .members _ | .payload .. => "Unit"

private partial def Env.leaves (env : Env) : Ty → Option (Array Ty)
  | .int _ _ w => some #[.int "" false w]
  | .enum _ => some #[.int "" false 32]
  | .record key => env.records[key]?.bind fun r =>
    (r.fields.toArray.mapM fun ((_, f) : String × Field) => f.ty >>= env.leaves).map Array.flatten
  | .variant key => env.variants[key]?.bind fun v => do
    let fields := (v.members.toArray.flatMap fun (_, m) => m.fields.toArray).map (·.2.ty)
    let leaves ← (fields.push v.tag).mapM (· >>= env.leaves)
    return leaves.flatten
  | ty => some #[ty]

def Env.mayOverlap (env : Env) (a b : Ty) : Bool :=
  let char : Ty → Bool := fun | .int _ _ 8 => true | _ => false
  env.flags.overlap || match env.leaves a, env.leaves b with
    | some xs, some ys => xs.any char || ys.any char || xs.any ys.contains
    | _, _ => true

private def Env.cType (env : Env) (qual : String) : String :=
  (((env.expand qual).map strip).filter (!·.contains ' ')).getLast?.getD (strip qual)

private def boundaryOf (env : Env) (qual : String) (ty : Ty) : String :=
  if (env.expand qual).any (strip · == "size_t") then "USize" else env.lean ty

private def annotation (attr : Node) : Option (Array String) := do
  guard (attr.kind == "AnnotateAttr")
  attr.children.mapM fun expr => do
    let literal ← expr.walk.find? (·.kind == "StringLiteral")
    let .ok (.str value) := Json.parse (literal.string "value") | none
    return value

private def annotations (node : Node) (kind : String) : Array (Array String) :=
  node.children.filterMap fun attr => do
    let args ← annotation attr
    guard (args[0]? == some kind)
    return args.extract 1 args.size

private def mayAlias (node : Node) : Bool :=
  node.children.any (·.kind == "MayAliasAttr")

private partial def namedTag (aliasing : Std.HashSet String) (type : Node) : Option String := do
  let decl := (type.get? "decl").bind fun decl => (decl.getObjValAs? String "id").toOption
  if ["RecordType", "EnumType"].contains type.kind then decl
  else
    guard (["ElaboratedType", "TypedefType", "QualType", "ParenType", "AttributedType"].contains type.kind)
    guard !(type.kind == "TypedefType" && decl.any aliasing.contains)
    guard (type.kind != "QualType" || type.string "qualifiers" == "const")
    namedTag aliasing (← type.children[0]?)

private def leanPath (name : String) : String :=
  if name.contains '«' then name else ".".intercalate ((name.splitOn ".").map leanIdent)

private def leanName (node : Node) : Option String :=
  (annotations node "lean")[0]? >>= (·[0]?)

/-- The initializer of a declaration, whose children are also its attributes and its comment. -/
private def initializer? (decl : Node) : Option Node :=
  decl.children.find? fun c => !c.kind.endsWith "Attr" && c.kind != "FullComment"

private partial def constantValue (node : Node) : Option Int :=
  match node.kind with
  | "ConstantExpr" => (node.string "value").toInt?
  | "ImplicitCastExpr" | "ParenExpr" => node.children[0]? >>= constantValue
  | _ => none

private def enumeratorValues (constants : Array Node) : Option (Array Int) := do
  let mut values := #[]
  let mut next : Int := 0
  for c in constants do
    let value ← match initializer? c with
      | some init => constantValue init
      | none => some next
    values := values.push value
    next := value + 1
  return values

private def readEnum (node : Node) (values : Array Int) (constants : Array Node) : Option Enum := do
  guard ((node.get? "fixedUnderlyingType").isNone && !mayAlias node && !node.children.any (·.kind == "PackedAttr"))
  let underlying ← if values.all (fun v => 0 ≤ v ∧ v < 2 ^ 32) then some (intTy "UInt32")
    else if values.all (fun v => -(2 ^ 31) ≤ v ∧ v < 2 ^ 31) then some (intTy "Int32") else none
  let lean := (leanName node).map leanPath |>.getD ""
  let ctors := constants.filterMap leanName
  if !lean.isEmpty then
    guard (ctors.size == constants.size && values == (Array.range values.size).map Int.ofNat)
  return {lean, ctors, count := constants.size, underlying}

/-- The typedefs of the file scope with the types that they name, without those that are `may_alias` or name one. -/
def typedefs (root : Node) : Std.HashMap String (Array String) := Id.run do
  let nodes := root.children.filter (·.kind == "TypedefDecl")
  let mut aliasing : Std.HashSet String := {}
  for node in nodes do
    if mayAlias node || aliasing.contains (strip node.typeName) then aliasing := aliasing.insert (node.string "name")
  return nodes.foldl (init := {}) fun defs node =>
    let name := node.string "name"
    if aliasing.contains name then defs
    else defs.insert name
      (#[node.typeName, node.typeName "desugaredQualType"].filter fun ty => !ty.isEmpty && strip ty != name)

def sizeTypes (root : Node) : Array String :=
  let env : Env := {typedefs := typedefs root, canonical := canonicalTypes root.fileScope}
  (env.typedefs.toArray.map (·.1)).filter fun name => name != "size_t" && (env.expand name).any (strip · == "size_t")

def readRecords (root : Node) (flags : Flags) : Env := Id.run do
  let nodes := root.fileScope
  let mut env : Env := {flags, typedefs := typedefs root, canonical := canonicalTypes nodes}
  for node in nodes do
    if node.kind != "EnumDecl" then continue
    let constants := node.children.filter (·.kind == "EnumConstantDecl")
    let some values := enumeratorValues constants | continue
    for (c, value) in constants.zip values do
      env := {env with enumerators := env.enumerators.insert (c.string "id") value}
    if flags.layout.isSome then continue
    let some info := readEnum node values constants | continue
    let id := node.string "id"
    let tag := node.string "name"
    unless tag.isEmpty do env := {env with names := env.names.insert s!"enum {tag}" id}
    env := {env with enums := env.enums.insert id info}
  let mut tagged : Array (String × Node × String) := #[]
  let mut variants : Array (String × Node) := #[]
  let mut structs : Std.HashMap String Node := {}
  for node in nodes do
    if node.kind != "RecordDecl" || (node.get? "completeDefinition") != some (.bool true) ||
        node.string "tagUsed" != "struct" then continue
    if flags.layout.isSome || mayAlias node then continue
    let packed := node.children.any fun c => ["PackedAttr", "MaxFieldAlignmentAttr"].contains c.kind
    if (leanName node).isSome && packed then continue
    let id := node.string "id"
    let tag := node.string "name"
    structs := structs.insert id node
    unless tag.isEmpty do env := {env with names := env.names.insert s!"struct {tag}" id}
    let isVariant := node.children.any (fun c => c.kind == "RecordDecl" && c.string "tagUsed" == "union") &&
      node.children.any (fun c => c.kind == "FieldDecl" && c.string "name" == "tag")
    if let (some name, true) := (leanName node, isVariant) then
      variants := variants.push (id, node)
      env := {env with variants := env.variants.insert id {lean := leanPath name, ctors := 0, members := {}}}
    else if let some #[name] := (annotations node "lean")[0]? then
      tagged := tagged.push (id, node, leanPath name)
    else if (annotations node "struct").size == 1 then
      tagged := tagged.push (id, node, if cIdentifier tag then leanIdent tag else "")
  let mut aliases : Std.HashMap String (Array String) := {}
  let aliasing : Std.HashSet String := nodes.foldl (init := {}) fun ids node =>
    if node.kind == "TypedefDecl" && mayAlias node then ids.insert (node.string "id") else ids
  for node in nodes do
    if node.kind != "TypedefDecl" || mayAlias node then continue
    let byTag := env.names[strip node.typeName]?
    let some id := byTag <|> (node.children[0]? >>= namedTag aliasing).filter fun id =>
      tagged.any (·.1 == id) || env.enums.contains id || structs.contains id | continue
    let name := node.string "name"
    env := {env with names := env.names.insert name id}
    aliases := aliases.insert id ((aliases[id]?.getD #[]).push name)
  for (id, _, lean) in tagged do
    let lean := if lean.isEmpty then
        ((((aliases[id]?.getD #[]).filter cIdentifier).qsort (· < ·))[0]?.map leanIdent).getD ""
      else lean
    unless lean.isEmpty do env := {env with records := env.records.insert id {lean, fields := {}}}
  for (id, node, _) in tagged do
    let some record := env.records[id]? | continue
    let mut fields := {}
    for field in node.children.filter (·.kind == "FieldDecl") do
      let name := field.string "name"
      let leanName := ((annotations field "lean")[0]?.bind (·[0]?)).getD name
      let qual := field.typeName
      let ty := if (field.get? "isBitfield") == some (.bool true) then none
        else env.resolve qual (field.typeName "desugaredQualType")
      let boundary := ty.map (boundaryOf env qual) |>.getD ""
      fields := fields.insert name {lean := leanIdent leanName, ty, boundary}
    env := {env with records := env.records.insert id {record with fields}}
  for (id, node) in variants do
    let some variant := env.variants[id]? | continue
    let tagEnum := (node.children.find? fun c => c.kind == "FieldDecl" && c.string "name" == "tag").bind fun f =>
      env.names[strip (f.typeName "desugaredQualType")]? <|> env.names[strip f.typeName]?
    let ctors := (tagEnum.bind (env.enums[·]?)).map (·.count) |>.getD 0
    let tag := (node.children.find? fun c => c.kind == "FieldDecl" && c.string "name" == "tag").bind fun f =>
      env.resolve f.typeName (f.typeName "desugaredQualType")
    let mut members := {}
    for union in node.children.filter (fun c => c.kind == "RecordDecl" && c.string "tagUsed" == "union") do
      for member in union.children.filter (·.kind == "FieldDecl") do
        let some ctor := leanName member | continue
        let some payload := env.names[strip (member.typeName "desugaredQualType")]? <|>
          env.names[strip member.typeName]? | continue
        let some payloadNode := structs[payload]? | continue
        let mut fields := {}
        for field in payloadNode.children.filter (·.kind == "FieldDecl") do
          let some key := leanName field | continue
          let qual := field.typeName
          let ty := env.resolve qual (field.typeName "desugaredQualType")
          let boundary := ty.map (boundaryOf env qual) |>.getD ""
          fields := fields.insert (field.string "name") {lean := key, ty, boundary}
        members := members.insert (member.string "name") {ctor, fields}
    env := {env with variants := env.variants.insert id {variant with ctors, members, tag}}
  return env

structure Code where
  text : String
  ty : Ty
  lifts : Bool := false
  bool : Option String := none
  prop : Option String := none
  literal : Option Int := none
  deriving Inhabited

inductive Context where
  | loop
  | switch
  deriving BEq

structure Local where
  lean : String
  ty : Ty
  array : Option (Ty × String) := none
  length : Option String := none
  deriving Inhabited

structure State where
  lines : Array String := #[]
  depth : Nat := 1
  fallible : Bool := false
  locals : Std.HashMap String Local := {}
  used : Std.HashSet String := {}
  counter : Nat := 0
  contexts : List Context := []
  out : Option Local := none
  outCall : Bool := false
  assigned : Std.HashSet String := {}
  lastLet : Bool := false
  result : Result := .value .unit "Unit"

abbrev M := StateT State (ReaderT Env (Except Problem))

private def fail (node : Node) (reason : String) : M α :=
  throw {location := node.location, reason}

private def emit (line : String) : M Unit :=
  modify fun s => {s with
    lines := s.lines.push (String.ofList (List.replicate (2 * s.depth) ' ') ++ line), lastLet := false}

private def indented (body : M α) : M α := do
  modify fun s => {s with depth := s.depth + 1}
  let result ← body
  modify fun s => {s with depth := s.depth - 1}
  return result

private def fresh (base : String) : M String := do
  modify fun s => {s with counter := s.counter + 1}
  return leanIdent s!"{base}#{(← get).counter}"

/-- The names that the translation writes and that a variable with the same name would hide. -/
private def writtenNames : List String :=
  ["Array", "Bool", "Float", "Int8", "Int16", "Int32", "Int64", "Option", "UInt8", "UInt16", "UInt32", "UInt64", "USize",
    "Unit"]

private def localName (name : String) : M String := do
  let s ← get
  let env ← read
  let types := env.enums.toArray.map (·.2.lean) ++ env.variants.toArray.map (·.2.lean) ++ env.records.toArray.map (·.2.lean)
  let hidden := writtenNames ++ types.toList.map fun type => (type.splitOn "».«")[0]!.replace "«" "" |>.replace "»" ""
  let mut candidate := name
  let mut i := 0
  while s.used.contains candidate || hidden.contains candidate do
    i := i + 1
    candidate := s!"{name}'{i}"
  modify fun s => {s with used := s.used.insert candidate}
  return leanIdent candidate

private def lift (text : String) : M String := do
  modify fun s => {s with fallible := true}
  return s!"(← {text})"

private def child (node : Node) (i : Nat) : M Node := do
  let some c := node.children[i]? | fail node s!"malformed {node.kind}"
  return c

private def unsupported (node : Node) (what qual : String) : M α := do
  let env ← read
  let canonical := env.canonical[strip qual]?.getD (strip qual)
  let reason := match env.flags.layout with
    | some reason => if canonical.startsWith "enum " || canonical.startsWith "struct " then s!": {reason}" else ""
    | none => ""
  fail node s!"unsupported {what} '{qual}'{reason}"

private def resolve (node : Node) (qual : String) (desugared : String := "") : M Ty := do
  if (← read).isStatus qual then return .status
  let some ty := (← read).resolve qual desugared | unsupported node "type" qual
  if ty == .unit then fail node "unsupported type 'void'"
  return ty

private def nodeTy (node : Node) : M Ty :=
  resolve node node.typeName (node.typeName "desugaredQualType")

private def leanOf (ty : Ty) : M String := return (← read).lean ty

private def castCode (node : Node) (code : Code) (to : Ty) : M Code := do
  if code.ty == to then return code
  if code.ty == .status || to == .status then fail node "lf_status used as an integer"
  let target ← leanOf to
  match code.ty, to with
  | .int .., .int _ signed width =>
    let lower : Int := if signed then -(2 ^ (width - 1)) else 0
    let upper : Int := if signed then 2 ^ (width - 1) else 2 ^ width
    if let some value := code.literal then
      if lower ≤ value ∧ value < upper then
        return {code with text := s!"({value} : {target})", ty := to}
    return {code with text := s!"(_root_.C.Cast.cast {code.text} : {target})", ty := to, prop := none, literal := none}
  | .bool, .int .. =>
    return {code with text := s!"(_root_.C.Cast.cast {code.text} : {target})", ty := to, bool := some code.text, literal := none}
  | .int .., .bool | .double, .bool =>
    let literal := code.literal.map fun value => if value == 0 then "_root_.Bool.false" else "_root_.Bool.true"
    let text := (code.bool <|> literal).getD s!"(_root_.C.Cast.cast {code.text} : Bool)"
    return {code with text, ty := .bool, bool := some text, literal := none}
  | .int .., .double | .bool, .double =>
    return {code with text := s!"(_root_.C.Cast.cast {code.text} : Float)", ty := to, bool := none, prop := none, literal := none}
  | .double, .int .. =>
    return {text := ← lift s!"(_root_.C.floatToInt {code.text} : _root_.C.M {target})", ty := to, lifts := true}
  | .enum _, .int .. =>
    return {code with text := s!"(_root_.C.IntType.ofInt (_root_.Int.ofNat {code.text}.ctorIdx) : {target})", ty := to, literal := none}
  | .enum _, .bool =>
    let text := s!"({code.text}.ctorIdx != 0)"
    return {code with text, ty := .bool, bool := some text, literal := none}
  | .int .., .enum key =>
    let some info := (← read).enums[key]? | fail node "unknown enum"
    let some value := code.literal | fail node s!"conversion from an integer to enum '{node.typeName}'"
    let some ctor := (if value < 0 then none else info.ctors[value.toNat]?)
      | fail node s!"value {value} has no constructor in enum '{node.typeName}'"
    return {text := s!"{info.lean}.{leanIdent ctor}", ty := to, lifts := code.lifts}
  | _, _ => fail node "unsupported conversion"

private def boolOf (node : Node) (code : Code) : M String := do
  return (← castCode node code .bool).text

private def condition (node : Node) (code : Code) : M String := do
  if let some prop := code.prop then return prop
  boolOf node code

private def boundaryIn (code : String) (boundary : String) (ty : Ty) : M String := do
  if boundary == (← leanOf ty) then return code
  return s!"(_root_.C.Cast.cast {code} : {← leanOf ty})"

private def boundaryOut (code : String) (boundary : String) (ty : Ty) : M String := do
  if boundary == (← leanOf ty) then return code
  return s!"(_root_.C.Cast.cast {code} : {boundary})"

private def truth (bool : String) (prop : Option String := none) : Code :=
  {text := s!"(_root_.C.Cast.cast {bool} : Int32)", ty := intTy "Int32", bool := some bool, prop}



private partial def stripCasts (node : Node) : Node :=
  if ["ImplicitCastExpr", "ParenExpr", "ConstantExpr"].contains node.kind then
    match node.children[0]? with
    | some c => stripCasts c
    | none => node
  else node

private def referenced (node : Node) : Option (String × String × String) := do
  guard (node.kind == "DeclRefExpr")
  let decl ← node.get? "referencedDecl"
  let id ← (decl.getObjValAs? String "id").toOption
  let kind ← (decl.getObjValAs? String "kind").toOption
  let name := ((decl.getObjValAs? String "name").toOption).getD ""
  return (id, kind, name)

private def statusName (node : Node) : Option String := do
  let (_, kind, name) ← referenced (stripCasts node)
  guard (kind == "EnumConstantDecl")
  [("LF_OK", "ok"), ("LF_INVALID", "invalid"), ("LF_EXCEPT", "except"), ("LF_IO", "io"),
    ("LF_NOT_INITIALIZED", "notInitialized")].lookup name

private def isStatus (node : Node) : Bool :=
  (statusName node).isSome || strip node.typeName == "lf_status"

private def wrapped (ty : Ty) (value : Int) : Option Int :=
  match ty with
  | .int _ true width => some (value.bmod (2 ^ width))
  | .int _ false width => some (value.emod (2 ^ width))
  | _ => none

private def integerLiteral (node : Node) : M Nat := do
  let some value := (node.string "value").toNat? | fail node s!"unsupported integer constant '{node.string "value"}'"
  if (← read).flags.wideLiterals.contains value then
    fail node s!"decimal constant {value}, which no signed integer type holds"
  return value

private partial def labelValue (node : Node) : M Int := do
  let invalid := fail node "case label that is not an integer constant"
  let value ← match node.kind with
    | "IntegerLiteral" => pure (some (Int.ofNat (← integerLiteral node)))
    | "ParenExpr" | "ConstantExpr" | "ImplicitCastExpr" => pure (some (← labelValue (← child node 0)))
    | "UnaryOperator" =>
      if node.string "opcode" == "-" then pure (some (-(← labelValue (← child node 0)))) else pure none
    | "DeclRefExpr" =>
      let enumerators := (← read).enumerators
      pure ((referenced node).bind fun (id, _, _) => enumerators[id]?)
    | _ => pure none
  let some value := value >>= wrapped (← nodeTy node) | invalid
  return value

private def arith (node : Node) (op : String) (ty : Ty) (a b : Code) : M Code := do
  let lifted := a.lifts || b.lifts
  let pure' (text : String) : Code := {text, ty, lifts := lifted}
  match ty, op with
  | .int _ true _, "+" => return {pure' (← lift s!"_root_.C.addS {a.text} {b.text}") with lifts := true}
  | .int _ true _, "-" => return {pure' (← lift s!"_root_.C.subS {a.text} {b.text}") with lifts := true}
  | .int _ true _, "*" => return {pure' (← lift s!"_root_.C.mulS {a.text} {b.text}") with lifts := true}
  | .int _ false _, "+" | .double, "+" => return pure' s!"({a.text} + {b.text})"
  | .int _ false _, "-" | .double, "-" => return pure' s!"({a.text} - {b.text})"
  | .int _ false _, "*" | .double, "*" => return pure' s!"({a.text} * {b.text})"
  | .int .., "/" => return {pure' (← lift s!"_root_.C.div {a.text} {b.text}") with lifts := true}
  | .int .., "%" => return {pure' (← lift s!"_root_.C.mod {a.text} {b.text}") with lifts := true}
  | .double, "/" => return pure' s!"({a.text} / {b.text})"
  | .int .., "<<" =>
    return {pure' (← lift s!"_root_.C.shl {a.text} (_root_.C.IntType.toInt {b.text})") with lifts := true}
  | .int .., ">>" =>
    return {pure' (← lift s!"_root_.C.shr {a.text} (_root_.C.IntType.toInt {b.text})") with lifts := true}
  | .int .., "&" => return pure' s!"({a.text} &&& {b.text})"
  | .int .., "|" => return pure' s!"({a.text} ||| {b.text})"
  | .int .., "^" => return pure' s!"({a.text} ^^^ {b.text})"
  | _, _ => fail node s!"unsupported operator '{op}'"

private def promoted (ty : Ty) : Ty :=
  match ty with
  | .int _ _ width => if width < 32 then intTy "Int32" else ty
  | _ => ty

mutual

private partial def expr (node : Node) : M Code := do
  match node.kind with
  | "ParenExpr" | "ConstantExpr" =>
    let inner ← expr (← child node 0)
    return {inner with text := inner.text}
  | "ImplicitCastExpr" | "CStyleCastExpr" => cast node
  | "IntegerLiteral" =>
    let ty ← nodeTy node
    let value ← integerLiteral node
    return {text := s!"({value} : {← leanOf ty})", ty, literal := some (Int.ofNat value)}
  | "FloatingLiteral" =>
    let ty ← nodeTy node
    let value := node.string "value"
    unless ty == .double && value.toList.all (fun c => c.isDigit || ".eE+-".contains c) &&
        value.toList.any Char.isDigit do
      fail node s!"unsupported floating-point literal '{value}'"
    let value := if value.contains '.' || value.contains 'e' || value.contains 'E' then value
      else value ++ ".0"
    return {text := s!"({value} : Float)", ty}
  | "DeclRefExpr" =>
    let some (id, kind, name) := referenced node | fail node "malformed reference"
    if let some status := statusName node then return {text := s!"_root_.C.Status.{status}", ty := .status}
    if kind == "EnumConstantDecl" then
      let some value := (← read).enumerators[id]? | fail node s!"enumerator '{name}' without a value"
      let ty ← nodeTy node
      return {text := s!"({value} : {← leanOf ty})", ty, literal := some value}
    if kind == "ParmVarDecl" || kind == "VarDecl" then
      let some var := (← get).locals[id]? | fail node s!"global variable '{name}'"
      if var.array.isSome then fail node s!"array '{name}' used as a value"
      if (← get).out.any (·.lean == var.lean) then fail node "reading the out parameter"
      return {text := var.lean, ty := var.ty}
    fail node s!"unsupported reference to {kind} '{name}'"
  | "BinaryOperator" => binary node
  | "UnaryOperator" => unary node
  | "ConditionalOperator" =>
    let cond ← expr (← child node 0)
    let c ← condition node cond
    let a ← expr (← child node 1)
    let b ← expr (← child node 2)
    let ty ← nodeTy node
    if a.lifts || b.lifts then
      let text ← lift s!"(if {c} then (do _root_.Pure.pure {a.text}) else (do _root_.Pure.pure {b.text}) : _root_.C.M {← leanOf ty})"
      return {text, ty, lifts := true}
    return {text := s!"(if {c} then {a.text} else {b.text})", ty, lifts := cond.lifts}
  | "ArraySubscriptExpr" =>
    let base := stripCasts (← child node 0)
    if base.kind == "StringLiteral" then fail base "string literal"
    let some (id, _, name) := referenced base | fail node "array subscript of a non-parameter"
    let some {lean, array := some (elem, boundary), ..} := (← get).locals[id]?
      | fail node s!"subscript of '{name}', which is not an LF_ARRAY parameter"
    let index ← expr (← child node 1)
    let index ← match index.ty with
      | .int .. => pure index
      | _ => castCode node index (intTy "Int32")
    let read ← lift s!"_root_.C.index {lean} (_root_.C.IntType.toInt {index.text})"
    return {text := ← boundaryIn read boundary elem, ty := elem, lifts := true}
  | "MemberExpr" =>
    if (node.get? "isArrow") == some (.bool true) then fail node "member access through a pointer"
    let base ← expr (← child node 0)
    let member := node.string "name"
    match base.ty with
    | .variant key =>
      if member == "tag" then
        let ty ← nodeTy node
        return {text := s!"(_root_.C.IntType.ofInt (_root_.Int.ofNat {base.text}.ctorIdx) : {← leanOf ty})", ty, lifts := base.lifts}
      if member == "as" then return {base with ty := .members key}
      fail node s!"unknown member '{member}' of a tagged union"
    | .members key => return {base with ty := .payload key member}
    | .payload key m =>
      let some variant := (← read).variants[key]? | fail node "unknown tagged union"
      let some info := variant.members[m]? | fail node s!"unknown constructor member '{m}'"
      let some field := info.fields[member]? | fail node s!"unknown field '{member}'"
      let some ty := field.ty | fail node s!"unsupported type of field '{member}'"
      let var ← fresh "field"
      let args := if field.lean.startsWith "#" then
          String.join (List.replicate (field.lean.drop 1).toString.toNat! "_ ") ++ var
        else s!"({leanIdent field.lean} := {var})"
      let other := if variant.ctors > 1 then " | _ => _root_.MonadExcept.throw _root_.C.Exc.inactiveMember" else ""
      let read' ← lift s!"(match {base.text} with | {variant.lean}.{leanIdent info.ctor} {args} .. => _root_.Pure.pure {var}{other} : _root_.C.M {field.boundary})"
      return {text := ← boundaryIn read' field.boundary ty, ty, lifts := true}
    | _ => pure ()
    let .record key := base.ty | fail node "member access on a non-struct value"
    let some record := (← read).records[key]? | fail node "unknown struct"
    let some field := record.fields[node.string "name"]?
      | fail node s!"unknown field '{node.string "name"}'"
    let some ty := field.ty | fail node s!"unsupported type of field '{node.string "name"}'"
    let text ← boundaryIn s!"{base.text}.{field.lean}" field.boundary ty
    return {text, ty, lifts := base.lifts}
  | "CallExpr" => call node
  | "StringLiteral" => fail node "string literal"
  | kind => fail node s!"unsupported expression {kind}"

private partial def cast (node : Node) : M Code := do
  let inner ← child node 0
  match node.string "castKind" with
  | "LValueToRValue" | "NoOp" => expr inner
  | "IntegralCast" | "IntegralToBoolean" | "IntegralToFloating" | "FloatingToIntegral"
  | "FloatingToBoolean" | "FloatingCast" =>
    let to ← nodeTy node
    castCode node (← expr inner) to
  | kind => fail node s!"unsupported conversion {kind}"

private partial def binary (node : Node) : M Code := do
  let op := node.string "opcode"
  if op == "=" then fail node "assignment used as a value"
  if op == "," then fail node "comma operator"
  if op == "&&" || op == "||" then
    let a ← expr (← child node 0)
    let b ← expr (← child node 1)
    let aBool ← boolOf node a
    let bBool ← boolOf node b
    if b.lifts then
      let fn := if op == "&&" then "_root_.C.andThen" else "_root_.C.orElse"
      let text ← lift s!"{fn} {aBool} (fun () => do _root_.Pure.pure {bBool})"
      return {truth text with lifts := true}
    let bool := if op == "&&" then s!"({aBool} && {bBool})" else s!"({aBool} || {bBool})"
    let prop := match a.prop, b.prop with
      | some pa, some pb => some (if op == "&&" then s!"({pa} ∧ {pb})" else s!"({pa} ∨ {pb})")
      | _, _ => none
    return {truth bool prop with lifts := a.lifts}
  if op == "==" || op == "!=" then
    let sa := stripCasts (← child node 0)
    let sb := stripCasts (← child node 1)
    if isStatus sa || isStatus sb then
      let a ← expr sa
      let b ← expr sb
      unless a.ty == .status && b.ty == .status do fail node "lf_status compared with an integer"
      let prop := if op == "==" then s!"({a.text} = {b.text})" else s!"({a.text} ≠ {b.text})"
      return {truth s!"(_root_.Decidable.decide {prop})" (some prop) with lifts := a.lifts || b.lifts}
  let a ← expr (← child node 0)
  let b ← expr (← child node 1)
  if ["<", "<=", ">", ">=", "==", "!="].contains op then
    let lifts := a.lifts || b.lifts
    let rel := [("<", "<"), ("<=", "≤"), (">", ">"), (">=", "≥")].lookup op
    if let some rel := rel then
      let prop := s!"({a.text} {rel} {b.text})"
      return {truth s!"(_root_.Decidable.decide {prop})" (some prop) with lifts}
    if a.ty == .double then
      let bool := if op == "==" then s!"({a.text} == {b.text})" else s!"({a.text} != {b.text})"
      return {truth bool with lifts}
    let prop := if op == "==" then s!"({a.text} = {b.text})" else s!"({a.text} ≠ {b.text})"
    return {truth s!"(_root_.Decidable.decide {prop})" (some prop) with lifts}
  arith node op (← nodeTy node) a b

private partial def unary (node : Node) : M Code := do
  let op := node.string "opcode"
  let operand ← child node 0
  match op with
  | "-" =>
    let ty ← nodeTy node
    let literal := stripCasts operand
    if literal.kind == "IntegerLiteral" && operand.kind != "ImplicitCastExpr" then
      if let .int _ true width := ty then
        let value := (literal.string "value").toNat!
        if value ≤ 2 ^ (width - 1) then
          return {text := s!"(-{value} : {← leanOf ty})", ty, literal := some (-(Int.ofNat value))}
    let a ← expr operand
    match ty with
    | .int _ true _ => return {text := ← lift s!"_root_.C.negS {a.text}", ty, lifts := true}
    | .int .. | .double => return {a with text := s!"(-{a.text})", bool := none, prop := none, literal := none}
    | _ => fail node "unsupported operand of '-'"
  | "+" => expr operand
  | "~" =>
    let a ← expr operand
    let .int .. := a.ty | fail node "unsupported operand of '~'"
    return {a with text := s!"(~~~{a.text})", bool := none, prop := none, literal := none}
  | "!" =>
    let a ← expr operand
    let bool ← boolOf node a
    return {truth s!"(!{bool})" (a.prop.map (s!"(¬{·})")) with lifts := a.lifts}
  | "++" | "--" => fail node s!"'{op}' used as a value"
  | "&" => fail node "address-of operator"
  | "*" => fail node "pointer dereference"
  | _ => fail node s!"unsupported operator '{op}'"

private partial def arrayArg (node : Node) (elem : Ty) (boundary : String) : M Local := do
  let arg := stripCasts node
  let some (id, _, name) := referenced arg | fail node "array argument other than an LF_ARRAY parameter"
  let some var := (← get).locals[id]? | fail node s!"array argument '{name}' is a global variable"
  let some (elem', boundary') := var.array
    | fail node s!"array argument '{name}', which is not an LF_ARRAY parameter"
  unless elem' == elem && boundary' == boundary do
    fail node s!"array argument '{name}' of a different element type"
  return var

private partial def lengthArg (node : Node) (array : Local) (param : Param) : M String := do
  if let some (id, _, _) := referenced (stripCasts node) then
    if let some var := (← get).locals[id]? then
      let narrows := match var.ty, param.ty with
        | .int _ _ own, .int _ _ passed => passed ≤ own
        | _, _ => false
      if var.length == some array.lean && narrows && !(← get).assigned.contains id then return array.lean
  let n ← castCode node (← expr node) param.ty
  lift s!"_root_.C.arrayPrefix {array.lean} (_root_.C.IntType.toInt {n.text})"

private partial def outArg (node : Node) (ty : Ty) : M Local := do
  let arg := stripCasts node
  if let some (id, _, _) := referenced arg then
    if let some out := (← get).out then
      if (← get).locals[id]?.any (·.lean == out.lean) then
        unless out.ty == ty do fail node "out argument of a different type"
        return out
    fail node "out argument other than the address of a local variable"
  unless arg.kind == "UnaryOperator" && arg.string "opcode" == "&" do
    fail node "out argument other than the address of a local variable"
  let some (id, _, name) := referenced (stripCasts (← child arg 0))
    | fail node "out argument other than the address of a local variable"
  let some var := (← get).locals[id]? | fail node s!"out argument '{name}' is a global variable"
  if var.array.isSome || (← get).out.any (·.lean == var.lean) then
    fail node "out argument other than the address of a local variable"
  unless var.ty == ty do fail node s!"out argument '{name}' of a different type"
  return var

private partial def call (node : Node) : M Code := do
  let callee := stripCasts (← child node 0)
  let some (_, "FunctionDecl", name) := referenced callee | fail node "indirect call"
  let some fn := (← read).functions[name]?
    | if (← read).defined.contains name then
        throw {location := node.location, reason := s!"calls {name}, which is unextracted", callee? := some name}
      fail node s!"call to '{name}', which has no definition in this file"
  if !fn.params.isEmpty && (stripCasts (← child node 0)).typeName.endsWith "()" then
    fail node s!"call to '{name}' without a prototype"
  if node.children.size != fn.params.size + 1 then
    fail node s!"call to '{name}' with {node.children.size - 1} arguments for {fn.params.size} parameters"
  let outCall := (← get).outCall
  modify fun s => {s with outCall := false}
  if let .status .. := fn.result then
    unless outCall do fail node s!"call to '{name}', which returns lf_status, inside an expression"
  let mut args := #[]
  let mut lifts := false
  let mut out : Option Local := none
  for (param, i) in fn.params.zipIdx do
    let argNode ← child node (i + 1)
    match param.kind with
    | .value =>
      let arg ← expr argNode
      unless arg.ty == param.ty do fail argNode s!"argument of another type than parameter '{param.name}' of '{name}'"
      lifts := lifts || arg.lifts
      args := args.push (← boundaryOut arg.text param.boundary param.ty)
    | .array elem boundary length =>
      let array ← arrayArg argNode elem boundary
      let some j := fn.params.findIdx? (·.name == length) | fail node s!"malformed call to '{name}'"
      let text ← lengthArg (← child node (j + 1)) array fn.params[j]!
      lifts := lifts || text != array.lean
      args := args.push text
    | .length _ => pure ()
    | .out => out := some (← outArg argNode param.ty)
  let applied := if args.isEmpty then fn.lean else s!"{fn.lean} {" ".intercalate args.toList}"
  match fn.result with
  | .value ty boundary =>
    if fn.fallible then
      let text ← boundaryIn (← lift applied) boundary ty
      return {text, ty, lifts := true}
    let text ← boundaryIn s!"({applied})" boundary ty
    return {text, ty, lifts}
  | .status ty boundary =>
    let some var := out | fail node s!"malformed call to '{name}'"
    let r ← fresh "call"
    if fn.fallible then
      modify fun s => {s with fallible := true}
      emit s!"let {r} ← {applied}"
    else emit s!"let {r} := {applied}"
    let v ← fresh "out"
    let value ← boundaryIn v boundary ty
    let callerOut := (← get).out.any (·.lean == var.lean)
    let stored ← if callerOut then
        match (← get).result with
        | .status _ b => pure s!"_root_.Option.some {← boundaryOut value b ty}"
        | _ => fail node s!"malformed call to '{name}'"
      else pure value
    emit s!"if let _root_.Option.some {v} := {r}.2 then {var.lean} := {stored}"
    return {text := s!"{r}.1", ty := .status}

end

private def topExpr (node : Node) : M Code := do
  let n := stripCasts node
  let compared := n.kind == "BinaryOperator" && ["==", "!="].contains (n.string "opcode") &&
    n.children.any (fun c => (statusName c).isSome) &&
    n.children.any (fun c => (stripCasts c).kind == "CallExpr")
  if n.kind == "CallExpr" || compared then modify fun s => {s with outCall := true}
  let code ← expr node
  modify fun s => {s with outCall := false}
  return code

private def target (node : Node) : M (Local × String) := do
  let node := stripCasts node
  if node.kind == "MemberExpr" then fail node "assignment to a struct field"
  if node.kind == "ArraySubscriptExpr" then fail node "assignment to an array element"
  let some (id, _, name) := referenced node | fail node "unsupported assignment target"
  let some var := (← get).locals[id]? | fail node s!"assignment to global variable '{name}'"
  if var.array.isSome then fail node s!"assignment to array '{name}'"
  return (var, id)

private def assignOut (node : Node) (value : Node) : M Bool := do
  let lhs := stripCasts node
  unless lhs.kind == "UnaryOperator" && lhs.string "opcode" == "*" do return false
  let some out := (← get).out | fail lhs "pointer dereference"
  let some (id, _, _) := referenced (stripCasts (← child lhs 0)) | fail lhs "pointer dereference"
  unless (← get).locals[id]?.any (·.lean == out.lean) do fail lhs "pointer dereference"
  let v ← castCode value (← expr value) out.ty
  let .status _ boundary := (← get).result | fail lhs "pointer dereference"
  emit s!"{out.lean} := _root_.Option.some {← boundaryOut v.text boundary out.ty}"
  return true

private def update (node : Node) (var : Local) (opTy : Ty) (op : String) (rhs : Code) : M Unit := do
  let current ← castCode node {text := var.lean, ty := var.ty} opTy
  let result ← arith node op opTy current rhs
  let value ← castCode node result var.ty
  emit s!"{var.lean} := {value.text}"

private partial def alwaysReturns (node : Node) : Bool :=
  match node.kind with
  | "ReturnStmt" => true
  | "CompoundStmt" =>
    match (node.children.filter (·.kind != "NullStmt")).back? with
    | some last => alwaysReturns last
    | none => false
  | "IfStmt" =>
    (node.get? "hasElse") == some (.bool true) && node.children.size == 3 &&
      alwaysReturns node.children[1]! && alwaysReturns node.children[2]!
  | "SwitchStmt" =>
    match node.children[1]? with
    | some body =>
      let items := if body.kind == "CompoundStmt" then body.children else #[body]
      let isLabel := fun (n : Node) => n.kind == "CaseStmt" || n.kind == "DefaultStmt"
      let rec inner (fuel : Nat) (n : Node) : Node × Bool :=
        match fuel with
        | 0 => (n, false)
        | fuel + 1 =>
          if n.kind == "CaseStmt" then inner fuel (n.children[1]?.getD n)
          else if n.kind == "DefaultStmt" then ((inner fuel (n.children[0]?.getD n)).1, true)
          else (n, false)
      let hasDefault := items.any fun n => isLabel n && (inner 64 n).2
      let ends := items.zipIdx.filter fun (_, i) => i + 1 == items.size || isLabel items[i + 1]!
      hasDefault && !items.isEmpty && ends.all fun (n, _) => alwaysReturns (inner 64 n).1
    | none => false
  | _ => false

private def unknownAttribute (node : Node) (known : List String) : Option Node :=
  node.children.find? fun c => c.kind.endsWith "Attr" && !known.contains c.kind

private def attributeProblem (attr : Node) (name : String) : String :=
  s!"attribute '{attr.kind.dropEnd 4}' of '{name}'"

private def localAttributes : List String :=
  ["AnnotateAttr", "UnusedAttr", "AlignedAttr", "DeprecatedAttr", "UninitializedAttr"]

mutual

private partial def block (nodes : Array Node) : M Unit := do
  let before := (← get).lines.size
  for node in nodes do stmt node
  if (← get).lines.size == before || (← get).lastLet then emit "_root_.Pure.pure ()"

private partial def body (node : Node) : M Unit := indented do
  if node.kind == "CompoundStmt" then block node.children else block #[node]

private partial def loop (header : M Unit) (node : Node) : M Unit := do
  modify fun s => {s with fallible := true, contexts := .loop :: s.contexts}
  emit "for _ in _root_.C.Loop.forever do"
  indented do
    header
    block (if node.kind == "CompoundStmt" then node.children else #[node])
  modify fun s => {s with contexts := s.contexts.tail}

private partial def stmt (node : Node) : M Unit := do
  match node.kind with
  | "NullStmt" => pure ()
  | "CompoundStmt" =>
    emit "do"
    body node
  | "DeclStmt" =>
    for decl in node.children do
      unless decl.kind == "VarDecl" do fail decl s!"unsupported declaration {decl.kind}"
      let name := decl.string "name"
      unless (decl.string "storageClass").isEmpty do
        fail decl s!"'{decl.string "storageClass"}' local variable '{name}'"
      if let some attr := unknownAttribute decl localAttributes then fail attr (attributeProblem attr name)
      let some init := initializer? decl
        | fail decl s!"local variable '{name}' without an initializer"
      let id := decl.string "id"
      if let some self := init.walk.find? fun n => (referenced n).any (·.1 == id) then
        fail self s!"'{name}' read in its own initializer"
      let ty ← resolve decl decl.typeName (decl.typeName "desugaredQualType")
      let value ← castCode init (← topExpr init) ty
      let lean ← localName name
      modify fun s => {s with locals := s.locals.insert id {lean, ty}}
      let keyword := if (← get).assigned.contains id then "let mut" else "let"
      emit s!"{keyword} {lean} : {← leanOf ty} := {value.text}"
      modify fun s => {s with lastLet := true}
  | "ReturnStmt" =>
    if let some out := (← get).out then
      let some value := node.children[0]? | fail node "return without a status"
      let code ← topExpr value
      unless code.ty == .status do fail value "lf_status return other than an lf_status value"
      emit s!"return ({code.text}, {out.lean})"
    else
      match node.children[0]? with
      | none => emit "return ()"
      | some value =>
        let .value ty boundary := (← get).result | fail node "return in a status function"
        let code ← castCode value (← expr value) ty
        emit s!"return {← boundaryOut code.text boundary ty}"
  | "IfStmt" =>
    let c ← condition node (← topExpr (← child node 0))
    emit s!"if {c} then"
    body (← child node 1)
    if let some other := node.children[2]? then
      emit "else"
      body other
  | "WhileStmt" =>
    let cond ← child node 0
    loop (do emit s!"unless {← condition cond (← topExpr cond)} do break") (← child node 1)
  | "DoStmt" =>
    let cond ← child node 1
    let first ← fresh "first"
    emit s!"let mut {first} := _root_.Bool.true"
    loop (do
      emit s!"if {first} then"
      indented (emit s!"{first} := _root_.Bool.false")
      emit "else"
      indented (emit s!"unless {← condition cond (← topExpr cond)} do break")) (← child node 0)
  | "ForStmt" =>
    let parts := node.children
    unless parts.size == 5 do fail node "malformed for statement"
    if parts[1]!.kind != "" then fail parts[1]! "declaration in a for condition"
    if parts[0]!.kind != "" then stmt parts[0]!
    let inc := parts[3]!
    let first ← if inc.kind != "" then
        let first ← fresh "first"
        emit s!"let mut {first} := _root_.Bool.true"
        pure (some first)
      else pure none
    loop (do
      if let some first := first then
        emit s!"if {first} then"
        indented (emit s!"{first} := _root_.Bool.false")
        emit "else"
        indented (stmt inc)
      if parts[2]!.kind != "" then
        let cond := parts[2]!
        emit s!"unless {← condition cond (← topExpr cond)} do break") parts[4]!
  | "SwitchStmt" => switch node
  | "BreakStmt" =>
    match (← get).contexts with
    | .loop :: _ => emit "break"
    | _ => fail node "break inside a switch case before its end"
  | "ContinueStmt" =>
    unless (← get).contexts.contains .loop do fail node "continue outside a loop"
    emit "continue"
  | "GotoStmt" => fail node "goto"
  | "LabelStmt" => fail node "label"
  | "BinaryOperator" =>
    unless node.string "opcode" == "=" do fail node s!"unsupported statement '{node.string "opcode"}'"
    let lhs ← child node 0
    let rhs ← child node 1
    if ← assignOut lhs rhs then return
    let (var, _) ← target lhs
    let value ← castCode rhs (← topExpr rhs) var.ty
    emit s!"{var.lean} := {value.text}"
  | "CompoundAssignOperator" =>
    let (var, _) ← target (← child node 0)
    let opTy ← resolve node (((node.get? "computeLHSType").getD .null).getObjValAs? String "qualType"
      |>.toOption.getD "")
    let op := (node.string "opcode").dropEnd 1 |>.toString
    let rhs ← expr (← child node 1)
    update node var opTy op rhs
  | "UnaryOperator" =>
    let op := node.string "opcode"
    unless op == "++" || op == "--" do fail node s!"unsupported statement '{op}'"
    let (var, _) ← target (← child node 0)
    let opTy := promoted var.ty
    let one ← match opTy with
      | .int lean .. => pure s!"(1 : {lean})"
      | .double => pure "(1.0 : Float)"
      | _ => fail node s!"'{op}' on a non-arithmetic variable"
    update node var opTy (if op == "++" then "+" else "-") {text := one, ty := opTy}
  | "CallExpr" =>
    let code ← topExpr node
    if code.lifts then emit s!"let _ := {code.text}"
  | "ParenExpr" => stmt (← child node 0)
  | kind => fail node s!"unsupported statement {kind}"

private partial def switch (node : Node) : M Unit := do
  let scrutinee ← expr (← child node 0)
  let .int .. := scrutinee.ty | fail node "switch on a non-integer value"
  let name ← fresh "switch"
  emit s!"let {name} := {scrutinee.text}"
  let bodyNode ← child node 1
  let items := if bodyNode.kind == "CompoundStmt" then bodyNode.children else #[bodyNode]
  let mut groups : Array (Array (Option Node) × Array Node) := #[]
  for item in items do
    let mut labels := #[]
    let mut current := item
    while current.kind == "CaseStmt" || current.kind == "DefaultStmt" do
      if current.kind == "CaseStmt" then
        if current.children.size != 2 then fail current "case range"
        labels := labels.push (some (← child current 0))
        current ← child current 1
      else
        labels := labels.push none
        current ← child current 0
    if labels.isEmpty then
      let some (labels', stmts) := groups.back? | fail item "statement before the first case"
      groups := groups.pop.push (labels', stmts.push current)
    else
      if let some (_, stmts) := groups.back? then
        unless stmts.back?.any (fun s => ["BreakStmt", "ReturnStmt", "ContinueStmt"].contains s.kind) do
          fail item "switch fallthrough"
      groups := groups.push (labels, #[current])
  let defaults := groups.filter (·.1.any Option.isNone)
  let cases := groups.filter (·.1.all Option.isSome)
  modify fun s => {s with contexts := .switch :: s.contexts}
  let emitGroup (stmts : Array Node) : M Unit := indented do
    let stmts := if stmts.back?.any (·.kind == "BreakStmt") then stmts.pop else stmts
    block stmts
  let mut first := true
  for (labels, stmts) in cases do
    let mut tests := #[]
    for label in labels do
      let some label := label | continue
      let value ← labelValue label
      tests := tests.push s!"{name} = ({value} : {← leanOf scrutinee.ty})"
    emit s!"{if first then "if" else "else if"} {" ∨ ".intercalate tests.toList} then"
    emitGroup stmts
    first := false
  if let some (_, stmts) := defaults[0]? then
    if first then
      emit "do"
      emitGroup stmts
    else
      emit "else"
      emitGroup stmts
  modify fun s => {s with contexts := s.contexts.tail}

end

private def assignedIds (node : Node) : Std.HashSet String :=
  node.walk.foldl (init := {}) fun ids n =>
    let targetNode := match n.kind with
      | "BinaryOperator" => if n.string "opcode" == "=" then n.children[0]? else none
      | "CompoundAssignOperator" => n.children[0]?
      | "UnaryOperator" =>
        if ["++", "--", "&"].contains (n.string "opcode") then n.children[0]? else none
      | _ => none
    match targetNode.bind (referenced ∘ stripCasts) with
    | some (id, _, _) => ids.insert id
    | none => ids

private def functionType (node : Node) : String × String :=
  let split := fun (ty : String) => ((ty.splitOn "(")[0]!).trimAscii.toString
  (split node.typeName, split (node.typeName "desugaredQualType"))

private def pointee? (qual : String) : Option (String × Bool) :=
  let pointer := strip qual
  let isRestrict := pointer.endsWith "*restrict"
  let pointer := if isRestrict then (pointer.dropEnd 8).toString else pointer
  if pointer.endsWith "*" then some ((pointer.dropEnd 1).trimAscii.toString, isRestrict) else none

private def sourceOffset (node : Node) (key : String) : Option Nat := do
  let range ← node.get? "range"
  ((← (range.getObjVal? key).toOption).getObjValAs? Nat "offset").toOption

/-- Whether the parameter can have the form `xs[static <length>]`, which clang's AST does not keep: the file has the
    form, and the parameter comes from a macro or ends after its name. -/
private def staticArray (flags : Flags) (param : Node) : Bool :=
  flags.staticArrays && match sourceOffset param "end", (param.get? "loc").bind fun loc =>
      (loc.getObjValAs? Nat "offset").toOption with
    | some last, some name => last != name
    | _, _ => true

private def paramAttributes : List String :=
  ["AnnotateAttr", "UnusedAttr", "DeprecatedAttr", "NonNullAttr", "NoEscapeAttr"]

private def signature (node : Node) : M Signature := do
  if (node.get? "variadic") == some (.bool true) then fail node "variadic function"
  if node.typeName.contains "(*" then fail node "function pointer type"
  let params := node.children.filter (·.kind == "ParmVarDecl")
  let env ← read
  let (resultQual, resultDesugared) := functionType node
  let isStatus := env.isStatus resultQual
  let mut result : Result := .value .unit "Unit"
  unless isStatus do
    let some ty := env.resolve resultQual resultDesugared
      | unsupported node "result type" resultQual
    result := .value ty (if ty == .unit then "Unit" else boundaryOf env resultQual ty)
  let mut out : Array Param := #[]
  for (param, index) in params.zipIdx do
    let pname := param.string "name"
    if pname.isEmpty then fail param "unnamed parameter"
    if let some attr := unknownAttribute param paramAttributes then fail attr (attributeProblem attr pname)
    let expanded := env.expand param.typeName
    let qual := (expanded.find? (pointee? · |>.isSome)).getD param.typeName
    let lean ← localName pname
    let id := param.string "id"
    if let some (pointee, _) := pointee? qual then
      let arrays := annotations param "array"
      if let some #[length] := arrays[0]? then
        unless qual.trimAscii.startsWith "const " do fail param s!"LF_ARRAY parameter '{pname}' must point to const"
        if staticArray (← read).flags param then fail param s!"LF_ARRAY parameter '{pname}' with a static length"
        let some elem := (← read).resolve pointee | unsupported param "element type" pointee
        if elem == .unit then fail param s!"unsupported element type '{pointee}'"
        let boundary := boundaryOf (← read) pointee elem
        out := out.push {name := pname, id, lean, ty := elem, boundary, kind := .array elem boundary length, cType := env.cType pointee}
      else if isStatus && index + 1 == params.size && !pointee.startsWith "const " then
        let some ty := (← read).resolve pointee | unsupported param "out type" pointee
        if ty == .unit then fail param s!"unsupported out type '{pointee}'"
        let boundary := boundaryOf (← read) pointee ty
        result := .status ty boundary
        out := out.push {name := pname, id, lean, ty, boundary, kind := .out, cType := env.cType pointee}
      else fail param s!"pointer parameter '{pname}'"
    else
      let ty ← resolve param qual (param.typeName "desugaredQualType")
      let boundary := boundaryOf (← read) qual ty
      out := out.push {name := pname, id, lean, ty, boundary, kind := .value, cType := env.cType qual}
  let restricted := params.filter (fun p => (env.expand p.typeName).any fun type => (pointee? type).any (·.2)) |>.map (·.string "name")
  match out.find? fun p => match p.kind with | .out => true | _ => false with
  | none => if isStatus then fail node "lf_status result without an out parameter"
  | some o =>
    for p in out do
      if let .array elem _ _ := p.kind then
        if (← read).mayOverlap o.ty elem && !restricted.contains p.name && !restricted.contains o.name then
          fail node s!"out parameter '{o.name}' of type '{o.cType} *' may point into LF_ARRAY parameter '{p.name}' of element type '{p.cType}'; declare one of them restrict"
  let mut params := out
  for p in out do
    if let .array _ _ length := p.kind then
      let some i := params.findIdx? (·.name == length)
        | fail node s!"LF_ARRAY({length}) names no parameter"
      let .value := params[i]!.kind | fail node s!"LF_ARRAY({length}) names a non-integer parameter"
      let .int .. := params[i]!.ty | fail node s!"LF_ARRAY({length}) names a non-integer parameter"
      params := params.set! i {params[i]! with kind := .length p.lean}
  return {params, result, resultType := env.cType resultQual}

private def translateFunction (node : Node) : M Function := do
  let name := node.string "name"
  let some bodyNode := node.children.find? (·.kind == "CompoundStmt") | fail node "function without a body"
  modify fun s => {s with assigned := assignedIds bodyNode}
  let {params, result, resultType := resultCType} ← signature node
  for p in params do
    match p.kind with
    | .array elem boundary _ =>
      modify fun s => {s with locals := s.locals.insert p.id {lean := p.lean, ty := elem, array := some (elem, boundary)}}
    | .length array =>
      modify fun s => {s with locals := s.locals.insert p.id {lean := p.lean, ty := p.ty, length := some array}}
      let keyword := if (← get).assigned.contains p.id then "let mut" else "let"
      emit s!"{keyword} {p.lean} : {← leanOf p.ty} := _root_.C.IntType.ofInt (_root_.Int.ofNat {array}.size)"
    | .out =>
      let var : Local := {lean := p.lean, ty := p.ty}
      modify fun s => {s with locals := s.locals.insert p.id var, out := some var}
      emit s!"let mut {p.lean} : Option {p.boundary} := _root_.Option.none"
    | .value =>
      modify fun s => {s with locals := s.locals.insert p.id {lean := p.lean, ty := p.ty}}
      if p.boundary != (← leanOf p.ty) then
        let keyword := if (← get).assigned.contains p.id then "let mut" else "let"
        emit s!"{keyword} {p.lean} : {← leanOf p.ty} := _root_.C.Cast.cast {p.lean}"
      else if (← get).assigned.contains p.id then
        emit s!"let mut {p.lean} := {p.lean}"
  let returnsValue := match result with | .value .unit _ => false | _ => true
  modify fun s => {s with result}
  block bodyNode.children
  unless alwaysReturns bodyNode do
    if returnsValue then
      modify fun s => {s with fallible := true}
      emit "_root_.MonadExcept.throw _root_.C.Exc.missingReturn"
    else emit "_root_.Pure.pure ()"
  let st ← get
  let binders := params.filterMap fun p =>
    match p.kind with
    | .value => some s!"({p.lean} : {p.boundary})"
    | .array _ boundary _ => some s!"({p.lean} : Array {boundary})"
    | _ => none
  let resultType ← match result with
    | .value ty boundary => pure (if ty == .unit then "Unit" else boundary)
    | .status _ boundary => pure s!"_root_.C.Status × Option {boundary}"
  let lean := leanIdent name
  let header := s!"def {lean}{String.join (binders.toList.map (" " ++ ·))} : "
  let source := if st.fallible then s!"{header}_root_.C.M ({resultType}) := do\n"
    else s!"{header}{resultType} := _root_.Id.run do\n"
  let resultValue := match result with
    | .value ty boundary => Result.value ty boundary
    | .status ty boundary => Result.status ty boundary
  let source := source ++ "\n".intercalate st.lines.toList ++ "\n"
  return {name := name, lean := lean, params := params, result := resultValue, fallible := st.fallible, source := source, resultType := resultCType}

def callees (node : Node) : Array String :=
  (node.walk.filterMap fun n => do
    guard (n.kind == "CallExpr")
    let callee := stripCasts (← n.children[0]?)
    let (_, kind, name) ← referenced callee
    guard (kind == "FunctionDecl")
    return name).toList.eraseDups.toArray

structure Output where
  functions : Array Function
  unextracted : Array (String × Problem)
  signatures : Std.HashMap String Signature := {}

private partial def visit (byName : Std.HashMap String Node) (name : String) (path : List String) :
    StateM (Array String × Std.HashSet String × Std.HashSet String) Unit := do
  let (_, done, _) ← get
  if done.contains name then return
  if path.contains name then
    let cycle := name :: path.takeWhile (· != name)
    modify fun (order, done, recursive) => (order, done, cycle.foldl (·.insert ·) recursive)
    return
  let some node := byName[name]? | return
  for callee in callees node do
    if byName.contains callee then visit byName callee (name :: path)
  modify fun (order, done, recursive) =>
    if done.contains name then (order, done, recursive) else (order.push name, done.insert name, recursive)

def usesDouble (node : Node) : Bool :=
  node.walk.any fun n => (n.typeName.splitOn "double").length > 1 ||
    ((n.typeName "desugaredQualType").splitOn "double").length > 1

private def functionAttributes : List String :=
  ["AlignedAttr", "AlwaysInlineAttr", "AnnotateAttr", "AvailabilityAttr", "CFICanonicalJumpTableAttr", "ColdAttr", "ConstAttr",
    "ConstructorAttr", "DeprecatedAttr", "DestructorAttr", "DisableTailCallsAttr", "FlattenAttr", "HotAttr", "LeafAttr",
    "MinSizeAttr", "NoDebugAttr", "NoDuplicateAttr", "NoInlineAttr", "NoInstrumentFunctionAttr", "NoMergeAttr",
    "NoProfileFunctionAttr", "NoSanitizeAttr", "NoSplitStackAttr", "NoStackProtectorAttr", "NoThrowAttr", "NonNullAttr",
    "OptimizeNoneAttr", "PureAttr", "RetainAttr", "SectionAttr", "SpeculativeLoadHardeningAttr", "UnusedAttr", "UsedAttr",
    "VisibilityAttr", "WarnUnusedResultAttr", "XRayInstrumentAttr"]

private def targetAttributes : List String :=
  ["TargetAttr", "TargetClonesAttr"]

/-- Functions of arithmetic types that GCC replaces by its own, in addition to those that clang marks with `BuiltinAttr`. -/
private def gccBuiltins : List String :=
  ["acospi", "asinpi", "atan2pi", "atanpi", "cospi", "drem", "exp10", "feclearexcept", "feraiseexcept", "fesetround",
    "fetestexcept", "ffs", "ffsimax", "ffsl", "ffsll", "finite", "gamma", "imaxabs", "isascii", "isinf", "isnan",
    "iswalnum", "iswalpha", "iswblank", "iswcntrl", "iswdigit", "iswgraph", "iswlower", "iswprint", "iswpunct",
    "iswspace", "iswupper", "iswxdigit", "j0", "j1", "jn", "pow10", "putchar", "putchar_unlocked", "roundeven",
    "scalb", "signbit", "significand", "sinpi", "tanpi", "toascii", "towlower", "towupper", "uabs", "ulabs", "ullabs",
    "umaxabs", "y0", "y1", "yn"]

/-- Why a call of the function `node` with the declarations `decls` may run other code than its body, or another code
    than the one that clang's AST describes. -/
private def definitionProblem (flags : Flags) (decls : Array Node) (node : Node) : Option Problem := Id.run do
  let name := node.string "name"
  let at' (node : Node) (reason : String) : Option Problem := some {location := node.location, reason}
  let known := functionAttributes ++ if usesDouble node then [] else targetAttributes
  let isStatic := decls.any (·.string "storageClass" == "static")
  if (node.typeName.splitOn "__attribute__").length > 1 then
    return at' node s!"function type '{node.typeName}'"
  if flags.builtins && !isStatic &&
      (gccBuiltins.contains name || decls.any fun d => d.children.any (·.kind == "BuiltinAttr")) then
    return at' node s!"the compiler may replace '{name}' by its function of the same name"
  for decl in decls do
    if let some attr := unknownAttribute decl ("BuiltinAttr" :: known) then
      return at' node (attributeProblem attr name)
  let isInline (d : Node) := (d.get? "inline") == some (.bool true)
  let isExtern (d : Node) := d.string "storageClass" == "extern"
  let onlyInline := if flags.gnuInline then decls.any fun d => isInline d && isExtern d
    else decls.all fun d => isInline d && !isExtern d
  if onlyInline && !isStatic then return at' node "inline definition, which a call need not use"
  return none

def translate (root : Node) (file : FilePath) (directory : FilePath) (flags : Flags := {}) : Output := Id.run do
  let mut env := readRecords root flags
  let defs := root.children.filter fun n =>
    n.kind == "FunctionDecl" && n.children.any (·.kind == "CompoundStmt") &&
      absolute directory n.location.file == file
  let byName : Std.HashMap String Node := defs.foldl (init := {}) fun m n => m.insert (n.string "name") n
  env := {env with defined := byName.fold (init := {}) fun s k _ => s.insert k}
  let ((), (order, _, recursive)) := (defs.forM fun n => visit byName (n.string "name") []).run (#[], {}, {})
  let mut functions := #[]
  let mut unextracted := #[]
  for name in order do
    let some node := byName[name]? | continue
    if let some reason := flags.target then
      unextracted := unextracted.push (name, {location := node.location, reason})
      continue
    if let some reason := flags.float.filter fun _ => usesDouble node then
      unextracted := unextracted.push (name, {location := node.location, reason})
      continue
    let decls := root.children.filter fun n => n.kind == "FunctionDecl" && n.string "name" == name
    if let some problem := definitionProblem flags decls node then
      unextracted := unextracted.push (name, problem)
      continue
    if recursive.contains name then
      unextracted := unextracted.push (name, {location := node.location, reason := "recursion"})
      continue
    match (translateFunction node).run {} |>.run env with
    | .ok (fn, _) =>
      functions := functions.push fn
      env := {env with functions := env.functions.insert name fn}
    | .error problem => unextracted := unextracted.push (name, problem)
  let signatures := defs.foldl (init := {}) fun m node =>
    match (signature node).run {} |>.run env with
    | .ok (s, _) => m.insert (node.string "name") s
    | .error _ => m
  let rank : Std.HashMap String Nat := defs.zipIdx.foldl (init := {}) fun m (n, i) => m.insert (n.string "name") i
  return {functions, signatures, unextracted := unextracted.qsort fun a b => rank[a.1]?.getD 0 < rank[b.1]?.getD 0}

def emitModule (block : String) (imports : Array String) (functions : Array Function) : String :=
  let ns := s!"LeanCModel.{leanIdent block}"
  String.join ((#["LeanCLib.C"] ++ imports).toList.map (s!"import {·}\n")) ++
    s!"\nnamespace {ns}\n\n" ++ String.join (functions.toList.map (·.source ++ "\n")) ++ s!"end {ns}\n"

end LeanC.Verify
