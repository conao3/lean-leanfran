import Lean.Compiler.IR
import Lean.Compiler.CSimpAttr

/-! The calls that a `@[csimp]` lemma whose target is an extern of a language replaces in the IR, for the emitters. -/

open Lean Lean.IR

namespace Leanfran.Csimp

/-- The extern `scheme:…` of `c`, the function of the language that `c` runs. -/
def target? (env : Environment) (scheme : String) (c : Name) : Option String :=
  (getExternNameFor env `c c).filter (·.startsWith s!"{scheme}:")

/-- The definitions of the `@[csimp]` lemmas of the imported modules whose other side is an extern
    `scheme:…`. The state of the environment extensions is not needed. -/
def replacements (env : Environment) (scheme : String) : Std.HashMap Name Name := Id.run do
  let mut found := {}
  for idx in [0:env.header.moduleNames.size] do
    for e in Compiler.CSimp.ext.ext.getModuleEntries env idx do
      match e with
      | .global e | .scoped _ e =>
        if (target? env scheme e.toDeclName).isSome then found := found.insert e.fromDeclName e.toDeclName
  return found

def substExpr (s : Std.HashMap Name Name) : IR.Expr → IR.Expr
  | .fap c ys => .fap (s.getD c c) ys
  | .pap c ys => .pap (s.getD c c) ys
  | e => e

partial def substBody (s : Std.HashMap Name Name) : FnBody → FnBody
  | .vdecl x ty e b => .vdecl x ty (substExpr s e) (substBody s b)
  | .jdecl j xs v b => .jdecl j xs (substBody s v) (substBody s b)
  | .case tid x xty alts => .case tid x xty (alts.map (·.modifyBody (substBody s)))
  | other => if other.isTerminal then other else other.setBody (substBody s other.body)

def substDecl (s : Std.HashMap Name Name) : Decl → Decl
  | .fdecl f xs ty b info => if s.isEmpty then .fdecl f xs ty b info else .fdecl f xs ty (substBody s b) info
  | d => d

private def exprCalls (e : IR.Expr) (acc : Array Name) : Array Name :=
  match e with
  | .fap c _ | .pap c _ => acc.push c
  | _ => acc

/-- The functions that `b` calls or makes closures of. -/
partial def calls (b : FnBody) (acc : Array Name := #[]) : Array Name := Id.run do
  let mut acc := acc
  let mut b := b
  repeat
    match b with
    | .vdecl _ _ e b2 => acc := exprCalls e acc; b := b2
    | .jdecl _ _ v b2 => acc := calls v acc; b := b2
    | .case _ _ _ alts =>
        for alt in alts do acc := calls alt.body acc
        return acc
    | .jmp _ _ | .ret _ | .unreachable => return acc
    | other => b := other.body
  return acc

/-- The declarations of `decls` that reach a key of `subst`, the keys included. -/
def reaches (decls : Array Decl) (subst : Std.HashMap Name Name) : Std.HashSet Name := Id.run do
  if subst.isEmpty then return {}
  let mut callers : Std.HashMap Name (Array Name) := {}
  for d in decls do
    if let .fdecl (f := f) (body := b) .. := d then
      for c in calls b do callers := callers.alter c fun old => some ((old.getD #[]).push f)
  let mut reached : Std.HashSet Name := {}
  let mut stack := decls.filterMap fun d => if subst.contains d.name then some d.name else none
  repeat
    match stack.back? with
    | none => break
    | some n =>
      stack := stack.pop
      if reached.contains n then continue
      reached := reached.insert n
      stack := stack ++ callers.getD n #[]
  return reached

/-- The name of the copy of `c` that keeps the Lean bodies of the replaced functions. -/
def specName (c : Name) : Name := c.str "_leanfran_spec"

/-- The copies, under `specName`, of the declarations `reached`: they call each other and no
    replacement. -/
def checkedSpecDecls (decls : Array Decl) (reached : Std.HashSet Name) : Except String (Array Decl) := do
  if reached.isEmpty then return #[]
  let names := Std.HashSet.ofArray (decls.map Decl.name)
  for d in decls do
    if let .fdecl f .. := d then
      if reached.contains f && names.contains (specName f) then
        throw s!"spec copy of {f} conflicts with existing declaration {specName f}"
  let rename := reached.fold (fun m n => m.insert n (specName n)) {}
  return decls.filterMap fun
    | .fdecl f xs ty b info =>
      if reached.contains f then some (.fdecl (specName f) xs ty (substBody rename b) info) else none
    | .extern .. => none

def specDecls (decls : Array Decl) (reached : Std.HashSet Name) : Array Decl :=
  match checkedSpecDecls decls reached with
  | .ok copies => copies
  | .error message => panic! message

end Leanfran.Csimp
