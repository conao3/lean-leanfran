import LeanVerilog.Analyze

/-! Partial evaluation of kernel expressions to a netlist.

The evaluator is a lazy abstract machine on `ConstantInfo.value?`. A number, an enumeration and a fixed-width
integer are a node of the netlist, and a value of another inductive type has one alternative for each constructor
that it may have. Calls are inlined, so a helper on `BitVec n` is specialized to the width of its caller, and
recursion is unfolded. Types and proofs have no value, and nothing evaluates them. -/

open Lean

namespace LeanVerilog

/-- The value of an expression. -/
inductive Value where
  /-- A type, a proof, or the result of an unreachable branch. -/
  | erased
  | num (node : Node)
  /-- The constructors that the value may have, with their conditions, indices and fields. The conditions exclude
      each other, and one of them holds. -/
  | data (alts : Array (Node × Nat × Array Value))
  | lam (function : Expr) (env : List Value)
  /-- A constant that needs more arguments. -/
  | partialApp (name : Name) (args : Array Value)
  /-- `if cond then yes else no` on functions. -/
  | choice (cond : Node) (yes no : Value)
  /-- A local function that several branches may call last. Its body is evaluated once, for the joined arguments. -/
  | join (id : Nat) (function : Value)
  | text
  /-- An expression that is evaluated when its value is needed, at most once. -/
  | thunk (id : Nat)
  deriving Inhabited

abbrev Alternative := Node × Nat × Array Value

inductive Suspended where
  | done (value : Value)
  | expr (e : Expr) (env : List Value)
  | mux (cond : Node) (yes no : Value)
  deriving Inhabited

structure Memory where
  thunks : Array Suspended := #[]
  /-- The thunks whose fields are evaluated too. -/
  strict : Std.HashSet Nat := {}
  joins : Nat := 0
  steps : Nat := 0

structure Context where
  env : Environment
  /-- The joins that a call in tail position reaches. -/
  joins : List Nat := []
  /-- The nested unfoldings of each recursive function. -/
  recursion : NameMap Nat := {}
  depth : Nat := 0

/-- The nested calls of one recursive function, or the iterations of a loop. -/
def maxRecursion : Nat := 1024

/-- The nested evaluations, which bound the stack of the generator. -/
def maxDepth : Nat := 20000

/-- The unfolded constants of one definition. -/
def maxSteps : Nat := 1000000

abbrev Eval := ReaderT Context (StateT Memory Build)

/-- What an expression in tail position does: the value that it returns, and its calls of joins with their conditions
    and arguments. The conditions exclude each other, and the expression returns when none of them holds. Without
    value and calls it is unreachable. -/
structure Outcome where
  value? : Option Value := none
  jumps : Array (Nat × Node × Array Value) := #[]
  deriving Inhabited

namespace Eval

open Build (low high)

/-- The number of arguments of an operation, and its node. -/
abbrev Operation := Nat × (Array Value → Eval Node)

def reject (reason : String) : Eval α := throw reason

def suspend (thunk : Suspended) : Eval Value :=
  modifyGet fun m => (.thunk m.thunks.size, {m with thunks := m.thunks.push thunk})

/-- Types and functions need no evaluation, and a variable shares the thunk that it is bound to. -/
partial def delay (e : Expr) (env : List Value) : Eval Value :=
  match e with
  | .mdata _ e => delay e env
  | .bvar i => return env[i]!
  | .lam .. => return .lam e env
  | .sort _ | .forallE .. => return .erased
  | _ => suspend (.expr e env)

def tail (joins : List Nat) (x : Eval α) : Eval α := withReader (fun ctx => {ctx with joins}) x

def returns (value : Value) : Outcome := {value? := some value}

def unreachable : Outcome := {}

def _root_.LeanVerilog.Outcome.take? (out : Outcome) (id : Nat) : Option (Node × Array Value) :=
  (out.jumps.find? fun jump => jump.1 == id).map fun jump => jump.2

def _root_.LeanVerilog.Outcome.without (out : Outcome) (id : Nat) : Outcome :=
  {out with jumps := out.jumps.filter fun jump => jump.1 != id}

/-- `if c then a else b`, which is evaluated when it is needed unless it is a node. -/
def muxLater (c : Node) (a b : Value) : Eval Value := do
  match a, b with
  | .erased, v | v, .erased => return v
  | .num a, .num b => return .num (← Build.mux c a b)
  | .thunk i, .thunk j => if i == j then return a else suspend (.mux c a b)
  | _, _ => suspend (.mux c a b)

private def pick (a? b? : Option α) (merge : α → α → Eval α) : Eval (Option α) :=
  match a?, b? with
  | some a, some b => some <$> merge a b
  | some a, none => return some a
  | none, b? => return b?

/-- `if c then a else b` on evaluated values. A constructor that one side lacks has the fields of the other. -/
def muxValue (c : Node) (a b : Value) : Eval Value := do
  match a, b with
  | .erased, v | v, .erased => return v
  | .num a, .num b => return .num (← Build.mux c a b)
  | .text, .text => return .text
  | .data as, .data bs =>
    let indices := (as ++ bs).foldl (init := #[]) fun out alt => if out.contains alt.2.1 then out else out.push alt.2.1
    let alts ← (indices.qsort fun i j => i < j).filterMapM fun index => do
      let a? := as.find? fun alt => alt.2.1 == index
      let b? := bs.find? fun alt => alt.2.1 == index
      let cond ← Build.mux c ((a?.map Prod.fst).getD (← low)) ((b?.map Prod.fst).getD (← low))
      pick a? b? (fun (_, _, xs) (_, _, ys) => return (cond, index, ← (xs.zip ys).mapM fun (x, y) => muxLater c x y))
        <&> Option.map fun (_, _, fields) => (cond, index, fields)
    return .data alts
  | .num _, .data _ | .data _, .num _ => reject "joins values of different representations"
  | _, _ => return .choice c a b

/-- `if c then a else b`. The other side of an unreachable one is always taken. -/
def Outcome.mux (c : Node) (a b : Outcome) : Eval Outcome := do
  if a.value?.isNone && a.jumps.isEmpty then return b
  if b.value?.isNone && b.jumps.isEmpty then return a
  match ← Build.const? c with
  | some 0 => return b
  | some _ => return a
  | none => pure ()
  let value? ← pick a.value? b.value? (muxValue c)
  let mut jumps := #[]
  for (id, cond, args) in a.jumps do
    match b.take? id with
    | none => jumps := jumps.push (id, ← Build.mux c cond (← low), args)
    | some (cond', args') =>
      unless args.size == args'.size do reject "calls a local function with different numbers of arguments"
      jumps := jumps.push (id, ← Build.mux c cond cond', ← (args.zip args').mapM fun (x, y) => muxLater c x y)
  for (id, cond, args) in b.jumps do
    if (a.take? id).isNone then jumps := jumps.push (id, ← Build.mux c (← low) cond, args)
  return {value?, jumps}

/-- Types that wrap one number: their constructor and their projection are the identity. -/
def isWrapper (type : Name) : Bool :=
  [``BitVec, ``Fin, ``UInt8, ``UInt16, ``UInt32, ``UInt64, ``Int8, ``Int16, ``Int32, ``Int64, ``Decidable].contains type

/-- Why a constant has no hardware translation although it may have a value. -/
def excluded? (name : Name) : Option String :=
  let uses (reason : String) := some s!"uses `{privateToUserName name}`, but {reason}"
  match (privateToUserName name).getRoot.toString with
  | "Array" | "ByteArray" | "FloatArray" | "Vector" | "Subarray" => uses "the length of the value is dynamic"
  | "String" | "Substring" | "Char" => uses "text has no hardware translation"
  | "Float" | "Float32" => uses "floating point has no hardware translation"
  | "IO" | "ST" | "EST" | "EIO" | "BaseIO" => uses "`IO` has side effects"
  | "USize" | "ISize" | "System" => uses "its width depends on the platform"
  | "panic" | "panicCore" | "panicWithPos" | "panicWithPosWithDecl" => some "may panic"
  | _ => none

/-- The expression `fun y _ => f y` for `f` on the environment. -/
private def dropProof : Expr :=
  .lam `y (.sort .zero) (.lam `h (.sort .zero) (.app (.bvar 2) (.bvar 1)) .default) .default

private def isProposition (type : Expr) : Bool := type.getForallBody == .sort .zero

mutual
  /-- Evaluate an expression that is applied to `stack`. -/
  partial def run (e : Expr) (env : List Value) (stack : Array Value) : Eval Outcome := do
    match e with
    | .mdata _ e => run e env stack
    | .bvar i => enter env[i]! stack
    | .lit (.natVal n) => return returns (.num (← Build.nat n))
    | .lit (.strVal _) => return returns .text
    | .sort _ | .forallE .. => return returns .erased
    | .lam .. => beta e env stack
    | .const name _ => constant name stack
    | .app .. =>
      let args ← e.getAppArgs.mapM fun arg => delay arg env
      run e.getAppFn env (args ++ stack)
    | .proj type i s => do
      let value ← force (← delay s env)
      enter (← project type i value) stack
    | .letE _ _ value body _ => do
      match ← delay value env with
      | function@(.lam ..) => joined #[function] fun joins => run body (joins[0]! :: env) stack
      | value => run body (value :: env) stack
    | .fvar _ | .mvar _ => reject "has a free variable"

  partial def beta (e : Expr) (env : List Value) (stack : Array Value) : Eval Outcome := do
    let mut e := e
    let mut env := env
    let mut i := 0
    while h : i < stack.size do
      match e with
      | .lam _ _ body _ => e := body; env := stack[i] :: env; i := i + 1
      | .mdata _ body => e := body
      | _ => break
    if i == 0 then return returns (.lam e env)
    run e env (stack.extract i stack.size)

  /-- Evaluate `body` with functions that it calls last at most once each. -/
  partial def joined (functions : Array Value) (body : Array Value → Eval Outcome) : Eval Outcome := do
    let first := (← get).joins
    modify fun m => {m with joins := first + functions.size}
    let ids := (Array.range functions.size).map fun i => first + i
    let mut out ← tail (ids.toList ++ (← read).joins) <|
      body ((ids.zip functions).map fun (id, function) => .join id function)
    for (id, function) in ids.zip functions do
      if let some (cond, args) := out.take? id then
        out ← Outcome.mux cond (← enter function args) (out.without id)
    return out

  /-- Evaluate a value that is applied to `stack`. -/
  partial def enter (value : Value) (stack : Array Value) : Eval Outcome := do
    match value with
    | .thunk id => do
      match (← get).thunks[id]! with
      | .done value => enter value stack
      | .expr e env => do
        unless stack.isEmpty do return ← run e env stack
        let ctx ← read
        if ctx.depth ≥ maxDepth then reject s!"needs more than {maxDepth} nested evaluations"
        let out ← withReader (fun ctx => {ctx with depth := ctx.depth + 1}) (run e env stack)
        if let (some value, true) := (out.value?, out.jumps.isEmpty) then store id value
        return out
      | .mux c a b => do
        let value ← muxValue c (← force a) (← force b)
        store id value
        enter value stack
    | _ =>
      if stack.isEmpty then return returns value
      match value with
      | .lam e env => beta e env stack
      | .partialApp name args => constant name (args ++ stack)
      | .choice c a b => do Outcome.mux c (← enter a stack) (← enter b stack)
      | .join id function =>
        if (← read).joins.contains id then return {jumps := #[(id, ← high, stack)]}
        enter function stack
      | .erased => return returns .erased
      | _ => reject "calls a value that is not a function"
  where
    store (id : Nat) (value : Value) : Eval Unit :=
      modify fun m => {m with thunks := m.thunks.set! id (.done value)}

  partial def force (value : Value) : Eval Value := do
    match value with
    | .thunk id =>
      if let .done value := (← get).thunks[id]! then return value
      let ctx ← read
      if ctx.depth ≥ maxDepth then reject s!"needs more than {maxDepth} nested evaluations"
      return (← withReader (fun ctx => {ctx with joins := [], depth := ctx.depth + 1}) (enter value #[])).value?.getD .erased
    | _ => return value

  /-- Evaluate a value and the fields of its constructors, as a call by value does. -/
  partial def forceAll (value : Value) : Eval Unit := do
    if let .thunk id := value then
      if (← get).strict.contains id then return
      modify fun m => {m with strict := m.strict.insert id}
    if let .data alts ← force value then
      for (_, _, fields) in alts do fields.forM forceAll

  partial def project (type : Name) (i : Nat) (value : Value) : Eval Value := do
    match value with
    | .erased => return .erased
    | .num _ => return if i == 0 && isWrapper type then value else .erased
    | .data alts => do
      let found := alts.filterMap fun (cond, _, fields) => fields[i]?.map fun field => (cond, field)
      let some (_, last) := found.back? | reject "reads a field that no constructor has"
      found.pop.foldrM (fun (cond, v) rest => muxLater cond v rest) last
    | _ => reject "reads a field of a function"

  partial def number (value : Value) : Eval Node := do
    match ← force value with
    | .num n => return n
    | .erased => reject "uses a value without run-time content as a number"
    | .text => reject "uses a `String`, but text has no hardware translation"
    | _ => reject "uses a value that is not a number as a number"

  partial def constantNumber (value : Value) (what : String) : Eval Nat := do
    let some n ← Build.const? (← number value) | reject s!"{what} is not constant"
    return n

  /-- Evaluate a branch for every constructor that `value` may have, and join the results. -/
  partial def branch (info : InductiveVal) (value : Value) (body : Nat → Array Value → Eval Outcome) :
      Eval Outcome := do
    if isProposition info.type then
      match info.ctors with
      | [] => return unreachable
      | [ctor] =>
        let some (.ctorInfo ctor) := (← read).env.find? ctor | reject s!"unknown constructor `{ctor}`"
        return ← body 0 (Array.replicate ctor.numFields .erased)
      | _ => reject s!"computes with a proof of `{info.name}`"
    match value with
    | .erased => return unreachable
    | .num n =>
      if isWrapper info.name then return ← body 0 #[value, .erased]
      if info.name == ``Nat then
        let zero ← Build.eq n (← Build.nat 0)
        return ← match ← Build.const? zero with
          | some 0 => do body 1 #[← pred n]
          | some _ => body 0 #[]
          | none => do Outcome.mux zero (← body 0 #[]) (← body 1 #[← pred n])
      enumeration n info.ctors.length 0 body
    | .data alts => do
      let mut outs := #[]
      for (cond, index, fields) in alts do
        if (← Build.const? cond) == some 0 then continue
        outs := outs.push (cond, ← body index fields)
      let some (_, last) := outs.back? | return unreachable
      outs.pop.foldrM (fun (cond, out) rest => Outcome.mux cond out rest) last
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
      | none => do Outcome.mux cond (← body index #[]) (← enumeration n count (index + 1) body)

  /-- Count a nested call of a recursive function. -/
  partial def recursive (name : Name) (body : Eval α) : Eval α := do
    let count := ((← read).recursion.find? name).getD 0
    if count ≥ maxRecursion then
      reject s!"the recursion of `{privateToUserName name}` is not bounded by constants ({maxRecursion} nested calls unfolded)"
    withReader (fun ctx => {ctx with recursion := ctx.recursion.insert name (count + 1)}) body

  partial def construct (ctor : ConstructorVal) (args : Array Value) : Eval Value := do
    let fields := args.extract ctor.numParams args.size
    match ctor.name with
    | ``Nat.zero => return .num (← Build.nat 0)
    | ``Nat.succ => return .num (← natural (fun x y => max x y + 1) Build.add fields[0]! (.num (← Build.nat 1)))
    | ``BitVec.ofFin =>
      return .num (← Build.resize (← number fields[0]!) (← constantNumber args[0]! "the width of a `BitVec`"))
    | _ => pure ()
    if isWrapper ctor.induct then return .num (← number fields[0]!)
    let some (.inductInfo info) := (← read).env.find? ctor.induct | reject s!"unknown type `{ctor.induct}`"
    if isProposition info.type then return .erased
    let env := (← read).env
    let numbers := info.ctors.all fun name => match env.find? name with
      | some (.ctorInfo c) => c.numFields == 0
      | _ => false
    if numbers then return .num (← Build.const (enumWidth info.ctors.length) ctor.cidx)
    return .data #[(← high, ctor.cidx, fields)]

  /-- An operation on natural numbers of bounded size, in the width that holds its result. -/
  partial def natural (width : Nat → Nat → Nat) (f : Node → Node → Build Node) (a b : Value) : Eval Node := do
    let x ← Build.trim (← number a)
    let y ← Build.trim (← number b)
    let width := width x.width y.width
    Build.trim (← f (← Build.resize x width) (← Build.resize y width))

  /-- Evaluate a constant that is applied to `args`. -/
  partial def constant (name : Name) (args : Array Value) : Eval Outcome := do
    modify fun m => {m with steps := m.steps + 1}
    if (← get).steps > maxSteps then reject s!"needs more than {maxSteps} evaluation steps"
    if let some (arity, operation) := primitive? name then
      if args.size < arity then return returns (.partialApp name args)
      return ← enter (.num (← operation args)) (args.extract arity args.size)
    if let some reason := excluded? name then reject reason
    let env := (← read).env
    let some info := env.find? name | reject s!"uses the unknown constant `{name}`"
    match info with
    | .inductInfo _ | .thmInfo _ => return returns .erased
    | .axiomInfo _ =>
      if name == ``sorryAx then reject "uses `sorry`"
      if [``propext, ``Quot.sound].contains name then
        return returns .erased
      reject s!"uses the axiom `{name}`, which has no value"
    | .quotInfo q =>
      match q.kind with
      | .ctor => if h : args.size ≥ 3 then enter args[2] (args.extract 3 args.size) else return returns (.partialApp name args)
      | .lift =>
        if h : args.size ≥ 6 then enter args[3] (#[args[5]] ++ args.extract 6 args.size)
        else return returns (.partialApp name args)
      | _ => return returns .erased
    | .opaqueInfo _ =>
      let user := privateToUserName name
      if env.contains (Compiler.mkUnsafeRecName name) then
        reject s!"the recursion of `{user}` is not bounded by constants, because the function is `partial`"
      if (getInitFnNameFor? env name).isSome then reject s!"uses `{user}`, which `IO` initializes"
      reject s!"uses `{user}`, which has no hardware translation"
    | .ctorInfo ctor =>
      let arity := ctor.numParams + ctor.numFields
      if args.size < arity then return returns (.partialApp name args)
      return returns (← construct ctor args)
    | .recInfo r =>
      let major := r.getMajorIdx
      if h : major < args.size then
        let some (.inductInfo type) := env.find? r.getMajorInduct | reject s!"unknown type `{r.getMajorInduct}`"
        let common := args.extract 0 (r.numParams + r.numMotives + r.numMinors)
        let rest := args.extract (major + 1) args.size
        let value ← if isProposition type.type then pure .erased else force args[major]
        let step := branch type value fun index fields => do
          let some rule := r.rules[index]? | return unreachable
          run rule.rhs [] (common ++ fields.extract 0 rule.nfields ++ rest)
        if type.isRec then recursive name step else step
      else return returns (.partialApp name args)
    | .defnInfo d => do
      if let some out ← eliminate? name args then return out
      let twin := Compiler.mkUnsafeRecName name
      match env.find? twin with
      | some (.defnInfo twin) => unfold twin.name twin.value args
      | _ => unfold name d.value args

  partial def unfold (name : Name) (body : Expr) (args : Array Value) : Eval Outcome := do
    if let some function := Compiler.isUnsafeRecName? name then
      if (← read).recursion.contains function then args.forM forceAll
      return ← recursive function (run body [] args)
    let some matcher := Meta.Match.Extension.getMatcherInfo? (← read).env name | return ← run body [] args
    let first := matcher.getFirstAltPos
    if args.size < matcher.arity then return ← run body [] args
    joined (args.extract first (first + matcher.numAlts)) fun joins =>
      run body [] (args.extract 0 first ++ joins ++ args.extract (first + matcher.numAlts) args.size)

  /-- Functions with a rule of their own: eliminators, and fixed points of well-founded recursion. -/
  partial def eliminate? (name : Name) (args : Array Value) : Eval (Option Outcome) := do
    let env := (← read).env
    match name with
    | ``WellFounded.fix | ``WellFounded.extrinsicFix => return ← fixpoint 4
    | ``WellFounded.Nat.fix => return ← fixpoint 3
    -- The definition composes a function for each step, and the equal `foldlTR` counts.
    | ``Fin.foldl => return ← constant ``Fin.foldlTR args
    | _ => pure ()
    unless isCasesOnRecursor env name do return none
    let some (.inductInfo info) := env.find? name.getPrefix | return none
    let major := info.numParams + 1 + info.numIndices
    let first := major + 1
    let count := info.ctors.length
    if args.size < first + count then return some (returns (.partialApp name args))
    let rest := args.extract (first + count) args.size
    let value ← if isProposition info.type then pure .erased else force args[major]!
    branch info value fun index fields => do
      let some (.ctorInfo ctor) := env.find? info.ctors[index]! | reject s!"unknown type `{info.name}`"
      enter args[first + index]! (fields.extract 0 ctor.numFields ++ rest)
  where
    fixpoint (function : Nat) : Eval (Option Outcome) := do
      if args.size < function + 2 then return some (returns (.partialApp name args))
      let again := .lam dropProof [.partialApp name (args.extract 0 (function + 1))]
      recursive name <| enter args[function]! (#[args[function + 1]!, again] ++ args.extract (function + 2) args.size)

  /-- The operations that become nodes, with the number of their arguments. Every other function is evaluated from
      its definition. -/
  partial def primitive? (name : Name) : Option Operation :=
    match name with
    | .str (.str .anonymous "Nat") op => natOperation? op
    | .str (.str .anonymous "BitVec") op => bitVecOperation? op
    | .str (.str .anonymous type) op =>
      if ["UInt8", "UInt16", "UInt32", "UInt64"].contains type then unsignedOperation? op
      else if ["Int8", "Int16", "Int32", "Int64"].contains type then signedOperation? op
      else none
    | ``instDecidableEqBitVec => bitVecOperation? "decEq"
    | ``instDecidableLtBitVec => bitVecOperation? "ult"
    | ``instDecidableLeBitVec => bitVecOperation? "ule"
    | _ => none

  partial def natOperation? (op : String) : Option Operation :=
    let arithmetic (width : Nat → Nat → Nat) (f : Node → Node → Build Node) : Option Operation := some (2, fun args =>
      natural width f args[0]! args[1]!)
    let compare (f : Node → Node → Build Node) : Option Operation := some (2, fun args => do
      f (← number args[0]!) (← number args[1]!))
    match op with
    | "add" => arithmetic (fun x y => if x == 0 || y == 0 then max x y else max x y + 1) Build.add
    | "mul" => arithmetic (fun x y => if x == 0 || y == 0 then 0 else x + y) Build.mul
    | "land" => arithmetic min Build.and
    | "lor" => arithmetic max Build.or
    | "xor" => arithmetic max Build.xor
    | "div" => some (2, fun args => do
      let x ← Build.trim (← number args[0]!)
      let y ← Build.trim (← number args[1]!)
      if (← Build.const? (← Build.ult x y)) == some 1 then return ← Build.nat 0
      natural max Build.div (.num x) (.num y))
    | "mod" | "modCore" => some (2, fun args => do
      let x ← Build.trim (← number args[0]!)
      let y ← Build.trim (← number args[1]!)
      if (← Build.const? (← Build.ult x y)) == some 1 then return x
      natural max Build.mod (.num x) (.num y))
    | "sub" => some (2, fun args => do
      let x ← Build.trim (← number args[0]!)
      let y ← Build.trim (← number args[1]!)
      -- A larger constant than `x` can hold leaves nothing.
      if (← Build.const? (← Build.ult x y)) == some 1 then return ← Build.nat 0
      let width := max x.width y.width
      let difference ← Build.sub (← Build.resize x width) (← Build.resize y width)
      Build.trim (← Build.mux (← Build.ult x y) (← Build.nat 0) difference))
    | "shiftLeft" => some (2, fun args => do
      let x ← Build.trim (← number args[0]!)
      shiftLeft x (← Build.trim (← number args[1]!)))
    | "shiftRight" => some (2, fun args => do
      Build.trim (← Build.shr (← Build.trim (← number args[0]!)) (← number args[1]!)))
    | "testBit" => some (2, fun args => do
      Build.resize (← Build.shr (← Build.trim (← number args[0]!)) (← number args[1]!)) 1)
    | "pow" => some (2, fun args => do
      let y ← Build.trim (← number args[1]!)
      match ← Build.const? (← number args[0]!), ← Build.const? y with
      | some x, some y =>
        if x > 1 && Build.bitsFor x * y > 2 * maxConstant then reject s!"needs a constant of more than {maxConstant} bits"
        Build.nat (x ^ y)
      | some 2, none => shiftLeft (← Build.nat 1) y
      | _, none => reject "the exponent of a power is not constant"
      | none, some y =>
        let mut out ← Build.nat 1
        for _ in [0:y] do out ← natural (fun x y => x + y) Build.mul (.num out) args[0]!
        return out)
    | "log2" => some (1, fun args => do Build.trim (← Build.log2 (← Build.trim (← number args[0]!))))
    | "pred" => some (1, fun args => do
      let x ← Build.trim (← number args[0]!)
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
  partial def bitVecOperation? (op : String) : Option Operation :=
    let one (f : Node → Build Node) : Option Operation := some (2, fun args => do f (← number args[1]!))
    let two (f : Node → Node → Build Node) : Option Operation := some (3, fun args => do f (← number args[1]!) (← number args[2]!))
    let width (v : Value) := constantNumber v "the width of a `BitVec`"
    let resize : Option Operation := some (3, fun args => do Build.resize (← number args[2]!) (← width args[1]!))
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
    | "sshiftRight'" => some (4, fun args => do Build.sar (← number args[2]!) (← number args[3]!))
    | "ofNat" => some (2, fun args => do Build.resize (← number args[1]!) (← width args[0]!))
    | "ofNatLT" => some (3, fun args => do Build.resize (← number args[1]!) (← width args[0]!))
    | "setWidth" => resize
    | "setWidth'" => some (4, fun args => do Build.resize (← number args[3]!) (← width args[1]!))
    | "cast" => some (4, fun args => number args[3]!)
    | "signExtend" => some (3, fun args => do Build.signExtend (← number args[2]!) (← width args[1]!))
    | "append" => some (4, fun args => do Build.concat (← number args[2]!) (← number args[3]!))
    | "extractLsb'" => some (4, fun args => do
      let x ← number args[3]!
      let length ← width args[2]!
      let start ← number args[1]!
      match ← Build.const? start with
      | some start => Build.slice x start length
      | none => do Build.resize (← Build.shr x start) length)
    | _ => none

  /-- The other operations of `UInt8` to `UInt64` reach those of `BitVec` by their definitions. -/
  partial def unsignedOperation? (op : String) : Option Operation :=
    match op with
    | "decLt" => natOperation? "decLt"
    | "decLe" => natOperation? "decLe"
    | "decEq" => natOperation? "decEq"
    | _ => none

  /-- Shift amounts are taken modulo the width. -/
  partial def signedOperation? (op : String) : Option Operation :=
    let compare (f : Node → Node → Build Node) : Option Operation := some (2, fun args => do
      f (← number args[0]!) (← number args[1]!))
    let shift (f : Node → Node → Build Node) : Option Operation := compare fun x amount => do
      f x (← Build.slice amount 0 x.width.log2)
    match op with
    | "decLt" => compare Build.slt
    | "decLe" => compare fun x y => do Build.not (← Build.slt y x)
    | "decEq" => compare Build.eq
    | "shiftLeft" => shift Build.shl
    | "shiftRight" => shift Build.sar
    | _ => none
end

/-- The value of the input ports of a type; `name` starts their names. -/
partial def input (name : String) : HwType → Build Value
  | .bits width => leaf width
  | .enum count => leaf (enumWidth count)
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
  | .enum count => leaf (enumWidth count)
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
    | value => return #[← Build.resize (← number value) width]
  zeros (type : HwType) : Eval (Array Node) := type.leaves.mapM fun (_, width) => Build.const width 0

/-- Evaluate a definition on arguments. -/
def call (name : Name) (args : Array Value) : Eval Value := do
  let some value := (← constant name args).value? | reject "no input reaches a result"
  return value

end Eval

end LeanVerilog
