import LeanDynamo.Ir
import Leanfran.Synth.Library
import Leanfran.Synth.Audit
import Leanfran.Names

/-! The operations of Lean 4.37.1 that become nodes of the graph, and the reasons for those that do not.

The table has only concrete functions such as `Int32.add`, never `HAdd.hAdd` or another method of a class. The machine
unfolds a method to the function of its instance, so an instance of the user is evaluated by its own definition. -/

open Lean

namespace LeanDynamo

abbrev Library := Leanfran.Synth.Library
abbrev ArgKind := Leanfran.Synth.ArgKind
abbrev Primitive := Leanfran.Synth.Primitive IrSort NodeId Graph

namespace Build

def const? (id : NodeId) : Build (Option Val) := return match ← op id with
  | .constBool b => some (.bool b)
  | .constInt n => some (.int n)
  | .constStr s => some (.str s)
  | _ => none

def constBool? (id : NodeId) : Build (Option Bool) := return match ← const? id with
  | some (.bool b) => some b
  | _ => none

def constInt? (id : NodeId) : Build (Option Int) := return match ← const? id with
  | some (.int n) => some n
  | _ => none

/-- `a` as a natural number: 0 instead of a negative number. -/
def clampNat (a : NodeId) : Build NodeId := do
  if (← info a).range.nonneg then return a
  intMax a (← constInt 0)

/-- Whether a number is a constant, or an `ite` with at most `fuel` nested branches that are constants. -/
private def isTable (id : NodeId) : Nat → Build Bool
  | 0 => return false
  | fuel + 1 => do
    match ← op id with
    | .constInt _ => return true
    | .ite _ t e => return (← isTable t fuel) && (← isTable e fuel)
    | _ => return false

/-- The value of the Boolean `goal` where `fact` holds, if a search of the depth `fuel` finds it. Equalities of one
operand with two constants exclude each other, as in a match on string literals. -/
private def decided (fact goal : NodeId) : Nat → Build (Option Bool)
  | 0 => return none
  | fuel + 1 => do
    if fact == goal then return some true
    let exclusive (a b x y : NodeId) : Build (Option Bool) := do
      let some c := ← const? b | return none
      let some d := ← const? y | return none
      return if a == x && c != d then some false else none
    let factOp ← op fact
    match ← op goal with
    | .not a => return (← decided fact a fuel).map fun b => !b
    | .and a b => match ← decided fact a fuel, ← decided fact b fuel with
      | some false, _ | _, some false => return some false
      | some true, some true => return some true
      | _, _ => pure ()
    | .or a b => match ← decided fact a fuel, ← decided fact b fuel with
      | some true, _ | _, some true => return some true
      | some false, some false => return some false
      | _, _ => pure ()
    | .strEq x y => if let .strEq a b := factOp then return ← exclusive a b x y
    | .intEq x y => if let .intEq a b := factOp then return ← exclusive a b x y
    | _ => pure ()
    match factOp with
    | .not a => return if a == goal then some false else none
    | .and a b => return (← decided a goal fuel) <|> (← decided b goal fuel)
    | .or a b => match ← decided a goal fuel, ← decided b goal fuel with
      | some x, some y => return if x == y then some x else none
      | _, _ => return none
    | _ => return none

/-- The depth of the search of `decided`. -/
private def searchDepth : Nat := 6

/-- `a && b` without an operand that the other one implies. -/
def conj (a b : NodeId) : Build NodeId := do
  match ← decided b a searchDepth with
  | some true => return b
  | some false => return ← constBool false
  | none => match ← decided a b searchDepth with
    | some true => return a
    | some false => constBool false
    | none => and a b

/-- `a || b` without an operand that implies the other one. -/
def disj (a b : NodeId) : Build NodeId := do
  if (← decided a b searchDepth) == some true then return b
  if (← decided b a searchDepth) == some true then return a
  or a b

/-- `if c then a else b` with the shorter forms on Booleans and those of a minimum and a maximum. -/
partial def mux (c a b : NodeId) : Build NodeId := do
  if let some c := ← constBool? c then return if c then a else b
  if a == b then return a
  match ← op c with
  | .not c => return ← mux c b a
  | .intLe x y =>
    if a == x && b == y then return ← intMin x y
    if a == y && b == x then return ← intMax x y
  | _ => pure ()
  unless (← info a).sort == .bool do return ← ite c a b
  match ← constBool? a, ← constBool? b with
  | some true, some false => return c
  | some false, some true => not c
  | some true, _ => disj c b
  | some false, _ => conj (← not c) b
  | _, some false => conj c a
  | _, some true => disj (← not c) a
  | none, none => ite c a b

/-- The parameter whose constructor number `id` is, for a parameter of an enumeration. -/
private partial def constructorIndexOf? (id : NodeId) : Build (Option NodeId) := do
  let .ite c .. := ← op id | return none
  let .strEq param _ := ← op c | return none
  let .param _ (.enumeration _ names) _ := ← op param | return none
  let mut node := id
  for (name, i) in names.zipIdx do
    if i + 1 == names.length then
      return if (← op node) == .constInt i then some param else none
    let .ite c t e := ← op node | return none
    unless (← op c) == .strEq param (← constStr name) && (← op t) == .constInt i do return none
    node := e
  return none

/-- `a == b`. A constructor number has a constant for each case, so a comparison with a constant becomes a condition, and
one of two values of the same enumeration compares their names. -/
partial def equal (a b : NodeId) : Build NodeId := do
  match ← op a, ← op b with
  | .constInt _, .wrap .. => return ← equal b a
  -- The bits of a number determine it, as in a match of a signed number with literals.
  | .wrap w signed x, .constInt n =>
    if (← info x).range.within (.ofWidth w !signed) && (Range.const n).within (.ofWidth w signed) then
      return ← intEq x (← constInt (wrapInt w (!signed) n))
  | .ite c t e, .constInt _ => if ← isTable a 256 then return ← mux c (← equal t b) (← equal e b)
  | .constInt _, .ite .. => return ← equal b a
  | .ite .., .ite .. =>
    if let (some x, some y) := (← constructorIndexOf? a, ← constructorIndexOf? b) then
      if let (.param _ s _, .param _ t _) := (← op x, ← op y) then
        if s == t then return ← strEq x y
  | _, _ => pure ()
  intEq a b

end Build

namespace Domain

private def p (args : Array ArgKind) (result : IrSort) (build : Array NodeId → Build NodeId) : Primitive :=
  {args, result, build}

private def int1 (f : NodeId → Build NodeId) : Primitive := p #[.int] .int fun args => f args[0]!

private def int2 (f : NodeId → NodeId → Build NodeId) (result : IrSort := .int) : Primitive :=
  p #[.int, .int] result fun args => f args[0]! args[1]!

private def str2 (f : NodeId → NodeId → Build NodeId) (result : IrSort := .bool) : Primitive :=
  p #[.str, .str] result fun args => f args[0]! args[1]!

/-- The largest exponent of a power, also of a constant. -/
def maxExponent : Nat := 1024

/-- An operation that only the code of a matcher may use. -/
private def inMatcher (p : Primitive) : Primitive := {p with matcherOnly := true}

/-- `a ^ n` for a constant `n`; `reduce` is applied to every product. -/
private def power (reduce : NodeId → Build NodeId := pure) : Primitive := p #[.int, .constant] .int fun args => do
  let some n ← Build.constInt? args[1]! | throw "an exponent is not constant"
  if n > maxExponent then throw s!"uses a power with the exponent {n}; the limit is {maxExponent}"
  let mut out ← reduce (← Build.constInt 1)
  for _ in [0:n.toNat] do out ← reduce (← Build.mul out args[0]!)
  return out

private def absolute (a : NodeId) : Build NodeId := do
  let range := (← Build.info a).range
  if range.nonneg then return a
  if range.neg.nonneg then return ← Build.neg a
  Build.intMax a (← Build.neg a)

/-- The Euclidean quotient. It is the truncated one for a dividend that is not negative. -/
private def quotient (a b : NodeId) : Build NodeId := do
  if (← Build.info a).range.nonneg then Build.tdiv a b else Build.ediv a b

/-- The Euclidean remainder, as `quotient`. -/
private def remainder (a b : NodeId) : Build NodeId := do
  if (← Build.info a).range.nonneg then Build.tmod a b else Build.emod a b

private def comparisons : List (String × Primitive) := [
  ("decEq", int2 Build.equal .bool), ("decLt", int2 Build.intLt .bool), ("decLe", int2 Build.intLe .bool)]

private def natural : List (String × Primitive) := comparisons ++ [
  ("add", int2 Build.add),
  ("sub", int2 fun a b => do Build.clampNat (← Build.sub a b)),
  ("mul", int2 Build.mul),
  ("div", int2 quotient),
  ("mod", int2 remainder),
  ("pow", power),
  ("pred", int1 fun a => do Build.clampNat (← Build.sub a (← Build.constInt 1))),
  ("min", int2 Build.intMin),
  ("max", int2 Build.intMax),
  ("beq", int2 Build.equal .bool),
  ("ble", int2 Build.intLe .bool),
  ("blt", int2 Build.intLt .bool)]

private def integer : List (String × Primitive) := comparisons ++ [
  ("add", int2 Build.add),
  ("sub", int2 Build.sub),
  ("mul", int2 Build.mul),
  ("neg", int1 Build.neg),
  ("tdiv", int2 Build.tdiv),
  ("tmod", int2 Build.tmod),
  ("ediv", int2 quotient),
  ("emod", int2 remainder),
  ("pow", power),
  ("toNat", int1 Build.clampNat),
  ("natAbs", int1 absolute)]

private def boolean : List (String × Primitive) := [
  ("not", p #[.bool] .bool fun args => Build.not args[0]!),
  ("xor", p #[.bool, .bool] .bool fun args => do Build.not (← Build.boolEq args[0]! args[1]!)),
  ("beq", p #[.bool, .bool] .bool fun args => Build.boolEq args[0]! args[1]!),
  ("decEq", p #[.bool, .bool] .bool fun args => Build.boolEq args[0]! args[1]!)]

private def text : List (String × Primitive) := [
  ("decEq", str2 Build.strEq),
  ("decidableLT", str2 Build.strLt),
  ("decLE", str2 Build.strLe),
  ("append", str2 Build.strAppend .string),
  ("length", p #[.str] .int fun args => Build.strLength args[0]!),
  ("utf8ByteSize", p #[.str] .int fun args => Build.strByteSize args[0]!),
  ("isPrefixOf", str2 fun a b => Build.startsWith b a),
  ("isEmpty", p #[.str] .bool fun args => do Build.strEq args[0]! (← Build.constStr ""))]

private def widths : List Nat := [8, 16, 32, 64]

/-- The operations of a fixed-width type. The result of the exact operation is wrapped to the width. -/
private def fixedWidth (w : Nat) (signed : Bool) : List (String × Primitive) :=
  let wrap := Build.wrap w signed
  let wrapped (f : NodeId → NodeId → Build NodeId) : Primitive := int2 fun a b => do wrap (← f a b)
  let own := if signed then "Int" else "UInt"
  let other := if signed then "UInt" else "Int"
  let common := comparisons ++ [
    ("add", wrapped Build.add),
    ("sub", wrapped Build.sub),
    ("mul", wrapped Build.mul),
    ("neg", int1 fun a => do wrap (← Build.neg a)),
    ("pow", power wrap),
    ("ofNat", int1 wrap),
    ("ofInt", int1 wrap)]
  let casts := (widths.filter fun v => v != w).map fun v => (s!"to{own}{v}", int1 (Build.wrap v signed))
  let special := if signed then [
      ("div", wrapped Build.tdiv),
      ("mod", wrapped Build.tmod),
      ("abs", int1 fun a => do wrap (← absolute a)),
      ("toInt", int1 pure),
      ("toNatClampNeg", int1 Build.clampNat),
      ("ofIntClamp", int1 fun a => do
        let {lo, hi} := Leanfran.Synth.Interval.signedBounds w
        Build.intMax (← Build.constInt lo) (← Build.intMin a (← Build.constInt hi))),
      ("ofIntLE", p #[.int, .skip, .skip] .int fun args => wrap args[0]!),
      (s!"ofUInt{w}", int1 wrap)]
    else [
      ("div", wrapped quotient),
      ("mod", wrapped remainder),
      ("toNat", int1 pure),
      ("ofNatLT", p #[.int, .skip] .int fun args => wrap args[0]!),
      ("ofBitVec", inMatcher (int1 pure))]
  common ++ casts ++ special ++ [(s!"to{other}{w}", int1 (Build.wrap w !signed))]

/-- Lean compiles a match of a signed number with literals to comparisons of its `BitVec`, whose value is the unsigned
number of its bits. Only the code of a matcher may use these operations. -/
private def bitVec : List (String × Primitive) := [
  ("decEq", inMatcher <| p #[.constant, .int, .int] .bool fun args => do
    discard <| width args[0]!
    Build.equal args[1]! args[2]!),
  ("ofNat", inMatcher <| p #[.constant, .int] .int fun args => do
    Build.wrap (← width args[0]!) false args[1]!)]
where
  /-- The width of a `BitVec`, which is that of a fixed-width type. -/
  width (node : NodeId) : Build Nat := do
    let some w ← Build.constInt? node | throw "the width of a `BitVec` is not constant"
    unless widths.contains w.toNat do throw s!"uses a `BitVec` of {w} bits, which has no DynamoDB representation"
    return w.toNat

def table : Leanfran.Synth.Table IrSort NodeId Graph :=
  Leanfran.Synth.primitiveTable {
    natural, integer, boolean, text, bitVec, signedWidths := widths, unsignedWidths := widths, fixedWidth }

/-- The instance with which `String.startsWith` takes a `String` as its pattern. -/
def stringPattern : Name := ``String.Slice.Pattern.ForwardSliceSearcher.instForwardPattern_1

private def signedTypes : List String := widths.map fun w => s!"Int{w}"
private def unsignedTypes : List String := widths.map fun w => s!"UInt{w}"
private def numberTypes : List String := ["Nat", "Int"] ++ signedTypes ++ unsignedTypes

private def bitwise : List String :=
  ["land", "lor", "xor", "not", "lnot", "complement", "shiftLeft", "shiftRight", "testBit", "log2", "bitwise"]

private def floating : String := "floating point has no exact DynamoDB translation"
private def platform : String := "its width depends on the platform"
private def noText : String := "only comparisons, `++`, `length`, `utf8ByteSize`, `isEmpty`, `isPrefixOf` and `startsWith` " ++
  "with a `String` have a DynamoDB translation"

/-- Why a function of the library has no DynamoDB translation. -/
def reason? (name : Name) : Option String :=
  match (privateToUserName name).components with
  | root :: rest =>
    let root := root.toString
    let op := (rest.head?.map fun n => n.toString).getD ""
    match root with
    -- The machine evaluates the comparison and `startsWith`.
    | "String" | "Substring" => if root == "String" && ["compare", "startsWith"].contains op then none else some noText
    | "Char" => some "a `Char` has no DynamoDB representation"
    | "BitVec" =>
      -- The code of such a match reads the number in the `BitVec`.
      if op == "casesOn" then some "a match of a fixed-width number has no negative literals here; match on its `toInt`"
      else some "a `BitVec` has no DynamoDB representation"
    | "Float" | "Float32" => some floating
    | "USize" | "ISize" | "System" => some platform
    | "Array" | "ByteArray" | "FloatArray" | "Vector" | "Subarray" => some "the length of the value is dynamic"
    | "IO" | "ST" | "EST" | "EIO" | "BaseIO" => some "`IO` has side effects"
    | "panic" | "panicCore" | "panicWithPos" | "panicWithPosWithDecl" => some "it may panic"
    | _ =>
      if root != "Bool" && !numberTypes.contains root then none
      else if root != "Bool" && bitwise.contains op then some "bitwise operations and shifts have no DynamoDB translation"
      else match op with
        | "toUSize" | "toISize" => some platform
        | "toFloat" | "toFloat32" => some floating
        | "toBitVec" | "toFin" | "ofBitVec" | "ofFin" => some "the representation of a number has no DynamoDB translation"
        | "repr" | "toDigits" => some "the text of a number has no DynamoDB translation"
        | _ => none
  | [] => none

/-- The field of `IntN` is the `UIntN` with the same bits, and that of `UIntN` is a `BitVec`. Only a matcher reads it. -/
def view? (type : Name) : Option (NodeId → Build NodeId) :=
  let find (kind : String) := widths.find? fun w => type == Name.mkSimple s!"{kind}{w}"
  match find "Int", find "UInt" with
  | some w, _ => some (Build.wrap w false)
  | none, some _ => some pure
  | none, none => none

/-- Types with values of the graph, or without any, whose constructors and fields the machine does not evaluate. -/
def isOpaque (type : Name) : Bool :=
  let name := type.toString
  signedTypes.contains name || unsignedTypes.contains name ||
    ["String", "Char", "BitVec", "USize", "ISize", "Float", "Float32", "Array", "ByteArray"].contains name

export Leanfran.Synth.Audit (allowedAxioms)

def library : CoreM Library :=
  Leanfran.Synth.Audit.library "DynamoDB" (fun name matcher =>
    name == ``String.startsWith || name == stringPattern ||
      (table.get? name).any fun p => matcher || !p.matcherOnly) reason? isOpaque

def checkPrimitives : CoreM Unit :=
  Leanfran.Synth.checkPrimitives table (fun
    | .bool => .bool
    | .int => .int
    | .string => .str) numberTypes

end Domain
end LeanDynamo
