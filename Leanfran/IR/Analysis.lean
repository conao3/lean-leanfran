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

def externsOf (isHost : String → Bool) (env : Environment) (exports : Std.HashMap String Name) (decls : Array Decl) : Except String (Array String) := do
  let mut out : Array String := #[]
  for d in decls do
    if let .extern f .. := d then
      match externSymbol env f with
      | some s => unless out.contains s || exports.contains s || isHost s do out := out.push s
      | none => throw s!"extern without a C symbol: {f}"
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
    let some d := resolve n | throw s!"no IR for {n} (is it noncomputable?)"
    out := out.push d
    if let some copy := fallback n then
      unless seen.contains copy do stack := stack.push copy
    if let .extern f .. := d then
      if let some t := exportFor f then
        unless seen.contains t do stack := stack.push t
    if let .fdecl _ _ _ b _ := d then
      for c in (Csimp.calls b).reverse do
        unless seen.contains c do stack := stack.push c
  return out

/-- The reason to reject `decls` when one of them gets its value from an `initialize` declaration that is not in
    `slots`, those that the backend initializes. Its IR has no value: code generated from it fails on first use. -/
def uninitialized? (env : Environment) (decls : Array Decl) (slots : Std.HashSet Name := {}) : Option String :=
  (decls.find? fun d => (getInitFnNameFor? env d.name).isSome && !slots.contains d.name).map fun d =>
    s!"{d.name} gets its value from an 'initialize' declaration, which the generated code does not run"

/-- The declarations that `roots` reach. With `checkInits`, an `initialize` value among them is an error. -/
def collect (env : Environment) (exports : Std.HashMap String Name) (roots : Array Name)
    (subst : Std.HashMap Name Name := {}) (checkInits : Bool := true) : Except String (Array Decl) := do
  let decls ← collectWith roots (fun n => (findEnvDecl env n).map (Csimp.substDecl subst))
    (fun f => (externSymbol env f).bind (exports[·]?))
  if checkInits then
    if let some reason := uninitialized? env decls then throw reason
  return decls

end Leanfran.IRAnalysis
