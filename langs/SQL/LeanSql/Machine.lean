import LeanSql.Domain
import Leanfran.Synth.Machine

open Lean

namespace LeanSql

abbrev Value := Leanfran.Synth.Value NodeId
abbrev Eval := Leanfran.Synth.Eval NodeId Graph
abbrev Outcome := Leanfran.Synth.Outcome NodeId
abbrev Force := Leanfran.Synth.Force NodeId Graph

namespace Eval

open Leanfran.Synth (isProposition)
open Leanfran.Synth.Eval (blamed unreachable)
export Leanfran.Synth.Eval (reject call force project)

/-- `if c then a else b` on values of one sort. -/
private def muxNode? (c : NodeId) : Value → Value → Option (Build Value)
  | .irBool a, .irBool b => some (.irBool <$> Build.mux c a b)
  | .irInt a, .irInt b => some (.irInt <$> Build.mux c a b)
  | .irStr a, .irStr b => some (.irStr <$> Build.mux c a b)
  | .unreachable, v | v, .unreachable => some (pure v)
  | .erased, .erased => some (pure .erased)
  | _, _ => none

instance : Leanfran.Synth.Guards NodeId Graph where
  boolean := Build.constBool
  known := Build.constBool?
  mux := Build.mux
  muxNode?
  missing := .unreachable
  eagerLow := true
  fallback c a b := do
    match a, b with
    | .irBool _, _ | .irInt _, _ | .irStr _, _ | .data _, _ | .erased, _
    | _, .irBool _ | _, .irInt _ | _, .irStr _ | _, .data _ | _, .erased =>
      reject "joins values of different representations"
    | _, _ => return .choice c a b

private def projectScalar (type : Name) (i : Nat) (value : Value) : Eval Value := do
  if type == ``Decidable then return if i == 0 then value else .erased
  if value matches .unreachable then return value
  if (← read).scope.inMatcher then
    if let (0, .irInt n, some view) := (i, value, Domain.view? type) then return .irInt (← view n)
  if (← read).library.isOpaque type then
    reject s!"uses `{← blamed type}`, which reads the representation of `{type}`"
  match value with
  | .erased => return .erased
  | _ => reject s!"reads a field of a value that is not of the type `{type}`"

private def describeKind : ArgKind → String
  | .bool => "a `Bool`"
  | .str => "a `String`"
  | _ => "a number"

/-- The node of an argument of a primitive. -/
private def argument (force : Force) (name : Name) (kind : ArgKind) (value : Value) : Eval NodeId := do
  match kind, ← force value with
  | .bool, .irBool n | .int, .irInt n | .str, .irStr n => return n
  | .constant, .irInt n =>
    let what := if name.getRoot == ``BitVec then "a width" else "an exponent"
    if (← Build.constInt? n).isNone then reject s!"uses `{← blamed name}` with {what} that is not constant"
    return n
  | _, .unreachable => reject s!"uses `{← blamed name}` on a value that no input reaches"
  | _, .erased => reject s!"uses `{← blamed name}` on a value without run-time content"
  | _, _ => reject s!"uses `{← blamed name}` on a value that is not {describeKind kind}"

private def branchScalar (info : InductiveVal) (value : Value) (body : Nat → Array Value → Eval Outcome) :
    Eval Outcome := do
  if info.name == ``Decidable then return ← body 0 #[value, .erased]
  if value matches .unreachable then return unreachable
  if (← read).scope.inMatcher then
    if let (.irInt n, some view) := (value, Domain.view? info.name) then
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
  | _ => reject s!"matches on a value that is not of the type `{info.name}`"
where
  choose (c : NodeId) (yes no : Eval Outcome) : Eval Outcome := do
    match ← Build.constBool? c with
    | some true => yes
    | some false => no
    | none => do Leanfran.Synth.Eval.Outcome.mux c (← yes) (← no)

private def construct (force : Force) (ctor : ConstructorVal) (args : Array Value) : Eval Value := do
  let fields := args.extract ctor.numParams args.size
  let int (value : Value) := argument force ctor.name .int value
  match ctor.name with
  | ``Nat.zero => return .irInt (← Build.constInt 0)
  | ``Nat.succ => return .irInt (← Build.add (← int fields[0]!) (← Build.constInt 1))
  | ``Int.ofNat => return .irInt (← int fields[0]!)
  | ``Int.negSucc => return .irInt (← Build.sub (← Build.neg (← int fields[0]!)) (← Build.constInt 1))
  | ``Bool.false => return .irBool (← Build.constBool false)
  | ``Bool.true => return .irBool (← Build.constBool true)
  | _ => pure ()
  if ctor.induct == ``Decidable then return .irBool (← argument force ctor.name .bool fields[0]!)
  if (← read).library.isOpaque ctor.induct then
    reject s!"uses `{← blamed ctor.name}`, which makes a `{ctor.induct}` from its representation"
  let some (.inductInfo info) := (← read).env.find? ctor.induct | reject s!"unknown type `{ctor.induct}`"
  if isProposition info.type then return .erased
  return .data #[(← Build.constBool true, ctor.cidx, fields)]

private def primitive (force : Force) (name : Name) (p : Primitive) (args : Array Value) : Eval Value := do
  let mut nodes := #[]
  for (kind, value) in p.args.zip args do
    unless kind == .skip do nodes := nodes.push (← argument force name kind value)
  let node ← p.build nodes
  return match p.result with
    | .bool => .irBool node
    | .int => .irInt node
    | .string => .irStr node

/-- `startsWith` takes every type with an instance of `ForwardPattern`. Only the instance of Lean for `String` compares
the start of the text. -/
private def startsWith (force : Force) (args : Array Value) : Eval Value := do
  let name := ``String.startsWith
  let pattern? := match args[3]! with
    | .thunk id => return match (← get).thunks[id]! with
      | .expr e _ _ => e.getAppFn.constName?
      | _ => none
    | _ => pure none
  unless (← pattern?) == some Domain.stringPattern do
    reject s!"uses `{← blamed name}` with a pattern that is not a `String`"
  return .irBool (← Build.startsWith (← argument force name .str args[1]!) (← argument force name .str args[2]!))

private def operation (force : Force) (name : Name) (matcher : Bool) :
    Option (Nat × (Array Value → Eval Value)) := do
  if name == ``String.startsWith then return (4, startsWith force)
  if name == ``String.compare then
    return (2, fun args => do
      let a ← argument force name .str args[0]!
      let b ← argument force name .str args[1]!
      return .data #[(← Build.strLt a b, 0, #[]), (← Build.strEq a b, 1, #[]), (← Build.strLt b a, 2, #[])])
  let p ← Domain.table.get? name
  guard (matcher || !p.matcherOnly)
  return (p.args.size, primitive force name p)

instance : Leanfran.Synth.Target NodeId Graph where
  countCalls := true
  literal
    | .natVal n => return .irInt (← Build.constInt n)
    | .strVal s => return .irStr (← Build.constStr s)
  construct
  operation
  project := projectScalar
  branch := branchScalar

/-- The node of a result of a scalar type. -/
def scalar (type : BoundaryScalar) (value : Value) : Eval NodeId := do
  let value ← force value
  if let .enumeration _ names := type then
    let .data alts := value | reject "expected an enumeration"
    let some (_, idx, _) := alts.back? | reject "empty enumeration result"
    let mut result ← Build.constStr names[idx]!
    for (cond, i, _) in alts.pop.reverse do
      result ← Build.ite cond (← Build.constStr names[i]!) result
    return result
  match type.sort, value with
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
