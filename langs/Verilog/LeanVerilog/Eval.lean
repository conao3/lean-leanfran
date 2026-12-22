import Leanfran.IR.Analysis
import LeanVerilog.Analyze

/-! Evaluation of Lean IR on circuit nodes. Calls are inlined and loops with constant bounds are unrolled. -/

open Lean Lean.IR
open Leanfran.IRAnalysis

namespace LeanVerilog

/-- A run-time value. A scalar, an enumeration and a natural number are the number of a node, boxed or not. -/
inductive Value where
  | erased
  | num (node : Node)
  /-- An object that has one of several constructors: `(guard, cidx, fields, scalars by offset)`. -/
  | object (alts : Array (Node × Nat × Array Value × Array (Nat × Value)))
  deriving Inhabited

abbrev Alternative := Node × Nat × Array Value × Array (Nat × Value)

namespace Eval

open Build (low high)

private def pick (a? b? : Option α) (merge : α → α → Build α) : Build (Option α) :=
  match a?, b? with
  | some a, some b => some <$> merge a b
  | some a, none => return some a
  | none, b? => return b?

/-- `if c then a else b`. A part that one side lacks is that of the other, since no program reads it. -/
partial def mux (c : Node) (a b : Value) : Build Value := do
  match a, b with
  | .erased, v | v, .erased => return v
  | .num a, .num b => return .num (← Build.mux c a b)
  | .object as, .object bs =>
    let mut out := #[]
    for index in tags (as ++ bs) do
      let a? := as.find? (·.2.1 == index)
      let b? := bs.find? (·.2.1 == index)
      let guard ← Build.mux c ((a?.map (·.1)).getD (← low)) ((b?.map (·.1)).getD (← low))
      let merged ← pick a? b? fun (_, _, xs, ss) (_, _, ys, ts) => do
        let mut fields := #[]
        for i in [0:max xs.size ys.size] do
          fields := fields.push ((← pick xs[i]? ys[i]? (mux c)).getD .erased)
        let mut scalars := #[]
        for offset in keys (ss ++ ts) do
          let read (vs : Array (Nat × Value)) := (vs.find? (·.1 == offset)).map (·.2)
          if let some v ← pick (read ss) (read ts) (mux c) then scalars := scalars.push (offset, v)
        return (guard, index, fields, scalars)
      if let some (_, _, fields, scalars) := merged then out := out.push (guard, index, fields, scalars)
    return .object out
  | .num _, .object _ | .object _, .num _ => throw "joins values of different representations"
where
  distinct (xs : Array Nat) : Array Nat :=
    (xs.foldl (fun out x => if out.contains x then out else out.push x) #[]).qsort (· < ·)
  tags (alts : Array Alternative) := distinct (alts.map (·.2.1))
  keys (scalars : Array (Nat × Value)) := distinct (scalars.map (·.1))

/-- Merge `read alt` over the constructors that have it. -/
def project (value : Value) (read : Alternative → Option Value) : Build Value := do
  let .object alts := value | throw "reads a field of a value without fields"
  let found := alts.filterMap fun alt => (read alt).map (alt.1, ·)
  let some (_, last) := found.back? | throw "reads a field that no constructor has"
  found.pop.foldrM (fun (guard, v) rest => mux guard v rest) last

inductive Target where
  | self
  | join (index : Nat)
  deriving BEq

/-- What a function body does: the value that it returns, and its jumps with their conditions and arguments.
    The conditions exclude each other. A body returns when no condition holds. -/
structure Outcome where
  ret? : Option Value := none
  jumps : Array (Target × Node × Array Value) := #[]
  deriving Inhabited

def Outcome.take? (out : Outcome) (target : Target) : Option (Node × Array Value) :=
  (out.jumps.find? (·.1 == target)).map (·.2)

def Outcome.without (out : Outcome) (target : Target) : Outcome :=
  {out with jumps := out.jumps.filter (·.1 != target)}

def Outcome.empty (out : Outcome) : Bool := out.ret?.isNone && out.jumps.isEmpty

/-- `if c then a else b`. A side without outcome is unreachable. -/
def Outcome.mux (c : Node) (a b : Outcome) : Build Outcome := do
  if a.empty then return b
  if b.empty then return a
  match ← Build.const? c with
  | some 0 => return b
  | some _ => return a
  | none => pure ()
  let ret? ← pick a.ret? b.ret? (Eval.mux c)
  let mut jumps := #[]
  for (target, cond, args) in a.jumps do
    match b.take? target with
    | none => jumps := jumps.push (target, ← Build.mux c cond (← low), args)
    | some (cond', args') =>
      let args ← (args.zip args').mapM fun (x, y) => Eval.mux c x y
      jumps := jumps.push (target, ← Build.mux c cond cond', args)
  for (target, cond, args) in b.jumps do
    if (a.take? target).isNone then jumps := jumps.push (target, ← Build.mux c (← low) cond, args)
  return {ret?, jumps}

def maxIterations : Nat := 4096

def maxDepth : Nat := 256

def maxCalls : Nat := 200000

/-- Run a body until it stops jumping to `target`. -/
def iterate (target : Target) (name : Name) (body : Array Value → Build Outcome) (args : Array Value) :
    Build Outcome := do
  let mut args := args
  let mut earlier := #[]
  for _ in [0:maxIterations] do
    let out ← body args
    match out.take? target with
    | none => return ← earlier.foldrM (fun (again, out) rest => Outcome.mux again rest out) out
    | some (again, next) =>
      earlier := earlier.push (again, out.without target)
      args := next
  throw s!"the recursion of `{name}` is not bounded by constants ({maxIterations} iterations unrolled)"

def num (v : Value) : Build Node :=
  match v with
  | .num n => return n
  | .object #[(_, index, #[], #[])] => Build.nat index
  | .erased => throw "uses an erased value as a number"
  | .object _ => throw "uses an object as a number"

def constArg (v : Value) (what : String) : Build Nat := do
  let some n ← Build.const? (← num v) | throw s!"{what} is not constant"
  return n

private def fixedWidth? : String → Option (Nat × Bool)
  | "UInt8" => some (8, false) | "UInt16" => some (16, false)
  | "UInt32" => some (32, false) | "UInt64" => some (64, false)
  | "Int8" => some (8, true) | "Int16" => some (16, true)
  | "Int32" => some (32, true) | "Int64" => some (64, true)
  | _ => none

private def binary (width : Nat) (f : Node → Node → Build Node) (a b : Value) : Build Node := do
  f (← Build.resize (← num a) width) (← Build.resize (← num b) width)

/-- Operations of `UInt8` to `UInt64` and `Int8` to `Int64`. Shift amounts are taken modulo the width. -/
def fixedOp? (width : Nat) (signed : Bool) (op : String) (args : Array Value) : Option (Build Node) :=
  let amount (b : Value) : Build Node := do Build.resize (← Build.resize (← num b) width.log2) width
  match op, args with
  | "add", #[a, b] => some (binary width Build.add a b)
  | "sub", #[a, b] => some (binary width Build.sub a b)
  | "mul", #[a, b] => some (binary width Build.mul a b)
  | "div", #[a, b] => some (binary width (if signed then Build.sdiv else Build.div) a b)
  | "mod", #[a, b] => some (binary width (if signed then Build.srem else Build.mod) a b)
  | "land", #[a, b] => some (binary width Build.and a b)
  | "lor", #[a, b] => some (binary width Build.or a b)
  | "xor", #[a, b] => some (binary width Build.xor a b)
  | "shiftLeft", #[a, b] => some do Build.shl (← Build.resize (← num a) width) (← amount b)
  | "shiftRight", #[a, b] =>
    some do (if signed then Build.sar else Build.shr) (← Build.resize (← num a) width) (← amount b)
  | "complement", #[a] => some do Build.not (← Build.resize (← num a) width)
  | "neg", #[a] => some do Build.neg (← Build.resize (← num a) width)
  | "decEq", #[a, b] => some do Build.eq (← num a) (← num b)
  | "decLt", #[a, b] => some (binary width (if signed then Build.slt else Build.ult) a b)
  | "decLe", #[a, b] =>
    some do Build.not (← binary width (if signed then Build.slt else Build.ult) b a)
  | "ofNat", #[a] | "ofBitVec", #[a] | "toBitVec", #[a] => some do Build.resize (← num a) width
  | _, _ => if signed then signedOp? else unsignedOp?
where
  signedOp? := match op, args with
    | "abs", #[a] => some do Build.magnitude (← Build.resize (← num a) width)
    | "toInt8", #[a] => some (extend a 8)
    | "toInt16", #[a] => some (extend a 16)
    | "toInt32", #[a] => some (extend a 32)
    | "toInt64", #[a] => some (extend a 64)
    | "minValue", #[] => some (Build.const width (2 ^ (width - 1)))
    | "maxValue", #[] => some (Build.const width (2 ^ (width - 1) - 1))
    | _, _ => none
  extend (a : Value) (to : Nat) : Build Node := do
    Build.signExtend (← Build.resize (← num a) width) to
  unsignedOp? := match op, args with
    | "log2", #[a] => some do Build.log2 (← num a)
    | "ofNatLT", _ => args[0]?.map fun a => do Build.resize (← num a) width
    | "toNat", #[a] => some (num a)
    | "toUInt8", #[a] => some do Build.resize (← num a) 8
    | "toUInt16", #[a] => some do Build.resize (← num a) 16
    | "toUInt32", #[a] => some do Build.resize (← num a) 32
    | "toUInt64", #[a] => some do Build.resize (← num a) 64
    | _, _ => none

/-- Natural numbers grow to the width that holds every result. -/
def natOp? (op : String) (args : Array Value) : Option (Build Node) :=
  match op, args with
  | "add", #[a, b] => some do wide a b (fun x y => max x y + 1) Build.add
  | "mul", #[a, b] => some do wide a b (· + ·) Build.mul
  | "sub", #[a, b] => some do
    let x ← arg a; let y ← arg b
    let width := max x.width y.width
    let difference ← Build.sub (← Build.resize x width) (← Build.resize y width)
    Build.mux (← Build.ult x y) (← Build.nat 0) difference
  | "succ", #[a] => some do wide a (.num (← Build.nat 1)) (fun x y => max x y + 1) Build.add
  | "pred", #[a] => some do
    let x ← arg a
    if x.width == 0 then return x
    Build.mux (← Build.eq x (← Build.nat 0)) x (← Build.sub x (← Build.const x.width 1))
  | "div", #[a, b] => some do wide a b max Build.div
  | "mod", #[a, b] | "modCore", #[a, b] => some do
    let x ← arg a; let y ← arg b
    if (← Build.const? (← Build.ult x y)) == some 1 then return x
    wide a b max Build.mod
  | "land", #[a, b] => some do wide a b max Build.and
  | "lor", #[a, b] => some do wide a b max Build.or
  | "xor", #[a, b] => some do wide a b max Build.xor
  | "shiftLeft", #[a, b] => some do
    let x ← arg a; let y ← arg b
    let most ← match ← Build.const? y with
      | some n => pure n
      | none => if y.width > 14 then pure maxWidth else pure (2 ^ y.width - 1)
    if x.width == 0 then return x
    if x.width + most > maxWidth then throw s!"needs a natural number of more than {maxWidth} bits"
    Build.shl (← Build.resize x (x.width + most)) y
  | "shiftRight", #[a, b] => some do Build.trim (← Build.shr (← arg a) (← arg b))
  | "pow", #[a, b] => some do
    let x ← constArg a "the base of a power"
    let y ← constArg b "the exponent of a power"
    if x > 1 && Build.bitsFor x * y > 2 * maxWidth then
      throw s!"needs a natural number of more than {maxWidth} bits"
    Build.nat (x ^ y)
  | "log2", #[a] => some do Build.log2 (← arg a)
  | "decEq", #[a, b] | "beq", #[a, b] => some do Build.eq (← num a) (← num b)
  | "decLt", #[a, b] | "blt", #[a, b] => some do Build.ult (← num a) (← num b)
  | "decLe", #[a, b] | "ble", #[a, b] => some do Build.ule (← num a) (← num b)
  | "testBit", #[a, b] => some do Build.resize (← Build.shr (← arg a) (← arg b)) 1
  | _, _ => none
where
  arg (v : Value) : Build Node := do Build.trim (← num v)
  wide (a b : Value) (width : Nat → Nat → Nat) (f : Node → Node → Build Node) : Build Node := do
    let x ← arg a; let y ← arg b
    let width := width x.width y.width
    Build.trim (← f (← Build.resize x width) (← Build.resize y width))

/-- Operations of `BitVec` whose first argument is the width. Other functions use their Lean bodies. -/
def bitVecOp? (op : String) (args : Array Value) : Option (Build Node) :=
  let width := constArg args[0]! "the width of a `BitVec`"
  let two (a b : Value) (f : Node → Node → Build Node) : Option (Build Node) :=
    some do binary (← width) f a b
  let one (a : Value) (f : Node → Build Node) : Option (Build Node) :=
    some do f (← Build.resize (← num a) (← width))
  match op, args with
  | "add", #[_, a, b] => two a b Build.add
  | "sub", #[_, a, b] => two a b Build.sub
  | "mul", #[_, a, b] => two a b Build.mul
  | "udiv", #[_, a, b] => two a b Build.div
  | "umod", #[_, a, b] => two a b Build.mod
  | "sdiv", #[_, a, b] => two a b Build.sdiv
  | "srem", #[_, a, b] => two a b Build.srem
  | "slt", #[_, a, b] => two a b Build.slt
  | "sle", #[_, a, b] => two a b fun x y => do Build.not (← Build.slt y x)
  | "neg", #[_, a] => one a Build.neg
  | "not", #[_, a] => one a Build.not
  | "ofNat", #[_, a] => one a pure
  | "shiftLeft", #[_, a, s] => one a fun x => do Build.shl x (← num s)
  | "ushiftRight", #[_, a, s] => one a fun x => do Build.shr x (← num s)
  | "sshiftRight", #[_, a, s] => one a fun x => do Build.sar x (← num s)
  | "sshiftRight'", #[_, _, a, s] => one a fun x => do Build.sar x (← num s)
  | "signExtend", #[_, to, a] =>
    one a fun x => do Build.signExtend x (← constArg to "the width of a `BitVec`")
  | "setWidth", #[_, to, a] | "zeroExtend", #[_, to, a] | "truncate", #[_, to, a] =>
    one a fun x => do Build.resize x (← constArg to "the width of a `BitVec`")
  | _, _ => none

def primitive? (name : Name) (args : Array Value) : Option (Build Node) :=
  match name with
  | .str (.str .anonymous type) op =>
    if type == "Nat" then natOp? op args
    else if type == "BitVec" then bitVecOp? op args
    else if type == "Bool" then
      if args.size == 1 && (op.startsWith "toUInt" || op.startsWith "toInt") then
        (fixedWidth? (op.drop 2).toString).map fun (width, _) => do
          Build.resize (← num args[0]!) width
      else none
    else (fixedWidth? type).bind fun (width, signed) => fixedOp? width signed op args
  | ``strictAnd => some (binary 1 Build.and args[0]! args[1]!)
  | ``strictOr => some (binary 1 Build.or args[0]! args[1]!)
  | _ => none

/-- Why a declaration without a Lean body has no hardware translation. -/
def externReason (name : Name) : String :=
  let last := Leanfran.componentString name
  if last == "toInt" || last == "ofInt" then s!"uses `{name}`, but `Int` has arbitrary precision" else
  match name.getRoot.toString with
  | "Int" => s!"uses `{name}`, but `Int` has arbitrary precision"
  | "Array" | "ByteArray" | "FloatArray" | "List" => s!"uses `{name}`, but the length of the value is dynamic"
  | "String" | "Substring" | "Char" => s!"uses `{name}`, but text has no hardware translation"
  | "Float" | "Float32" => s!"uses `{name}`, but floating point has no hardware translation"
  | "IO" | "ST" | "EIO" | "BaseIO" => s!"uses `{name}`, but `IO` has side effects"
  | "USize" | "ISize" => s!"uses `{name}`, but its width depends on the platform"
  | "panicCore" => "may panic"
  | _ => s!"uses `{name}`, which has no hardware translation"

structure Context where
  env : Environment
  self : Name
  stack : List Name := []

abbrev Vars := Std.HashMap Nat Value

private def checkType : IRType → Build Unit
  | .float | .float32 => throw "uses floating point, which has no hardware translation"
  | .usize => throw "uses a `USize`, whose width depends on the platform"
  | _ => pure ()

private def read (vars : Vars) (x : VarId) : Build Value := do
  let some v := vars[x.idx]? | throw s!"reads the unknown variable {x.idx}"
  return v

private def readArg (vars : Vars) : Arg → Build Value
  | .var x => read vars x
  | .erased => return .erased

private def matching (index : Nat) : Alt → Bool
  | .ctor info _ => info.cidx == index
  | .default _ => true

private partial def skipOwnership : FnBody → FnBody
  | .inc _ _ _ _ k | .dec _ _ _ _ k | .del _ k => skipOwnership k
  | b => b

private def scalarField (offset : Nat) : Alternative → Option Value
  | (_, _, _, scalars) => (scalars.find? (·.1 == offset)).map (·.2)

private def update (vars : Vars) (x : VarId) (f : Alternative → Alternative) : Build Vars := do
  let .object alts ← read vars x | throw "writes a field of a value without fields"
  return vars.insert x.idx (.object (alts.map f))

mutual
  partial def call (ctx : Context) (name : Name) (args : Array Value) : Build Value := do
    if let some result := primitive? name args then return .num (← result)
    let some decl := findEnvDecl ctx.env name | throw s!"uses `{name}`, which has no IR"
    if (getInitFnNameFor? ctx.env name).isSome then throw s!"uses `{name}`, which `IO` initializes"
    let .fdecl (xs := params) (body := body) .. := decl | throw (externReason name)
    if (ctx.stack.filter (· == name)).length ≥ maxDepth then
      throw s!"the recursion of `{name}` is not bounded by constants ({maxDepth} nested calls inlined)"
    modify fun c => {c with calls := c.calls + 1}
    if (← get).calls > maxCalls then throw s!"needs more than {maxCalls} function calls"
    for p in params do checkType p.ty
    let ctx := {ctx with self := name, stack := name :: ctx.stack}
    let out ← iterate .self name (args := args) fun args =>
      run ctx ((params.zip args).foldl (fun vars (p, v) => vars.insert p.x.idx v) {}) body
    let some value := out.ret? | throw s!"`{name}` returns no value"
    return value

  partial def expression (ctx : Context) (vars : Vars) (type : IRType) : IR.Expr → Build Value
    | .ctor info ys | .reuse _ info _ ys => do
      if type.isScalar then return .num (← Build.nat info.cidx)
      return .object #[(← high, info.cidx, ← ys.mapM (readArg vars), #[])]
    | .reset .. => return .erased
    | .proj i x => do project (← read vars x) (·.2.2.1[i]?)
    | .sproj _ offset x => do project (← read vars x) (scalarField offset)
    | .uproj .. => throw "uses a `USize`, whose width depends on the platform"
    | .fap c ys => do call ctx c (← ys.mapM (readArg vars))
    | .pap c _ => throw s!"makes a closure of `{c}`, which needs heap allocation"
    | .ap .. => throw "calls a function value, which needs a closure"
    | .box _ x | .unbox x => read vars x
    | .lit (.num n) => return .num (← Build.nat n)
    | .lit (.str _) => throw "uses a `String`, which has no hardware translation"
    | .isShared _ => return .num (← high)

  partial def run (ctx : Context) (vars : Vars) (body : FnBody) : Build Outcome := do
    match body with
    | .vdecl x type e k =>
      checkType type
      if let some ys := isSelfTailCall ctx.self body skipOwnership then
        return {jumps := #[(.self, ← high, ← ys.mapM (readArg vars))]}
      run ctx (vars.insert x.idx (← expression ctx vars type e)) k
    | .jdecl j params v k =>
      let out ← run ctx vars k
      let target := Target.join j.idx
      let some (cond, args) := out.take? target | return out
      let after ← iterate target ctx.self (args := args) fun args =>
        run ctx ((params.zip args).foldl (fun vars (p, v) => vars.insert p.x.idx v) vars) v
      Outcome.mux cond after (out.without target)
    | .set x i y k =>
      let y ← readArg vars y
      run ctx (← update vars x fun (guard, index, fields, scalars) =>
        (guard, index, fields.setIfInBounds i y, scalars)) k
    | .sset x _ offset y _ k =>
      let y ← read vars y
      run ctx (← update vars x fun (guard, index, fields, scalars) =>
        (guard, index, fields, (scalars.filter (·.1 != offset)).push (offset, y))) k
    | .setTag x index k =>
      run ctx (← update vars x fun (guard, _, fields, scalars) => (guard, index, fields, scalars)) k
    | .uset .. => throw "uses a `USize`, whose width depends on the platform"
    | .inc _ _ _ _ k | .dec _ _ _ _ k | .del _ k => run ctx vars k
    | .case _ x _ alts => do
      match ← read vars x with
      | .object ctors => caseObject ctx vars x ctors alts
      | value => caseNumber ctx vars (← num value) alts.toList
    | .ret x => return {ret? := some (← readArg vars x)}
    | .jmp j ys => return {jumps := #[(.join j.idx, ← high, ← ys.mapM (readArg vars))]}
    | .unreachable => return {}

  /-- The last alternative takes every remaining number. -/
  partial def caseNumber (ctx : Context) (vars : Vars) (n : Node) : List Alt → Build Outcome
    | [] => return {}
    | [alt] | alt@(.default _) :: _ => run ctx vars alt.body
    | .ctor info body :: rest => do
      let cond ← Build.eq n (← Build.nat info.cidx)
      match ← Build.const? cond with
      | some 0 => caseNumber ctx vars n rest
      | some _ => run ctx vars body
      | none => do
        let out ← run ctx vars body
        Outcome.mux cond out (← caseNumber ctx vars n rest)

  /-- Every branch sees `x` with the constructor that it matches. -/
  partial def caseObject (ctx : Context) (vars : Vars) (x : VarId) (ctors : Array Alternative)
      (alts : Array Alt) : Build Outcome := do
    let mut outs := #[]
    for ctor in ctors do
      if (← Build.const? ctor.1) == some 0 then continue
      let some alt := alts.find? (matching ctor.2.1) | continue
      let vars := vars.insert x.idx (.object #[(← high, ctor.2)])
      outs := outs.push (ctor.1, ← run ctx vars alt.body)
    let some (_, last) := outs.back? | return {}
    outs.pop.foldrM (fun (guard, out) rest => Outcome.mux guard out rest) last
end

/-- The value of the input ports of a type; `prefix` starts their names. -/
partial def input (name : String) : HwType → Build Value
  | .bits width => leaf width
  | .enum count => leaf (enumWidth count)
  | .option payload => do
    let valid ← Build.node (.input (name ++ "_valid")) 1
    let value ← input (name ++ "_payload") payload
    return .object #[(← Build.not valid, 0, #[], #[]), (valid, 1, #[value], #[])]
  | .struct fields => do
    let mut objects := #[]
    let mut scalars := #[]
    for (field, type, slot) in fields do
      let value ← input (name ++ "_" ++ field) type
      match slot with
      | .whole => return value
      | .object i =>
        objects := (objects ++ Array.replicate (i + 1 - objects.size) Value.erased).set! i value
      | .scalar offset => scalars := scalars.push (offset, value)
    return .object #[(← high, 0, objects, scalars)]
where
  leaf (width : Nat) : Build Value := do
    if width == 0 then return .num (← Build.nat 0)
    return .num (← Build.node (.input name) width)

/-- The nodes of the output ports of a type, in the order of `HwType.leaves`. The payload of `none` is 0. -/
partial def output (type : HwType) (value : Value) : Build (Array Node) := do
  match type with
  | .bits width => leaf width
  | .enum count => leaf (enumWidth count)
  | .option payload =>
    let .object alts := value | throw "returns an `Option` of an unknown representation"
    let some (valid, _, fields, _) := alts.find? (·.2.1 == 1)
      | return #[← low] ++ (← payload.leaves.mapM fun (_, width) => Build.const width 0)
    let nodes ← output payload (fields[0]?.getD .erased)
    let valid ← if alts.size == 1 then high else pure valid
    return #[valid] ++ (← nodes.mapM fun n => do Build.mux valid n (← Build.const n.width 0))
  | .struct fields =>
    fields.flatMapM fun (_, type, slot) => do
      output type <| ← match slot with
        | .whole => pure value
        | .object i => project value (·.2.2.1[i]?)
        | .scalar offset => project value (scalarField offset)
where
  leaf (width : Nat) : Build (Array Node) := do
    if width == 0 then return #[]
    return #[← Build.resize (← num value) width]

end Eval

end LeanVerilog
