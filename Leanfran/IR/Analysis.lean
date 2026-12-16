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

/-- Join point parameters, body and number of incoming jumps. -/
partial def joinPoints (b : FnBody) (acc : Std.HashMap Nat (Array Param × FnBody × Nat)) :
    Std.HashMap Nat (Array Param × FnBody × Nat) :=
  match b with
  | .jdecl j xs v k =>
    let acc := acc.alter j.idx fun
      | some (_, _, n) => some (xs, v, n)
      | none => some (xs, v, 0)
    joinPoints k (joinPoints v acc)
  | .case _ _ _ alts => alts.foldl (fun acc a => joinPoints a.body acc) acc
  | .jmp j _ => acc.alter j.idx fun
    | some (xs, v, n) => some (xs, v, n + 1)
    | none => some (#[], .unreachable, 1)
  | .ret _ | .unreachable => acc
  | b => joinPoints b.body acc

partial def bodyVars (b : FnBody) (acc : Std.HashMap Nat IRType) : Std.HashMap Nat IRType :=
  match b with
  | .vdecl x t _ k => bodyVars k (acc.insert x.idx t)
  | .jdecl _ xs v k =>
    let acc := xs.foldl (fun a p => a.insert p.x.idx p.ty) acc
    bodyVars k (bodyVars v acc)
  | .case _ _ _ alts => alts.foldl (fun a alt => bodyVars alt.body a) acc
  | .ret _ | .jmp .. | .unreachable => acc
  | b => bodyVars b.body acc

def isSelfTailCall (self : Name) : FnBody → Option (Array Arg)
  | .vdecl x _ (.fap c ys) (.ret (.var r)) => if c == self && r == x then some ys else none
  | _ => none

partial def bodySelfTail (f : Name) (b : FnBody) : Bool :=
  match b with
  | .vdecl x _ (.fap c _) (.ret (.var r)) => (c == f && r == x)
  | .jdecl _ _ v k => bodySelfTail f v || bodySelfTail f k
  | .case _ _ _ alts => alts.any fun a => bodySelfTail f a.body
  | .ret _ | .jmp .. | .unreachable => false
  | b => bodySelfTail f b.body

structure TailEdges where
  direct : Std.HashSet Name := {}
  apply : Bool := false

partial def tailEdges (eligible : IRType → VarId → FnBody → Bool) (b : FnBody) (edges : TailEdges) : TailEdges :=
  match b with
  | .vdecl x ty e k =>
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

def collect (env : Environment) (exports : Std.HashMap String Name) (roots : Array Name)
    (subst : Std.HashMap Name Name := {}) : Except String (Array Decl) :=
  collectWith roots (fun n => (findEnvDecl env n).map (Csimp.substDecl subst))
    (fun f => (externSymbol env f).bind (exports[·]?))

end Leanfran.IRAnalysis
