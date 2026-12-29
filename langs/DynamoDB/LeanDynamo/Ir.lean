import Leanfran.Synth.Interval
import Lean.Data.Name
import Std.Data.HashMap

/-! A typed graph of total operations. A node is an item node if it depends on an attribute of the stored item, and a
request node otherwise. Only the client evaluates request nodes, so DynamoDB never computes with them. -/

namespace LeanDynamo

export Leanfran.Synth (Interval)

/-- The integers from `lo?` to `hi?`. A missing bound is infinite. -/
structure Range where
  lo? : Option Int := none
  hi? : Option Int := none
  deriving BEq, DecidableEq, Hashable, Inhabited, Repr

namespace Range

def all : Range := {}
def natural : Range := {lo? := some 0}
def const (n : Int) : Range := {lo? := some n, hi? := some n}
def ofInterval (a : Interval) : Range := {lo? := some a.lo, hi? := some a.hi}
def interval? (a : Range) : Option Interval := return ⟨← a.lo?, ← a.hi?⟩
def nonneg (a : Range) : Bool := a.lo?.any (fun n => 0 ≤ n)

/-- Whether `a` lies in `b`. -/
def within (a b : Range) : Bool :=
  b.lo?.all (fun lo => a.lo?.any fun n => lo ≤ n) && b.hi?.all (fun hi => a.hi?.any fun n => n ≤ hi)

/-- Whether every number of `a` is below every number of `b`. -/
def below (a b : Range) : Bool := a.hi?.any fun hi => b.lo?.any fun n => hi < n

/-- Whether no number of `a` is above one of `b`. -/
def atMost (a b : Range) : Bool := a.hi?.any fun hi => b.lo?.any fun n => hi ≤ n

private def both (f : Int → Int → Int) (a b : Option Int) : Option Int := return f (← a) (← b)

private def either (f : Int → Int → Int) : Option Int → Option Int → Option Int
  | some a, some b => some (f a b)
  | a, b => a <|> b

def add (a b : Range) : Range := {lo? := both Int.add a.lo? b.lo?, hi? := both Int.add a.hi? b.hi?}
def neg (a : Range) : Range := {lo? := a.hi?.map Int.neg, hi? := a.lo?.map Int.neg}
def sub (a b : Range) : Range := a.add b.neg
def join (a b : Range) : Range := {lo? := both min a.lo? b.lo?, hi? := both max a.hi? b.hi?}
def intMin (a b : Range) : Range := {lo? := both min a.lo? b.lo?, hi? := either min a.hi? b.hi?}
def intMax (a b : Range) : Range := {lo? := either max a.lo? b.lo?, hi? := both max a.hi? b.hi?}

/-- The rule of `Interval` for finite operands, and `other` for the rest. -/
private def finite (f : Interval → Interval → Interval) (other : Range → Range → Range) (a b : Range) : Range :=
  match a.interval?, b.interval? with
  | some x, some y => ofInterval (f x y)
  | _, _ => other a b

def mul : Range → Range → Range := finite .mul fun a b => if a.nonneg && b.nonneg then natural else all

/-- A quotient and a remainder of natural numbers are not above the dividend, also for the divisor 0. -/
private def divided (a b : Range) : Range := if a.nonneg && b.nonneg then {lo? := some 0, hi? := a.hi?} else all

def tdiv : Range → Range → Range := finite .tdiv divided
def ediv : Range → Range → Range := finite .ediv divided
def tmod : Range → Range → Range := finite .tmod divided
def emod : Range → Range → Range := finite .emod divided

def ofWidth (w : Nat) (signed : Bool) : Range := ofInterval (.wrapBounds w signed)

end Range

inductive IrSort where
  | bool
  | int
  | string
  deriving BEq, DecidableEq, Hashable, Inhabited, Repr

/-- The type of a parameter without its `Option`. -/
inductive Scalar where
  | bool
  | string
  | nat
  | int
  | fixed (w : Nat) (signed : Bool)
  | enumeration (type : Lean.Name) (constructors : List String)
  deriving BEq, Hashable, Inhabited, Repr

namespace Scalar

def sort : Scalar → IrSort
  | .bool => .bool
  | .string | .enumeration .. => .string
  | .nat | .int | .fixed .. => .int

/-- The type descriptor of the attribute value. -/
def ddbType : Scalar → String
  | .bool => "BOOL"
  | .string | .enumeration .. => "S"
  | .nat | .int | .fixed .. => "N"

def range : Scalar → Range
  | .nat => .natural
  | .fixed w signed => .ofWidth w signed
  | _ => .all

end Scalar

/-- `item` tells an attribute of the stored item from a request parameter. -/
structure Param where
  segments : Array String
  name : String
  leanType : String
  scalar : Scalar
  optional : Bool
  item : Bool
  deriving BEq, Inhabited, Repr

abbrev NodeId := Nat

/-- `param` is the payload of a parameter, which is `false`, 0, `""` or the first constructor for `none`, and `present`
tells whether an `Option` parameter is `some`. -/
inductive Op where
  | constBool (b : Bool)
  | constInt (n : Int)
  | constStr (s : String)
  | param (idx : Nat) (scalar : Scalar) (item : Bool)
  | present (idx : Nat) (item : Bool)
  | not (a : NodeId)
  | and (a b : NodeId)
  | or (a b : NodeId)
  | boolEq (a b : NodeId)
  | add (a b : NodeId)
  | sub (a b : NodeId)
  | mul (a b : NodeId)
  | neg (a : NodeId)
  | intMin (a b : NodeId)
  | intMax (a b : NodeId)
  | tdiv (a b : NodeId)
  | tmod (a b : NodeId)
  | ediv (a b : NodeId)
  | emod (a b : NodeId)
  | wrap (w : Nat) (signed : Bool) (a : NodeId)
  | intEq (a b : NodeId)
  | intLe (a b : NodeId)
  | strEq (a b : NodeId)
  | strLe (a b : NodeId)
  | strAppend (a b : NodeId)
  | strLength (a : NodeId)
  | strByteSize (a : NodeId)
  | startsWith (a b : NodeId)
  | ite (c t e : NodeId)
  deriving BEq, Hashable, Inhabited, Repr

def Op.operands : Op → List NodeId
  | .constBool _ | .constInt _ | .constStr _ | .param .. | .present .. => []
  | .not a | .neg a | .wrap _ _ a | .strLength a | .strByteSize a => [a]
  | .and a b | .or a b | .boolEq a b | .add a b | .sub a b | .mul a b | .intMin a b | .intMax a b | .tdiv a b
  | .tmod a b | .ediv a b | .emod a b | .intEq a b | .intLe a b | .strEq a b | .strLe a b | .strAppend a b
  | .startsWith a b => [a, b]
  | .ite c t e => [c, t, e]

inductive Val where
  | bool (b : Bool)
  | int (n : Int)
  | str (s : String)
  deriving BEq, DecidableEq, Inhabited, Repr

def Val.op : Val → Op
  | .bool b => .constBool b
  | .int n => .constInt n
  | .str s => .constStr s

/-- The value of the low `w` bits of `n` in two's complement. -/
def wrapInt (w : Nat) (signed : Bool) (n : Int) : Int :=
  if signed then Int.bmod n (2 ^ w) else n % 2 ^ w

/-- The value of an operation with constant operands. -/
def Op.apply (op : Op) (args : List Val) : Option Val :=
  match op, args with
  | .not _, [.bool a] => some (.bool !a)
  | .and .., [.bool a, .bool b] => some (.bool (a && b))
  | .or .., [.bool a, .bool b] => some (.bool (a || b))
  | .boolEq .., [.bool a, .bool b] => some (.bool (a == b))
  | .add .., [.int a, .int b] => some (.int (a + b))
  | .sub .., [.int a, .int b] => some (.int (a - b))
  | .mul .., [.int a, .int b] => some (.int (a * b))
  | .neg _, [.int a] => some (.int (-a))
  | .intMin .., [.int a, .int b] => some (.int (min a b))
  | .intMax .., [.int a, .int b] => some (.int (max a b))
  | .tdiv .., [.int a, .int b] => some (.int (a.tdiv b))
  | .tmod .., [.int a, .int b] => some (.int (a.tmod b))
  | .ediv .., [.int a, .int b] => some (.int (a.ediv b))
  | .emod .., [.int a, .int b] => some (.int (a.emod b))
  | .wrap w signed _, [.int a] => some (.int (wrapInt w signed a))
  | .intEq .., [.int a, .int b] => some (.bool (a == b))
  | .intLe .., [.int a, .int b] => some (.bool (a ≤ b))
  | .strEq .., [.str a, .str b] => some (.bool (a == b))
  | .strLe .., [.str a, .str b] => some (.bool (a ≤ b))
  | .strAppend .., [.str a, .str b] => some (.str (a ++ b))
  | .strLength _, [.str a] => some (.int a.length)
  | .strByteSize _, [.str a] => some (.int a.utf8ByteSize)
  | .startsWith .., [.str a, .str b] => some (.bool (a.startsWith b))
  | _, _ => none

/-- A node with its sort, its range if it is an integer, and whether it depends on the stored item. -/
structure NodeInfo where
  op : Op
  sort : IrSort
  range : Range := .all
  item : Bool := false
  deriving Inhabited, Repr

/-- The operands of a node come before it, and equal nodes are shared. Only the functions of `Build` add nodes. -/
structure Graph where
  private mk ::
  nodes : Array NodeInfo
  index : Std.HashMap Op NodeId

def Graph.empty : Graph := ⟨#[], {}⟩

instance : Inhabited Graph := ⟨.empty⟩

def maxIrNodes : Nat := 200000

/-- The limit for a constant, which keeps repeated multiplication from exhausting the memory. -/
def maxIntegerBits : Nat := 4096

/-- The limit for the bytes of a string constant. -/
def maxStringBytes : Nat := 65536

abbrev Build := StateT Graph (Except String)

namespace Build

def info (id : NodeId) : Build NodeInfo := do
  let some n := (← get).nodes[id]? | throw s!"the node {id} does not exist"
  return n

def op (id : NodeId) : Build Op := return (← info id).op
def isItem (id : NodeId) : Build Bool := return (← info id).item

private def push (op : Op) (sort : IrSort) (range : Range := .all) (item : Bool := false) : Build NodeId := do
  if let some id := (← get).index[op]? then return id
  let bits (n? : Option Int) : Nat := (n?.map fun n => n.natAbs.log2).getD 0
  if max (bits range.lo?) (bits range.hi?) ≥ maxIntegerBits then
    throw s!"needs an integer of more than {maxIntegerBits} bits"
  let id := (← get).nodes.size
  if id ≥ maxIrNodes then throw s!"needs more than {maxIrNodes} IR nodes"
  modify fun g => ⟨g.nodes.push {op, sort, range, item}, g.index.insert op id⟩
  return id

def constBool (b : Bool) : Build NodeId := push (.constBool b) .bool
def constInt (n : Int) : Build NodeId := push (.constInt n) .int (.const n)

def constStr (s : String) : Build NodeId := do
  if s.utf8ByteSize > maxStringBytes then
    throw s!"a string constant has {s.utf8ByteSize} bytes; the limit is {maxStringBytes}"
  push (.constStr s) .string

def constVal : Val → Build NodeId
  | .bool b => constBool b
  | .int n => constInt n
  | .str s => constStr s

/-- The payload of the parameter `idx`. -/
def param (idx : Nat) (p : Param) : Build NodeId :=
  push (.param idx p.scalar p.item) p.scalar.sort p.scalar.range p.item

def present (idx : Nat) (p : Param) : Build NodeId := push (.present idx p.item) .bool .all p.item

private def const? (n : NodeInfo) : Option Val :=
  match n.op with
  | .constBool b => some (.bool b)
  | .constInt n => some (.int n)
  | .constStr s => some (.str s)
  | _ => none

/-- Adds an operation, or the constant that it computes from constants. -/
private def node (op : Op) (args : List IrSort) (sort : IrSort) (range : List Range → Range := fun _ => .all) :
    Build NodeId := do
  let infos ← op.operands.mapM info
  unless infos.map (fun i => i.sort) == args do throw s!"an operand has the wrong sort in {repr op}"
  if let some vals := infos.mapM const? then
    if let some v := op.apply vals then return ← constVal v
  push op sort (range (infos.map fun i => i.range)) (infos.any fun i => i.item)

private def int2 (op : Op) (f : Range → Range → Range) : Build NodeId := node op [.int, .int] .int fun
  | [a, b] => f a b
  | _ => .all

private def isInt (id : NodeId) (n : Int) : Build Bool := return (← info id).op == .constInt n
private def isBool (id : NodeId) (b : Bool) : Build Bool := return (← info id).op == .constBool b

/-- Throws unless `id` has the sort, so that an identity does not hide a wrong operand. -/
private def expect (id : NodeId) (sort : IrSort) : Build Unit := do
  unless (← info id).sort == sort do throw s!"the node {id} has the wrong sort"

def not (a : NodeId) : Build NodeId := do
  if let .not b := ← op a then return b
  node (.not a) [.bool] .bool

def and (a b : NodeId) : Build NodeId := do
  expect a .bool; expect b .bool
  if (← isBool a true) || a == b then return b
  if ← isBool b true then return a
  if (← isBool a false) || (← isBool b false) then return ← constBool false
  node (.and a b) [.bool, .bool] .bool

def or (a b : NodeId) : Build NodeId := do
  expect a .bool; expect b .bool
  if (← isBool a false) || a == b then return b
  if ← isBool b false then return a
  if (← isBool a true) || (← isBool b true) then return ← constBool true
  node (.or a b) [.bool, .bool] .bool

def boolEq (a b : NodeId) : Build NodeId := do
  expect a .bool; expect b .bool
  if a == b then return ← constBool true
  if ← isBool a true then return b
  if ← isBool b true then return a
  if ← isBool a false then return ← not b
  if ← isBool b false then return ← not a
  node (.boolEq a b) [.bool, .bool] .bool

def add (a b : NodeId) : Build NodeId := do
  expect a .int; expect b .int
  if ← isInt a 0 then return b
  if ← isInt b 0 then return a
  int2 (.add a b) .add

def sub (a b : NodeId) : Build NodeId := do
  expect a .int; expect b .int
  if ← isInt b 0 then return a
  int2 (.sub a b) .sub

def mul (a b : NodeId) : Build NodeId := do
  expect a .int; expect b .int
  if ← isInt a 1 then return b
  if ← isInt b 1 then return a
  if (← isInt a 0) || (← isInt b 0) then return ← constInt 0
  int2 (.mul a b) .mul

def neg (a : NodeId) : Build NodeId := node (.neg a) [.int] .int fun
  | [a] => a.neg
  | _ => .all

def intMin (a b : NodeId) : Build NodeId := int2 (.intMin a b) .intMin
def intMax (a b : NodeId) : Build NodeId := int2 (.intMax a b) .intMax
def tdiv (a b : NodeId) : Build NodeId := int2 (.tdiv a b) .tdiv
def tmod (a b : NodeId) : Build NodeId := int2 (.tmod a b) .tmod
def ediv (a b : NodeId) : Build NodeId := int2 (.ediv a b) .ediv
def emod (a b : NodeId) : Build NodeId := int2 (.emod a b) .emod

/-- The low `w` bits in two's complement; `a` itself when its range has only values of that width. -/
def wrap (w : Nat) (signed : Bool) (a : NodeId) : Build NodeId := do
  expect a .int
  let bounds := Range.ofWidth w signed
  if (← info a).range.within bounds then return a
  node (.wrap w signed a) [.int] .int fun _ => bounds

/-- `a == b`, with a constant on the right. -/
def intEq (a b : NodeId) : Build NodeId := do
  let x ← info a
  let y ← info b
  if a == b then return ← constBool true
  if x.range.below y.range || y.range.below x.range then return ← constBool false
  if x.op matches .constInt _ then node (.intEq b a) [.int, .int] .bool else node (.intEq a b) [.int, .int] .bool

/-- `a ≤ b`. The ranges of the operands can decide it, and a comparison of a difference with 0 becomes one of its
operands. -/
partial def intLe (a b : NodeId) : Build NodeId := do
  let x ← info a
  let y ← info b
  if a == b || x.range.atMost y.range then return ← constBool true
  if y.range.below x.range then return ← constBool false
  match x.op, y.op with
  | .constInt 0, .sub p q => intLe q p
  | .sub p q, .constInt 0 => intLe p q
  | _, _ => node (.intLe a b) [.int, .int] .bool

def intLt (a b : NodeId) : Build NodeId := do not (← intLe b a)

/-- `a == b`, with a constant on the right. -/
def strEq (a b : NodeId) : Build NodeId := do
  if a == b then return ← constBool true
  if (← op a) matches .constStr _ then node (.strEq b a) [.string, .string] .bool
  else node (.strEq a b) [.string, .string] .bool

def strLe (a b : NodeId) : Build NodeId := do
  if a == b then return ← constBool true
  node (.strLe a b) [.string, .string] .bool

def strLt (a b : NodeId) : Build NodeId := do not (← strLe b a)
def strAppend (a b : NodeId) : Build NodeId := node (.strAppend a b) [.string, .string] .string
def strLength (a : NodeId) : Build NodeId := node (.strLength a) [.string] .int fun _ => .natural
def strByteSize (a : NodeId) : Build NodeId := node (.strByteSize a) [.string] .int fun _ => .natural
def startsWith (a b : NodeId) : Build NodeId := node (.startsWith a b) [.string, .string] .bool

def ite (c t e : NodeId) : Build NodeId := do
  expect c .bool
  let sort := (← info t).sort
  expect e sort
  if ← isBool c true then return t
  if ← isBool c false then return e
  if t == e then return t
  node (.ite c t e) [.bool, sort, sort] sort fun
    | [_, t, e] => t.join e
    | _ => .all

end Build

end LeanDynamo
