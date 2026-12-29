import LeanVerilog.Analyze
import Leanfran.Synth.Machine

/-! Partial evaluation of kernel expressions to a netlist.

The evaluator is a lazy abstract machine on `ConstantInfo.value?`. A number, an enumeration and a fixed-width
integer are a node of the netlist, and a value of another inductive type has one alternative for each constructor
that it may have. Calls are inlined, so a helper on `BitVec n` is specialized to the width of its caller, and
recursion is unfolded. Types and proofs have no value, and nothing evaluates them. -/

open Lean

namespace LeanVerilog

abbrev Value := Leanfran.Synth.Value Node
abbrev Eval := Leanfran.Synth.Eval Node Netlist
abbrev Outcome := Leanfran.Synth.Outcome Node
abbrev Force := Leanfran.Synth.Force Node Netlist

namespace Eval

open Leanfran.Synth (isProposition)
open Leanfran.Synth.Eval (unreachable)
export Leanfran.Synth.Eval (reject call force project)

open Build (low high)

/-- The number of arguments of an operation, and its node. -/
abbrev Operation := Nat × (Array Value → Eval Node)

/-- Types that wrap one number: their constructor and their projection are the identity. -/
def isWrapper (type : Name) : Bool :=
  [``BitVec, ``Fin, ``UInt8, ``UInt16, ``UInt32, ``UInt64, ``Int8, ``Int16, ``Int32, ``Int64, ``Decidable].contains type

/-- Why a constant has no hardware translation although it may have a value. -/
def excluded? (name : Name) : Option String :=
  let uses (reason : String) := some s!"uses `{privateToUserName name}`, but {reason}"
  if name == ``Vector.instGetElemNatLt then none else
  match (privateToUserName name).getRoot.toString with
  | "Array" | "ByteArray" | "FloatArray" | "Subarray" => uses "the length of the value is dynamic"
  | "Vector" => uses "this Vector operation has no hardware translation"
  | "String" | "Substring" | "Char" => uses "text has no hardware translation"
  | "Float" | "Float32" => uses "floating point has no hardware translation"
  | "IO" | "ST" | "EST" | "EIO" | "BaseIO" => uses "`IO` has side effects"
  | "USize" | "ISize" | "System" => uses "its width depends on the platform"
  | "panic" | "panicCore" | "panicWithPos" | "panicWithPosWithDecl" => some "may panic"
  | _ => none

instance : Leanfran.Synth.Guards Node Netlist where
  boolean b := if b then high else low
  known c := return (← Build.const? c).map (· != 0)
  mux := Build.mux
  missing := .erased
  eagerLow := false
  muxNode? c
    | .erased, v | v, .erased => some (pure v)
    | .num a, .num b => some (.num <$> Build.mux c a b)
    | _, _ => none
  fallback c a b := do
    match a, b with
    | .text, .text => return .text
    | .num _, .data _ | .data _, .num _ => reject "joins values of different representations"
    | _, _ => return .choice c a b

private partial def branchScalar (info : InductiveVal) (value : Value) (body : Nat → Array Value → Eval Outcome) :
    Eval Outcome := do
  match value with
  | .erased => return unreachable
  | .num n =>
    if isWrapper info.name then return ← body 0 #[value, .erased]
    if info.name == ``Nat then
      let zero ← Build.eq n (← Build.nat 0)
      return ← match ← Build.const? zero with
        | some 0 => do body 1 #[← pred n]
        | some _ => body 0 #[]
        | none => do Leanfran.Synth.Eval.Outcome.mux zero (← body 0 #[]) (← body 1 #[← pred n])
    enumeration n info.ctors.length 0 body
  | _ => reject s!"matches on a value that is not of the type `{info.name}`"
where
  pred (n : Node) : Eval Value := do
    return .num (← Build.trim (← Build.sub n (← Build.const n.width 1)))
  /-- The last constructor takes every remaining number. -/
  enumeration (n : Node) (count index : Nat) (body : Nat → Array Value → Eval Outcome) : Eval Outcome := do
    if index + 1 ≥ count then return ← body index #[]
    let cond ← Build.eq n (← Build.nat index)
    match ← Build.const? cond with
    | some 0 => enumeration n count (index + 1) body
    | some _ => body index #[]
    | none => do Leanfran.Synth.Eval.Outcome.mux cond (← body index #[]) (← enumeration n count (index + 1) body)

private def number (force : Force) (value : Value) : Eval Node := do
  match ← force value with
  | .num n => return n
  | .erased => reject "uses a value without run-time content as a number"
  | .text => reject "uses a `String`, but text has no hardware translation"
  | _ => reject "uses a value that is not a number as a number"

private def constantNumber (force : Force) (value : Value) (what : String) : Eval Nat := do
  let some n ← Build.const? (← number force value) | reject s!"{what} is not constant"
  return n

/-- An operation on natural numbers of bounded size, in the width that holds its result. -/
private def natural (force : Force) (width : Nat → Nat → Nat) (f : Node → Node → Build Node) (a b : Value) : Eval Node := do
  let x ← Build.trim (← number force a)
  let y ← Build.trim (← number force b)
  let width := width x.width y.width
  Build.trim (← f (← Build.resize x width) (← Build.resize y width))

private def construct (force : Force) (ctor : ConstructorVal) (args : Array Value) : Eval Value := do
  let fields := args.extract ctor.numParams args.size
  match ctor.name with
  | ``Nat.zero => return .num (← Build.nat 0)
  | ``Nat.succ => return .num (← natural force (fun x y => max x y + 1) Build.add fields[0]! (.num (← Build.nat 1)))
  | ``BitVec.ofFin =>
    return .num (← Build.resize (← number force fields[0]!) (← constantNumber force args[0]! "the width of a `BitVec`"))
  | _ => pure ()
  if isWrapper ctor.induct then return .num (← number force fields[0]!)
  let some (.inductInfo info) := (← read).env.find? ctor.induct | reject s!"unknown type `{ctor.induct}`"
  if isProposition info.type then return .erased
  let env := (← read).env
  let numbers := info.ctors.all fun name => match env.find? name with
    | some (.ctorInfo c) => c.numFields == 0
    | _ => false
  if numbers then return .num (← Build.const (enumWidth info.ctors.length) ctor.cidx)
  return .data #[(← high, ctor.cidx, fields)]

private def natOperation? (force : Force) (op : String) : Option Operation :=
  let arithmetic (width : Nat → Nat → Nat) (f : Node → Node → Build Node) : Option Operation := some (2, fun args =>
    natural force width f args[0]! args[1]!)
  let compare (f : Node → Node → Build Node) : Option Operation := some (2, fun args => do
    f (← number force args[0]!) (← number force args[1]!))
  match op with
  | "add" => arithmetic (fun x y => if x == 0 || y == 0 then max x y else max x y + 1) Build.add
  | "mul" => arithmetic (fun x y => if x == 0 || y == 0 then 0 else x + y) Build.mul
  | "land" => arithmetic min Build.and
  | "lor" => arithmetic max Build.or
  | "xor" => arithmetic max Build.xor
  | "div" => some (2, fun args => do
    let x ← Build.trim (← number force args[0]!)
    let y ← Build.trim (← number force args[1]!)
    if (← Build.const? (← Build.ult x y)) == some 1 then return ← Build.nat 0
    natural force max Build.div (.num x) (.num y))
  | "mod" | "modCore" => some (2, fun args => do
    let x ← Build.trim (← number force args[0]!)
    let y ← Build.trim (← number force args[1]!)
    if (← Build.const? (← Build.ult x y)) == some 1 then return x
    natural force max Build.mod (.num x) (.num y))
  | "sub" => some (2, fun args => do
    let x ← Build.trim (← number force args[0]!)
    let y ← Build.trim (← number force args[1]!)
    -- A larger constant than `x` can hold leaves nothing.
    if (← Build.const? (← Build.ult x y)) == some 1 then return ← Build.nat 0
    let width := max x.width y.width
    let difference ← Build.sub (← Build.resize x width) (← Build.resize y width)
    Build.trim (← Build.mux (← Build.ult x y) (← Build.nat 0) difference))
  | "shiftLeft" => some (2, fun args => do
    let x ← Build.trim (← number force args[0]!)
    shiftLeft x (← Build.trim (← number force args[1]!)))
  | "shiftRight" => some (2, fun args => do
    Build.trim (← Build.shr (← Build.trim (← number force args[0]!)) (← number force args[1]!)))
  | "testBit" => some (2, fun args => do
    Build.resize (← Build.shr (← Build.trim (← number force args[0]!)) (← number force args[1]!)) 1)
  | "pow" => some (2, fun args => do
    let y ← Build.trim (← number force args[1]!)
    match ← Build.const? (← number force args[0]!), ← Build.const? y with
    | some x, some y =>
      if x > 1 && Build.bitsFor x * y > 2 * maxConstant then reject s!"needs a constant of more than {maxConstant} bits"
      Build.nat (x ^ y)
    | some 2, none => shiftLeft (← Build.nat 1) y
    | _, none => reject "the exponent of a power is not constant"
    | none, some y =>
      let mut out ← Build.nat 1
      for _ in [0:y] do out ← natural force (fun x y => x + y) Build.mul (.num out) args[0]!
      return out)
  | "log2" => some (1, fun args => do Build.trim (← Build.log2 (← Build.trim (← number force args[0]!))))
  | "pred" => some (1, fun args => do
    let x ← Build.trim (← number force args[0]!)
    if x.width == 0 then return x
    Build.mux (← Build.eq x (← Build.nat 0)) x (← Build.sub x (← Build.const x.width 1)))
  | "decEq" | "beq" => compare Build.eq
  | "decLt" | "blt" => compare Build.ult
  | "decLe" | "ble" => compare Build.ule
  | _ => none
where
  shiftLeft (x y : Node) : Eval Node := do
    if x.width == 0 then return x
    let most ← match ← Build.const? y with
      | some n => pure n
      | none => pure (2 ^ min y.width 16 - 1)
    let width := x.width + most
    let constant := (← Build.const? x).isSome && (← Build.const? y).isSome
    if width > (if constant then maxConstant else maxWidth) then
      reject s!"needs a number of {width} bits; the limit is {maxWidth}"
    Build.trim (← Build.shl (← Build.resize x width) y)

/-- The first arguments of these functions are widths. A shift by the width or more leaves no bit. -/
private def bitVecOperation? (force : Force) (op : String) : Option Operation :=
  let one (f : Node → Build Node) : Option Operation := some (2, fun args => do f (← number force args[1]!))
  let two (f : Node → Node → Build Node) : Option Operation := some (3, fun args => do f (← number force args[1]!) (← number force args[2]!))
  let width (v : Value) := constantNumber force v "the width of a `BitVec`"
  let resize : Option Operation := some (3, fun args => do Build.resize (← number force args[2]!) (← width args[1]!))
  match op with
  | "add" => two Build.add
  | "sub" => two Build.sub
  | "mul" => two Build.mul
  | "udiv" => two Build.div
  | "umod" => two Build.mod
  | "sdiv" => two Build.sdiv
  | "srem" => two Build.srem
  | "and" => two Build.and
  | "or" => two Build.or
  | "xor" => two Build.xor
  | "ult" => two Build.ult
  | "ule" => two Build.ule
  | "slt" => two Build.slt
  | "sle" => two fun x y => do Build.not (← Build.slt y x)
  | "decEq" => two Build.eq
  | "not" => one Build.not
  | "neg" => one Build.neg
  | "toNat" => one Build.trim
  | "msb" => one fun x => if x.width == 0 then low else Build.signBit x
  | "getLsbD" | "getLsb" => two fun x i => do Build.resize (← Build.shr x i) 1
  | "shiftLeft" => two Build.shl
  | "ushiftRight" => two Build.shr
  | "sshiftRight" => two Build.sar
  | "sshiftRight'" => some (4, fun args => do Build.sar (← number force args[2]!) (← number force args[3]!))
  | "ofNat" => some (2, fun args => do Build.resize (← number force args[1]!) (← width args[0]!))
  | "ofNatLT" => some (3, fun args => do Build.resize (← number force args[1]!) (← width args[0]!))
  | "setWidth" => resize
  | "setWidth'" => some (4, fun args => do Build.resize (← number force args[3]!) (← width args[1]!))
  | "cast" => some (4, fun args => number force args[3]!)
  | "signExtend" => some (3, fun args => do Build.signExtend (← number force args[2]!) (← width args[1]!))
  | "append" => some (4, fun args => do Build.concat (← number force args[2]!) (← number force args[3]!))
  | "extractLsb'" => some (4, fun args => do
    let x ← number force args[3]!
    let length ← width args[2]!
    let start ← number force args[1]!
    match ← Build.const? start with
    | some start => Build.slice x start length
    | none => do Build.resize (← Build.shr x start) length)
  | _ => none

/-- The other operations of `UInt8` to `UInt64` reach those of `BitVec` by their definitions. -/
private def unsignedOperation? (force : Force) (op : String) : Option Operation :=
  match op with
  | "decLt" => natOperation? force "decLt"
  | "decLe" => natOperation? force "decLe"
  | "decEq" => natOperation? force "decEq"
  | _ => none

/-- Shift amounts are taken modulo the width. -/
private def signedOperation? (force : Force) (op : String) : Option Operation :=
  let compare (f : Node → Node → Build Node) : Option Operation := some (2, fun args => do
    f (← number force args[0]!) (← number force args[1]!))
  let shift (f : Node → Node → Build Node) : Option Operation := compare fun x amount => do
    f x (← Build.slice amount 0 x.width.log2)
  match op with
  | "decLt" => compare Build.slt
  | "decLe" => compare fun x y => do Build.not (← Build.slt y x)
  | "decEq" => compare Build.eq
  | "shiftLeft" => shift Build.shl
  | "shiftRight" => shift Build.sar
  | _ => none
/-- The operations that become nodes, with the number of their arguments. Every other function is evaluated from
    its definition. -/
private def primitive? (force : Force) (name : Name) : Option Operation :=
  match name with
  | .str (.str .anonymous "Nat") op => natOperation? force op
  | .str (.str .anonymous "BitVec") op => bitVecOperation? force op
  | .str (.str .anonymous type) op =>
    if ["UInt8", "UInt16", "UInt32", "UInt64"].contains type then unsignedOperation? force op
    else if ["Int8", "Int16", "Int32", "Int64"].contains type then signedOperation? force op
    else none
  | ``instDecidableEqBitVec => bitVecOperation? force "decEq"
  | ``instDecidableLtBitVec => bitVecOperation? force "ult"
  | ``instDecidableLeBitVec => bitVecOperation? force "ule"
  | _ => none

/-- Elements have the same representation as the fields of a single constructor. -/
private def vector (xs : Array Value) : Eval Value := do
  return .data #[(← high, 0, xs)]

private def elements (force : Force) (xs : Value) : Eval (Array Value) := do
  let .data #[(_, 0, fields)] ← force xs | reject "expected a vector"
  return fields

/-- Delay a callback in the evaluator so unused elements stay lazy. -/
private def applyLater (f x : Value) (y? : Option Value := none) : Eval Value := do
  let app := mkApp (mkBVar 0) (mkBVar 1)
  let expr := if y?.isSome then mkApp app (mkBVar 2) else app
  Leanfran.Synth.Eval.delay expr (f :: x :: y?.toList)

/-- Split the index range in half at each multiplexer. -/
private partial def selectElement (xs : Array Value) (index : Node) (first stop : Nat) : Eval Value := do
  if first >= stop then return .erased
  if first + 1 == stop then return xs[first]!
  let mid := (first + stop) / 2
  let left ← Build.ult index (← Build.nat mid)
  Leanfran.Synth.Eval.muxLater left (← selectElement xs index first mid) (← selectElement xs index mid stop)

private def vectorOperation? (force : Force) : Name → Option (Nat × (Array Value → Eval Value))
  | ``Vector.ofFn => some (3, fun args => do
    let n ← constantNumber force args[0]! "the length of Vector"
    if n > maxNodes then reject s!"Vector exceeds {maxNodes} elements"
    vector (← (Array.range n).mapM fun i => do applyLater args[2]! (.num (← Build.nat i))))
  | ``Vector.map => some (5, fun args => do
    vector (← (← elements force args[4]!).mapM fun x => applyLater args[3]! x))
  | ``Vector.foldl => some (6, fun args => do
    let mut acc := args[4]!
    for x in ← elements force args[5]! do
      acc ← force (← applyLater args[3]! acc x)
    return acc)
  | ``Vector.get => some (4, fun args => do
    let xs ← elements force args[2]!
    let index ← number force args[3]!
    if let some i ← Build.const? index then return xs[i]?.getD .erased
    selectElement xs index 0 xs.size)
  | ``Vector.set => some (6, fun args => do
    let xs ← elements force args[2]!
    let index ← number force args[3]!
    if let some i ← Build.const? index then return ← vector (xs.setIfInBounds i args[4]!)
    vector (← xs.zipIdx.mapM fun (x, i) => do
      Leanfran.Synth.Eval.muxLater (← Build.eq index (← Build.nat i)) args[4]! x))
  | _ => none

instance : Leanfran.Synth.Target Node Netlist where
  countCalls := false
  literal
    | .natVal n => return .num (← Build.nat n)
    | .strVal _ => return .text
  project type i value := do
    match value with
    | .erased => return .erased
    | .num _ => return if i == 0 && isWrapper type then value else .erased
    | _ => reject "reads a field of a function"
  branch := branchScalar
  construct
  excluded?
  operation force name _ := vectorOperation? force name <|>
    (primitive? force name).map fun (arity, op) => (arity, fun args => .num <$> op args)

def library : CoreM Leanfran.Synth.Library :=
  Leanfran.Synth.Audit.library "hardware" (isOpaque := fun name => name == ``Vector) fun name _ =>
    (primitive? pure name).isSome || (vectorOperation? pure name).isSome

/-- The value of the input ports of a type; `name` starts their names. -/
partial def input (name : String) : HwType → Build Value
  | .bits width => leaf width
  | .enum count => leaf (enumWidth count)
  | .fin bound => do
    let width := enumWidth bound
    if bound == 2 ^ width then return ← leaf width
    -- The largest input is below twice the bound, so one subtraction suffices.
    let x ← Build.node (.input name) width
    let n ← Build.const width bound
    return .num (← Build.mux (← Build.ult x n) x (← Build.sub x n))
  | .sum tag ctors => do
    let last := ctors.size - 1
    let tagNode ← Build.node (.input (name ++ tag)) (enumWidth ctors.size)
    let mut alts := #[]
    let mut rest ← high
    for (fields, index) in ctors.zipIdx do
      -- The last constructor takes every remaining number.
      let cond ← if index == last then pure rest else Build.eq tagNode (← Build.nat index)
      rest ← Build.and rest (← Build.not cond)
      alts := alts.push (cond, index, ← fields.mapM fun (field, type) => input (name ++ field) type)
    return .data alts
  | .struct fields => do
    return .data #[(← high, 0, ← fields.mapM fun (field, type) => input (name ++ field) type)]
where
  leaf (width : Nat) : Build Value := do
    if width == 0 then return .num (← Build.const 0 0)
    return .num (← Build.node (.input name) width)

/-- The nodes of the output ports of a type, in the order of `HwType.leaves`. The ports of a constructor that the
    value does not have are 0. -/
partial def output (type : HwType) (value : Value) : Eval (Array Node) := do
  match type with
  | .bits width => leaf width
  | .fin count | .enum count => leaf (enumWidth count)
  | .struct fields => match ← force value with
    | .erased => zeros type
    | value => fields.zipIdx.flatMapM fun ((_, type), i) => do output type (← project .anonymous i value)
  | .sum _ ctors => do
    let alts ← match ← force value with
      | .data alts => pure alts
      | .erased => return ← zeros type
      | _ => reject "returns a value of an unknown representation"
    let width := enumWidth ctors.size
    let mut tag ← Build.const width ((alts.back?.map fun alt => alt.2.1).getD 0)
    for (cond, index, _) in alts.pop.reverse do tag ← Build.mux cond (← Build.const width index) tag
    let mut nodes := #[tag]
    for (fields, index) in ctors.zipIdx do
      match alts.find? fun alt => alt.2.1 == index with
      | none => nodes := nodes ++ (← zeros (.struct fields))
      | some (cond, _, values) =>
        for ((_, type), value) in fields.zip values do
          nodes := nodes ++ (← (← output type value).mapM fun n => do Build.mux cond n (← Build.const n.width 0))
    return nodes
where
  leaf (width : Nat) : Eval (Array Node) := do
    if width == 0 then return #[]
    match ← force value with
    | .erased => return #[← Build.const width 0]
    | value => return #[← Build.resize (← number force value) width]
  zeros (type : HwType) : Eval (Array Node) := type.leaves.mapM fun (_, width) => Build.const width 0

end Eval

end LeanVerilog
