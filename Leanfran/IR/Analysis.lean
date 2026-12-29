import Leanfran.Csimp
import Lean

open Lean Lean.IR

namespace Leanfran.IRAnalysis

def externSymbol (env : Environment) (c : Name) : Option String :=
  getExternNameFor env `c c

def exportedFns (env : Environment) : Std.HashMap String Name := Id.run do
  let mut m : Std.HashMap String Name := {}
  for idx in [0:env.header.moduleNames.size] do
    for (n, sym) in exportAttr.ext.getModuleEntries env idx do
      m := m.insert sym.toString n
  return m

def isSelfTailCall (self : Name) (b : @& FnBody) (skip : @& (FnBody → FnBody) := id) : Option (Array Arg) := do
  let .vdecl x _ (.fap c ys) k := b | none
  guard (c == self)
  let .ret (.var r) := skip k | none
  guard (r == x)
  return ys

structure BodyInfo where
  joins : Std.HashMap Nat (Array Param × FnBody × Nat) := {}
  recursive : Std.HashSet Nat := {}
  vars : Std.HashMap Nat IRType := {}
  selfTail : Bool := false
  deriving Inhabited

/-- A join is recursive when its own body jumps to it, including through a
    nested join. Its continuation contributes only to the total jump count. -/
partial def analyzeBody (b : FnBody) (self : Name := .anonymous) (skip : FnBody → FnBody := id)
    (locals := true) : BodyInfo :=
  go b {} {} {} false
where
  go (b : @& FnBody) (joins : Std.HashMap Nat (Array Param × FnBody × Nat))
      (recursive : Std.HashSet Nat) (vars : Std.HashMap Nat IRType) (selfTail : Bool) : BodyInfo :=
    match b with
    | .vdecl x t _ k =>
      let vars := if locals then vars.insert x.idx t else vars
      go k joins recursive vars (selfTail || (isSelfTailCall self b skip).isSome)
    | .jdecl j xs v k =>
      let vars := if locals then xs.foldl (fun a p => a.insert p.x.idx p.ty) vars else vars
      let ⟨joins, recursive, vars, selfTail⟩ := go v joins recursive vars selfTail
      let n : Nat := joins[j.idx]?.map (·.2.2) |>.getD 0
      let recursive := if n > 0 then recursive.insert j.idx else recursive
      go k (joins.insert j.idx (xs, v, n)) recursive vars selfTail
    | .case _ _ _ alts =>
      alts.foldl (fun a alt => go alt.body a.joins a.recursive a.vars a.selfTail)
        ⟨joins, recursive, vars, selfTail⟩
    | .jmp j _ =>
      let joins := joins.alter j.idx fun
        | some (xs, v, n) => some (xs, v, n + 1)
        | none => some (#[], .unreachable, 1)
      ⟨joins, recursive, vars, selfTail⟩
    | .ret _ | .unreachable => ⟨joins, recursive, vars, selfTail⟩
    | b => go b.body joins recursive vars selfTail

structure TailEdges where
  direct : Std.HashSet Name := {}
  apply : Bool := false
  closures : Std.HashSet Name := {}

partial def tailEdges (eligible : IRType → VarId → FnBody → Bool) (b : FnBody) (edges : TailEdges) : TailEdges :=
  match b with
  | .vdecl x ty e k =>
    let edges := match e with
      | .pap c _ => { edges with closures := edges.closures.insert c }
      | _ => edges
    let edges := if eligible ty x k then
      match e with
      | .fap c _ => { edges with direct := edges.direct.insert c }
      | .ap .. => { edges with apply := true }
      | _ => edges
      else edges
    tailEdges eligible k edges
  | .jdecl _ _ v k => tailEdges eligible k (tailEdges eligible v edges)
  | .case _ _ _ alts => alts.foldl (fun acc a => tailEdges eligible a.body acc) edges
  | .ret _ | .jmp .. | .unreachable => edges
  | b => tailEdges eligible b.body edges

/-- Targets of cross-function tail calls and functions that need a trampoline core.
    Some runtimes also require a core for each target, even a leaf. -/
def tailPlan (edges : Std.HashMap Name TailEdges) (wrapTargets : Bool) :
    Std.HashSet Name × Std.HashSet Name := Id.run do
  let mut tailTargets : Std.HashSet Name := {}
  for (f, calls) in edges.toList do
    for c in calls.direct do
      if c != f && edges.contains c then
        tailTargets := tailTargets.insert c
  let mut cores := if wrapTargets then tailTargets else {}
  for (f, calls) in edges.toList do
    if calls.apply || calls.direct.toList.any (fun c => c != f && tailTargets.contains c) then
      cores := cores.insert f
  return (tailTargets, cores)

/-- The first occurrence of each callee determines the traversal order. -/
private def edges (d : Decl) (exportFor : Name → Option Name) : Array Name := Id.run do
  match d with
  | .extern f .. => return (exportFor f).toArray
  | .fdecl _ _ _ b _ =>
    let mut seen : Std.HashSet Name := {}
    let mut out := #[]
    for c in Csimp.calls b do
      unless seen.contains c do
        seen := seen.insert c
        out := out.push c
    return out

/-- Search only on failure. When the emitter supplies just declarations, infer
    entry points from the incoming edges and include the first caller for cycles. -/
private def callPath (decls : Array Decl) (target : Name) (roots : Array Name)
    (exportFor : Name → Option Name) (fallback : Name → Option Name := fun _ => none) :
    String := Id.run do
  let mut graph : Std.HashMap Name (Array Name) := {}
  let mut targets : Std.HashSet Name := {}
  for d in decls do
    let next := edges d exportFor ++ (fallback d.name).toArray
    graph := graph.insert d.name next
    if roots.isEmpty then
      for c in next do targets := targets.insert c
  let mut starts := roots
  if starts.isEmpty then
    for d in decls do
      if !targets.contains d.name then starts := starts.push d.name
    if starts.isEmpty then starts := (decls[0]?).map Decl.name |>.toArray
  let mut queue := starts.map fun n => [n]
  let mut seen : Std.HashSet Name := {}
  let mut i := 0
  while let some path := queue[i]? do
    i := i + 1
    let n := path.head!
    if n == target then
      return " (call path: " ++ String.intercalate " -> " (path.reverse.map toString) ++ ")"
    if seen.contains n then continue
    seen := seen.insert n
    for c in graph.getD n #[] do queue := queue.push (c :: path)
  return s!" (call path: {target})"

def externsOf (isHost : String → Bool) (env : Environment) (exports : Std.HashMap String Name)
    (decls : Array Decl) (roots : Array Name := #[]) : Except String (Array String) := do
  let mut seen : Std.HashSet String := {}
  let mut out : Array String := #[]
  for d in decls do
    if let .extern f .. := d then
      match externSymbol env f with
      | some s =>
        if seen.contains s then continue
        seen := seen.insert s
        unless exports.contains s || isHost s do out := out.push s
      | none =>
        let path := callPath decls f roots fun n => (externSymbol env n).bind fun sym => exports[sym]?
        throw s!"extern without a C symbol: {f}{path}"
  return out

/-- Visit callers before callees in root and argument order. A fallback is visited
    after the ordinary dependencies of the declaration that needs it. -/
def collectWith (roots : Array Name) (resolve : Name → Option Decl)
    (exportFor : Name → Option Name) (fallback : Name → Option Name := fun _ => none) :
    Except String (Array Decl) := do
  let mut seen : Std.HashSet Name := {}
  let mut out : Array Decl := #[]
  let mut stack := roots.reverse
  while !stack.isEmpty do
    let n := stack.back!
    stack := stack.pop
    if seen.contains n then continue
    seen := seen.insert n
    let some d := resolve n
      | throw s!"no IR for {n} (is it noncomputable?){callPath out n roots exportFor fallback}"
    out := out.push d
    if let some copy := fallback n then
      unless seen.contains copy do stack := stack.push copy
    for c in (edges d exportFor).reverse do
      unless seen.contains c do stack := stack.push c
  return out

/-- The reason to reject `decls` when one of them gets its value from an `initialize` declaration that is not in
    `slots`, those that the backend initializes. Its IR has no value: code generated from it fails on first use. -/
def uninitialized? (env : Environment) (decls : Array Decl) (slots : Std.HashSet Name := {})
    (roots : Array Name := #[]) (exports : Std.HashMap String Name := {}) : Option String :=
  (decls.find? fun d => (getInitFnNameFor? env d.name).isSome && !slots.contains d.name).map fun d =>
    let path := callPath decls d.name roots fun n => (externSymbol env n).bind fun sym => exports[sym]?
    s!"{d.name} gets its value from an 'initialize' declaration, which the generated code does not run{path}"

/-- The declarations that `roots` reach. With `checkInits`, an `initialize` value among them is an error. -/
def collect (env : Environment) (exports : Std.HashMap String Name) (roots : Array Name)
    (subst : Std.HashMap Name Name := {}) (checkInits : Bool := true) : Except String (Array Decl) := do
  let decls ← collectWith roots (fun n => (findEnvDecl env n).map (Csimp.substDecl subst))
    (fun f => (externSymbol env f).bind (exports[·]?))
  if checkInits then
    if let some reason := uninitialized? env decls {} roots exports then throw reason
  return decls

end Leanfran.IRAnalysis
