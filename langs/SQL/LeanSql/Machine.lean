import Lean
import LeanSql.Ir

/-! Partial evaluation of kernel expressions to the graph of `LeanSql.Ir`.

The evaluator is a lazy abstract machine on `ConstantInfo.value?`. A Boolean, an integer and a string are a node of the
graph, and a value of another inductive type has one alternative for each constructor that it may have. Calls are
inlined and recursion is unfolded. Types and proofs have no value, and nothing evaluates them.

The machine knows no operation on integers or strings. `Domain` gives it a table of primitives, which it consults
before it unfolds a constant. -/

open Lean

namespace LeanSql

/-- Where an expression comes from. A value keeps the scope of its expression. -/
structure Scope where
  /-- The library function that the user's code calls, for messages; anonymous in the user's code. -/
  origin : Name := .anonymous
  /-- Whether the expression belongs to a matcher that Lean made, or to a library function that the matcher calls. -/
  inMatcher : Bool := false
  deriving Inhabited

/-- The value of an expression. -/
inductive Value where
  /-- A type or a proof. -/
  | erased
  /-- The result of a branch that no input reaches. It alone gives way to the other side of a condition. -/
  | unreachable
  | irBool (node : NodeId)
  /-- An integer of any type of Lean, as the number that it stands for. -/
  | irInt (node : NodeId)
  | irStr (node : NodeId)
  /-- The constructors that the value may have, with their conditions, indices and fields. The conditions exclude
      each other, and one of them holds. -/
  | data (alts : Array (NodeId × Nat × Array Value))
  /-- A function with the values of its variables. -/
  | lam (function : Expr) (env : List Value) (scope : Scope)
  /-- A constant that needs more arguments. -/
  | partialApp (name : Name) (args : Array Value) (scope : Scope)
  /-- `if cond then yes else no` on functions. -/
  | choice (cond : NodeId) (yes no : Value)
  /-- A local function that several branches may call last. Its body is evaluated once, for the joined arguments. -/
  | join (id : Nat) (function : Value)
  /-- An expression that is evaluated when its value is needed, at most once. -/
  | thunk (id : Nat)
  deriving Inhabited

inductive Suspended where
  | done (value : Value)
  | expr (e : Expr) (env : List Value) (scope : Scope)
  | mux (cond : NodeId) (yes no : Value)
  deriving Inhabited

/-- How a primitive uses an argument. -/
inductive ArgKind where
  /-- A type, an instance or a proof, which is not evaluated. -/
  | skip
  | bool
  | int
  /-- A number that must be constant: an exponent or a width. -/
  | constant
  | str
  deriving BEq, Inhabited, Repr

/-- An operation that becomes nodes. `build` gets the nodes of the arguments that are not skipped. -/
structure Primitive where
  args : Array ArgKind
  result : IrSort
  build : Array NodeId → Build NodeId
  /-- Whether only the code of a matcher may use it. -/
  matcherOnly : Bool := false

/-- What the machine needs to know about constants. -/
structure Library where
  primitive? : Name → Option Primitive
  /-- Why a constant is outside the subset, although it may have a value. -/
  rejected? : Name → Option String
  /-- Why the compiled code may have another function instead of the constant, which can be a primitive. -/
  replaced? : Name → Option String
  /-- The definition that the compiler made for the recursion of a function, or the reason to reject the function. -/
  twin? : Name → Except String (Option DefinitionVal)
  /-- Whether the constant is one of Lean's own library. -/
  isLibrary : Name → Bool
  /-- Whether the name is no useful name in a message, as that of an instance. -/
  isGlue : Name → Bool
  /-- Whether a rejected constant only reads the representation of its argument. -/
  isProjection : Name → Bool
  /-- Whether Lean made the constant for a `match`. -/
  isMatcher : Name → Bool
  /-- The only field with a value of a type of numbers, computed from the number. -/
  view? : Name → Option (NodeId → Build NodeId)
  /-- Types whose constructors and fields are not values of the graph. -/
  isOpaque : Name → Bool

structure Memory where
  thunks : Array Suspended := #[]
  /-- The thunks whose fields are evaluated too. -/
  strict : Std.HashSet Nat := {}
  joins : Nat := 0
  steps : Nat := 0

structure Context where
  env : Environment
  library : Library
  /-- The joins that a call in tail position reaches. -/
  joins : List Nat := []
  /-- The nested unfoldings of each recursive function. -/
  recursion : NameMap Nat := {}
  depth : Nat := 0
  scope : Scope := {}

/-- The nested calls of one recursive function, or the iterations of a loop. -/
def maxRecursion : Nat := 1024

/-- The nested evaluations, which bound the stack of the generator. -/
def maxDepth : Nat := 20000

/-- The unfolded constants and the calls of functions of one definition. -/
def maxSteps : Nat := 1000000

abbrev Eval := ReaderT Context (StateT Memory Build)

/-- What an expression in tail position does: the value that it returns, and its calls of joins with their conditions
    and arguments. The conditions exclude each other, and the expression returns when none of them holds. Without
    value and calls it is unreachable. -/
structure Outcome where
  value? : Option Value := none
  jumps : Array (Nat × NodeId × Array Value) := #[]
  deriving Inhabited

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

/-- Why a definition without a visible value has no translation. `shown` is the name for the message. -/
def opaqueReason (env : Environment) (shown name : Name) : String :=
  if env.contains (Compiler.mkUnsafeRecName name) then
    s!"the recursion of `{shown}` is not bounded by constants, because the function is `partial`"
  else if (getInitFnNameFor? env name).isSome then s!"uses `{shown}`, which `IO` initializes"
  else s!"uses `{shown}`, which has no SQL translation"

namespace Eval

def reject (reason : String) : Eval α := throw reason

/-- Counts one step. Every unfolded constant and every call is one, so an evaluation without recursion ends too. -/
def tick : Eval Unit := do
  modify fun m => {m with steps := m.steps + 1}
  if (← get).steps > maxSteps then reject s!"needs more than {maxSteps} evaluation steps"

/-- The name for a message about `name`: that of the library function that the user's code calls. -/
def blamed (name : Name) : Eval Name := do
  let {origin, ..} := (← read).scope
  return privateToUserName (if origin.isAnonymous then name else origin)

def suspend (thunk : Suspended) : Eval Value :=
  modifyGet fun m => (.thunk m.thunks.size, {m with thunks := m.thunks.push thunk})

/-- Types and functions need no evaluation, and a variable shares the thunk that it is bound to. -/
partial def delay (e : Expr) (env : List Value) : Eval Value := do
  match e with
  | .mdata _ e => delay e env
  | .bvar i => return env[i]!
  | .lam .. => return .lam e env (← read).scope
  | .sort _ | .forallE .. => return .erased
  | _ => suspend (.expr e env (← read).scope)

def tail (joins : List Nat) (x : Eval α) : Eval α := withReader (fun ctx => {ctx with joins}) x

def within (scope : Scope) (x : Eval α) : Eval α := withReader (fun ctx => {ctx with scope}) x

def returns (value : Value) : Outcome := {value? := some value}

def unreachable : Outcome := {}

def _root_.LeanSql.Outcome.take? (out : Outcome) (id : Nat) : Option (NodeId × Array Value) :=
  (out.jumps.find? fun jump => jump.1 == id).map fun jump => jump.2

def _root_.LeanSql.Outcome.without (out : Outcome) (id : Nat) : Outcome :=
  {out with jumps := out.jumps.filter fun jump => jump.1 != id}

/-- `if c then a else b` on values of one sort. -/
private def muxNode? (c : NodeId) : Value → Value → Option (Build Value)
  | .irBool a, .irBool b => some (.irBool <$> Build.mux c a b)
  | .irInt a, .irInt b => some (.irInt <$> Build.mux c a b)
  | .irStr a, .irStr b => some (.irStr <$> Build.mux c a b)
  | _, _ => none

/-- `if c then a else b`, which is evaluated when it is needed unless it is a node. -/
def muxLater (c : NodeId) (a b : Value) : Eval Value := do
  if let some mux := muxNode? c a b then return ← mux
  match a, b with
  | .unreachable, v | v, .unreachable => return v
  | .erased, .erased => return .erased
  | .thunk i, .thunk j => if i == j then return a else suspend (.mux c a b)
  | _, _ => suspend (.mux c a b)

private def pick (a? b? : Option α) (merge : α → α → Eval α) : Eval (Option α) :=
  match a?, b? with
  | some a, some b => some <$> merge a b
  | some a, none => return some a
  | none, b? => return b?

/-- `if c then a else b` on evaluated values. A constructor that one side lacks has the fields of the other. -/
def muxValue (c : NodeId) (a b : Value) : Eval Value := do
  if let some mux := muxNode? c a b then return ← mux
  match a, b with
  | .unreachable, v | v, .unreachable => return v
  | .erased, .erased => return .erased
  | .data as, .data bs =>
    let indices := (as ++ bs).foldl (init := #[]) fun out alt => if out.contains alt.2.1 then out else out.push alt.2.1
    let low ← Build.constBool false
    let alts ← (indices.qsort fun i j => i < j).filterMapM fun index => do
      let a? := as.find? fun alt => alt.2.1 == index
      let b? := bs.find? fun alt => alt.2.1 == index
      let cond ← Build.mux c ((a?.map Prod.fst).getD low) ((b?.map Prod.fst).getD low)
      pick a? b? (fun (_, _, xs) (_, _, ys) => return (cond, index, ← (xs.zip ys).mapM fun (x, y) => muxLater c x y))
        <&> Option.map fun (_, _, fields) => (cond, index, fields)
    return .data alts
  | .irBool _, _ | .irInt _, _ | .irStr _, _ | .data _, _ | .erased, _
  | _, .irBool _ | _, .irInt _ | _, .irStr _ | _, .data _ | _, .erased =>
    reject "joins values of different representations"
  | _, _ => return .choice c a b

/-- `if c then a else b`. The other side of an unreachable one is always taken. -/
def Outcome.mux (c : NodeId) (a b : Outcome) : Eval Outcome := do
  if a.value?.isNone && a.jumps.isEmpty then return b
  if b.value?.isNone && b.jumps.isEmpty then return a
  if let some c := ← Build.constBool? c then return if c then a else b
  let low ← Build.constBool false
  let value? ← pick a.value? b.value? (muxValue c)
  let mut jumps := #[]
  for (id, cond, args) in a.jumps do
    match b.take? id with
    | none => jumps := jumps.push (id, ← Build.mux c cond low, args)
    | some (cond', args') =>
      unless args.size == args'.size do reject "calls a local function with different numbers of arguments"
      jumps := jumps.push (id, ← Build.mux c cond cond', ← (args.zip args').mapM fun (x, y) => muxLater c x y)
  for (id, cond, args) in b.jumps do
    if (a.take? id).isNone then jumps := jumps.push (id, ← Build.mux c low cond, args)
  return {value?, jumps}

/-- The expression `fun y _ => f y` for `f` on the environment. -/
private def dropProof : Expr :=
  .lam `y (.sort .zero) (.lam `h (.sort .zero) (.app (.bvar 2) (.bvar 1)) .default) .default

private def isProposition (type : Expr) : Bool := type.getForallBody == .sort .zero

/-- Whether a proof with this constructor has data. A proposition with one constructor can be eliminated to data only if
each of its fields is a proof or an index of the result type, which is the rule of the kernel. A field that is an index
counts as data. -/
private def hasDataFields (ctor : ConstructorVal) : Bool := Id.run do
  let mut type := ctor.type
  for _ in [0:ctor.numParams + ctor.numFields] do
    let .forallE _ _ body _ := type.consumeMData | return true
    type := body
  return type.consumeMData.getAppArgs.any fun arg => match arg.consumeMData with
    | .bvar i => i < ctor.numFields
    | _ => false

private def describeKind : ArgKind → String
  | .bool => "a `Bool`"
  | .str => "a `String`"
  | _ => "a number"

/-- The value of an expression that is not in tail position, whose joins are all resolved. -/
private def result (out : Outcome) : Eval Value := do
  unless out.jumps.isEmpty do reject "internal error: unresolved join point"
  return out.value?.getD .unreachable

mutual
  /-- Evaluate an expression that is applied to `stack`. -/
  partial def run (e : Expr) (env : List Value) (stack : Array Value) : Eval Outcome := do
    match e with
    | .mdata _ e => run e env stack
    | .bvar i => enter env[i]! stack
    | .lit (.natVal n) => return returns (.irInt (← Build.constInt n))
    | .lit (.strVal s) => return returns (.irStr (← Build.constStr s))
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
    tick
    let mut e := e
    let mut env := env
    let mut i := 0
    while h : i < stack.size do
      match e with
      | .lam _ _ body _ => e := body; env := stack[i] :: env; i := i + 1
      | .mdata _ body => e := body
      | _ => break
    if i == 0 then return returns (.lam e env (← read).scope)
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
    tick
    match value with
    | .thunk id => do
      match (← get).thunks[id]! with
      | .done value => enter value stack
      | .expr e env scope => do
        unless stack.isEmpty do return ← within scope (run e env stack)
        let ctx ← read
        if ctx.depth ≥ maxDepth then reject s!"needs more than {maxDepth} nested evaluations"
        let out ← withReader (fun ctx => {ctx with depth := ctx.depth + 1, scope}) (run e env stack)
        if let (some value, true) := (out.value?, out.jumps.isEmpty) then store id value
        return out
      | .mux c a b => do
        let value ← muxValue c (← force a) (← force b)
        store id value
        enter value stack
    | .unreachable => return unreachable
    | _ =>
      if stack.isEmpty then return returns value
      match value with
      | .lam e env scope => within scope (beta e env stack)
      | .partialApp name args scope => within scope (constant name (args ++ stack))
      | .choice c a b => do Outcome.mux c (← enter a stack) (← enter b stack)
      | .join id function =>
        if (← read).joins.contains id then return {jumps := #[(id, ← Build.constBool true, stack)]}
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
      result (← withReader (fun ctx => {ctx with joins := [], depth := ctx.depth + 1}) (enter value #[]))
    | _ => return value

  /-- Evaluate a value and the fields of its constructors, as a call by value does. -/
  partial def forceAll (value : Value) : Eval Unit := do
    if let .thunk id := value then
      if (← get).strict.contains id then return
      modify fun m => {m with strict := m.strict.insert id}
    if let .data alts ← force value then
      for (_, _, fields) in alts do fields.forM forceAll

  partial def project (type : Name) (i : Nat) (value : Value) : Eval Value := do
    if type == ``Decidable then return if i == 0 then value else .erased
    if value matches .unreachable then return value
    if (← read).scope.inMatcher then
      if let (0, .irInt n, some view) := (i, value, (← read).library.view? type) then return .irInt (← view n)
    if (← read).library.isOpaque type then
      reject s!"uses `{← blamed type}`, which reads the representation of `{type}`"
    match value with
    | .erased => return .erased
    | .data alts => do
      let found := alts.filterMap fun (cond, _, fields) => fields[i]?.map fun field => (cond, field)
      let some (_, last) := found.back? | reject "reads a field that no constructor has"
      found.pop.foldrM (fun (cond, v) rest => muxLater cond v rest) last
    | _ => reject s!"reads a field of a value that is not of the type `{type}`"

  /-- The node of an argument of a primitive. -/
  partial def argument (name : Name) (kind : ArgKind) (value : Value) : Eval NodeId := do
    match kind, ← force value with
    | .bool, .irBool n | .int, .irInt n | .str, .irStr n => return n
    | .constant, .irInt n =>
      let what := if name.getRoot == ``BitVec then "a width" else "an exponent"
      if (← Build.constInt? n).isNone then reject s!"uses `{← blamed name}` with {what} that is not constant"
      return n
    | _, .unreachable => reject s!"uses `{← blamed name}` on a value that no input reaches"
    | _, .erased => reject s!"uses `{← blamed name}` on a value without run-time content"
    | _, _ => reject s!"uses `{← blamed name}` on a value that is not {describeKind kind}"

  /-- Evaluate a branch for every constructor that `value` may have, and join the results. -/
  partial def branch (info : InductiveVal) (value : Value) (body : Nat → Array Value → Eval Outcome) :
      Eval Outcome := do
    if isProposition info.type then
      match info.ctors with
      | [] => return unreachable
      | [ctor] =>
        let some (.ctorInfo ctor) := (← read).env.find? ctor | reject s!"unknown constructor `{ctor}`"
        if hasDataFields ctor then
          reject s!"eliminating a proposition with data fields is not supported: `{info.name}`"
        return ← body 0 (Array.replicate ctor.numFields .erased)
      | _ => reject s!"computes with a proof of `{info.name}`"
    if info.name == ``Decidable then return ← body 0 #[value, .erased]
    if value matches .unreachable then return unreachable
    if (← read).scope.inMatcher then
      if let (.irInt n, some view) := (value, (← read).library.view? info.name) then
        return ← body 0 #[.irInt (← view n)]
    if (← read).library.isOpaque info.name then
      reject s!"uses `{← blamed info.name}`, which reads the representation of `{info.name}`"
    match value with
    | .erased => reject s!"matches on a value of the type `{info.name}` without run-time content"
    | .irBool n => choose n (body 1 #[]) (body 0 #[])
    | .irInt n =>
      let origin ← Build.constInt 0
      if info.name == ``Nat then
        choose (← Build.equal n origin) (body 0 #[]) do
          body 1 #[.irInt (← Build.clampNat (← Build.sub n (← Build.constInt 1)))]
      else if info.name == ``Int then
        choose (← Build.decideLe origin n) (do body 0 #[.irInt (← Build.clampNat n)]) do
          body 1 #[.irInt (← Build.clampNat (← Build.sub (← Build.neg n) (← Build.constInt 1)))]
      else reject s!"matches on a number of the type `{info.name}`"
    | .data alts => do
      let mut outs := #[]
      for (cond, index, fields) in alts do
        if (← Build.constBool? cond) == some false then continue
        outs := outs.push (cond, ← body index fields)
      let some (_, last) := outs.back? | return unreachable
      outs.pop.foldrM (fun (cond, out) rest => Outcome.mux cond out rest) last
    | _ => reject s!"matches on a value that is not of the type `{info.name}`"
  where
    choose (c : NodeId) (yes no : Eval Outcome) : Eval Outcome := do
      match ← Build.constBool? c with
      | some true => yes
      | some false => no
      | none => do Outcome.mux c (← yes) (← no)

  /-- Count a nested call of a recursive function. -/
  partial def recursive (name : Name) (body : Eval α) : Eval α := do
    let count := ((← read).recursion.find? name).getD 0
    if count ≥ maxRecursion then
      reject s!"the recursion of `{← blamed name}` is not bounded by constants ({maxRecursion} nested calls unfolded)"
    withReader (fun ctx => {ctx with recursion := ctx.recursion.insert name (count + 1)}) body

  partial def construct (ctor : ConstructorVal) (args : Array Value) : Eval Value := do
    let fields := args.extract ctor.numParams args.size
    let int (value : Value) := argument ctor.name .int value
    match ctor.name with
    | ``Nat.zero => return .irInt (← Build.constInt 0)
    | ``Nat.succ => return .irInt (← Build.add (← int fields[0]!) (← Build.constInt 1))
    | ``Int.ofNat => return .irInt (← int fields[0]!)
    | ``Int.negSucc => return .irInt (← Build.sub (← Build.neg (← int fields[0]!)) (← Build.constInt 1))
    | ``Bool.false => return .irBool (← Build.constBool false)
    | ``Bool.true => return .irBool (← Build.constBool true)
    | _ => pure ()
    if ctor.induct == ``Decidable then return .irBool (← argument ctor.name .bool fields[0]!)
    if (← read).library.isOpaque ctor.induct then
      reject s!"uses `{← blamed ctor.name}`, which makes a `{ctor.induct}` from its representation"
    let some (.inductInfo info) := (← read).env.find? ctor.induct | reject s!"unknown type `{ctor.induct}`"
    if isProposition info.type then return .erased
    return .data #[(← Build.constBool true, ctor.cidx, fields)]

  partial def primitive (name : Name) (p : Primitive) (args : Array Value) : Eval Value := do
    let mut nodes := #[]
    for (kind, value) in p.args.zip args do
      unless kind == .skip do nodes := nodes.push (← argument name kind value)
    let node ← p.build nodes
    return match p.result with
      | .bool => .irBool node
      | .int => .irInt node
      | .string => .irStr node

  /-- Evaluate a constant that is applied to `args`. -/
  partial def constant (name : Name) (args : Array Value) : Eval Outcome := do
    tick
    let {env, library, scope, ..} ← read
    let origin := scope.origin
    if let some reason := library.replaced? name then reject s!"uses `{privateToUserName name}`, but {reason}"
    if let some p := (library.primitive? name).filter fun p => scope.inMatcher || !p.matcherOnly then
      if args.size < p.args.size then return returns (.partialApp name args scope)
      return ← enter (← primitive name p (args.extract 0 p.args.size)) (args.extract p.args.size args.size)
    let some info := env.find? name | reject s!"uses the unknown constant `{name}`"
    if info matches .inductInfo _ | .thmInfo _ then return returns .erased
    if let some reason := library.rejected? name then
      -- The value whose representation is read has the function that the user knows.
      if library.isProjection name then args.forM fun arg => discard <| force arg
      reject s!"uses `{← blamed name}`, but {reason}"
    match info with
    | .inductInfo _ | .thmInfo _ => return returns .erased
    | .axiomInfo _ =>
      if name == ``sorryAx then reject "uses `sorry`"
      if [``propext, ``Quot.sound].contains name then return returns .erased
      reject s!"uses the axiom `{name}`, which has no value"
    | .quotInfo q =>
      match q.kind with
      | .ctor =>
        if h : args.size ≥ 3 then enter args[2] (args.extract 3 args.size) else return returns (.partialApp name args scope)
      | .lift =>
        if h : args.size ≥ 6 then enter args[3] (#[args[5]] ++ args.extract 6 args.size)
        else return returns (.partialApp name args scope)
      | _ => return returns .erased
    | .opaqueInfo _ => reject (opaqueReason env (← blamed name) name)
    | .ctorInfo ctor =>
      let arity := ctor.numParams + ctor.numFields
      if args.size < arity then return returns (.partialApp name args scope)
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
      else return returns (.partialApp name args scope)
    | .defnInfo d => do
      if let some out ← eliminate? name args then return out
      let origin := if !library.isLibrary name then .anonymous
        else if origin.isAnonymous && !library.isGlue name then name else origin
      let inMatcher := library.isMatcher name || library.isLibrary name && scope.inMatcher
      within {origin, inMatcher} do
        match library.twin? name with
        | .error reason => reject s!"uses `{privateToUserName name}`, but {reason}"
        | .ok (some twin) => unfold twin.name twin.value args
        | .ok none => unfold name d.value args

  partial def unfold (name : Name) (body : Expr) (args : Array Value) : Eval Outcome := do
    if let some function := Compiler.isUnsafeRecName? name then
      if (← read).recursion.contains function then args.forM forceAll
      return ← recursive function (run body [] args)
    let some matcher := Meta.Match.Extension.getMatcherInfo? (← read).env name | return ← run body [] args
    let first := matcher.getFirstAltPos
    if args.size < matcher.arity then return ← run body [] args
    joined (args.extract first (first + matcher.numAlts)) fun joins =>
      run body [] (args.extract 0 first ++ joins ++ args.extract (first + matcher.numAlts) args.size)

  /-- Functions with a rule of their own: eliminators, fixed points of well-founded recursion, and the comparison of
  strings. -/
  partial def eliminate? (name : Name) (args : Array Value) : Eval (Option Outcome) := do
    let {env, scope, ..} ← read
    match name with
    | ``WellFounded.fix | ``WellFounded.extrinsicFix => return ← fixpoint 4
    | ``WellFounded.Nat.fix => return ← fixpoint 3
    -- The definition composes a function for each step, and the equal `foldlTR` counts.
    | ``Fin.foldl => return ← constant ``Fin.foldlTR args
    -- The definition compares the bytes. The `==` of strings uses it too.
    | ``String.compare =>
      if args.size < 2 then return some (returns (.partialApp name args scope))
      let a ← argument name .str args[0]!
      let b ← argument name .str args[1]!
      let ordering := #[(← Build.strLt a b, 0, #[]), (← Build.strEq a b, 1, #[]), (← Build.strLt b a, 2, #[])]
      return some (returns (.data ordering))
    | _ => pure ()
    unless isCasesOnRecursor env name do return none
    let some (.inductInfo info) := env.find? name.getPrefix | return none
    let major := info.numParams + 1 + info.numIndices
    let first := major + 1
    let count := info.ctors.length
    if args.size < first + count then return some (returns (.partialApp name args scope))
    let rest := args.extract (first + count) args.size
    let value ← if isProposition info.type then pure .erased else force args[major]!
    branch info value fun index fields => do
      let some (.ctorInfo ctor) := env.find? info.ctors[index]! | reject s!"unknown type `{info.name}`"
      enter args[first + index]! (fields.extract 0 ctor.numFields ++ rest)
  where
    fixpoint (function : Nat) : Eval (Option Outcome) := do
      let {scope, ..} ← read
      if args.size < function + 2 then return some (returns (.partialApp name args scope))
      let again := .lam dropProof [.partialApp name (args.extract 0 (function + 1)) scope] scope
      recursive name <| enter args[function]! (#[args[function + 1]!, again] ++ args.extract (function + 2) args.size)
end

/-- Evaluate a definition on arguments. -/
def call (name : Name) (args : Array Value) : Eval Value := do
  match ← result (← constant name args) with
  | .unreachable => reject "no input reaches a result"
  | value => force value

/-- The node of a result of a scalar type. -/
def scalar (type : BoundaryScalar) (value : Value) : Eval NodeId := do
  match type.sort, ← force value with
  | .bool, .irBool n | .int, .irInt n | .string, .irStr n => return n
  | _, .erased | _, .unreachable => reject "has a result without a value"
  | _, _ => reject "has a result of an unknown representation"

/-- The payload of a result, and for an `Option` whether it is `some`. -/
def output (type : BoundaryType) (value : Value) : Eval (NodeId × Option NodeId) := do
  unless type.nullable do return (← scalar type.scalar value, none)
  let .data alts ← force value | reject "has a result of an unknown representation"
  match alts.find? fun alt => alt.2.1 == 1 with
  | some (cond, _, #[payload]) => return (← scalar type.scalar payload, some cond)
  | _ => return (← Build.constVal (.default type.scalar.sort), some (← Build.constBool false))

end Eval

end LeanSql
