import LeanDynamo.Condition

/-! The JSON document of a list of definitions. -/

open Lean

namespace LeanDynamo

/-- A JSON value whose keys have a fixed order. -/
inductive Doc where
  | null
  | bool (b : Bool)
  | num (n : Nat)
  | str (s : String)
  | arr (values : Array Doc)
  | obj (fields : Array (String × Doc))
  deriving BEq, Hashable, Inhabited

namespace Doc

/-- The longest line that holds a whole array or object. -/
private def lineLength : Nat := 100

private partial def compact : Doc → String
  | .null => "null"
  | .bool b => toString b
  | .num n => toString n
  | .str s => (Json.str s).compress
  | .arr values => s!"[{", ".intercalate (values.map compact).toList}]"
  | .obj fields => s!"\{{", ".intercalate (fields.map fun (key, value) => s!"{(Json.str key).compress}: {compact value}").toList}}"

/-- The text of a value. An array or an object that fits stays on one line. -/
partial def pretty (doc : Doc) (indent : String := "") : String :=
  let line := doc.compact
  if line.length + indent.length ≤ lineLength then line else
  let inner := indent ++ "  "
  let block (opening closing : String) (lines : Array String) : String :=
    s!"{opening}\n{inner}{s!",\n{inner}".intercalate lines.toList}\n{indent}{closing}"
  match doc with
  | .arr values => block "[" "]" (values.map fun value => value.pretty inner)
  | .obj fields => block "{" "}" (fields.map fun (key, value) => s!"{(Json.str key).compress}: {value.pretty inner}")
  | _ => line

/-- Count the request nodes in the emitted document, including each shared value only once per branch. -/
partial def requestNodes : Doc → Nat
  | .obj fields =>
    let node := fields.any fun (key, _) => ["op", "param", "const"].contains key
    fields.foldl (fun total entry => total + entry.2.requestNodes) (if node then 1 else 0)
  | .arr entries => entries.foldl (fun total entry => total + entry.requestNodes) 0
  | _ => 0

end Doc

namespace Emit

/-- The limit of DynamoDB for the bytes of an expression. -/
def maxExpressionBytes : Nat := 4096

/-- The limit of DynamoDB for the operators and functions of an expression. -/
def maxOperators : Nat := 300

/-- The limit for the nodes of the request expressions of a definition. -/
def maxRequestNodes : Nat := 8192

/-- DynamoDB stores every integer below this absolute value exactly. -/
def numberBound : Int := 10 ^ 38

def format : String := "leanfran.dynamodb.v1"

/-! Request expressions. -/

structure Metrics where
  maxExpressionBytes : Nat := 0
  maxExpressionBytesBranch : Nat := 0
  maxOperators : Nat := 0
  maxOperatorsBranch : Nat := 0
  requestNodes : Nat := 0
  deriving Inhabited, ToJson

structure PrintState where
  metrics : Metrics := {}
  graph : Graph
  nodes : Nat := 0

abbrev PrintM := ReaderT (Array Param) (StateT PrintState (Except String))

private def attributeValue (type value : String) : Doc :=
  .obj #[("const", .obj #[(type, if type == "BOOL" then .bool (value == "true") else .str value)])]

private def constant : Val → Doc
  | .bool b => attributeValue "BOOL" (toString b)
  | .int n => attributeValue "N" (toString n)
  | .str s => attributeValue "S" s

/-- The payload of an absent parameter. -/
private def placeholder : Scalar → Val
  | .bool => .bool false
  | .string => .str ""
  | .enumeration _ names => .str (names.headD "")
  | .nat | .int | .fixed .. => .int 0

private def call (op : String) (args : Array Doc) (more : Array (String × Doc) := #[]) : Doc :=
  .obj (#[("op", .str op)] ++ more ++ #[("args", .arr args)])

private partial def request (node : NodeId) : PrintM Doc := do
  modify fun s => {s with nodes := s.nodes + 1}
  if (← get).nodes > maxRequestNodes then
    throw s!"needs more than {maxRequestNodes} nodes in the expressions of the request"
  let op (node : NodeId) : PrintM Op := return (← get).graph.nodes[node]!.op
  let binary (name : String) (a b : NodeId) : PrintM Doc := return call name #[← request a, ← request b]
  let param (idx : Nat) : PrintM Doc := return .obj #[("param", .str (← read)[idx]!.name)]
  match ← op node with
  | .constBool b => return constant (.bool b)
  | .constInt n => return constant (.int n)
  | .constStr s => return constant (.str s)
  | .param idx scalar _ =>
    unless (← read)[idx]!.optional do return ← param idx
    return call "getD" #[← param idx, constant (placeholder scalar)]
  | .present idx _ => return call "isSome" #[← param idx]
  | .not a =>
    match ← op a with
    | .intLe x y | .strLe x y => binary "lt" y x
    | .intEq x y | .strEq x y | .boolEq x y => binary "ne" x y
    | _ => return call "not" #[← request a]
  | .and .. => return call "and" (← (← operands node true).mapM request)
  | .or .. => return call "or" (← (← operands node false).mapM request)
  | .boolEq a b | .intEq a b | .strEq a b => binary "eq" a b
  | .intLe a b | .strLe a b => binary "le" a b
  | .add a b => binary "add" a b
  | .sub a b => binary "sub" a b
  | .mul a b => binary "mul" a b
  | .neg a => return call "neg" #[← request a]
  | .intMin a b => binary "min" a b
  | .intMax a b => binary "max" a b
  | .tdiv a b => binary "tdiv" a b
  | .tmod a b => binary "tmod" a b
  | .ediv a b => binary "ediv" a b
  | .emod a b => binary "emod" a b
  | .wrap w signed a => return call "wrap" #[← request a] #[("bits", .num w), ("signed", .bool signed)]
  | .strAppend a b => binary "concat" a b
  | .strLength a => return call "length" #[← request a]
  | .strByteSize a => return call "utf8_byte_size" #[← request a]
  | .startsWith a b => binary "starts_with" a b
  | .ite c t e => return call "ite" #[← request c, ← request t, ← request e]
where
  /-- The operands of nested conjunctions or disjunctions. -/
  operands (node : NodeId) (conjunction : Bool) : PrintM (Array NodeId) := do
    match conjunction, (← get).graph.nodes[node]!.op with
    | true, .and a b | false, .or a b => return (← operands a conjunction) ++ (← operands b conjunction)
    | _, _ => return #[node]

/-! Condition expressions. -/

/-- The placeholders of an expression in the order of their first use. -/
structure Names where
  attributes : Array (String × Doc) := #[]
  index : Std.HashMap Doc String := {}
  values : Array (String × Doc) := #[]
  operators : Nat := 0

/-- The text of an expression with its connective, which decides about parentheses. -/
private inductive Text where
  | test (s : String)
  | and (parts : Array Text)
  | or (parts : Array Text)
  deriving Inhabited

private partial def Text.string : Text → String
  | .test s => s
  | .and parts => " AND ".intercalate (parts.map operand).toList
  | .or parts => " OR ".intercalate (parts.map operand).toList
where
  operand (part : Text) : String := if part matches .test _ then part.string else s!"({part.string})"

private abbrev TextM := StateT Names PrintM

/-- Whether DynamoDB accepts the text after `#`. -/
private def isPlain (name : String) : Bool := name.toList.all fun c => c.isAlphanum || c == '_'

/-- The placeholder of an attribute: its name, or a number if DynamoDB does not accept the name there. -/
private def segment (name : String) : TextM String := do
  let mut placeholderName := name
  unless isPlain name do
    let all := (← read).flatMap fun p => p.segments
    placeholderName := s!"a{all.idxOf name}"
    while all.contains placeholderName do placeholderName := placeholderName ++ "_"
  let key := "#" ++ placeholderName
  unless (← get).attributes.any fun a => a.1 == key do
    modify fun s => {s with attributes := s.attributes.push (key, .str name)}
  return key

private def renderPath (segments : Array String) : TextM String := do
  return ".".intercalate (← segments.mapM segment).toList

private def nameOf (idx : Nat) : TextM String := do
  renderPath (← read)[idx]!.segments

private def slot (type : String) (expr : Doc) : TextM String := do
  let value := Doc.obj #[("ddbType", .str type), ("expr", expr)]
  if let some name := (← get).index[value]? then return name
  let name := s!":v{(← get).values.size}"
  modify fun s => {s with index := s.index.insert value name, values := s.values.push (name, value)}
  return name

private def test (s : String) (operators : Nat := 1) : TextM Text := do
  modify fun s => {s with operators := s.operators + operators}
  return .test s

private def path (p : Path) : TextM String :=
  renderPath p.segments

/-- Whether a test of the same conjunction is false for the values outside the range or the names of the type. -/
private def bounds (graph : Graph) (idx : Nat) (scalar : Scalar) : Cond → Bool
  | .atom (.oneOf other _) => other == idx
  | .atom (.cmp op {idx := other, ..} (.value node nonneg)) =>
    other == idx && match scalar with
      | .nat => nonneg && (op matches .eq | .ge | .gt)
      | .fixed .. => op == .eq && graph.nodes[node]!.range.within scalar.range
      | .enumeration .. => op == .eq
      | _ => true
  | _ => false

private def names (idx : Nat) (list : List String) : TextM Text := do
  let slots ← list.mapM fun value => slot "S" (constant (.str value))
  let name ← nameOf idx
  match slots with
  | [one] => test s!"{name} = {one}"
  | _ => test s!"{name} IN ({", ".intercalate slots})"

/-- The tests of the type of an attribute. `others` are the other tests of the conjunction. -/
private def typed (idx : Nat) (others : Array Cond) : TextM (Array Text) := do
  let {scalar, ..} := (← read)[idx]!
  let name ← nameOf idx
  let type ← slot "S" (constant (.str scalar.ddbType))
  let first ← test s!"attribute_type({name}, {type})"
  if others.any (bounds (← getThe PrintState).graph idx scalar) then return #[first]
  match scalar, scalar.range.lo?, scalar.range.hi? with
  | .enumeration _ all, _, _ => return #[first, ← names idx all]
  | _, some lo, some hi =>
    let lo ← slot "N" (constant (.int lo))
    let hi ← slot "N" (constant (.int hi))
    return #[first, ← test s!"{name} BETWEEN {lo} AND {hi}"]
  | _, some lo, none => return #[first, ← test s!"{name} >= {← slot "N" (constant (.int lo))}"]
  | _, _, _ => return #[first]

private def atom (a : Atom) : TextM Text := do
  match a with
  | .absent idx => test s!"attribute_not_exists({← nameOf idx})"
  | .typed idx => return .and (← typed idx #[])
  | .cmp op a b =>
    let left ← path a
    let right ← match b with
      | .path b => path b
      | .value node _ =>
        let {scalar, ..} := (← read)[a.idx]!
        slot scalar.ddbType (← request node)
    test s!"{left} {op.text} {right}"
  | .oneOf idx list => names idx list
  | .startsWith idx value holds =>
    let text := s!"begins_with({← nameOf idx}, {← slot "S" (← request value)})"
    if holds then test text else test s!"NOT {text}" 2

private partial def expression (c : Cond) : TextM Text := do
  match c with
  | .const _ | .request _ => throw "internal error: a formula depends on the request"
  | .atom a =>
    match ← atom a with
    | .and #[one] => return one
    | .and parts => connective .and parts
    | text => return text
  | .and cs =>
    let parts ← cs.mapIdxM fun i c => do
      match c with
      | .atom (.typed idx) => typed idx (cs.eraseIdx! i)
      | c => return #[← expression c]
    connective .and parts.flatten
  | .or cs => connective .or (← cs.mapM expression)
where
  connective (make : Array Text → Text) (parts : Array Text) : TextM Text := do
    modify fun s => {s with operators := s.operators + (parts.size - 1)}
    return make parts

/-- All record ancestors must be maps, even when every field is optional. -/
private def guarded (c : Cond) : TextM Text := do
  let mut seen : Std.HashSet (Array String) := {}
  let mut guards := #[]
  for p in ← read do
    unless p.item do continue
    for depth in [1:p.segments.size] do
      let parent := p.segments.extract 0 depth
      if seen.contains parent then continue
      seen := seen.insert parent
      let name ← renderPath parent
      let kind ← slot "S" (constant (.str "M"))
      guards := guards.push (← test s!"attribute_type({name}, {kind})")
  let body ← expression c
  if guards.isEmpty then return body
  modify fun s => {s with operators := s.operators + guards.size}
  match body with
  | .and parts => return .and (guards ++ parts)
  | _ => return .and (guards.push body)

/-- The request nodes whose values become numbers of DynamoDB, with whether they are known to be natural numbers. -/
private partial def numbers (params : Array Param) : Cond → Array (NodeId × Bool)
  | .atom (.cmp _ a (.value node nonneg)) =>
    if params[a.idx]!.scalar.sort == .int then #[(node, nonneg)] else #[]
  | .and cs | .or cs => cs.flatMap (numbers params)
  | _ => #[]

/-- Restricts a case of the request to the numbers that DynamoDB stores exactly. -/
private def bounded (params : Array Param) (node : NodeId) (c : Cond) : Build NodeId := do
  let mut node := node
  for (value, nonneg) in numbers params c do
    let upper ← Build.intLt value (← Build.constInt numberBound)
    let lower ← if nonneg then Build.constBool true else Build.intLt (← Build.constInt (-numberBound)) value
    let guard ← Build.conj lower upper
    if (← Build.constBool? guard) == some false then throw "compares an item attribute with a number of more than 38 digits"
    node ← Build.conj node guard
  return node

private def branch (i : Nat) (node : NodeId) (c : Cond) : PrintM Doc := do
  let common := fun (allow : Bool) (expression : Doc) (names values : Array (String × Doc)) => return Doc.obj #[
    ("when", ← request node), ("allow", .bool allow), ("conditionExpression", expression),
    ("expressionAttributeNames", .obj names), ("expressionAttributeValues", .obj values)]
  if let .const b := c then return ← common b .null #[] #[]
  let (text, names) ← (guarded c).run {}
  let text := text.string
  if text.utf8ByteSize > maxExpressionBytes then
    throw s!"a condition expression has {text.utf8ByteSize} bytes; the limit is {maxExpressionBytes}"
  if names.operators > maxOperators then
    throw s!"a condition expression has {names.operators} operators and functions; the limit is {maxOperators}"
  modify fun s =>
    let m := s.metrics
    let m := if text.utf8ByteSize > m.maxExpressionBytes then
      {m with maxExpressionBytes := text.utf8ByteSize, maxExpressionBytesBranch := i} else m
    let m := if names.operators > m.maxOperators then
      {m with maxOperators := names.operators, maxOperatorsBranch := i} else m
    {s with metrics := m}
  common true (.str text) names.attributes names.values

private def parameter (p : Param) : Doc := .obj #[("name", .str p.name), ("leanType", .str p.leanType),
  ("ddbType", .str p.scalar.ddbType), ("optional", .bool p.optional)]

/-- A condition of the document. -/
structure Condition where
  leanName : String
  name : String
  doc : Doc
  metrics : Metrics
  branches : Nat
  deriving Inhabited

def conditionName (strip name : Name) : String :=
  ".".intercalate ((Leanfran.stripName strip name).components.map Leanfran.componentString)

/-- The condition of a definition, or the reason why it has none. -/
def condition (library : Library) (attrs : Array String) (strip root : Name) : CoreM (Except String Condition) := do
  let compiled ← compile library attrs root
  return do
    let {leanName, params, graph, result} ← compiled
    let lowered : Cond.LowerM (Array (NodeId × Cond)) := do
      let cases ← Cond.cases (← Cond.lower result)
      let cases ← cases.mapM fun (node, c) => do
        let c ← Cond.closed c
        return (← Cond.build (bounded params node c), c)
      let isDenied : NodeId × Cond → Bool := fun (_, c) => c == .const false
      return cases.filter (fun x => !isDenied x) ++ cases.filter isDenied
    let (cases, {graph, ..}) ← (lowered.run params).run {graph}
    let (branches, state) ← ((cases.mapIdxM fun i (node, c) => branch i node c).run params).run {graph}
    let name := conditionName strip root
    let list (item : Bool) : Doc := .arr ((params.filter fun p => p.item == item).map parameter)
    return {leanName, name, metrics := {state.metrics with requestNodes := (Doc.arr branches).requestNodes}, branches := branches.size, doc := .obj #[("name", .str name), ("leanName", .str leanName),
      ("itemAttributes", list true), ("requestParams", list false), ("branches", .arr branches)]}

def document (generator : String) (module : Name) (conditions : Array Condition) : String :=
  (Doc.obj #[("format", .str format), ("generator", .str generator), ("module", .str module.toString),
    ("conditions", .arr (conditions.map fun c => c.doc))]).pretty ++ "\n"

end Emit

end LeanDynamo
