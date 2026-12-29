import LeanSql.Ir
import Leanfran.Synth.Library
import Leanfran.Synth.Audit
import Leanfran.Names

/-! The operations of Lean 4.37.1 that become nodes of the graph, and the reasons for those that do not.

The table has only concrete functions such as `Int32.add`, never `HAdd.hAdd` or another method of a class. The machine
unfolds a method to the function of its instance, so an instance of the user is evaluated by its own definition. -/

open Lean

namespace LeanSql

abbrev Library := Leanfran.Synth.Library
abbrev ArgKind := Leanfran.Synth.ArgKind
abbrev Primitive := Leanfran.Synth.Primitive IrSort NodeId Graph

namespace Build

def const? (id : NodeId) : Build (Option Val) := return match (← info id).op with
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
  if (← info a).iv.lo ≥ 0 then return a
  intMax a (← constInt 0)

/-- Whether a number is a constant, or an `ite` with at most `fuel` nested branches that are constants. -/
private def isTable (id : NodeId) : Nat → Build Bool
  | 0 => return false
  | fuel + 1 => do
    match (← info id).op with
    | .constInt _ => return true
    | .ite _ t e => return (← isTable t fuel) && (← isTable e fuel)
    | _ => return false

/-- A comparison, or its value when the intervals of the operands decide it. -/
def decideEq (a b : NodeId) : Build NodeId := do
  let x := (← info a).iv
  let y := (← info b).iv
  if a == b then return ← constBool true
  if x.hi < y.lo || y.hi < x.lo then return ← constBool false
  intEq a b

def decideLt (a b : NodeId) : Build NodeId := do
  let x := (← info a).iv
  let y := (← info b).iv
  if x.hi < y.lo then return ← constBool true
  if a == b || y.hi ≤ x.lo then return ← constBool false
  intLt a b

def decideLe (a b : NodeId) : Build NodeId := do
  let x := (← info a).iv
  let y := (← info b).iv
  if a == b || x.hi ≤ y.lo then return ← constBool true
  if y.hi < x.lo then return ← constBool false
  intLe a b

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
    let factOp := (← info fact).op
    match (← info goal).op with
    | .not a => return (← decided fact a fuel).map (!·)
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
  if ← decided a b searchDepth <&> (· == some true) then return b
  if ← decided b a searchDepth <&> (· == some true) then return a
  or a b

/-- `!a`, where a conjunction or a disjunction of negations becomes one without them. -/
def negate (a : NodeId) (fuel : Nat := 64) : Build NodeId := do
  match fuel, (← info a).op with
  | fuel + 1, .and x y => if (← negated x) || (← negated y) then disj (← negate x fuel) (← negate y fuel) else not a
  | fuel + 1, .or x y => if (← negated x) && (← negated y) then conj (← negate x fuel) (← negate y fuel) else not a
  | _, _ => not a
where
  negated (a : NodeId) : Build Bool := return (← info a).op matches .not _

/-- `if c then a else b` with the shorter forms on Booleans and those of a minimum and a maximum. -/
partial def mux (c a b : NodeId) : Build NodeId := do
  if let some c := ← constBool? c then return if c then a else b
  if a == b then return a
  match (← info c).op with
  | .not c => return ← mux c b a
  | .intLe x y | .intLt x y =>
    if a == x && b == y then return ← intMin x y
    if a == y && b == x then return ← intMax x y
  | _ => pure ()
  unless (← info a).sort == .bool do return ← ite c a b
  match ← constBool? a, ← constBool? b with
  | some true, some false => return c
  | some false, some true => negate c
  | some true, _ => disj c b
  | some false, _ => conj (← negate c) b
  | _, some false => conj c a
  | _, some true => disj (← negate c) a
  | none, none => ite c a b

/-- `a == b`. A constructor number has a constant for each case, so a comparison with one becomes a condition. -/
partial def equal (a b : NodeId) : Build NodeId := do
  match (← info a).op, (← info b).op with
  | .ite c t e, .constInt _ => if ← isTable a 16 then return ← mux c (← equal t b) (← equal e b)
  | .constInt _, .ite .. => return ← equal b a
  | _, _ => pure ()
  decideEq a b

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
  if let some base ← Build.constInt? args[0]! then
    if base.natAbs ≤ 1 || n.toNat * (base.natAbs.log2 + 1) ≤ maxIntervalBits then
      return ← reduce (← Build.constInt (if base == 1 then 1 else if base == 0 && n > 0 then 0
        else if base == -1 then (if n % 2 == 0 then 1 else -1) else base ^ n.toNat))
  let mut out ← reduce (← Build.constInt 1)
  for _ in [0:n.toNat] do out ← reduce (← Build.mul out args[0]!)
  return out

private def absolute (a : NodeId) : Build NodeId := do
  let iv := (← Build.info a).iv
  if iv.lo ≥ 0 then return a
  if iv.hi ≤ 0 then return ← Build.neg a
  Build.intMax a (← Build.clampNat (← Build.neg a))

/-- The Euclidean quotient. It is the truncated one for a dividend that is not negative, whose SQL is shorter. -/
private def quotient (a b : NodeId) : Build NodeId := do
  if (← Build.info a).iv.lo ≥ 0 then Build.tdiv a b else Build.ediv a b

/-- The Euclidean remainder, as `quotient`. -/
private def remainder (a b : NodeId) : Build NodeId := do
  if (← Build.info a).iv.lo ≥ 0 then Build.tmod a b else Build.emod a b

private def comparisons : List (String × Primitive) := [
  ("decEq", int2 Build.equal .bool), ("decLt", int2 Build.decideLt .bool), ("decLe", int2 Build.decideLe .bool)]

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
  ("ble", int2 Build.decideLe .bool),
  ("blt", int2 Build.decideLt .bool)]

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
  ("length", p #[.str] .int fun args => Build.strCharLen args[0]!),
  ("utf8ByteSize", p #[.str] .int fun args => Build.strByteLen args[0]!),
  ("isEmpty", p #[.str] .bool fun args => do Build.strEq args[0]! (← Build.constStr ""))]

/-- The operations of a fixed-width type. The result of the exact operation is wrapped to the width. -/
private def fixedWidth (w : Nat) (signed : Bool) : List (String × Primitive) :=
  let wrap := Build.wrap w signed
  let wrapped (f : NodeId → NodeId → Build NodeId) : Primitive := int2 fun a b => do wrap (← f a b)
  let other := if signed then "UInt" else "Int"
  let common := comparisons ++ [
    ("add", wrapped Build.add),
    ("sub", wrapped Build.sub),
    ("mul", wrapped Build.mul),
    ("neg", int1 fun a => do wrap (← Build.neg a)),
    ("pow", power wrap),
    ("ofNat", int1 wrap),
    ("ofInt", int1 wrap)]
  let widths := ([8, 16, 32] ++ if signed then [64] else []).filter (· != w)
  let casts := widths.map fun v => (s!"to{if signed then "Int" else "UInt"}{v}", int1 (Build.wrap v signed))
  let own := if signed then [
      ("div", wrapped Build.tdiv),
      ("mod", wrapped Build.tmod),
      ("abs", int1 fun a => do wrap (← absolute a)),
      ("toInt", int1 pure),
      ("toNatClampNeg", int1 Build.clampNat),
      ("ofIntClamp", int1 fun a => do
        let {lo, hi} := Interval.signedBounds w
        Build.intMax (← Build.constInt lo) (← Build.intMin a (← Build.constInt hi))),
      ("ofIntLE", p #[.int, .skip, .skip] .int fun args => wrap args[0]!)]
    else [
      ("div", wrapped quotient),
      ("mod", wrapped remainder),
      ("toNat", int1 pure),
      ("ofNatLT", p #[.int, .skip] .int fun args => wrap args[0]!)]
  let reinterpreted := if signed && w == 64 then [("ofUInt64", inMatcher (int1 pure))] else
    [(s!"to{other}{w}", int1 (Build.wrap w !signed))] ++
      if signed then [(s!"ofUInt{w}", int1 wrap)] else [("ofBitVec", inMatcher (int1 pure))]
  common ++ casts ++ own ++ reinterpreted

/-- Lean compiles a match of a signed number with literals to comparisons of its `BitVec`. The value of a `BitVec` is
the unsigned number of its bits, but that of a `BitVec 64` is the signed one, which fits in the types of SQL. Only the
code of a matcher may use these operations, and no other operation of a `BitVec` or a `UInt64` has a translation, so that
no code depends on the choice. -/
private def bitVec : List (String × Primitive) := [
  ("decEq", inMatcher <| p #[.constant, .int, .int] .bool fun args => do
    discard <| width args[0]!
    Build.equal args[1]! args[2]!),
  ("ofNat", inMatcher <| p #[.constant, .int] .int fun args => do
    let w ← width args[0]!
    Build.wrap w (w == 64) args[1]!)]
where
  /-- The width of a `BitVec`, which is that of a fixed-width type. -/
  width (node : NodeId) : Build Nat := do
    let some w ← Build.constInt? node | throw "the width of a `BitVec` is not constant"
    unless [8, 16, 32, 64].contains w do throw s!"uses a `BitVec` of {w} bits, which has no SQL representation"
    return w.toNat

private def signedWidths : List Nat := [8, 16, 32, 64]
private def unsignedWidths : List Nat := [8, 16, 32]

def table : Leanfran.Synth.Table IrSort NodeId Graph :=
  Leanfran.Synth.primitiveTable {
    natural, integer, boolean, text, bitVec, signedWidths, unsignedWidths, fixedWidth
    extra := [("UInt64", [("ofBitVec", inMatcher (int1 pure))])] }

private def signedTypes : List String := signedWidths.map (s!"Int{·}")
private def unsignedTypes : List String := unsignedWidths.map (s!"UInt{·}")
private def numberTypes : List String := ["Nat", "Int"] ++ signedTypes ++ unsignedTypes

private def bitwise : List String :=
  ["land", "lor", "xor", "not", "lnot", "complement", "shiftLeft", "shiftRight", "testBit", "log2", "bitwise"]

private def floating : String := "floating point has no exact SQL translation"
private def unsigned64 : String := "no SQL integer type holds the values of `UInt64`"
private def platform : String := "its width depends on the platform"
private def bits : String := "bitwise operations and shifts have no SQL translation"

def stringPattern : Name := ``String.Slice.Pattern.ForwardSliceSearcher.instForwardPattern_1

private def noText : String := "only comparisons, `++`, `length`, `utf8ByteSize`, `isEmpty` and `startsWith` of strings have an SQL translation"
private def noDigits : String := "the text of a number has no SQL translation"

/-- Why a function of the library has no SQL translation. -/
def reason? (name : Name) : Option String :=
  match (privateToUserName name).components with
  | root :: rest =>
    let root := root.toString
    let op := (rest.head?.map (·.toString)).getD ""
    match root with
    -- The machine handles comparison and prefix patterns.
    | "String" | "Substring" => if root == "String" && ["compare", "startsWith"].contains op then none else some noText
    | "Char" => some "a `Char` has no SQL representation"
    | "BitVec" =>
      -- The code of such a match reads the number in the `BitVec`.
      if op == "casesOn" then some "a match of a fixed-width number has no negative literals in SQL; match on its `toInt`"
      else some "a `BitVec` has no SQL representation"
    | "Float" | "Float32" => some floating
    | "UInt64" => if op == "casesOn" then none else some unsigned64
    | "USize" | "ISize" | "System" => some platform
    | "Array" | "ByteArray" | "FloatArray" | "Vector" | "Subarray" => some "the length of the value is dynamic"
    | "IO" | "ST" | "EST" | "EIO" | "BaseIO" => some "`IO` has side effects"
    | "panic" | "panicCore" | "panicWithPos" | "panicWithPosWithDecl" => some "it may panic"
    | _ =>
      if root != "Bool" && !numberTypes.contains root then none
      else if root != "Bool" && bitwise.contains op then some bits
      else match op with
        | "toUInt64" | "ofUInt64" => some unsigned64
        | "toUSize" | "toISize" => some platform
        | "toFloat" | "toFloat32" => some floating
        | "toBitVec" | "toFin" | "ofBitVec" | "ofFin" => some "the representation of a number has no SQL translation"
        | "repr" | "toDigits" => some noDigits
        | _ => none
  | [] => none

/-- The field of `IntN` is the `UIntN` with the same bits, and that of `UIntN` is a `BitVec`. Only a matcher reads it. -/
def view? (type : Name) : Option (NodeId → Build NodeId) :=
  let find (prefix_ : String) (widths : List Nat) := widths.find? fun w => type == Name.mkSimple s!"{prefix_}{w}"
  match find "Int" signedWidths, find "UInt" (64 :: unsignedWidths) with
  | some w, _ => some (if w == 64 then pure else Build.wrap w false)
  | none, some _ => some pure
  | none, none => none

/-- Types with values of the graph, or without any, whose constructors and fields the machine does not evaluate. -/
def isOpaque (type : Name) : Bool :=
  let name := type.toString
  signedTypes.contains name || unsignedTypes.contains name ||
    ["String", "Char", "BitVec", "UInt64", "USize", "ISize", "Float", "Float32", "Array", "ByteArray"].contains name

export Leanfran.Synth.Audit (allowedAxioms)

def library : CoreM Library :=
  Leanfran.Synth.Audit.library "SQL" (fun name matcher =>
    name == ``String.startsWith || name == stringPattern ||
    (table.get? name).any fun p => matcher || !p.matcherOnly) reason? isOpaque fun s =>
      if s.contains '\x00' then some "a string constant with the character U+0000 has no SQL value" else none

def checkPrimitives : CoreM Unit :=
  Leanfran.Synth.checkPrimitives table (fun
    | .bool => .bool
    | .int => .int
    | .string => .str) numberTypes

end Domain
end LeanSql
