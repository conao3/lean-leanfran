import Leanfran.Synth.Audit

/-! Lazy evaluation of kernel expressions. N is a node in the target graph G. -/

open Lean

namespace Leanfran.Synth

/-- Where an expression comes from. A value keeps the scope of its expression. -/
structure Scope where
  /-- The library function that the user's code calls, for messages; anonymous in the user's code. -/
  origin : Name := .anonymous
  /-- Whether the expression belongs to a matcher that Lean made, or to a library function that the matcher calls. -/
  inMatcher : Bool := false
  deriving Inhabited

/-- The value of an expression. -/
inductive Value (N : Type) where
  /-- A type or a proof. -/
  | erased
  /-- The result of a branch that no input reaches. It alone gives way to the other side of a condition. -/
  | unreachable
  /-- A number or enumeration whose width is part of the node. -/
  | num (node : N)
  /-- A string on a target without string nodes. -/
  | text
  | irBool (node : N)
  /-- An integer of any type of Lean, as the number that it stands for. -/
  | irInt (node : N)
  | irStr (node : N)
  /-- The constructors that the value may have, with their conditions, indices and fields. The conditions exclude
      each other, and one of them holds. -/
  | data (alts : Array (N × Nat × Array (Value N)))
  /-- A function with the values of its variables. -/
  | lam (function : Expr) (env : List (Value N)) (scope : Scope)
  /-- A constant that needs more arguments. -/
  | partialApp (name : Name) (args : Array (Value N)) (scope : Scope)
  /-- `if cond then yes else no` on functions. -/
  | choice (cond : N) (yes no : Value N)
  /-- A local function that several branches may call last. Its body is evaluated once, for the joined arguments. -/
  | join (id : Nat) (function : Value N)
  /-- An expression that is evaluated when its value is needed, at most once. -/
  | thunk (id : Nat)
  deriving Inhabited

inductive Suspended (N : Type) where
  | done (value : Value N)
  | expr (e : Expr) (env : List (Value N)) (scope : Scope)
  | mux (cond : N) (yes no : Value N)
  deriving Inhabited

structure Memory (N : Type) where
  thunks : Array (Suspended N) := #[]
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

abbrev Build (G : Type) := StateT G (Except String)
abbrev Eval (N G : Type) := ReaderT Context (StateT (Memory N) (Build G))

/-- What an expression in tail position does: the value that it returns, and its calls of joins with their conditions
    and arguments. The conditions exclude each other, and the expression returns when none of them holds. Without
    value and calls it is unreachable. -/
structure Outcome (N : Type) where
  value? : Option (Value N) := none
  jumps : Array (Nat × N × Array (Value N)) := #[]
  deriving Inhabited

/-- Branch conditions and the representation of values with no runtime content. -/
class Guards (N G : Type) where
  boolean : Bool → Build G N
  known : N → Build G (Option Bool)
  mux : N → N → N → Build G N
  muxNode? : N → Value N → Value N → Option (Build G (Value N))
  fallback : N → Value N → Value N → Eval N G (Value N)
  missing : Value N
  /-- Allocate the false guard before the value merge when node numbering depends on that order. -/
  eagerLow : Bool

abbrev Force (N G : Type) := Value N → Eval N G (Value N)

/-- Rules for the leaf operations of a target. Only the machine forces suspended expressions. -/
class Target (N G : Type) where
  /-- Count beta reduction and entering a value in addition to unfolding constants. -/
  countCalls : Bool
  literal : Literal → Build G (Value N)
  project : Name → Nat → Value N → Eval N G (Value N)
  branch : InductiveVal → Value N → (Nat → Array (Value N) → Eval N G (Outcome N)) → Eval N G (Outcome N)
  construct : Force N G → ConstructorVal → Array (Value N) → Eval N G (Value N)
  operation : Force N G → Name → Bool → Option (Nat × (Array (Value N) → Eval N G (Value N)))
  excluded? : Name → Option String := fun _ => none

namespace Eval

variable {N G : Type}

def reject (reason : String) : Eval N G α := throw reason

/-- Counts one step. The step bound also applies to evaluation without recursion. -/
def tick : Eval N G Unit := do
  modify fun m => {m with steps := m.steps + 1}
  if (← get).steps > maxSteps then reject s!"needs more than {maxSteps} evaluation steps"

/-- The name for a message about `name`: that of the library function that the user's code calls. -/
def blamed (name : Name) : Eval N G Name := do
  let {origin, ..} := (← read).scope
  return privateToUserName (if origin.isAnonymous then name else origin)

def suspend (thunk : Suspended N) : Eval N G (Value N) :=
  modifyGet fun m => (.thunk m.thunks.size, {m with thunks := m.thunks.push thunk})

/-- Types and functions need no evaluation, and a variable shares the thunk that it is bound to. -/
partial def delay (e : Expr) (env : List (Value N)) : Eval N G (Value N) := do
  match e with
  | .mdata _ e => delay e env
  | .bvar i => return env[i]!
  | .lam .. => return .lam e env (← read).scope
  | .sort _ | .forallE .. => return .erased
  | _ => suspend (.expr e env (← read).scope)

def tail (joins : List Nat) (x : Eval N G α) : Eval N G α := withReader (fun ctx => {ctx with joins}) x

def within (scope : Scope) (x : Eval N G α) : Eval N G α := withReader (fun ctx => {ctx with scope}) x

def returns (value : Value N) : Outcome N := {value? := some value}

def unreachable : Outcome N := {}

def _root_.Leanfran.Synth.Outcome.take? (out : Outcome N) (id : Nat) : Option (N × Array (Value N)) :=
  (out.jumps.find? fun jump => jump.1 == id).map fun jump => jump.2

def _root_.Leanfran.Synth.Outcome.without (out : Outcome N) (id : Nat) : Outcome N :=
  {out with jumps := out.jumps.filter fun jump => jump.1 != id}

variable [ops : Guards N G]

/-- `if c then a else b`, which is evaluated when it is needed unless it is a node. -/
def muxLater (c : N) (a b : Value N) : Eval N G (Value N) := do
  if let some mux := ops.muxNode? c a b then return ← mux
  match a, b with
  | .thunk i, .thunk j => if i == j then return a else suspend (.mux c a b)
  | _, _ => suspend (.mux c a b)

private def pick (a? b? : Option α) (merge : α → α → Eval N G α) : Eval N G (Option α) :=
  match a?, b? with
  | some a, some b => some <$> merge a b
  | some a, none => return some a
  | none, b? => return b?

/-- `if c then a else b` on evaluated values. A constructor that one side lacks has the fields of the other. -/
def muxValue (c : N) (a b : Value N) : Eval N G (Value N) := do
  if let some mux := ops.muxNode? c a b then return ← mux
  match a, b with
  | .data as, .data bs =>
    let indices := (as ++ bs).foldl (init := #[]) fun out alt => if out.contains alt.2.1 then out else out.push alt.2.1
    let low ← ops.boolean false
    let alts ← (indices.qsort fun i j => i < j).filterMapM fun index => do
      let a? := as.find? fun alt => alt.2.1 == index
      let b? := bs.find? fun alt => alt.2.1 == index
      let cond ← ops.mux c ((a?.map Prod.fst).getD low) ((b?.map Prod.fst).getD low)
      pick a? b? (fun (_, _, xs) (_, _, ys) => return (cond, index, ← (xs.zip ys).mapM fun (x, y) => muxLater c x y))
        <&> Option.map fun (_, _, fields) => (cond, index, fields)
    return .data alts
  | _, _ => ops.fallback c a b

/-- `if c then a else b`. The other side of an unreachable one is always taken. -/
def Outcome.mux (c : N) (a b : Outcome N) : Eval N G (Outcome N) := do
  if a.value?.isNone && a.jumps.isEmpty then return b
  if b.value?.isNone && b.jumps.isEmpty then return a
  if let some c := ← ops.known c then return if c then a else b
  let low? ← if ops.eagerLow then some <$> ops.boolean false else pure none
  let low := match low? with
    | some n => pure n
    | none => ops.boolean false
  let value? ← pick a.value? b.value? (muxValue c)
  let mut jumps := #[]
  for (id, cond, args) in a.jumps do
    match b.take? id with
    | none => jumps := jumps.push (id, ← ops.mux c cond (← low), args)
    | some (cond', args') =>
      unless args.size == args'.size do reject "calls a local function with different numbers of arguments"
      jumps := jumps.push (id, ← ops.mux c cond cond', ← (args.zip args').mapM fun (x, y) => muxLater c x y)
  for (id, cond, args) in b.jumps do
    if (a.take? id).isNone then jumps := jumps.push (id, ← ops.mux c (← low) cond, args)
  return {value?, jumps}

/-- The expression `fun y _ => f y` for `f` on the environment. -/
private def dropProof : Expr :=
  .lam `y (.sort .zero) (.lam `h (.sort .zero) (.app (.bvar 2) (.bvar 1)) .default) .default

/-- The value of an expression that is not in tail position, whose joins are all resolved. -/
private def result (out : Outcome N) : Eval N G (Value N) := do
  unless out.jumps.isEmpty do reject "internal error: unresolved join point"
  return out.value?.getD ops.missing

variable [target : Target N G]

mutual
  /-- Evaluate an expression that is applied to `stack`. -/
  partial def run (e : Expr) (env : List (Value N)) (stack : Array (Value N)) : Eval N G (Outcome N) := do
    match e with
    | .mdata _ e => run e env stack
    | .bvar i => enter env[i]! stack
    | .lit l => return returns (← target.literal l)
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

  partial def beta (e : Expr) (env : List (Value N)) (stack : Array (Value N)) : Eval N G (Outcome N) := do
    if target.countCalls then tick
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
  partial def joined (functions : Array (Value N)) (body : Array (Value N) → Eval N G (Outcome N)) : Eval N G (Outcome N) := do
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
  partial def enter (value : Value N) (stack : Array (Value N)) : Eval N G (Outcome N) := do
    if target.countCalls then tick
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
        if (← read).joins.contains id then return {jumps := #[(id, ← ops.boolean true, stack)]}
        enter function stack
      | .erased => return returns .erased
      | _ => reject "calls a value that is not a function"
  where
    store (id : Nat) (value : Value N) : Eval N G Unit :=
      modify fun m => {m with thunks := m.thunks.set! id (.done value)}

  partial def force (value : Value N) : Eval N G (Value N) := do
    match value with
    | .thunk id =>
      if let .done value := (← get).thunks[id]! then return value
      let ctx ← read
      if ctx.depth ≥ maxDepth then reject s!"needs more than {maxDepth} nested evaluations"
      result (← withReader (fun ctx => {ctx with joins := [], depth := ctx.depth + 1}) (enter value #[]))
    | _ => return value

  /-- Evaluate a value and the fields of its constructors, as a call by value does. -/
  partial def forceAll (value : Value N) : Eval N G Unit := do
    if let .thunk id := value then
      if (← get).strict.contains id then return
      modify fun m => {m with strict := m.strict.insert id}
    if let .data alts ← force value then
      for (_, _, fields) in alts do fields.forM forceAll

  partial def project (type : Name) (i : Nat) (value : Value N) : Eval N G (Value N) := do
    match value with
    | .data alts => do
      let found := alts.filterMap fun (cond, _, fields) => fields[i]?.map fun field => (cond, field)
      let some (_, last) := found.back? | reject "reads a field that no constructor has"
      found.pop.foldrM (fun (cond, v) rest => muxLater cond v rest) last
    | _ => target.project type i value

  /-- Evaluate a branch for every constructor that `value` may have, and join the results. -/
  partial def branch (info : InductiveVal) (value : Value N) (body : Nat → Array (Value N) → Eval N G (Outcome N)) :
      Eval N G (Outcome N) := do
    if isProposition info.type then
      match info.ctors with
      | [] => return unreachable
      | [ctor] =>
        let some (.ctorInfo ctor) := (← read).env.find? ctor | reject s!"unknown constructor `{ctor}`"
        if hasDataFields ctor then
          reject s!"eliminating a proposition with data fields is not supported: `{info.name}`"
        return ← body 0 (Array.replicate ctor.numFields .erased)
      | _ => reject s!"computes with a proof of `{info.name}`"
    match value with
    | .data alts => do
      let mut outs := #[]
      for (cond, index, fields) in alts do
        if (← ops.known cond) == some false then continue
        outs := outs.push (cond, ← body index fields)
      let some (_, last) := outs.back? | return unreachable
      outs.pop.foldrM (fun (cond, out) rest => Outcome.mux cond out rest) last
    | _ => target.branch info value body

  /-- Count a nested call of a recursive function. -/
  partial def recursive (name : Name) (body : Eval N G α) : Eval N G α := do
    let count := ((← read).recursion.find? name).getD 0
    if count ≥ maxRecursion then
      reject s!"the recursion of `{← blamed name}` is not bounded by constants ({maxRecursion} nested calls unfolded)"
    withReader (fun ctx => {ctx with recursion := ctx.recursion.insert name (count + 1)}) body

  /-- Evaluate a constant that is applied to `args`. -/
  partial def constant (name : Name) (args : Array (Value N)) : Eval N G (Outcome N) := do
    tick
    let {env, library, scope, ..} ← read
    let origin := scope.origin
    if let some reason := library.replaced? name then reject s!"uses `{privateToUserName name}`, but {reason}"
    if let some (arity, apply) := target.operation force name scope.inMatcher then
      if args.size < arity then return returns (.partialApp name args scope)
      return ← enter (← apply (args.extract 0 arity)) (args.extract arity args.size)
    if let some reason := target.excluded? name then reject reason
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
    | .opaqueInfo _ => reject (opaqueReason library.target env (← blamed name) name)
    | .ctorInfo ctor =>
      let arity := ctor.numParams + ctor.numFields
      if args.size < arity then return returns (.partialApp name args scope)
      return returns (← target.construct force ctor args)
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

  partial def unfold (name : Name) (body : Expr) (args : Array (Value N)) : Eval N G (Outcome N) := do
    if let some function := Compiler.isUnsafeRecName? name then
      if (← read).recursion.contains function then args.forM forceAll
      return ← recursive function (run body [] args)
    let some matcher := Meta.Match.Extension.getMatcherInfo? (← read).env name | return ← run body [] args
    let first := matcher.getFirstAltPos
    if args.size < matcher.arity then return ← run body [] args
    joined (args.extract first (first + matcher.numAlts)) fun joins =>
      run body [] (args.extract 0 first ++ joins ++ args.extract (first + matcher.numAlts) args.size)

  partial def eliminate? (name : Name) (args : Array (Value N)) : Eval N G (Option (Outcome N)) := do
    let {env, scope, ..} ← read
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
    if args.size < first + count then return some (returns (.partialApp name args scope))
    let rest := args.extract (first + count) args.size
    let value ← if isProposition info.type then pure .erased else force args[major]!
    branch info value fun index fields => do
      let some (.ctorInfo ctor) := env.find? info.ctors[index]! | reject s!"unknown type `{info.name}`"
      enter args[first + index]! (fields.extract 0 ctor.numFields ++ rest)
  where
    fixpoint (function : Nat) : Eval N G (Option (Outcome N)) := do
      let {scope, ..} ← read
      if args.size < function + 2 then return some (returns (.partialApp name args scope))
      let again := .lam dropProof [.partialApp name (args.extract 0 (function + 1)) scope] scope
      recursive name <| enter args[function]! (#[args[function + 1]!, again] ++ args.extract (function + 2) args.size)
end

/-- Evaluate a definition on arguments. -/
def call (name : Name) (args : Array (Value N)) : Eval N G (Value N) := do
  match ← result (← constant name args) with
  | .unreachable => reject "no input reaches a result"
  | value => force value

end Eval
end Leanfran.Synth
