import LeanCpp.Clang

/-! Translates free functions of C++20 to definitions over `LeanCppLib.Cpp`. -/

open Lean System
open LeanCpp.Clang

namespace LeanCpp.Verify

/-- Part of each function hash. Raise it when the translation of an unchanged function changes. -/
def translatorVersion : String := "2"

/-- The iterations after which a loop of a model ends in `Cpp.Exc.fuelExhausted`. -/
def loopFuel : Nat := 100000

structure Position where
  file : FilePath := ""
  line : Nat := 0
  column : Nat := 0
  deriving Inhabited, BEq

structure Problem where
  position : Position
  reason : String
  deriving Inhabited, BEq

/-- The type of a value in the model. An enumeration has its underlying type. -/
inductive Ty where
  | int (lean : String) (signed : Bool) (width : Nat)
  | bool
  | optional (payload : Ty)
  deriving BEq, Inhabited

def Ty.lean : Ty → String
  | .int lean _ _ => lean
  | .bool => "Bool"
  | .optional t => s!"(_root_.Option {t.lean})"

def Ty.wrap : Ty → Int → Int
  | .int _ true width, value => value.bmod (2 ^ width)
  | .int _ false width, value => value.emod (2 ^ width)
  | .optional _, value => value
  | .bool, value => if value == 0 then 0 else 1

def Ty.literal (ty : Ty) (value : Int) : String :=
  match ty with
  | .bool => if value == 0 then "_root_.Bool.false" else "_root_.Bool.true"
  | .optional _ => "_root_.Option.none"
  | .int lean .. => s!"({value} : {lean})"

structure Param where
  name : String
  id : String
  lean : String
  ty : Ty
  /-- The Lean type of the parameter of the model: `USize` for `std::size_t` and `ISize` for `std::ptrdiff_t`. -/
  boundary : String
  /-- The type as the source writes it. -/
  type : String
  deriving Inhabited

structure Function where
  /-- The qualified name, such as `shop::total`. -/
  id : String
  /-- The name of the model, such as `LeanCppModel.«shop».«total»`. -/
  lean : String
  params : Array Param
  result : Ty
  resultBoundary : String
  resultType : String
  fallible : Bool
  /-- The Lean definition. -/
  source : String
  hash : String := ""
  position : Position
  /-- The functions that the body calls. -/
  dependencies : Array String := #[]
  /-- The uses of `LEANFRAN_MODEL`, none for a function that only other models call. -/
  marks : Array Lex.Call := #[]
  deriving Inhabited

/-- The type of a parameter or a result as another source file writes it. -/
structure HostType where
  /-- Such as `std::int32_t` or `Mode`, in the namespace of the function. -/
  written : String
  /-- The same type in the global namespace, such as `::std::int32_t` or `::shop::Mode`. -/
  global : String
  /-- The namespaces, the name and the written underlying type of an enumeration. -/
  enum? : Option (Array Lex.Component × String × String) := none
  deriving Inhabited

/-- What a call from another source file needs. -/
structure Signature where
  params : Array (String × HostType)
  result : HostType
  noexcept : Bool
  /-- Whether each declaration has external linkage and is neither `inline` nor `constexpr`. -/
  separate : Bool
  /-- The first header of the project that declares the function. -/
  header? : Option FilePath
  deriving Inhabited

/-- A function with `LEANFRAN_MODEL`, also one that the translation rejects. -/
structure Marked where
  id : String
  path : Array Lex.Component := #[]
  name : String := ""
  position : Position
  /-- The uses of the macro, with their files. -/
  marks : Array (FilePath × Lex.Call)
  /-- The signature, or why another source file cannot call the function. -/
  signature : Except String Signature
  deriving Inhabited

structure Output where
  /-- The functions, each after those that it calls. -/
  functions : Array Function := #[]
  unextracted : Array (String × Problem) := #[]
  marked : Array Marked := #[]
  /-- The files of the project in the translation unit. -/
  files : Array FilePath := #[]
  deriving Inhabited

/-! ## The declarations of a namespace -/

structure Scanned where
  path : FilePath
  file : Lex.File
  deriving Inhabited

structure Enum where
  name : String
  path : Array Lex.Component := #[]
  underlying : Ty
  type : String
  enumerators : Array (String × Int)
  node : Node
  deriving Inhabited

structure Constant where
  name : String
  node : Node
  deriving Inhabited

/-- A function with all of its declarations. -/
structure Entity where
  path : Array Lex.Component
  name : String
  mangled : String
  declarations : Array Node
  deriving Inhabited

private def qualified (path : Array Lex.Component) (name : String) : String :=
  "::".intercalate ((path.toList.map fun c => if c.anonymous then "(anonymous namespace)" else c.name) ++ [name])

def Entity.id (e : Entity) : String := qualified e.path e.name

def Entity.definition? (e : Entity) : Option Node :=
  e.declarations.find? fun d => d.children.any (·.kind == "CompoundStmt")

structure Env where
  root : FilePath := ""
  /-- The outermost namespace. -/
  ns : String := ""
  /-- The scan of each file, by its name in the output of clang. -/
  files : Std.HashMap String Scanned := {}
  /-- All scans of the project. -/
  project : Array Scanned := #[]
  /-- The files of the project in the translation unit. -/
  unit : Array FilePath := #[]
  enums : Std.HashMap String Enum := {}
  /-- The names of clang that two enumerations have, in different inline namespaces. -/
  ambiguous : Std.HashSet String := {}
  /-- The value and the enumeration of each enumerator, by the identifier of its declaration. -/
  enumerators : Std.HashMap String (Int × String) := {}
  constants : Std.HashMap String Constant := {}
  entities : Std.HashMap String Entity := {}
  /-- The mangled names, in the order of the first declarations. -/
  order : Array String := #[]
  /-- The mangled name of the function of each declaration. -/
  mangled : Std.HashMap String String := {}
  /-- The qualified names of the declarations that are not functions, and their kinds. -/
  others : Array (String × Node) := #[]
  functions : Std.HashMap String Function := {}
  failed : Std.HashMap String Problem := {}
  recursive : Std.HashSet String := {}
  deriving Inhabited

private def Env.scanned? (env : Env) (location : Location) : Option Scanned := env.files[location.file]?

private def positionIn (s : Scanned) (offset : Nat) : Position :=
  let {line, column} := s.file.source.position offset
  {file := s.path, line, column}

def Env.position (env : Env) (location : Location) : Position :=
  match env.scanned? location with
  | some s => positionIn s (s.file.source.ofByte location.offset)
  | none => {file := location.file, line := 1, column := 1}

private def Env.display (env : Env) (p : Position) : String :=
  s!"{(Leanfran.Embed.relativeTo env.root p.file).getD p.file.toString}:{p.line}:{p.column}"

private def intTy (signed : Bool) (width : Nat) : Ty :=
  .int (if signed then s!"Int{width}" else s!"UInt{width}") signed width

/-- The types that a declaration may write, with their canonical types. -/
private def writtenTypes : List (String × Ty × List String) :=
  [("bool", .bool, ["bool"]),
    ("int8_t", intTy true 8, ["signed char"]), ("uint8_t", intTy false 8, ["unsigned char"]),
    ("int16_t", intTy true 16, ["short"]), ("uint16_t", intTy false 16, ["unsigned short"]),
    ("int32_t", intTy true 32, ["int"]), ("uint32_t", intTy false 32, ["unsigned int"]),
    ("int64_t", intTy true 64, ["long", "long long"]), ("uint64_t", intTy false 64, ["unsigned long", "unsigned long long"]),
    ("size_t", intTy false 64, ["unsigned long", "unsigned long long"]),
    ("ptrdiff_t", intTy true 64, ["long", "long long"])]

private def canonicalTypes : List (String × Ty) :=
  [("bool", .bool), ("signed char", intTy true 8), ("unsigned char", intTy false 8), ("short", intTy true 16),
    ("unsigned short", intTy false 16), ("int", intTy true 32), ("unsigned int", intTy false 32), ("long", intTy true 64),
    ("unsigned long", intTy false 64), ("long long", intTy true 64), ("unsigned long long", intTy false 64)]

private def strip (type : String) : String :=
  let type := type.trimAscii.toString
  if type.startsWith "const " then (type.drop 6).trimAscii.toString else type

private def unqualified (type : String) : String := (type.splitOn "::").getLast!

private structure Written where
  ty : Ty
  boundary : String
  enum? : Option String := none
  deriving Inhabited

private def optionalArg? (type : String) : Option String := do
  let type := (strip type).dropPrefix "::" |>.toString
  guard (type.startsWith "std::optional<" && type.endsWith ">")
  return ((type.drop 14).dropEnd 1).toString

/-- The meaning of a type that a declaration writes (R4), whose canonical type is `canonical`. -/
private def Env.written (env : Env) (type canonical : String) : Option Written := do
  let type := strip type
  let canonical := strip canonical
  let bare := if type.startsWith "::" then (type.drop 2).toString else type
  let name := if bare.startsWith "std::" then (bare.drop 5).toString else bare
  if let some inner := optionalArg? bare then
    let base ← optionalArg? canonical
    let name := (inner.dropPrefix "std::").toString
    let (payload, expected) ← writtenTypes.lookup name
    guard (expected.contains base && name != "size_t" && name != "ptrdiff_t")
    let ty := Ty.optional payload
    return {ty, boundary := ty.lean}
  if let some (ty, expected) := writtenTypes.lookup name then
    guard (expected.contains canonical && !(name == "bool" && bare != "bool"))
    return {ty, boundary := if name == "size_t" then "USize" else if name == "ptrdiff_t" then "ISize" else ty.lean}
  let enum ← env.enums[canonical]?
  guard (unqualified type == unqualified canonical)
  return {ty := enum.underlying, boundary := enum.underlying.lean, enum? := some canonical}

/-! ## The state of a translation -/

structure Code where
  text : String
  ty : Ty
  /-- Whether the text has an operation that can fail. -/
  lifts : Bool := false
  /-- The `Bool` that the value is a conversion of. -/
  bool : Option String := none
  prop : Option String := none
  literal : Option Int := none
  presence : Option (String × Bool) := none
  deriving Inhabited

private structure Local where
  lean : String
  ty : Ty
  deriving Inhabited

private structure State where
  lines : Array String := #[]
  depth : Nat := 1
  /-- The number of the expressions around the current one. -/
  nesting : Nat := 0
  present : Array String := #[]
  requires : Bool := false
  fallible : Bool := false
  locals : Std.HashMap String Local := {}
  names : Std.HashSet String := {}
  counter : Nat := 0
  /-- The variables that the body changes. -/
  changed : Std.HashSet String := {}
  lastLet : Bool := false
  enums : Array String := #[]
  constants : Array (String × String × Int) := #[]
  calls : Array String := #[]
  result : Written := default

private abbrev M := StateT State (ReaderT Env (Except Problem))

/-- The most expressions in each other. It is the limit of clang for brackets. -/
private def maxNesting : Nat := 256

private def fail (node : Node) (reason : String) : M α := do
  throw {position := (← read).position node.location, reason}

private def emit (line : String) : M Unit :=
  modify fun s => {s with
    lines := s.lines.push (String.ofList (List.replicate (2 * s.depth) ' ') ++ line), lastLet := false}

private def withPresence (test : Code) (branch : Bool) (body : M α) : M α := do
  let saved := (← get).present
  if let some (name, positive) := test.presence then
    if branch == positive then modify fun s => {s with present := saved.push name}
  let result ← body
  modify fun s => {s with present := saved}
  return result

private def indented (body : M α) : M α := do
  modify fun s => {s with depth := s.depth + 1}
  let result ← body
  modify fun s => {s with depth := s.depth - 1}
  return result

private def leanIdent (name : String) : String := s!"«{name}»"

private def fresh (base : String) : M String := do
  modify fun s => {s with counter := s.counter + 1}
  return leanIdent s!"{base}#{(← get).counter}"

/-- The names that the translation writes and that a variable or a function with the same name would hide. -/
private def writtenNames : List String :=
  ["Bool", "Int8", "Int16", "Int32", "Int64", "ISize", "UInt8", "UInt16", "UInt32", "UInt64", "USize"]

private def localName (name : String) : M String := do
  let mut candidate := name
  let mut i := 0
  while (← get).names.contains candidate || writtenNames.contains candidate do
    i := i + 1
    candidate := s!"{name}'{i}"
  modify fun s => {s with names := s.names.insert candidate}
  return leanIdent candidate

private def lift (text : String) : M String := do
  modify fun s => {s with fallible := true}
  return s!"(← {text})"

private def child (node : Node) (i : Nat) : M Node := do
  let some c := node.children[i]? | fail node s!"malformed {node.kind}"
  return c

private def useEnum (name : String) : M Unit :=
  modify fun s => if s.enums.contains name then s else {s with enums := s.enums.push name}

private def typeReason (type place : String) : String :=
  s!"unsupported type '{type}'{place}; use bool, an integer type of <cstdint>, std::size_t, std::ptrdiff_t or an enum class with one of them as its written underlying type"

/-- `place` follows the type in the message. -/
private def resolveWritten (node : Node) (type canonical : String) (place : String := "") : M Written := do
  let some written := (← read).written type canonical
    | fail node (typeReason type place)
  if let some name := written.enum? then useEnum name
  return written

/-- The type of an expression. -/
private def typeOf (node : Node) : M Ty := do
  let canonical := strip node.canonical
  if let some base := optionalArg? canonical then
    if let some ty := canonicalTypes.lookup base then return .optional ty
  if let some ty := canonicalTypes.lookup canonical then return ty
  let some enum := (← read).enums[canonical]? | fail node s!"unsupported type '{node.type}'"
  useEnum canonical
  return enum.underlying

private partial def stripCasts (node : Node) : Node :=
  if ["ImplicitCastExpr", "ParenExpr", "ConstantExpr"].contains node.kind then
    match node.children[0]? with
    | some c => stripCasts c
    | none => node
  else node

private structure Reference where
  id : String
  kind : String
  name : String

private def reference? (node : Node) : Option Reference := do
  guard (node.kind == "DeclRefExpr")
  let decl ← node.get? "referencedDecl"
  let field := fun key => (decl.getObjValAs? String key).toOption.getD ""
  return {id := field "id", kind := field "kind", name := field "name"}

private def bounds : Ty → Int × Int
  | .optional _ => (0, 0)
  | .bool => (0, 2)
  | .int _ true width => (-(2 ^ (width - 1)), 2 ^ (width - 1))
  | .int _ false width => (0, 2 ^ width)

private def Ty.holds (ty : Ty) (value : Int) : Bool := (bounds ty).1 ≤ value && value < (bounds ty).2

/-! ## Constants -/

/-- The macros of `<cstdint>` for the limits of the integer types, with their values. -/
def limitMacros : List (String × Int) :=
  ([8, 16, 32, 64].flatMap fun width =>
    [(s!"INT{width}_MIN", -(2 ^ (width - 1))), (s!"INT{width}_MAX", 2 ^ (width - 1) - 1), (s!"UINT{width}_MAX", 2 ^ width - 1)]) ++
  [("SIZE_MAX", 2 ^ 64 - 1), ("PTRDIFF_MIN", -(2 ^ 63)), ("PTRDIFF_MAX", 2 ^ 63 - 1)]

/-- The name of the macro whose expansion holds `location`. -/
private def Env.macroAt? (env : Env) (location : Location) : Option String := do
  guard location.expansion
  let s ← env.scanned? location
  let offset := s.file.source.ofByte location.offset
  let token ← s.file.tokens[s.file.tokenIndex offset]?
  guard (token.start == offset)
  return token.text

/-- The value of an expression that is one use of a macro of `limitMacros`. -/
private def Env.limit? (env : Env) (node : Node) : Option Int := do
  guard (node.start.expansion && node.stop.expansion && node.start.file == node.stop.file &&
    node.start.offset == node.stop.offset)
  limitMacros.lookup (← env.macroAt? node.start)

private def initializer? (decl : Node) : Option Node :=
  decl.children.find? fun c => !c.kind.endsWith "Attr" && !c.kind.endsWith "Comment"

private def Env.tyOf? (env : Env) (node : Node) : Option Ty :=
  let canonical := strip node.canonical
  canonicalTypes.lookup canonical <|> env.enums[canonical]?.map (·.underlying)

/-- The value of a constant expression of integers. Clang has checked that it is one. -/
private partial def Env.constant? (env : Env) (node : Node) : Option Int := do
  if let some value := env.limit? node then return (← env.tyOf? node).wrap value
  -- R4: a cast to a type that differs between platforms has no value.
  if ["CXXStaticCastExpr", "CXXFunctionalCastExpr", "CXXScalarValueInitExpr"].contains node.kind then
    guard (env.written node.type node.canonical).isSome
  let argument := fun i => node.children[i]? >>= env.constant?
  let truth (b : Bool) : Int := if b then 1 else 0
  match node.kind with
  | "IntegerLiteral" => (node.string "value").toInt?
  | "CXXBoolLiteralExpr" => return truth (node.flag "value")
  | "ParenExpr" | "ConstantExpr" => argument 0
  | "ImplicitCastExpr" | "CXXStaticCastExpr" | "CXXFunctionalCastExpr" | "InitListExpr" =>
    if node.kind == "InitListExpr" && node.children.isEmpty then return 0
    return (← env.tyOf? node).wrap (← argument 0)
  | "CXXScalarValueInitExpr" => return 0
  | "UnaryOperator" =>
    let ty ← env.tyOf? node
    match node.string "opcode" with
    | "-" => return ty.wrap (-(← argument 0))
    | "+" => argument 0
    | "~" => return ty.wrap (-(← argument 0) - 1)
    | "!" => return truth ((← argument 0) == 0)
    | _ => none
  | "ConditionalOperator" => if (← argument 0) != 0 then argument 1 else argument 2
  | "BinaryOperator" =>
    let ty ← env.tyOf? node
    let a ← argument 0
    match node.string "opcode" with
    | "&&" => if a == 0 then return 0 else return truth ((← argument 1) != 0)
    | "||" => if a != 0 then return 1 else return truth ((← argument 1) != 0)
    | op =>
      let b ← argument 1
      match op with
      | "+" => return ty.wrap (a + b)
      | "-" => return ty.wrap (a - b)
      | "*" => return ty.wrap (a * b)
      | "/" => return a.tdiv b
      | "%" => return a.tmod b
      | "<<" => return ty.wrap (a * 2 ^ b.toNat)
      | ">>" => return a >>> b.toNat
      | "&" => return ty.wrap (Int.ofNat ((a.emod (2 ^ 64)).toNat &&& (b.emod (2 ^ 64)).toNat))
      | "|" => return ty.wrap (Int.ofNat ((a.emod (2 ^ 64)).toNat ||| (b.emod (2 ^ 64)).toNat))
      | "^" => return ty.wrap (Int.ofNat ((a.emod (2 ^ 64)).toNat ^^^ (b.emod (2 ^ 64)).toNat))
      | "==" => return truth (a == b)
      | "!=" => return truth (a != b)
      | "<" => return truth (a < b)
      | "<=" => return truth (a ≤ b)
      | ">" => return truth (a > b)
      | ">=" => return truth (a ≥ b)
      | _ => none
  | "DeclRefExpr" =>
    let ref ← reference? node
    if ref.kind == "EnumConstantDecl" then return (← env.enumerators[ref.id]?).1
    let constant ← env.constants[ref.id]?
    env.constant? (← initializer? constant.node)
  | _ => none

/-! ## Side effects -/

private def targetOf? (node : Node) : Option Node :=
  match node.kind with
  | "BinaryOperator" => if node.string "opcode" == "=" then node.children[0]? else none
  | "CompoundAssignOperator" => node.children[0]?
  | "UnaryOperator" => if ["++", "--"].contains (node.string "opcode") then node.children[0]? else none
  | _ => none

/-- The side effects on variables in `node`: the node of the effect with the variable. -/
private def writes (node : Node) : Array (Node × Reference) :=
  node.walk.filterMap fun n => do return (n, ← reference? (stripCasts (← targetOf? n)))

private partial def reads (node : Node) : Array Reference :=
  match reference? node with
  | some ref => #[ref]
  | none =>
    let children := if node.kind == "BinaryOperator" && node.string "opcode" == "=" &&
      (node.children[0]?.bind (reference? ∘ stripCasts)).isSome then node.children.extract 1 node.children.size
      else node.children
    children.flatMap reads

/-- Rejects a full expression whose side effects C++ does not order, and one with two side effects on a variable. -/
private partial def checkEffects (node : Node) : M Unit := do
  let all := writes node
  if all.isEmpty then return
  let mut seen : Std.HashSet String := {}
  for (effect, ref) in all do
    if seen.contains ref.id then fail effect s!"two side effects on '{ref.name}' in one expression"
    seen := seen.insert ref.id
  for n in node.walk do
    let unordered := match n.kind with
      | "BinaryOperator" => !["&&", "||", ",", "="].contains (n.string "opcode")
      | "CallExpr" => true
      | _ => false
    unless unordered do continue
    for (a, i) in n.children.zipIdx do
      for (_, ref) in writes a do
        for (b, j) in n.children.zipIdx do
          if i != j && (reads b).any (·.id == ref.id) then
            fail n s!"'{ref.name}' is read and changed in one expression without an order"

private def hasEffects (node : Node) : Bool := node.walk.any fun n => (targetOf? n).isSome

/-! ## Expressions -/

private def castCode (node : Node) (code : Code) (to : Ty) : M Code := do
  if code.ty == to then return code
  match code.ty, to with
  | .bool, .int .. =>
    if let some value := code.literal then return {code with text := to.literal value, ty := to}
    return {code with text := s!"(_root_.Cpp.Cast.cast {code.text} : {to.lean})", ty := to, bool := some code.text}
  | .int .., .int .. =>
    if let some value := code.literal.filter to.holds then
      return {code with text := to.literal value, ty := to, prop := none, bool := none}
    return {code with
      text := s!"(_root_.Cpp.Cast.cast {code.text} : {to.lean})", ty := to, prop := none, bool := none, literal := none}
  | .int .., .bool =>
    if let some value := code.literal then return {text := Ty.bool.literal value, ty := .bool, literal := some (Ty.bool.wrap value)}
    let text := code.bool.getD s!"(_root_.Cpp.Cast.cast {code.text} : Bool)"
    return {code with text, ty := .bool, bool := none, literal := none}
  | _, _ => fail node "unsupported conversion"

private def boolean (node : Node) (code : Code) : M String := do
  unless code.ty == .bool do fail node "condition that is not bool"
  return code.text

private def condition (node : Node) (code : Code) : M String := do
  if let some prop := code.prop then return prop
  boolean node code

private def convert (text from' to : String) : String :=
  if from' == to then text else s!"(_root_.Cpp.Cast.cast {text} : {to})"

private def truth (bool : String) (prop : Option String := none) (lifts : Bool := false) : Code :=
  {text := bool, ty := .bool, prop, lifts}

private def arithmetic (node : Node) (op : String) (ty : Ty) (a b : Code) : M Code := do
  let plain (text : String) : Code := {text, ty, lifts := a.lifts || b.lifts}
  let failing (text : String) : M Code := return {text := ← lift text, ty, lifts := true}
  let .int _ signed _ := ty | fail node s!"unsupported operand type of '{op}'"
  match op, signed with
  | "+", true => failing s!"_root_.Cpp.addS {a.text} {b.text}"
  | "-", true => failing s!"_root_.Cpp.subS {a.text} {b.text}"
  | "*", true => failing s!"_root_.Cpp.mulS {a.text} {b.text}"
  | "+", false => return plain s!"({a.text} + {b.text})"
  | "-", false => return plain s!"({a.text} - {b.text})"
  | "*", false => return plain s!"({a.text} * {b.text})"
  | "/", _ => failing s!"_root_.Cpp.div {a.text} {b.text}"
  | "%", _ => failing s!"_root_.Cpp.mod {a.text} {b.text}"
  | "<<", _ => failing s!"_root_.Cpp.shl {a.text} (_root_.Cpp.IntType.toInt {b.text})"
  | ">>", _ => failing s!"_root_.Cpp.shr {a.text} (_root_.Cpp.IntType.toInt {b.text})"
  | "&", _ => return plain s!"({a.text} &&& {b.text})"
  | "|", _ => return plain s!"({a.text} ||| {b.text})"
  | "^", _ => return plain s!"({a.text} ^^^ {b.text})"
  | _, _ => fail node s!"unsupported operator '{op}'"

private def promoted : Ty → Ty
  | .optional t => .optional t
  | .bool => intTy true 32
  | .int lean signed width => if width < 32 then intTy true 32 else .int lean signed width

private def target (node : Node) : M Local := do
  let node := stripCasts node
  let some ref := reference? node | fail node "assignment to something other than a local variable or a parameter"
  let some var := (← get).locals[ref.id]? | fail node s!"assignment to '{ref.name}', which is not a local variable or a parameter"
  return var

/-- Whether the source leaves the type of a variable to the compiler. -/
private def Env.isDeduced (env : Env) (decl : Node) : Bool := Option.getD (do
  let s ← env.scanned? decl.location
  let offset := s.file.source.ofByte
  return (s.file.tokensIn (offset decl.start.offset) (offset decl.location.offset)).any fun t =>
    t.text == "auto" || t.text == "decltype") false

private def checkDeduced (decl : Node) : M Unit := do
  if (← read).isDeduced decl then
    fail decl s!"deduced type of '{decl.string "name"}'"

private def useConstant (node : Node) (ref : Reference) (constant : Constant) : M Code := do
  let env ← read
  let decl := constant.node
  unless decl.flag "constexpr" do
    fail node s!"global variable '{ref.name}' is not constexpr"
  checkDeduced decl
  let written ← resolveWritten decl decl.type decl.canonical s!" of '{ref.name}'"
  let some value := initializer? decl >>= env.constant?
    | fail node s!"the value of constexpr variable '{ref.name}' is not an integer expression that the translation computes"
  let value := written.ty.wrap value
  modify fun s => if s.constants.any (·.1 == constant.name) then s
    else {s with constants := s.constants.push (constant.name, strip decl.type, value)}
  return {text := written.ty.literal value, ty := written.ty, literal := some value}

mutual

private partial def expr (node : Node) : M Code := do
  -- Lean stops at expressions of this depth too, but with an error that depends on its elaborator.
  let isOperation := !["ParenExpr", "ConstantExpr", "ExprWithCleanups", "ImplicitCastExpr"].contains node.kind
  if !isOperation then return ← operation node
  if (← get).nesting ≥ maxNesting then fail node "expression too deep"
  modify fun s => {s with nesting := s.nesting + 1}
  let code ← operation node
  modify fun s => {s with nesting := s.nesting - 1}
  return code

private partial def operation (node : Node) : M Code := do
  if node.kind != "ImplicitCastExpr" then
    if let some value := (← read).limit? node then
      let ty ← typeOf node
      return {text := ty.literal value, ty, literal := some value}
  match node.kind with
  | "CXXConstructExpr" | "CXXTemporaryObjectExpr" =>
    let ty ← typeOf node
    let .optional payload := ty | fail node "unsupported constructor"
    if node.children.isEmpty then return {text := ty.literal 0, ty}
    let #[arg] := node.children | fail node "unsupported optional constructor"
    if strip arg.canonical == "std::nullopt_t" then
      let source ← if arg.kind == "CXXConstructExpr" then child arg 0 else pure arg
      unless (reference? (stripCasts source)).any (fun r => r.name == "nullopt") do
        fail arg "expected std::nullopt"
      return {text := ty.literal 0, ty}
    let value ← expr arg
    if value.ty == ty then return value
    let inner ← castCode arg value payload
    return {text := s!"(_root_.Option.some {inner.text})", ty, lifts := inner.lifts}
  | "MaterializeTemporaryExpr" | "ParenExpr" | "ConstantExpr" | "ExprWithCleanups" => expr (← child node 0)
  | "ImplicitCastExpr" =>
    let inner ← expr (← child node 0)
    match node.string "castKind" with
    | "ConstructorConversion" | "UserDefinedConversion" =>
      unless (inner.ty matches .optional _) || inner.presence.isSome do fail node "unsupported conversion"
      return inner
    | "LValueToRValue" | "NoOp" => return inner
    | "IntegralCast" | "IntegralToBoolean" => castCode node inner (← typeOf node)
    | kind => fail node s!"unsupported conversion {kind}"
  | "CXXStaticCastExpr" | "CXXFunctionalCastExpr" =>
    let {ty, ..} ← resolveWritten node node.type node.canonical " of a cast"
    let inner ← expr (← child node 0)
    match node.string "castKind" with
    | "NoOp" | "IntegralCast" | "IntegralToBoolean" => castCode node inner ty
    | kind => fail node s!"unsupported conversion {kind}"
  | "CStyleCastExpr" => fail node "C-style cast; use static_cast"
  | "InitListExpr" =>
    let ty ← typeOf node
    match node.children.size with
    | 0 => return {text := ty.literal 0, ty, literal := some 0}
    | 1 => castCode node (← expr (← child node 0)) ty
    | _ => fail node "initializer list with more than one value"
  | "CXXScalarValueInitExpr" =>
    let {ty, ..} ← resolveWritten node node.type node.canonical " of a cast"
    return {text := ty.literal 0, ty, literal := some 0}
  | "IntegerLiteral" =>
    let ty ← typeOf node
    let some value := (node.string "value").toNat? | fail node s!"unsupported integer literal '{node.string "value"}'"
    return {text := ty.literal value, ty, literal := some (Int.ofNat value)}
  | "CXXBoolLiteralExpr" =>
    let value : Int := if node.flag "value" then 1 else 0
    return {text := Ty.bool.literal value, ty := .bool, literal := some value}
  | "DeclRefExpr" =>
    let some ref := reference? node | fail node "malformed reference"
    if ref.kind == "EnumConstantDecl" then
      let some (value, enum) := (← read).enumerators[ref.id]? | fail node s!"enumerator '{ref.name}' of an enum outside the project"
      let some info := (← read).enums[enum]? | fail node s!"enumerator '{ref.name}' of an unsupported enum"
      useEnum enum
      return {text := info.underlying.literal value, ty := info.underlying, literal := some value}
    if let some var := (← get).locals[ref.id]? then return {text := var.lean, ty := var.ty}
    if let some constant := (← read).constants[ref.id]? then return ← useConstant node ref constant
    fail node s!"unsupported reference to '{ref.name}'"
  | "UnaryOperator" => unary node
  | "BinaryOperator" => binary node
  | "CompoundAssignOperator" => return {(← assign node) with lifts := false}
  | "ConditionalOperator" => conditional node
  | "CallExpr" => call node
  | "FloatingLiteral" => fail node "floating-point literal"
  | "StringLiteral" => fail node "string literal"
  | "CharacterLiteral" => fail node "character literal"
  | "LambdaExpr" => fail node "lambda expression"
  | "CXXThrowExpr" => fail node "throw expression"
  | "CXXDefaultArgExpr" => fail node "default argument"
  | "CXXMemberCallExpr" =>
    let member ← child node 0
    let receiver ← child member 0
    unless (optionalArg? receiver.canonical).isSome do fail node "call to a member function"
    let value ← expr receiver
    let .optional payload := value.ty | fail node "expected std::optional"
    match member.string "name" with
    | "has_value" | "operator bool" =>
      let test := truth s!"(_root_.Option.isSome {value.text})" none value.lifts
      let ref := reference? (stripCasts receiver)
      return {test with presence := ref.map fun r => (r.id, true)}
    | "value_or" =>
      let arg ← child node 1
      let fallback ← castCode arg (← expr arg) payload
      return {text := s!"(_root_.Option.getD {value.text} {fallback.text})", ty := payload
              lifts := value.lifts || fallback.lifts}
    | _ => fail member "unsupported optional member"
  | "CXXOperatorCallExpr" =>
    if node.children.size == 2 && (reference? (stripCasts node.children[0]!)).any (fun r => r.name == "operator*") then
      let arg ← child node 1
      let some ref := reference? (stripCasts arg) | fail node "expected an optional variable"
      let value ← expr arg
      let .optional payload := value.ty | fail node "expected std::optional"
      unless (← get).requires || (← get).present.contains ref.id do
        fail node "optional dereference needs a presence guard or precondition"
      return {text := ← lift s!"_root_.Cpp.unwrap {value.text}", ty := payload, lifts := true}
    fail node (if node.walk.any (·.kind == "LambdaExpr") then "lambda expression" else "call to an overloaded operator")
  | "ArraySubscriptExpr" => fail node "array subscript"
  | "MemberExpr" => fail node "member access"
  | kind => fail node s!"unsupported expression {kind}"

/-- The variable after an assignment, a compound assignment, `++` or `--`. -/
private partial def assign (node : Node) : M Code := do
  let targetNode ← child node 0
  let var ← target targetNode
  let change (value : Code) : M Code := do
    let value ← castCode node value var.ty
    emit s!"{var.lean} := {value.text}"
    return {text := var.lean, ty := var.ty}
  let current : Code := {text := var.lean, ty := var.ty}
  match node.kind with
  | "BinaryOperator" => change (← expr (← child node 1))
  | "CompoundAssignOperator" =>
    let canonical := strip (node.canonical "computeLHSType")
    let some ty := canonicalTypes.lookup canonical | fail node s!"unsupported type '{canonical}'"
    let value ← expr (← child node 1)
    let op := ((node.string "opcode").dropEnd 1).toString
    change (← arithmetic node op ty (← castCode node current ty) value)
  | _ =>
    let ty := promoted var.ty
    let op := if node.string "opcode" == "++" then "+" else "-"
    change (← arithmetic node op ty (← castCode node current ty) {text := ty.literal 1, ty})

private partial def unary (node : Node) : M Code := do
  let op := node.string "opcode"
  let operand ← child node 0
  match op with
  | "-" =>
    let ty ← typeOf node
    let a ← expr operand
    match a.literal, ty with
    | some value, .int _ true _ =>
      if ty.holds (-value) then return {text := ty.literal (-value), ty, literal := some (-value)}
      return {text := ← lift s!"_root_.Cpp.negS {a.text}", ty, lifts := true}
    | _, .int _ true _ => return {text := ← lift s!"_root_.Cpp.negS {a.text}", ty, lifts := true}
    | _, .int .. => return {text := s!"(-{a.text})", ty, lifts := a.lifts}
    | _, .bool | _, .optional _ => fail node "unsupported operand of '-'"
  | "+" => expr operand
  | "~" =>
    let a ← expr operand
    return {text := s!"(~~~{a.text})", ty := a.ty, lifts := a.lifts}
  | "!" =>
    let a ← expr operand
    let test := truth s!"(!{← boolean node a})" (a.prop.map fun p => s!"(¬{p})") a.lifts
    return {test with presence := a.presence.map fun (id, positive) => (id, !positive)}
  | "++" | "--" =>
    if node.flag "isPostfix" then
      let var ← target operand
      let old ← fresh "old"
      emit s!"let {old} := {var.lean}"
      discard <| assign node
      return {text := old, ty := var.ty}
    assign node
  | "&" => fail node "address-of operator"
  | "*" => fail node "pointer dereference"
  | _ => fail node s!"unsupported operator '{op}'"

private partial def binary (node : Node) : M Code := do
  let op := node.string "opcode"
  if op == "=" then return ← assign node
  if op == "," then fail node "comma operator"
  if op == "&&" || op == "||" then return ← logical node (op == "&&")
  let a ← expr (← child node 0)
  let b ← expr (← child node 1)
  let lifts := a.lifts || b.lifts
  let relations := [("<", "<"), ("<=", "≤"), (">", ">"), (">=", "≥"), ("==", "="), ("!=", "≠")]
  if let some relation := relations.lookup op then
    unless a.ty == b.ty do fail node s!"operands of '{op}' have different types"
    let prop := s!"({a.text} {relation} {b.text})"
    return truth s!"(_root_.Decidable.decide {prop})" (some prop) lifts
  arithmetic node op (← typeOf node) a b

private partial def logical (node : Node) (conjunction : Bool) : M Code := do
  let left ← child node 0
  let right ← child node 1
  let a ← expr left
  let aBool ← boolean left a
  if hasEffects right then
    let result ← fresh (if conjunction then "and" else "or")
    emit s!"let mut {result} : Bool := {aBool}"
    emit s!"if {if conjunction then result else s!"(!{result})"} then"
    indented do emit s!"{result} := {← boolean right (← expr right)}"
    return truth result
  let b ← withPresence a conjunction (expr right)
  let bBool ← boolean right b
  if b.lifts then
    let function := if conjunction then "_root_.Cpp.andThen" else "_root_.Cpp.orElse"
    return truth (← lift s!"{function} {aBool} (fun () => do _root_.Pure.pure {bBool})") none true
  let prop := match a.prop, b.prop with
    | some p, some q => some (if conjunction then s!"({p} ∧ {q})" else s!"({p} ∨ {q})")
    | _, _ => none
  return truth (if conjunction then s!"({aBool} && {bBool})" else s!"({aBool} || {bBool})") prop a.lifts

private partial def conditional (node : Node) : M Code := do
  let test ← child node 0
  let c ← expr test
  let condition ← condition test c
  let ty ← typeOf node
  let yes ← child node 1
  let no ← child node 2
  if hasEffects yes || hasEffects no then
    let result ← fresh "value"
    emit s!"let mut {result} : {ty.lean} := {ty.literal 0}"
    emit s!"if {condition} then"
    indented do emit s!"{result} := {(← castCode yes (← withPresence c true (expr yes)) ty).text}"
    emit "else"
    indented do emit s!"{result} := {(← castCode no (← withPresence c false (expr no)) ty).text}"
    return {text := result, ty}
  let a ← castCode yes (← withPresence c true (expr yes)) ty
  let b ← castCode no (← withPresence c false (expr no)) ty
  if a.lifts || b.lifts then
    let text ← lift s!"(if {condition} then (do _root_.Pure.pure {a.text}) else (do _root_.Pure.pure {b.text}) : _root_.Cpp.M {ty.lean})"
    return {text, ty, lifts := true}
  return {text := s!"(if {condition} then {a.text} else {b.text})", ty, lifts := c.lifts}

private partial def call (node : Node) : M Code := do
  let callee := stripCasts (← child node 0)
  let some ref := reference? callee | fail node "indirect call"
  let env ← read
  let entity? := env.mangled[ref.id]? >>= (env.entities[·]?)
  let some entity := entity? | fail node s!"call to '{ref.name}', which is not a function of namespace {env.ns} in the project"
  let id := entity.id
  if let some problem := env.failed[entity.mangled]? then
    fail node s!"calls {id}, which is unextracted: {env.display problem.position}: {problem.reason}"
  let some function := env.functions[entity.mangled]? | fail node s!"recursion through {id}"
  unless node.children.size == function.params.size + 1 do fail node s!"malformed call to {id}"
  let mut arguments := #[]
  let mut lifts := false
  for (param, i) in function.params.zipIdx do
    let argument ← child node (i + 1)
    let code ← castCode argument (← expr argument) param.ty
    lifts := lifts || code.lifts
    arguments := arguments.push (convert code.text param.ty.lean param.boundary)
  modify fun s => if s.calls.contains id then s else {s with calls := s.calls.push id}
  let applied := " ".intercalate (s!"_root_.{function.lean}" :: arguments.toList)
  let ty := function.result
  if function.fallible then return {text := convert (← lift applied) function.resultBoundary ty.lean, ty, lifts := true}
  return {text := convert s!"({applied})" function.resultBoundary ty.lean, ty, lifts}

end

/-- A full expression. -/
private def full (node : Node) : M Code := do
  checkEffects node
  expr node

/-! ## Statements -/

private def unattributed (node : Node) : Node :=
  if node.kind == "AttributedStmt" then (node.children.find? (!·.kind.endsWith "Attr")).getD node else node

private structure SwitchArm where
  labels : Array Node := #[]
  body : Array Node := #[]
  deriving Inhabited

private def switchArms (node : Node) : Option (Array SwitchArm) := do
  let #[_, body] := node.children | none
  guard (body.kind == "CompoundStmt")
  let mut arms : Array SwitchArm := #[]
  for item in body.children do
    let mut item := item
    if item.kind == "CaseStmt" || item.kind == "DefaultStmt" then
      let mut labels := #[]
      while item.kind == "CaseStmt" || item.kind == "DefaultStmt" do
        guard (item.children.size == if item.kind == "CaseStmt" then 2 else 1)
        labels := labels.push item
        item := item.children.back!
      arms := arms.push {labels}
    let some arm := arms.back? | none
    arms := arms.pop.push {arm with body := arm.body.push item}
  return arms

/-- Whether control never reaches the statement after `node`; `leaves` says so for `break` and `continue`. -/
private partial def ends (leaves : Bool) (node : Node) : Bool :=
  let node := unattributed node
  match node.kind with
  | "ReturnStmt" => true
  | "SwitchStmt" =>
    (switchArms node).any fun arms =>
      arms.any (fun a => a.labels.any fun l => l.kind == "DefaultStmt") &&
      arms.all (fun a => a.body.any (ends false) && !a.body.any fun n => n.walk.any fun x => x.kind == "BreakStmt")
  | "BreakStmt" | "ContinueStmt" => leaves
  | "CompoundStmt" => node.children.any (ends leaves)
  | "IfStmt" => node.children.size == 3 && ends leaves node.children[1]! && ends leaves node.children[2]!
  | _ => false

private def localAttributes : List String := ["UnusedAttr", "DeprecatedAttr"]
private def statementAttributes : List String := ["LikelyAttr", "UnlikelyAttr"]

mutual

private partial def block (nodes : Array Node) : M Unit := do
  let saved := (← get).present
  let before := (← get).lines.size
  for node in nodes do
    stmt node
    if ends true node then break
  modify fun s => {s with present := saved}
  if (← get).lines.size == before || (← get).lastLet then emit "_root_.Pure.pure ()"

private partial def items (node : Node) : Array Node :=
  if node.kind == "CompoundStmt" then node.children else #[node]

private partial def loop (header : M Unit) (body : Node) : M Unit := do
  modify fun s => {s with fallible := true}
  emit s!"for _ in _root_.Cpp.loop {loopFuel} do"
  indented do
    header
    block (items (unattributed body))

private partial def exitUnless (node : Node) : M Unit := do
  emit s!"unless {← condition node (← full node)} do break"

/-- `first` in the first iteration of a loop and `later` in the others. -/
private partial def afterFirst (first : String) (later : M Unit) : M Unit := do
  emit s!"if {first} then"
  indented (emit s!"{first} := _root_.Bool.false")
  emit "else"
  indented later

private partial def declaration (decl : Node) : M Unit := do
  if decl.kind == "StaticAssertDecl" then return
  unless decl.kind == "VarDecl" do fail decl s!"unsupported declaration {decl.kind}"
  let name := decl.string "name"
  let storage := decl.string "storageClass"
  unless storage.isEmpty do fail decl s!"{storage} local variable '{name}'"
  if (decl.get? "tls").isSome then fail decl s!"thread_local variable '{name}'"
  if let some attr := decl.children.find? fun c => c.kind.endsWith "Attr" && !localAttributes.contains c.kind then
    fail attr s!"attribute '{attr.kind.dropEnd 4}' of '{name}'"
  checkDeduced decl
  let {ty, ..} ← resolveWritten decl decl.type decl.canonical s!" of '{name}'"
  let some init := initializer? decl | fail decl s!"local variable '{name}' without an initializer"
  let id := decl.id
  if let some self := init.walk.find? fun n => (reference? n).any (·.id == id) then
    fail self s!"'{name}' in its own initializer"
  let value ← castCode init (← full init) ty
  let lean ← localName name
  let changed := (← get).changed.contains id
  modify fun s => {s with locals := s.locals.insert id {lean, ty}}
  emit s!"{if changed then "let mut" else "let"} {lean} : {ty.lean} := {value.text}"
  modify fun s => {s with lastLet := true}

private partial def stmt (statement : Node) : M Unit := do
  if statement.kind == "AttributedStmt" then
    if let some attr := statement.children.find? fun c => c.kind.endsWith "Attr" && !statementAttributes.contains c.kind then
      fail attr s!"attribute '{attr.kind.dropEnd 4}'"
  let node := unattributed statement
  match node.kind with
  | "NullStmt" => pure ()
  | "CompoundStmt" =>
    emit "do"
    indented (block node.children)
  | "DeclStmt" => for decl in node.children do declaration decl
  | "ReturnStmt" =>
    let some value := node.children[0]? | fail node "return without a value"
    let {ty, boundary, ..} := (← get).result
    let code ← castCode value (← full value) ty
    emit s!"return {convert code.text ty.lean boundary}"
  | "IfStmt" =>
    if node.flag "hasInit" then fail node "if statement with an initializer"
    if node.flag "hasVar" then fail node "if statement with a declaration in its condition"
    if node.flag "isConstexpr" then fail node "if constexpr"
    if node.flag "isConsteval" then fail node "if consteval"
    let test ← child node 0
    let code ← full test
    emit s!"if {← condition test code} then"
    let yes ← child node 1
    withPresence code true (indented (block (items yes)))
    if let some other := node.children[2]? then
      emit "else"
      withPresence code false (indented (block (items other)))
    if ends true yes then
      if let some (id, false) := code.presence then modify fun s => {s with present := s.present.push id}
  | "WhileStmt" =>
    if node.flag "hasVar" then fail node "while statement with a declaration in its condition"
    loop (exitUnless (← child node 0)) (← child node 1)
  | "DoStmt" =>
    let first ← fresh "first"
    emit s!"let mut {first} := _root_.Bool.true"
    loop (afterFirst first (exitUnless (← child node 1))) (← child node 0)
  | "ForStmt" =>
    let #[init, conditionDecl, test, increment, body] := node.children | fail node "malformed for statement"
    unless conditionDecl.kind.isEmpty do fail conditionDecl "for statement with a declaration in its condition"
    unless init.kind.isEmpty do stmt init
    let header := unless test.kind.isEmpty do exitUnless test
    if increment.kind.isEmpty then loop header body
    else
      let first ← fresh "first"
      emit s!"let mut {first} := _root_.Bool.true"
      loop (do afterFirst first (block #[increment]); header) body
  | "BreakStmt" => emit "break"
  | "ContinueStmt" => emit "continue"
  | "SwitchStmt" => switchStmt node
  | "GotoStmt" | "IndirectGotoStmt" => fail node "goto statement"
  | "LabelStmt" => fail node "label"
  | "CXXTryStmt" => fail node "try statement"
  | "CXXForRangeStmt" => fail node "range-based for statement"
  | "BinaryOperator" | "CompoundAssignOperator" | "UnaryOperator" =>
    checkEffects node
    if (targetOf? node).isSome then discard <| assign node else expression node
  | "ParenExpr" => stmt (← child node 0)
  | kind =>
    if kind.endsWith "Expr" || kind.endsWith "Operator" || kind.endsWith "Literal" then expression node
    else fail node s!"unsupported statement {kind}"

private partial def switchStmt (node : Node) : M Unit := do
  let some arms := switchArms node | fail node "unsupported switch body or initializer"
  let value ← full (← child node 0)
  let name ← fresh "switch"
  emit s!"let {name} := {value.text}"
  let mut other := none
  let mut first := true
  for (arm, i) in arms.zipIdx do
    let mut body := arm.body
    if let #[group] := body then body := items group
    if body.back?.any (fun n => n.kind == "BreakStmt") then body := body.pop
    else if i + 1 < arms.size && !body.any (ends true) then
      fail arm.labels[0]! "implicit switch fallthrough"
    if let some nested := body.find? (fun n => n.walk.any fun x => x.kind == "BreakStmt") then
      fail nested "switch break must end the case"
    if arm.labels.any (fun n => n.kind == "DefaultStmt") then
      other := some body
      continue
    let mut tests := #[]
    for label in arm.labels do
      let key ← child label 0
      let code ← castCode key (← expr key) value.ty
      if code.lifts then fail key "fallible case label"
      tests := tests.push s!"({name} == {code.text})"
    emit s!"{if first then "" else "else "}if {" || ".intercalate tests.toList} then"
    indented (block body)
    first := false
  if let some body := other then
    if first then block body
    else
      emit "else"
      indented (block body)
  else if first then emit "_root_.Pure.pure ()"

/-- An expression whose value the program drops. -/
private partial def expression (node : Node) : M Unit := do
  let code ← full node
  if code.lifts then
    emit s!"let _ := {code.text}"
    modify fun s => {s with lastLet := true}

end

/-! ## Functions -/

private def tokenAt? (s : Scanned) (location : Location) : Option Lex.Token :=
  s.file.tokens[s.file.tokenIndex (s.file.source.ofByte location.offset)]?

/-- The first token of the declaration that holds the token `i`: that after the last `;`, `{`, `}` or Lean block. -/
private def declarationStart (file : Lex.File) (i : Nat) : Nat := Id.run do
  let blocks := file.calls.filter (·.name == Lex.blockMacro)
  let mut first := i
  while first > 0 do
    let previous := file.tokens[first - 1]!
    if previous.kind == .punctuator && [";", "{", "}"].contains previous.text then break
    if blocks.any fun b => b.start ≤ previous.start && previous.start < b.stop then break
    first := first - 1
  return first

/-- The offsets of a declaration in its file, with the attributes and macros before it. -/
private def extent (s : Scanned) (node : Node) : Nat × Nat :=
  let name := s.file.tokenIndex (s.file.source.ofByte node.location.offset)
  let start := (s.file.tokens[declarationStart s.file name]?.map (·.start)).getD 0
  let stop := (tokenAt? s node.stop).map (·.stop) |>.getD (s.file.source.ofByte node.stop.offset)
  (start, stop)

private def unsupportedWords : List String :=
  ["_Pragma", "__pragma", "asm", "__asm", "__asm__", "__attribute__", "__attribute", "__declspec", "__extension__"]

private def knownAttributes : List String := ["maybe_unused", "nodiscard", "deprecated", "likely", "unlikely"]

/-- The rules R1, R2 and R3 on the text of a declaration, which hold for each compiler. -/
private def textProblem (macros : Std.HashSet String) (s : Scanned) (node : Node) : Option Problem := do
  let (start, stop) := extent s node
  let at' (offset : Nat) (reason : String) : Option Problem := some {position := positionIn s offset, reason}
  if let some region := s.file.regionAt start <|> s.file.regionAt (stop - 1) then
    let opening := region.branches[0]!
    return ← at' (s.file.source.ofByte node.location.offset) s!"declaration inside #{opening.name} of line {(s.file.source.position opening.start).line}; only an include guard may enclose it"
  if let some d := s.file.directives.find? fun d => start ≤ d.start && d.start < stop then
    return ← at' d.start s!"preprocessing directive #{d.name} inside the declaration"
  let tokens := s.file.tokensIn start stop
  let marks := s.file.calls.filter (·.name == Lex.modelMacro)
  for (t, i) in tokens.zipIdx do
    if marks.any fun m => m.start ≤ t.start && t.start < m.stop then continue
    if t.kind == .identifier then
      if unsupportedWords.contains t.text then return ← at' t.start s!"unsupported '{t.text}'"
      if macros.contains t.text then return ← at' t.start (macroReason t.text)
    if t.text == "[" && (tokens[i + 1]?.any (·.text == "[")) then
      let name := tokens[i + 2]!
      if !knownAttributes.contains name.text || tokens[i + 3]?.any (·.text == "::") then
        return ← at' name.start s!"unsupported attribute '{name.text}'"
  none
where
  macroReason (name : String) : String :=
    s!"macro '{name}'; only {Lex.modelMacro} and the limits of <cstdint> may expand in a model function"

/-- R3 on the declarations of clang: a use of a macro that no file of the project defines. -/
private def expansionProblem (env : Env) (node : Node) : Option Problem :=
  node.walk.findSome? fun n => #[n.start, n.location, n.stop].findSome? fun location => do
    guard location.expansion
    let name := env.macroAt? location
    guard !(name.any fun name => name == Lex.modelMacro || (limitMacros.lookup name).isSome)
    return {position := env.position location, reason := s!"macro '{name.getD "?"}'; only {Lex.modelMacro} and the limits of <cstdint> may expand in a model function"}

private def nameTexts (path : Array Lex.Component) : Array String := path.map (·.name)
private def withoutInline (path : Array Lex.Component) : Array String := (path.filter (!·.inline)).map (·.name)

/-- Whether `d` can declare `path::name`. -/
private def declares (d : Lex.Declared) (path : Array Lex.Component) (name : String) : Bool :=
  let wanted := #[(nameTexts path).push name, (withoutInline path).push name]
  let sizes := if d.name.size == 1 then [d.scope.size] else List.range (d.scope.size + 1)
  sizes.any fun k =>
    let scope := d.scope.extract 0 k
    wanted.contains (nameTexts scope ++ d.name) || wanted.contains (withoutInline scope ++ d.name)

private def functionAttributes : List String :=
  ["AnnotateAttr", "UnusedAttr", "WarnUnusedResultAttr", "DeprecatedAttr"]

/-- The result type as the source writes it. -/
private def writtenResult (node : Node) : String :=
  let type := node.type
  if type.startsWith "auto (" then ((type.splitOn " -> ").getLast!).trimAscii.toString
  else ((type.splitOn " (")[0]!).trimAscii.toString

private def exceptionSpecification (node : Node) : String :=
  match node.type.splitOn " noexcept" with
  | _ :: rest :: _ => if rest.startsWith "(" then "noexcept" ++ ((rest.splitOn " ->")[0]!) else "noexcept"
  | _ => ""

/-- The reason of a function that another translation unit may define. -/
def undefinedReason : String := "function without a definition in the translation unit"

/-- Why a call of the function may run other code than the definition that clang shows. -/
private def entityProblem (env : Env) (macros : Std.HashSet String) (e : Entity) : Option Problem := do
  let first := e.definition?.getD e.declarations[0]!
  let at' (node : Node) (reason : String) : Option Problem := some {position := env.position node.location, reason}
  if e.path.any (·.anonymous) then return ← at' first "function in an unnamed namespace; put the function in a named namespace"
  let same := env.order.filter fun m => env.entities[m]!.id == e.id
  if same.size > 1 || env.others.any fun (name, node) => name == e.id && node.kind == "FunctionTemplateDecl" then
    return ← at' first s!"overloaded function '{e.name}'"
  let some definition := e.definition? | at' first undefinedReason
  unless e.mangled.startsWith "_Z" || e.mangled.startsWith "__Z" do return ← at' first "function with C language linkage"
  if writtenNames.contains e.name then return ← at' first s!"the name '{e.name}' hides a Lean type of the translation"
  for node in e.declarations do
    if node.flag "immediate" then return ← at' node "consteval function"
    if node.flag "variadic" then return ← at' node "variadic function"
    if let some attr := node.children.find? fun c => c.kind.endsWith "Attr" && !functionAttributes.contains c.kind then
      return ← at' node s!"attribute '{attr.kind.dropEnd 4}'"
    if node.children.any (·.kind == "TemplateArgument") then return ← at' node "function template specialization"
    let some s := env.scanned? node.location | return ← at' node "declaration outside the project"
    if let some problem := textProblem macros s node then return problem
    if let some problem := expansionProblem env node then return problem
  let some s := env.scanned? definition.location | none
  let own := e.declarations.filterMap fun node => do
    let s ← env.scanned? node.location
    return (s.path, s.file.source.ofByte node.location.offset)
  for other in env.project do
    for d in other.file.declared do
      if declares d e.path e.name && !own.contains (other.path, d.start) then
        return ← at' definition s!"another declaration of {e.id} at {env.display (positionIn other d.start)}, which clang does not read as this function"
  let (start, _) := extent s definition
  let body := s.file.source.ofByte ((definition.children.find? (·.kind == "CompoundStmt")).map (·.start.offset) |>.getD 0)
  let header := (s.file.tokensIn start body).map (·.text)
  if (header.contains "auto" && !header.contains "->") || header.contains "decltype" then
    return ← at' definition "deduced result type"
  none

private def Env.hostType? (env : Env) (type canonical : String) : Option HostType := do
  let written ← env.written type canonical
  let type := strip type
  if let some arg := optionalArg? type then
    let name := if arg == "bool" then arg else "::std::" ++ unqualified arg
    let global := s!"::std::optional<{name}>"
    return {written := global, global}
  match written.enum? with
  | some key =>
    let enum ← env.enums[key]?
    return {written := type, global := "::" ++ enum.name, enum? := some (enum.path, unqualified enum.name, enum.type)}
  | none =>
    let bare := if type.startsWith "::" then (type.drop 2).toString else type
    let name := if bare.startsWith "std::" then (bare.drop 5).toString else bare
    let global := if name == "bool" then name else "::std::" ++ name
    return {written := global, global}

def isHeader (path : FilePath) : Bool := !(["c", "cc", "cpp", "cxx", "c++", "C"].contains (path.extension.getD ""))

/-- The signature of a function whose text the rules accept. The body may have statements without a translation. -/
private def signatureOf (env : Env) (e : Entity) (problem? : Option Problem) : Except String Signature := do
  if e.path.any (·.anonymous) then throw "a function in an unnamed namespace has internal linkage"
  if let some problem := problem? then throw problem.reason
  let some definition := e.definition? | throw undefinedReason
  let isStatic := e.declarations.any (·.string "storageClass" == "static")
  let isInline := e.declarations.any fun d => d.flag "inline" || d.flag "constexpr"
  -- A source can call an inline function only with its definition.
  let header? := (if isInline then #[definition] else e.declarations).findSome? fun d => do
    let s ← env.scanned? d.location
    guard (isHeader s.path)
    return s.path
  if isStatic then throw "a static function has internal linkage"
  if isInline && header?.isNone then throw "an inline function that no header defines"
  let mut params := #[]
  for (param, i) in (definition.children.filter (·.kind == "ParmVarDecl")).zipIdx do
    let some type := env.hostType? param.type param.canonical | throw s!"unsupported type '{param.type}' of parameter {i + 1}"
    let name := param.string "name"
    params := params.push (if name.isEmpty then s!"arg{i + 1}" else name, type)
  let written := writtenResult definition
  let some returned := ((definition.walk.filter (·.kind == "ReturnStmt")).findSome? (·.children[0]?))
    | throw s!"unsupported result type '{written}'"
  let some result := env.hostType? written returned.canonical | throw s!"unsupported result type '{written}'"
  return {params, result, noexcept := ["noexcept", "noexcept(true)"].contains (exceptionSpecification definition)
          separate := !isInline, header?}

/-- The words of the definition before its body, without `LEANFRAN_MODEL`. -/
private def writtenDeclaration (env : Env) (definition : Node) : String := Option.getD (do
  let s ← env.scanned? definition.location
  let (start, _) := extent s definition
  let body ← definition.children.find? (·.kind == "CompoundStmt")
  let marks := s.file.calls.filter (·.name == Lex.modelMacro)
  let tokens := (s.file.tokensIn start (s.file.source.ofByte body.start.offset)).filter fun t =>
    !marks.any fun m => m.start ≤ t.start && t.start < m.stop
  return " ".intercalate (tokens.toList.map (·.text))) ""

private def translateFunction (e : Entity) (definition : Node) : M Function := do
  let some body := definition.children.find? (·.kind == "CompoundStmt") | fail definition "function without a body"
  modify fun s => {s with changed := (writes body).foldl (fun ids (_, ref) => ids.insert ref.id) {}}
  let mut params := #[]
  for (param, i) in (definition.children.filter (·.kind == "ParmVarDecl")).zipIdx do
    let name := param.string "name"
    if let some attr := param.children.find? fun c => c.kind.endsWith "Attr" && !localAttributes.contains c.kind then
      fail attr s!"attribute '{attr.kind.dropEnd 4}' of '{name}'"
    let place := if name.isEmpty then s!" of parameter {i + 1}" else s!" of parameter '{name}'"
    let {ty, boundary, ..} ← resolveWritten param param.type param.canonical place
    let lean ← localName (if name.isEmpty then s!"arg{i + 1}" else name)
    params := params.push {name, id := param.id, lean, ty, boundary, type := strip param.type : Param}
  let written := writtenResult definition
  let returned := body.walk.filter (·.kind == "ReturnStmt")
  let some first := returned.findSome? (·.children[0]?)
    | fail definition (if written == "void" then "the result type is void" else "no return statement confirms the result type")
  let result ← resolveWritten definition written first.canonical " of the result"
  for r in returned do
    let some value := r.children[0]? | fail r "return without a value"
    unless strip value.canonical == strip first.canonical do fail r "return statements of different types"
  modify fun s => {s with result}
  for p in params do
    modify fun s => {s with locals := s.locals.insert p.id {lean := p.lean, ty := p.ty}}
    let changed := (← get).changed.contains p.id
    if changed || p.boundary != p.ty.lean then
      emit s!"{if changed then "let mut" else "let"} {p.lean} : {p.ty.lean} := {convert p.lean p.boundary p.ty.lean}"
  block body.children
  unless ends false body do
    modify fun s => {s with fallible := true}
    emit "_root_.MonadExcept.throw _root_.Cpp.Exc.missingReturn"
  let state ← get
  let binders := String.join (params.toList.map fun p => s!" ({p.lean} : {p.boundary})")
  let names := (nameTexts e.path).push e.name
  let relative := ".".intercalate (names.toList.map leanIdent)
  let head := s!"def {relative}{binders} : "
  let source := (if state.fallible then s!"{head}_root_.Cpp.M {result.boundary} := do\n"
    else s!"{head}{result.boundary} := _root_.Id.run do\n") ++ "\n".intercalate state.lines.toList ++ "\n"
  return {id := e.id, lean := s!"LeanCppModel.{relative}", params, result := result.ty, resultBoundary := result.boundary
          resultType := strip written, fallible := state.fallible, source, dependencies := state.calls
          position := (← read).position definition.location}

/-- The enumerations and constants that the function uses, and those that their values use. -/
private def usedNodes (env : Env) (state : State) : Array Node := Id.run do
  let mut pending := state.enums.filterMap (fun name => env.enums[name]?.map (·.node)) ++
    env.constants.toArray.filterMap fun (_, c) => if state.constants.any (·.1 == c.name) then some c.node else none
  let mut found : Array Node := #[]
  while let some node := pending.back? do
    pending := pending.pop
    if found.any (·.id == node.id) then continue
    found := found.push node
    for n in node.walk do
      let some ref := reference? n | continue
      if let some constant := env.constants[ref.id]? then pending := pending.push constant.node
      if let some enum := env.enumerators[ref.id]? >>= fun (_, name) => env.enums[name]? then pending := pending.push enum.node
  return found.qsort fun a b => a.location.offset < b.location.offset

/-! ## Names whose declarations depend on a condition

Clang shows the declarations of one branch of a conditional group, and another compiler can read another branch. So a
name of a function has the meaning that clang shows only when no conditional group can declare it in a namespace that
the function can reach. The tokens of all branches decide. -/

/-- The files of the project that `#include` of the file `s` can name. -/
private def includedFiles (env : Env) (s : Scanned) (d : Lex.Directive) : Array Scanned := Option.getD (do
  guard (["include", "include_next", "import"].contains d.name)
  let token ← d.tokens[0]?
  guard (token.kind == .headerName || token.kind == .string)
  let name := ((token.text.drop 1).dropEnd 1).toString
  let own := absolute (s.path.parent.getD "/") ⟨name⟩
  if token.kind == .string then
    if let some found := env.project.find? (·.path == own) then return #[found]
  let suffix := (absolute "/" ⟨name⟩).toString
  return env.project.filter (·.path.toString.endsWith suffix)) #[]

/-- The files that `s` includes outside conditional groups, and those that they include. -/
private def alwaysIncluded (env : Env) (s : Scanned) : Array FilePath := Id.run do
  let mut pending := #[s]
  let mut found : Array FilePath := #[]
  while let some file := pending.back? do
    pending := pending.pop
    if found.contains file.path then continue
    found := found.push file.path
    for d in file.file.directives do
      if (file.file.regionAt d.start).isNone then pending := pending ++ includedFiles env file d
  return found

/-- Why the meaning of a name depends on a condition. -/
private structure Condition where
  position : Position
  reason : String
  deriving Inhabited

private structure Unstable where
  names : Std.HashMap String Condition := {}
  /-- The names of declarations in the namespace `std`. -/
  std : Std.HashMap String Condition := {}
  /-- The `using` directives with the paths of their namespaces, without inline namespaces. -/
  directives : Array (Array String × Condition) := #[]
  operator? : Option Condition := none

private def isPrefix (a b : Array String) : Bool := a.size ≤ b.size && b.extract 0 a.size == a

/-- The names of the namespaces of `path` that a name must write. -/
private def writtenPath (path : Array Lex.Component) : Array String :=
  (path.filter fun c => !c.inline && !c.anonymous).map (·.name)

/-- What the conditional groups declare in the namespaces that a function of the file `own` in the namespace `path`
    reaches: those around the function and around what it uses, which are `paths`, and those that `used` or an alias
    names. -/
private def unstable (env : Env) (own : Scanned) (path : Array Lex.Component) (paths : Array (Array String))
    (used : Array String) : Unstable := Id.run do
  let line := fun (s : Scanned) (d : Lex.Directive) =>
    s!"inside #{d.name} of line {(s.file.source.position d.start).line}"
  let only := "; only an include guard may enclose it"
  let always := alwaysIncluded env own
  let unit := env.project.filter (env.unit.contains ·.path)
  -- The files that a conditional group includes.
  let mut included : Array (Scanned × String) := #[]
  let mut pending : Array (Scanned × String) := unit.flatMap fun s => s.file.directives.flatMap fun d =>
    match s.file.regionAt d.start with
    | some region =>
      let place := s!"{(Leanfran.Embed.relativeTo env.root s.path).getD s.path.toString}:{(s.file.source.position region.start).line}"
      (includedFiles env s d).map (·, s!"declaration in a file that #{region.branches[0]!.name} of {place} includes{only}")
    | none => #[]
  while let some (s, reason) := pending.back? do
    pending := pending.pop
    if always.contains s.path || included.any (·.1.path == s.path) then continue
    included := included.push (s, reason)
    pending := pending ++ s.file.directives.flatMap fun d => (includedFiles env s d).map (·, reason)
  let files := unit.map (fun s => (s, included.findSome? fun (i, reason) => if i.path == s.path then some reason else none)) ++
    (included.filter fun (s, _) => !env.unit.contains s.path).map fun (s, reason) => (s, some reason)
  -- The macros with a definition that depends on a condition, and those that use them.
  let mut macros : Std.HashMap String (Condition × Array Lex.Token) := {}
  let defines := files.flatMap fun (s, reason?) => s.file.directives.filterMap fun d => do
    guard (d.name == "define" || d.name == "undef")
    let name ← d.tokens[0]?
    guard (name.text != Lex.modelMacro && name.text != Lex.blockMacro)
    let region? := s.file.regionAt d.start
    let reason? := reason? <|> region?.map fun region => s!"macro '{name.text}' {line s region.branches[0]!}{only}"
    return (name.text, d.tokens.extract 1 d.tokens.size, positionIn s d.start, reason?)
  let mut grew := true
  while grew do
    grew := false
    for (name, tokens, position, reason?) in defines do
      let reason? := reason? <|> tokens.findSome? fun t => macros[t.text]?.map (·.1.reason)
      let some reason := reason? | continue
      let known := (macros[name]?.map (·.2)).getD #[]
      unless macros.contains name && tokens.all fun t => known.any (·.text == t.text) do
        macros := macros.insert name (((macros[name]?.map (·.1)).getD {position, reason}), known ++ tokens)
        grew := true
  let names := fun (path : Array Lex.Component) => path.map (·.name)
  let own' := names path
  -- A definition of a namespace that is open anyway declares no name.
  let isOpen := fun (s : Scanned) (start : Nat) (path : Array Lex.Component) =>
    isPrefix (names path) own' || names path == #["std"] || s.file.lookups.any fun l =>
      l.start < start && l.condition?.isNone && l.opens?.any fun opened => isPrefix (names path) (names opened)
  let mut out : Unstable := {}
  let mut lookups := files.flatMap fun (s, reason?) => s.file.lookups.map fun l => (s, reason?, l)
  let mentioned : Std.HashSet String := .ofArray (used ++ paths.flatten ++
    (lookups.filter (·.2.2.alias)).flatMap (·.2.2.mentions) ++ defines.flatMap fun (_, tokens, _) => tokens.map (·.text))
  lookups := lookups.filter fun (_, _, l) =>
    let scope := writtenPath l.scope
    paths.any (isPrefix scope) || scope.back?.any mentioned.contains
  grew := true
  while grew do
    grew := false
    let mut rest := #[]
    for (s, reason?, l) in lookups do
      let used := l.mentions.filterMap fun name => return (name, ← macros[name]?)
      let position := positionIn s l.start
      let condition? : Option Condition :=
        (reason?.map ({position, reason := ·})) <|>
        (l.condition?.map fun d => {position, reason := s!"declaration {line s d}{only}"}) <|>
        (used[0]?.map (·.2.1)) <|>
        (if l.alias then l.mentions.findSome? (out.names[·]?) else none)
      let some condition := condition? | rest := rest.push (s, reason?, l); continue
      grew := true
      -- A macro in an initializer declares a name only after the end of the declaration.
      let hidden := used.flatMap fun (name, _, tokens) =>
        if l.head.contains name || tokens.any fun t => t.text == ";" || t.text == "," then tokens else #[]
      let mut introduced := l.names ++ (hidden.filter (·.kind == .identifier)).map (·.text)
      if let some opened := l.opens? then
        introduced := (Array.range opened.size).filterMap fun i =>
          if reason?.isNone && isOpen s l.start (opened.extract 0 (i + 1)) || isPrefix (names (opened.extract 0 (i + 1))) own' then none
          else some opened[i]!.name
      for name in introduced do
        unless name.isEmpty || out.names.contains name do out := {out with names := out.names.insert name condition}
        if (l.scope[0]?.map (·.name)) == some "std" then out := {out with std := out.std.insertIfNew name condition}
      if l.directive || hidden.any fun t => t.text == "using" || t.text == "namespace" then
        let scope := writtenPath l.scope
        out := {out with directives := out.directives.push (scope, condition)}
        if let some last := scope.back? then out := {out with names := out.names.insertIfNew last condition}
      if l.operator || hidden.any (·.text == "operator") then
        out := {out with operator? := out.operator? <|> some condition}
    lookups := rest
  return out

/-- The names that the declaration looks up: those without `std::`, and those after it. -/
private def lookedUp (s : Scanned) (node : Node) : Array String × Array String := Id.run do
  let nodes := node.walk
  let offset := s.file.source.ofByte
  let locals : Std.HashSet String := .ofArray (nodes.filterMap fun n =>
    if n.kind == "ParmVarDecl" || (n.kind == "VarDecl" && n.id != node.id) then some n.id else none)
  let mut skipped : Std.HashSet Nat := {}
  for n in nodes do
    if n.kind.endsWith "Decl" && !n.location.expansion then skipped := skipped.insert (offset n.location.offset)
    if let some ref := reference? n then
      -- A local variable hides the other names, and an enumerator has the scope of its enumeration.
      let isLocal := locals.contains ref.id && n.start.offset == n.stop.offset
      if isLocal || (ref.kind == "EnumConstantDecl" && n.start.offset != n.stop.offset) then
        skipped := skipped.insert (offset n.stop.offset)
  let (start, stop) := extent s node
  let tokens := s.file.tokensIn start stop
  let marks := s.file.calls.filter (·.name == Lex.modelMacro)
  let mut plain := #[]
  let mut std := #[]
  for (t, i) in tokens.zipIdx do
    if t.kind != .identifier || skipped.contains t.start || marks.any fun m => m.start ≤ t.start && t.start < m.stop then continue
    if Lex.afterStd tokens i then std := std.push t.text else plain := plain.push t.text
  return (plain, std)

/-- The rule R6: no conditional group declares a name that the function, or a constant or an enumeration that it uses,
    looks up. A function that it calls has the same rule. -/
private def lookupProblem (env : Env) (e : Entity) (definition : Node) (state : State) : Option Problem := do
  let own ← env.scanned? definition.location
  let nodes := (e.declarations ++ usedNodes env state).filterMap fun node => return (← env.scanned? node.location, node)
  let looked := nodes.map fun (s, node) => lookedUp s node
  let paths := #[writtenPath e.path] ++ nodes.map fun (s, node) =>
    writtenPath (s.file.scopeAt (s.file.source.ofByte node.location.offset))
  let found := unstable env own e.path paths (looked.flatMap fun (plain, std) => plain ++ std)
  let problem := fun (name : String) (c : Condition) => some ({position := c.position, reason := s!"uses '{name}': {c.reason}"} : Problem)
  for (plain, std) in looked do
    for name in plain do
      if let some c := found.names[name]? then return ← problem name c
    for name in std do
      if let some c := found.std[name]? then return ← problem s!"std::{name}" c
  for (scope, c) in found.directives do
    if paths.any (isPrefix scope) then
      return {position := c.position, reason := s!"can use a name of a using directive: {c.reason}"}
  if !state.enums.isEmpty then
    if let some c := found.operator? then
      return {position := c.position, reason := s!"can use an overloaded operator: {c.reason}"}
  none

/-- The rules R1 to R4 for the enumerations and constants that the function uses. -/
private def usedProblem (env : Env) (macros : Std.HashSet String) (state : State) : Option Problem := do
  let nodes := usedNodes env state
  nodes.findSome? fun node => do
    let s ← env.scanned? node.location
    let problem ← textProblem macros s node <|> expansionProblem env node <|> typeProblem node
    return {problem with reason := s!"uses '{node.string "name"}': {problem.reason}"}

where
  typeProblem (node : Node) : Option Problem := do
    guard (node.kind == "VarDecl")
    let position := env.position node.location
    let name := node.string "name"
    if !node.flag "constexpr" then return {position, reason := s!"global variable '{name}' is not constexpr"}
    if env.isDeduced node then return {position, reason := s!"deduced type of '{name}'"}
    guard (env.written node.type node.canonical).isNone
    return {position, reason := typeReason node.type s!" of '{name}'"}

/-- The inputs of the hash of a function. They have no path, line, identifier of clang, or type that differs between
    platforms. -/
private def hashInputs (env : Env) (e : Entity) (definition : Node) (f : Function) (state : State) : Json :=
  let constants := (usedNodes env state).filterMap fun node => do
    guard (node.kind == "VarDecl")
    let written ← env.written node.type node.canonical
    return ((← env.constants[node.id]?).name, strip node.type, written.ty.wrap (← initializer? node >>= env.constant?))
  let constants := constants.qsort fun a b => a.1 < b.1
  let enums := (state.enums.filterMap (env.enums[·]?)).qsort fun a b => a.name < b.name
  let signature := " → ".intercalate (f.params.toList.map (·.boundary) ++
    [if f.fallible then s!"Cpp.M {f.resultBoundary}" else f.resultBoundary])
  Json.mkObj [("translator", toJson translatorVersion), ("model", toJson f.source), ("signature", toJson signature),
    ("declaration", toJson (writtenDeclaration env definition)), ("noexcept", toJson (exceptionSpecification definition)),
    ("linkage", toJson (if e.declarations.any (·.string "storageClass" == "static") then "internal" else "external")),
    ("enums", .arr (enums.map fun i => .arr #[toJson i.name, toJson i.type,
      .arr (i.enumerators.map fun (name, value) => .arr #[toJson name, toJson value])])),
    ("constants", .arr (constants.map fun (name, type, value) => .arr #[toJson name, toJson type, toJson value]))]

/-! ## Reading declarations -/

private def Env.addEnum (env : Env) (path : Array Lex.Component) (node : Node) : Env := Id.run do
  let name := node.string "name"
  unless ["class", "struct"].contains (node.string "scopedEnumTag") do return env
  let some written := env.written (node.type "fixedUnderlyingType") (node.canonical "fixedUnderlyingType") | return env
  let mut enumerators := #[]
  let mut ids := env.enumerators
  let mut next : Int := 0
  -- Clang omits an inline namespace from the name of a type.
  let key := "::".intercalate ((withoutInline path).toList ++ [name])
  if let some other := env.enums[key]? then
    if other.name != qualified path name then
      return {env with enums := env.enums.erase key, ambiguous := env.ambiguous.insert key}
  if env.ambiguous.contains key || !node.children.any (·.kind == "EnumConstantDecl") then return env
  for c in node.children do
    unless c.kind == "EnumConstantDecl" do continue
    let value? := match initializer? c with
      | some init => {env with enumerators := ids}.constant? init
      | none => some next
    let some value := value? | return env
    let value := written.ty.wrap value
    enumerators := enumerators.push (c.string "name", value)
    ids := ids.insert c.id (value, key)
    next := value + 1
  let type := strip (node.type "fixedUnderlyingType")
  return {env with enumerators := ids
                   enums := env.enums.insert key {name := qualified path name, path, underlying := written.ty, type, enumerators, node}}

private partial def Env.add (env : Env) (path : Array Lex.Component) (node : Node) : Env := Id.run do
  let name := node.string "name"
  match node.kind with
  | "NamespaceDecl" =>
    let path := path.push {name, inline := node.flag "isInline"}
    return node.children.foldl (init := env) fun env c => env.add path c
  | "LinkageSpecDecl" => return node.children.foldl (init := env) fun env c => env.add path c
  | "EnumDecl" => return env.addEnum path node
  | "VarDecl" =>
    return {env with constants := env.constants.insert node.id {name := qualified path name, node}
                     others := env.others.push (qualified path name, node)}
  | "FunctionDecl" =>
    let mangled := node.string "mangledName"
    let key := if mangled.isEmpty then node.id else mangled
    let env := {env with mangled := env.mangled.insert node.id key}
    match env.entities[key]? with
    | some e => return {env with entities := env.entities.insert key {e with declarations := e.declarations.push node}}
    | none =>
      return {env with order := env.order.push key
                       entities := env.entities.insert key {path, name, mangled := key, declarations := #[node]}}
  | _ => return {env with others := env.others.push (qualified path name, node)}

private def callees (env : Env) (e : Entity) : Array String :=
  let nodes := (e.definition?.map Node.walk).getD #[]
  nodes.filterMap fun n => do
    guard (n.kind == "CallExpr")
    let ref ← reference? (stripCasts (← n.children[0]?))
    let mangled ← env.mangled[ref.id]?
    guard (env.entities.contains mangled)
    return mangled

private partial def visit (env : Env) (mangled : String) (path : List String) :
    StateM (Array String × Std.HashSet String × Std.HashSet String) Unit := do
  if (← get).2.1.contains mangled then return
  if path.contains mangled then
    let cycle := mangled :: path.takeWhile (· != mangled)
    modify fun (order, done, recursive) => (order, done, cycle.foldl (·.insert ·) recursive)
    return
  for callee in callees env env.entities[mangled]! do visit env callee (mangled :: path)
  modify fun (order, done, recursive) => (order.push mangled, done.insert mangled, recursive)

/-! ## Translation units -/

/-- A use of `LEANFRAN_MODEL` in a file of the translation unit. -/
private structure Mark where
  scanned : Scanned
  call : Lex.Call
  deriving Inhabited

private def Mark.path (m : Mark) : Array Lex.Component := m.scanned.file.namespaceAt m.call.start

/-- The offset and the text of the name after the macro: that before the first `(`. -/
private def Mark.name (m : Mark) : Nat × String := Id.run do
  let tokens := m.scanned.file.tokens
  let first := m.scanned.file.tokenIndex m.call.stop
  let mut i := first
  let mut word := none
  while i < tokens.size do
    let t := tokens[i]!
    if t.kind == .punctuator && [";", "{", "}"].contains t.text then break
    if t.kind == .identifier then
      word := some (t.start, t.text)
      if tokens[i + 1]?.any (·.text == "(") && !["alignas", "noexcept", "decltype", "explicit"].contains t.text then break
    i := i + 1
  return word.getD (m.call.start, "?")

private def Mark.problem (m : Mark) (offset : Nat) (reason : String) : String × Problem :=
  (qualified m.path m.name.2, {position := positionIn m.scanned offset, reason})

private def Mark.rejected (m : Mark) (found : String × Problem) : Marked := {
  id := found.1, position := found.2.position, marks := #[(m.scanned.path, m.call)], signature := .error found.2.reason}

/-- The problems of a use of the macro that need no compiler. -/
private def Mark.check (m : Mark) : Option (String × Problem) := do
  let path := m.path
  if path.isEmpty || path[0]!.anonymous then return m.problem m.name.1 "put the function in a named namespace"
  if path.any (·.anonymous) then return m.problem m.name.1 "function in an unnamed namespace; put the function in a named namespace"
  let region ← m.scanned.file.regionAt m.call.start
  let opening := region.branches[0]!
  return m.problem m.name.1 s!"declaration inside #{opening.name} of line {(m.scanned.file.source.position opening.start).line}; only an include guard may enclose it"

private def kindReason (node : Node) : String :=
  match node.kind with
  | "FunctionTemplateDecl" => "function template"
  | "CXXMethodDecl" | "CXXConstructorDecl" | "CXXDestructorDecl" | "CXXConversionDecl" => "member function"
  | "CXXRecordDecl" | "ClassTemplateDecl" => "class"
  | "VarDecl" => if node.walk.any (·.kind == "LambdaExpr") then "lambda expression" else "variable, not a function"
  | _ => s!"{Lex.modelMacro} before {node.kind}, not a function"

/-- The declaration that follows the macro. -/
private def Mark.declaration? (m : Mark) (env : Env) (nodes : Array Node) : Option Node := Id.run do
  let file := m.scanned.file
  let mut limit := file.source.chars.size
  for t in file.tokens.extract (file.tokenIndex m.call.stop) file.tokens.size do
    if t.kind == .punctuator && [";", "{", "}"].contains t.text then
      limit := t.start
      break
  let mut best : Option (Nat × Node) := none
  for node in nodes do
    unless node.kind.endsWith "Decl" && node.kind != "ParmVarDecl" && !node.kind.startsWith "TemplateT" &&
      node.kind != "NonTypeTemplateParmDecl" do continue
    unless (env.scanned? node.location).any (·.path == m.scanned.path) do continue
    let offset := file.source.ofByte node.location.offset
    if m.call.stop ≤ offset && offset < limit && best.all (offset < ·.1) then best := some (offset, node)
  return best.map (·.2)

private def translateNamespace (env : Env) (macros : Std.HashSet String) (nodes : Array Node) (marks : Array Mark) :
    IO Output := do
  let mut env := nodes.foldl (init := env) fun env node =>
    let path := (env.scanned? node.location).map fun s => s.file.scopeAt (s.file.source.ofByte node.location.offset)
    env.add (path.getD #[]) node
  let all := nodes.flatMap Node.walk
  let mut unextracted : Array (String × Problem) := #[]
  let mut marked : Array Marked := #[]
  let mut wanted : Array (String × Array Mark) := #[]
  for m in marks do
    match m.declaration? env all with
    | none =>
      let found := m.problem m.name.1 s!"no declaration of namespace {env.ns} follows {Lex.modelMacro}"
      unextracted := unextracted.push found
      marked := marked.push (m.rejected found)
    | some node =>
      if let some key := env.mangled[node.id]? then
        match wanted.findIdx? (·.1 == key) with
        | some i => wanted := wanted.modify i fun (key, calls) => (key, calls.push m)
        | none => wanted := wanted.push (key, #[m])
      else
        let position := env.position node.location
        let found := (qualified m.path (node.string "name"), {position, reason := kindReason node})
        unextracted := unextracted.push found
        marked := marked.push (m.rejected found)
  let visited := wanted.foldl (init := ((#[], {}, {}) : Array String × Std.HashSet String × Std.HashSet String))
    fun state (key, _) => ((visit env key []).run state).2
  let (order, _, recursive) := visited
  let mut functions : Array Function := #[]
  for key in order do
    let e := env.entities[key]!
    let marks := ((wanted.find? (·.1 == key)).map (·.2)).getD #[]
    let problem? := entityProblem env macros e
    unless marks.isEmpty do
      let position := env.position (e.definition?.getD e.declarations[0]!).location
      marked := marked.push {
        id := e.id, path := e.path, name := e.name, position, marks := marks.map fun m => (m.scanned.path, m.call)
        signature := signatureOf env e problem?}
    let result : Except Problem (Function × State × Node) := do
      if let some problem := problem? then throw problem
      let some definition := e.definition? | throw default
      if recursive.contains key then throw {position := env.position definition.location, reason := "recursion"}
      let requires := marks.any fun m => m.call.arguments?.any fun args =>
        args.any fun arg => arg.tokens.any fun t => t.text.startsWith "\"requires="
      let (function, state) ← ((translateFunction e definition).run {requires}).run env
      if let some problem := usedProblem env macros state then throw problem
      if let some problem := lookupProblem env e definition state then throw problem
      return (function, state, definition)
    match result with
    | .ok (function, state, definition) =>
      let hash := Leanfran.Embed.sha256 (hashInputs env e definition function state).compress
      let function := {function with hash, marks := marks.map (·.call)}
      functions := functions.push function
      env := {env with functions := env.functions.insert key function}
    | .error problem =>
      env := {env with failed := env.failed.insert key problem}
      unless marks.isEmpty do unextracted := unextracted.push (e.id, problem)
  -- A function that only failed models call has no use.
  let mut needed : Std.HashSet String := {}
  for f in functions.reverse do
    if !f.marks.isEmpty || needed.contains f.id then needed := f.dependencies.foldl (·.insert ·) (needed.insert f.id)
  return {functions := functions.filter (needed.contains ·.id), unextracted, marked}

private def before (a b : Position) : Bool :=
  let key := fun (p : Position) => (p.file.toString, p.line, p.column)
  let (fa, la, ca) := key a
  let (fb, lb, cb) := key b
  fa < fb || (fa == fb && (la < lb || (la == lb && ca < cb)))

/-- Translates the functions with `LEANFRAN_MODEL` in the file of `command` and in the headers of the project that it
    includes, and the functions that they call. `sources` are the other sources of the project, in which R5 looks for
    declarations with the same names. -/
def translateUnit (root : FilePath) (settings : Settings) (command : Clang.Command) (sources : Array FilePath) : IO Output := do
  let root ← realPath root
  let hidden? := hiddenProblem command.flags
  let problem? ← if hidden?.isSome then pure hidden? else flagsProblem command <$> predefined settings command
  -- The headers may not support a target that the translation rejects.
  let files ← if hidden?.isSome then pure #[command.file] else try dependencies settings root command
    catch e => if problem?.isSome then pure #[command.file] else throw e
  let mut project : Array Scanned := #[]
  for path in files ++ (← sources.mapM (realPath ·)) do
    if project.any (·.path == path) then continue
    match Lex.scan (← IO.FS.readFile path) with
    | .ok file => project := project.push {path, file}
    | .error e => throw <| IO.userError s!"{path}:{e.line}:{e.column}: error: {e.message}"
  let scans := project
  let marks := (scans.filter (files.contains ·.path)).flatMap fun scanned =>
    (scanned.file.calls.filter (·.name == Lex.modelMacro)).map fun call => ({scanned, call} : Mark)
  if marks.isEmpty then return {files}
  let mut output : Output := {files}
  if let some reason := problem? then
    let found := marks.map fun m => (m, m.problem m.name.1 reason)
    return {output with unextracted := found.map (·.2), marked := found.map fun (m, p) => m.rejected p}
  let mut namespaces : Array (String × Array Mark) := #[]
  for m in marks do
    if let some problem := m.check then
      output := {output with unextracted := output.unextracted.push problem, marked := output.marked.push (m.rejected problem)}
      continue
    let ns := m.path[0]!.name
    match namespaces.findIdx? (·.1 == ns) with
    | some i => namespaces := namespaces.modify i fun (ns, marks) => (ns, marks.push m)
    | none => namespaces := namespaces.push (ns, #[m])
  let macros : Std.HashSet String := .ofArray ((scans.flatMap (·.file.defines)).filter (· != Lex.modelMacro))
  for (ns, marks) in namespaces do
    let known ← IO.mkRef ({} : Std.HashMap String Scanned)
    let find (path : FilePath) : IO (Option Lex.File) := do
      let path ← realPath path
      return (scans.find? (·.path == path)).map (·.file)
    let nodes ← declarations settings command ns find
    for node in nodes do
      let name := node.location.file
      if (← known.get).contains name then continue
      let path ← realPath (absolute command.directory ⟨name⟩)
      if let some s := scans.find? (·.path == path) then known.modify (·.insert name s)
    let env : Env := {root, ns, files := ← known.get, project := scans, unit := files}
    let found ← translateNamespace env macros nodes marks
    output := {output with
      functions := output.functions ++ found.functions
      unextracted := output.unextracted ++ found.unextracted
      marked := output.marked ++ found.marked}
  return {output with unextracted := output.unextracted.qsort fun a b => before a.2.position b.2.position}

/-- Translates a file under each of its compile commands, which must agree. -/
def translateFile (root file : FilePath) (settings : Settings) (database? : Option (Array Clang.Command))
    (sources : Array FilePath) : IO Output := do
  let commands := commandsFor (← realPath root) (← realPath file) settings database?
  let first ← translateUnit root settings commands[0]! sources
  let mut output := first
  for command in commands.extract 1 commands.size do
    let other ← translateUnit root settings command sources
    for (id, problem) in other.unextracted do
      unless output.unextracted.any (·.1 == id) do
        output := {output with unextracted := output.unextracted.push (id, problem)}
    for f in output.functions do
      if let some g := other.functions.find? (·.id == f.id) then
        if f.hash != g.hash then
          let problem := {position := f.position, reason := "the compile commands of the file give different translations"}
          output := {output with unextracted := output.unextracted.push (f.id, problem)}
  let failed := output.unextracted.map (·.1)
  -- A function also fails with a function that it calls.
  let mut functions := #[]
  let mut dropped := failed
  for f in output.functions do
    if failed.contains f.id then continue
    if let some callee := f.dependencies.find? dropped.contains then
      dropped := dropped.push f.id
      unless f.marks.isEmpty do
        let problem := {position := f.position, reason := s!"calls {callee}, which is unextracted"}
        output := {output with unextracted := output.unextracted.push (f.id, problem)}
    else functions := functions.push f
  return {output with functions}

/-- The module of the models. -/
def emitModule (functions : Array Function) : String :=
  "import LeanCppLib.Cpp\n\nset_option linter.unusedVariables false\n\nnamespace LeanCppModel\n\n" ++ String.join (functions.toList.map (·.source ++ "\n")) ++
    "end LeanCppModel\n"

end LeanCpp.Verify
