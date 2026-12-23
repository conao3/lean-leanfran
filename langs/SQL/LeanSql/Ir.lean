import LeanSql.Ident
import Std.Data.HashMap

/-! A typed graph of total operations without NULL. An integer node has a closed interval that holds its value for
every input. The intervals come from the operands only: a branch of `ite` does not narrow them, because a database may
evaluate a branch that it does not select. -/

namespace LeanSql

/-- The integers from `lo` to `hi`. -/
structure Interval where
  lo : Int
  hi : Int
  deriving BEq, DecidableEq, Hashable, Inhabited, Repr

namespace Interval

def signedBounds (w : Nat) : Interval := ⟨-(2 ^ (w - 1)), 2 ^ (w - 1) - 1⟩
def unsignedBounds (w : Nat) : Interval := ⟨0, 2 ^ w - 1⟩

def int8Bounds : Interval := signedBounds 8
def int16Bounds : Interval := signedBounds 16
def int32Bounds : Interval := signedBounds 32
def int64Bounds : Interval := signedBounds 64
def int128Bounds : Interval := signedBounds 128
def uint8Bounds : Interval := unsignedBounds 8
def uint16Bounds : Interval := unsignedBounds 16
def uint32Bounds : Interval := unsignedBounds 32
/-- Neither database holds a string of 2^31 bytes. -/
def strLenBounds : Interval := ⟨0, 2 ^ 31 - 1⟩

def const (n : Int) : Interval := ⟨n, n⟩
def contains (a : Interval) (n : Int) : Bool := a.lo ≤ n && n ≤ a.hi
def containsZero (a : Interval) : Bool := a.contains 0
/-- Whether `a` lies in `b`. -/
def within (a b : Interval) : Bool := b.lo ≤ a.lo && a.hi ≤ b.hi
def fitsSigned (a : Interval) (w : Nat) : Bool := a.within (signedBounds w)
def fitsUnsigned (a : Interval) (w : Nat) : Bool := a.within (unsignedBounds w)
def isConst? (a : Interval) : Option Int := if a.lo == a.hi then some a.lo else none

def join (a b : Interval) : Interval := ⟨min a.lo b.lo, max a.hi b.hi⟩

/-- The smallest interval with all the values, or 0 for none. -/
def hull : List Int → Interval
  | [] => const 0
  | n :: ns => ns.foldl (fun acc n => acc.join (const n)) (const n)

def add (a b : Interval) : Interval := ⟨a.lo + b.lo, a.hi + b.hi⟩
def sub (a b : Interval) : Interval := ⟨a.lo - b.hi, a.hi - b.lo⟩
def mul (a b : Interval) : Interval := hull [a.lo * b.lo, a.lo * b.hi, a.hi * b.lo, a.hi * b.hi]
def neg (a : Interval) : Interval := ⟨-a.hi, -a.lo⟩
def intMin (a b : Interval) : Interval := ⟨min a.lo b.lo, min a.hi b.hi⟩
def intMax (a b : Interval) : Interval := ⟨max a.lo b.lo, max a.hi b.hi⟩

/-- The divisors at which a quotient that rounds monotonically takes its extreme values, and 0. -/
private def extremeDivisors (b : Interval) : List Int := [b.lo, b.hi, -1, 0, 1].filter b.contains

/-- For divisors of one sign the quotient is monotone in each operand, so the corners bound it. -/
private def quotient (div : Int → Int → Int) (a b : Interval) : Interval :=
  hull ((extremeDivisors b).flatMap fun d => [div a.lo d, div a.hi d])

def tdiv : Interval → Interval → Interval := quotient Int.tdiv
def ediv : Interval → Interval → Interval := quotient Int.ediv

/-- The largest absolute value of a remainder by a divisor other than 0. -/
private def maxRemainder (b : Interval) : Int := max 0 (max b.lo.natAbs b.hi.natAbs - 1 : Int)

/-- The remainder has the sign of the dividend, and its absolute value is not larger. -/
def tmod (a b : Interval) : Interval :=
  let m := maxRemainder b
  let r : Interval := ⟨max (min a.lo 0) (-m), min (max a.hi 0) m⟩
  if b.containsZero then r.join a else r

def emod (a b : Interval) : Interval :=
  let r : Interval := ⟨0, maxRemainder b⟩
  if b.containsZero then r.join a else r

def wrapBounds (w : Nat) (signed : Bool) : Interval := if signed then signedBounds w else unsignedBounds w

def wrap (a : Interval) (w : Nat) (signed : Bool) : Interval :=
  let bounds := wrapBounds w signed
  if a.within bounds then a else bounds

end Interval

inductive BoundaryScalar where
  | bool
  | int16
  | int32
  | int64
  | string
  deriving BEq, DecidableEq, Hashable, Inhabited, Repr

/-- The sort of a node. Its name is not `Sort`, which is a keyword of Lean. -/
inductive IrSort where
  | bool
  | int
  | string
  deriving BEq, DecidableEq, Hashable, Inhabited, Repr

def BoundaryScalar.sort : BoundaryScalar → IrSort
  | .bool => .bool
  | .int16 | .int32 | .int64 => .int
  | .string => .string

def BoundaryScalar.bounds? : BoundaryScalar → Option Interval
  | .int16 => some .int16Bounds
  | .int32 => some .int32Bounds
  | .int64 => some .int64Bounds
  | .bool | .string => none

/-- The type of a parameter or a result; `nullable` stands for `Option`. -/
structure BoundaryType where
  scalar : BoundaryScalar
  nullable : Bool := false
  deriving BEq, DecidableEq, Hashable, Inhabited, Repr

structure Param where
  ident : Ident
  ty : BoundaryType
  leanName : String
  leanType : String
  deriving BEq, Inhabited, Repr

abbrev NodeId := Nat

/-- `paramBool`, `paramInt` and `paramStr` are the payload of a parameter, which is `false`, 0 or `""` for `none`;
`paramValid` tells whether an `Option` parameter is `some`. -/
inductive Op where
  | constBool (b : Bool)
  | constInt (n : Int)
  | constStr (s : String)
  | paramBool (idx : Nat)
  | paramInt (idx : Nat) (iv : Interval)
  | paramStr (idx : Nat)
  | paramValid (idx : Nat)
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
  | intLt (a b : NodeId)
  | intLe (a b : NodeId)
  | strEq (a b : NodeId)
  | strLt (a b : NodeId)
  | strLe (a b : NodeId)
  | strAppend (a b : NodeId)
  | strCharLen (a : NodeId)
  | strByteLen (a : NodeId)
  | ite (c t e : NodeId)
  deriving BEq, Hashable, Inhabited, Repr

def Op.operands : Op → List NodeId
  | .constBool _ | .constInt _ | .constStr _ | .paramBool _ | .paramInt .. | .paramStr _ | .paramValid _ => []
  | .not a | .neg a | .wrap _ _ a | .strCharLen a | .strByteLen a => [a]
  | .and a b | .or a b | .boolEq a b | .add a b | .sub a b | .mul a b | .intMin a b | .intMax a b | .tdiv a b
  | .tmod a b | .ediv a b | .emod a b | .intEq a b | .intLt a b | .intLe a b | .strEq a b | .strLt a b | .strLe a b
  | .strAppend a b => [a, b]
  | .ite c t e => [c, t, e]

inductive Val where
  | bool (b : Bool)
  | int (n : Int)
  | str (s : String)
  deriving BEq, DecidableEq, Inhabited, Repr

def Val.sort : Val → IrSort
  | .bool _ => .bool
  | .int _ => .int
  | .str _ => .string

def Val.default : IrSort → Val
  | .bool => .bool false
  | .int => .int 0
  | .string => .str ""

def Val.op : Val → Op
  | .bool b => .constBool b
  | .int n => .constInt n
  | .str s => .constStr s

/-- The value of the low `w` bits of `n` in two's complement. -/
def wrapInt (w : Nat) (signed : Bool) (n : Int) : Int :=
  if signed then Int.bmod n (2 ^ w) else n % 2 ^ w

/-- The value of an operation with the values of its operands; `none` for a parameter or operands of other sorts. -/
def Op.apply (op : Op) (args : List Val) : Option Val :=
  match op, args with
  | .constBool b, [] => some (.bool b)
  | .constInt n, [] => some (.int n)
  | .constStr s, [] => some (.str s)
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
  | .intLt .., [.int a, .int b] => some (.bool (a < b))
  | .intLe .., [.int a, .int b] => some (.bool (a ≤ b))
  | .strEq .., [.str a, .str b] => some (.bool (a == b))
  | .strLt .., [.str a, .str b] => some (.bool (a < b))
  | .strLe .., [.str a, .str b] => some (.bool (a ≤ b))
  | .strAppend .., [.str a, .str b] => some (.str (a ++ b))
  | .strCharLen _, [.str a] => some (.int a.length)
  | .strByteLen _, [.str a] => some (.int a.utf8ByteSize)
  | .ite .., [.bool c, t, e] => if t.sort == e.sort then some (if c then t else e) else none
  | _, _ => none

/-- A node with its sort and, for an integer, its interval. -/
structure NodeInfo where
  op : Op
  sort : IrSort
  iv : Interval := .const 0
  deriving Inhabited, Repr

/-- The operands of a node come before it, and equal nodes are shared. Only the functions of `Build` add nodes. -/
structure Graph where
  private mk ::
  nodes : Array NodeInfo
  index : Std.HashMap Op NodeId

def Graph.empty : Graph := ⟨#[], {}⟩

instance : Inhabited Graph := ⟨.empty⟩

def Graph.size (g : Graph) : Nat := g.nodes.size
def Graph.node (g : Graph) (id : NodeId) : NodeInfo := g.nodes[id]!
def Graph.op (g : Graph) (id : NodeId) : Op := (g.node id).op
def Graph.iv (g : Graph) (id : NodeId) : Interval := (g.node id).iv

def maxIrNodes : Nat := 200000

/-- The limit for the bounds of an interval, which keeps repeated multiplication from exhausting the memory. -/
def maxIntervalBits : Nat := 4096

/-- The limit for the bytes of a string constant, which is that of the generated SQL. -/
def maxStringBytes : Nat := 65536

abbrev Build := StateT Graph (Except String)

namespace Build

def info (id : NodeId) : Build NodeInfo := do
  let some n := (← get).nodes[id]? | throw s!"the node {id} does not exist"
  return n

private def push (op : Op) (sort : IrSort) (iv : Interval := .const 0) : Build NodeId := do
  if let some id := (← get).index[op]? then return id
  if max iv.lo.natAbs.log2 iv.hi.natAbs.log2 ≥ maxIntervalBits then
    throw s!"needs an integer of more than {maxIntervalBits} bits"
  let id := (← get).nodes.size
  if id ≥ maxIrNodes then throw s!"needs more than {maxIrNodes} IR nodes"
  modify fun g => ⟨g.nodes.push {op, sort, iv}, g.index.insert op id⟩
  return id

def constBool (b : Bool) : Build NodeId := push (.constBool b) .bool
def constInt (n : Int) : Build NodeId := push (.constInt n) .int (.const n)

def constStr (s : String) : Build NodeId := do
  if s.contains '\x00' then throw "a string constant with the character U+0000 has no SQL value"
  if s.utf8ByteSize > maxStringBytes then
    throw s!"a string constant has {s.utf8ByteSize} bytes; the limit is {maxStringBytes}"
  push (.constStr s) .string

def constVal : Val → Build NodeId
  | .bool b => constBool b
  | .int n => constInt n
  | .str s => constStr s

def paramBool (idx : Nat) : Build NodeId := push (.paramBool idx) .bool
def paramInt (idx : Nat) (iv : Interval) : Build NodeId := do
  if iv.lo > iv.hi then throw "the interval of a parameter is empty"
  push (.paramInt idx iv) .int iv
def paramStr (idx : Nat) : Build NodeId := push (.paramStr idx) .string
def paramValid (idx : Nat) : Build NodeId := push (.paramValid idx) .bool

/-- The payload of the parameter `idx` of the type `ty`. -/
def param (idx : Nat) (ty : BoundaryType) : Build NodeId :=
  match ty.scalar, ty.scalar.bounds? with
  | _, some iv => paramInt idx iv
  | .bool, none => paramBool idx
  | _, none => paramStr idx

private def const? (n : NodeInfo) : Option Val :=
  match n.op with
  | .constBool b => some (.bool b)
  | .constInt n => some (.int n)
  | .constStr s => some (.str s)
  | _ => none

/-- Adds an operation, or the constant that it computes from constants. -/
private def node (op : Op) (args : List IrSort) (sort : IrSort) (iv : List Interval → Interval := fun _ => .const 0) :
    Build NodeId := do
  let infos ← op.operands.mapM info
  unless infos.map (·.sort) == args do throw s!"an operand has the wrong sort in {repr op}"
  if let some vals := infos.mapM const? then
    if let some v := op.apply vals then return ← constVal v
  push op sort (iv (infos.map (·.iv)))

private def binary (f : Interval → Interval → Interval) : List Interval → Interval
  | [a, b] => f a b
  | _ => .const 0

private def int2 (op : Op) (f : Interval → Interval → Interval) : Build NodeId := node op [.int, .int] .int (binary f)

private def isInt (id : NodeId) (n : Int) : Build Bool := return (← info id).op == .constInt n
private def isBool (id : NodeId) (b : Bool) : Build Bool := return (← info id).op == .constBool b

/-- Throws unless `id` has the sort, so that an identity does not hide a wrong operand. -/
private def expect (id : NodeId) (sort : IrSort) : Build Unit := do
  unless (← info id).sort == sort do throw s!"the node {id} has the wrong sort"

def not (a : NodeId) : Build NodeId := do
  if let .not b := (← info a).op then return b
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
  int2 (.mul a b) .mul

def neg (a : NodeId) : Build NodeId := node (.neg a) [.int] .int fun
  | [a] => a.neg
  | _ => .const 0

def intMin (a b : NodeId) : Build NodeId := int2 (.intMin a b) .intMin
def intMax (a b : NodeId) : Build NodeId := int2 (.intMax a b) .intMax
def tdiv (a b : NodeId) : Build NodeId := int2 (.tdiv a b) .tdiv
def tmod (a b : NodeId) : Build NodeId := int2 (.tmod a b) .tmod
def ediv (a b : NodeId) : Build NodeId := int2 (.ediv a b) .ediv
def emod (a b : NodeId) : Build NodeId := int2 (.emod a b) .emod

/-- The low `w` bits in two's complement; `a` itself when its interval has only values of that width. -/
def wrap (w : Nat) (signed : Bool) (a : NodeId) : Build NodeId := do
  if w == 0 || w > 128 then throw s!"cannot wrap an integer to {w} bits; the widths are 1 to 128"
  expect a .int
  if (← info a).iv.within (.wrapBounds w signed) then return a
  node (.wrap w signed a) [.int] .int fun
    | [a] => a.wrap w signed
    | _ => .const 0

def intEq (a b : NodeId) : Build NodeId := node (.intEq a b) [.int, .int] .bool
def intLt (a b : NodeId) : Build NodeId := node (.intLt a b) [.int, .int] .bool
def intLe (a b : NodeId) : Build NodeId := node (.intLe a b) [.int, .int] .bool
def strEq (a b : NodeId) : Build NodeId := node (.strEq a b) [.string, .string] .bool
def strLt (a b : NodeId) : Build NodeId := node (.strLt a b) [.string, .string] .bool
def strLe (a b : NodeId) : Build NodeId := node (.strLe a b) [.string, .string] .bool
def strAppend (a b : NodeId) : Build NodeId := node (.strAppend a b) [.string, .string] .string
def strCharLen (a : NodeId) : Build NodeId := node (.strCharLen a) [.string] .int fun _ => .strLenBounds
def strByteLen (a : NodeId) : Build NodeId := node (.strByteLen a) [.string] .int fun _ => .strLenBounds

def ite (c t e : NodeId) : Build NodeId := do
  expect c .bool
  let sort := (← info t).sort
  expect e sort
  if ← isBool c true then return t
  if ← isBool c false then return e
  if t == e then return t
  node (.ite c t e) [.bool, sort, sort] sort fun
    | [_, t, e] => t.join e
    | _ => .const 0

end Build

/-- A function on boundary types. `valid?` is there exactly for an `Option` result and tells whether it is `some`. -/
structure IrFunc where
  leanName : String
  sqlName : Ident
  params : Array Param
  result : BoundaryType
  graph : Graph
  payload : NodeId
  valid? : Option NodeId := none
  deriving Inhabited

namespace IrFunc

/-- The nodes that the result depends on, without the operands that `operands` leaves out. -/
def reachable (fn : IrFunc) (operands : NodeId → List NodeId := fun id => (fn.graph.op id).operands) :
    Array Bool := Id.run do
  let mut seen := Array.replicate fn.graph.size false
  for id in fn.payload :: fn.valid?.toList do seen := seen.setIfInBounds id true
  for i in [0:fn.graph.size] do
    let id := fn.graph.size - 1 - i
    if seen[id]! then
      for a in operands id do seen := seen.setIfInBounds a true
  return seen

/-- Checks the parameters and the result against the graph. -/
def validate (fn : IrFunc) : Except String Unit := do
  let g := fn.graph
  let some payload := g.nodes[fn.payload]? | throw "the node of the result does not exist"
  unless payload.sort == fn.result.scalar.sort do throw "the result has the wrong sort"
  if let some bounds := fn.result.scalar.bounds? then
    unless payload.iv.within bounds do
      throw s!"the result is between {payload.iv.lo} and {payload.iv.hi}, which its type does not hold"
  unless fn.valid?.isSome == fn.result.nullable do throw "an Option result needs a validity node, and no other does"
  if let some valid := fn.valid? then
    unless g.nodes[valid]?.any (·.sort == .bool) do throw "the validity node is not a Bool"
  for h : i in [0:fn.params.size] do
    let ident := fn.params[i].ident
    if (fn.params.extract 0 i).any (·.ident == ident) then throw s!"two parameters have the SQL name {ident}"
  let seen := fn.reachable
  for h : id in [0:g.nodes.size] do
    unless seen[id]! do continue
    let node := g.nodes[id]
    let param (idx : Nat) : Except String Param := do
      let some p := fn.params[idx]? | throw s!"the parameter {idx} does not exist"
      return p
    match node.op with
    | .paramBool idx | .paramStr idx =>
      unless (← param idx).ty.scalar.sort == node.sort do throw s!"the parameter {idx} has another sort"
    | .paramInt idx iv =>
      unless (← param idx).ty.scalar.bounds?.any (·.within iv) do
        throw s!"the interval of the parameter {idx} does not hold its type"
    | .paramValid idx => unless (← param idx).ty.nullable do throw s!"the parameter {idx} is not an Option"
    | _ => pure ()

end IrFunc

namespace Ir

/-- Whether a scalar parameter type has the value. -/
def inDomain (ty : BoundaryScalar) (v : Val) : Bool :=
  v.sort == ty.sort && match v with
    | .int n => ty.bounds?.any (·.contains n)
    | .str s => !s.contains '\x00'
    | .bool _ => true

/-- The values of the nodes up to `last`; `args` has the parameters, and `none` is `Option.none`. -/
def evalNodes (g : Graph) (args : Array (Option Val)) (last : NodeId) : Option (Array Val) := do
  let mut vals : Array Val := Array.mkEmpty (last + 1)
  for node in g.nodes.extract 0 (last + 1) do
    let payload (idx : Nat) : Option Val := do
      let v := (← args[idx]?).getD (.default node.sort)
      if v.sort == node.sort then some v else none
    let v ← match node.op with
      | .paramBool idx | .paramInt idx _ | .paramStr idx => payload idx
      | .paramValid idx => args[idx]?.map fun arg => .bool arg.isSome
      | op => op.apply (← op.operands.mapM (vals[·]?))
    vals := vals.push v
  return vals

/-- The value of one node. -/
def evalNode (g : Graph) (args : Array (Option Val)) (id : NodeId) : Option Val := do (← evalNodes g args id)[id]?

/-- The value of the function: the outer `none` if an argument is not in the domain, which SQL maps to NULL, and the
inner `none` for `Option.none`. -/
def eval (fn : IrFunc) (args : Array (Option Val)) : Option (Option Val) := do
  unless args.size == fn.params.size do none
  for p in fn.params, arg in args do
    match arg with
    | none => unless p.ty.nullable do none
    | some v => unless inDomain p.ty.scalar v do none
  let vals ← evalNodes fn.graph args (max fn.payload (fn.valid?.getD 0))
  match fn.valid? with
  | none => return some (← vals[fn.payload]?)
  | some valid =>
    let .bool valid ← vals[valid]? | none
    if valid then return some (← vals[fn.payload]?) else return none

end Ir

end LeanSql
