import Lean
import Leanfran.IR.Analysis
import Leanfran.Header
import Leanfran.Names

open Lean Lean.IR
open Leanfran.IRAnalysis

namespace LeanRuby

def leanTarget (env : Environment) (c : Name) : Name :=
  let target := Leanfran.csimpTarget env c
  if (Leanfran.Csimp.target? env "ruby" target).isSome then c else target

def liveParam (p : Param) : Bool := !(p.ty.isErased || p.ty.isVoid)

def joinArgs (xs : Array String) : String := ", ".intercalate xs.toList

private def escapeChar (c : Char) : String :=
  if c.toNat < 32 || c.toNat ≥ 127 || ['#', '"', '\\'].contains c then
    "\\u{" ++ String.ofList (Nat.toDigits 16 c.toNat) ++ "}"
  else c.toString

def escape (s : String) := String.join (s.toList.map escapeChar)

def quoteRuby (s : String) := "\"" ++ escape s ++ "\""

def generatedLine (generator : String) (mod : Name) : String :=
  let h : Leanfran.Header := {lang := "ruby", generator, module? := some (escape mod.toString)}
  s!"# {h.text}\n# frozen_string_literal: true\n"

namespace Emit

def literal (ty : IRType) : LitVal → String
  | .str s => s!"RT.string({quoteRuby s})"
  | .num n =>
    match ty with
    | .uint8 => toString (n % 256)
    | .uint16 => toString (n % 65536)
    | .uint32 => toString (n % (2^32))
    | .uint64 | .usize => toString (n % (2^64))
    | .float => s!"{n}.0"
    | .float32 => s!"RT.f32({n}.0)"
    | _ => toString n

structure Plan where
  index : Std.HashMap Name Nat
  decls : Std.HashMap Name Decl
  targets : Std.HashSet Name
  cores : Std.HashSet Name
  closures : Std.HashSet Name

def Plan.method (p : Plan) (n : Name) : String := s!"f{p.index[n]!}"

def Plan.entry (p : Plan) (n : Name) : String :=
  if p.cores.contains n then s!"core{p.index[n]!}" else p.method n

structure Ctx extends Plan where
  self : Decl
  vars : Std.HashMap Nat IRType
  joins : Std.HashMap Nat (Array Param × FnBody × Nat)

def Ctx.value (_ : Ctx) (x : VarId) : String := s!"x{x.idx}"

def Ctx.core (ctx : Ctx) : Bool := ctx.cores.contains ctx.self.name

def Ctx.arg (ctx : Ctx) (a : Arg) : String := Id.run do
  let .var x := a | return "0"
  let actual := ctx.vars.getD x.idx .object
  if actual.isErased || actual.isVoid then return "0"
  return ctx.value x

def Ctx.arguments (ctx : Ctx) (c : Name) (ys : Array Arg) : String :=
  joinArgs (((ctx.decls[c]!.params.zip ys).filter (liveParam ·.1)).map fun (_, y) => ctx.arg y)

def Ctx.expression (ctx : Ctx) (ty : IRType) : IR.Expr → Except String String
  | .ctor info ys =>
    if ty.isScalar || info.isScalar then pure (toString info.cidx)
    else pure s!"RT::Ctor.new({info.cidx}, [{joinArgs (ys.map ctx.arg)}])"
  | .reset n y => pure s!"RT.reset({ctx.value y}, {n})"
  | .reuse y info _ ys =>
    pure s!"RT.reuse({ctx.value y}, {info.cidx}, [{joinArgs (ys.map ctx.arg)}])"
  | .proj i y => pure s!"{ctx.value y}.fields[{i}]"
  | .uproj i y => pure s!"{ctx.value y}.scalars[{8 * i}]"
  | .sproj n off y => pure s!"{ctx.value y}.scalars[{8 * n + off}]"
  | .fap c ys => pure s!"{ctx.method c}({ctx.arguments c ys})"
  | .pap c ys =>
    pure s!"RT::Closure.new(method(:apply{ctx.index[c]!}), {ctx.decls[c]!.params.size}, [{joinArgs (ys.map ctx.arg)}])"
  | .ap f ys => pure s!"RT.apply({ctx.value f}, [{joinArgs (ys.map ctx.arg)}])"
  | .box _ y | .unbox y => pure (ctx.value y)
  | .lit v => pure (literal ty v)
  | .isShared y => pure s!"RT.shared({ctx.value y})"

partial def skipDel : FnBody → FnBody
  | .del _ k => skipDel k
  | b => b

def tailReturns (t : IRType) (x : VarId) (k : FnBody) : Bool :=
  !t.isVoid && !t.isErased && skipDel k == .ret (.var x)

def line (level : Nat) (s : String) : String :=
  String.ofList (List.replicate (2 * level) ' ') ++ s ++ "\n"

/-- Parallel assignment, including swaps and permutations of the arguments. -/
def Ctx.jump (ctx : Ctx) (level pc : Nat) (ps : Array Param) (ys : Array Arg) : String := Id.run do
  let mut out := ""
  let moved := (ps.zip ys).filter fun (p, y) => liveParam p && y != .var p.x
  unless moved.isEmpty do
    let lhs := joinArgs (moved.map fun (p, _) => ctx.value p.x)
    let rhs := joinArgs (moved.map fun (_, y) => ctx.arg y)
    out := line level s!"{lhs} = {rhs}"
  return out ++ line level s!"pc = {pc}" ++ line level "next"

partial def bodyCode (ctx : Ctx) (level : Nat) (body : FnBody) : Except String String := do
  let mut b := body
  let mut out := ""
  let emit := line level
  repeat
    if let some ys := isSelfTailCall ctx.self.name b skipDel then
      return out ++ ctx.jump level 0 ctx.self.params ys
    match b with
    | .vdecl x ty e k =>
      if ctx.core && tailReturns ty x k then
        match e with
        | .fap c ys =>
          if ctx.targets.contains c then
            return out ++ emit s!"return RT::TailCall.new(method(:{ctx.entry c}), [{ctx.arguments c ys}])"
        | .ap f ys =>
          return out ++ emit s!"return RT.tail_apply({ctx.value f}, [{joinArgs (ys.map ctx.arg)}])"
        | _ => pure ()
      let rhs ← ctx.expression ty e
      if ty.isVoid || ty.isErased then
        if e matches .fap .. | .ap .. then out := out ++ emit rhs
      else
        out := out ++ emit s!"{ctx.value x} = {rhs}"
      b := k
    | .jdecl _ _ _ k => b := k
    | .set x i y k =>
      out := out ++ emit s!"{ctx.value x}.fields[{i}] = {ctx.arg y}"
      b := k
    | .uset x i y k =>
      out := out ++ emit s!"{ctx.value x}.scalars[{8*i}] = {ctx.value y}"
      b := k
    | .sset x n off y _ k =>
      out := out ++ emit s!"{ctx.value x}.scalars[{8*n + off}] = {ctx.value y}"
      b := k
    | .setTag x tag k =>
      out := out ++ emit s!"{ctx.value x}.tag = {tag}"
      b := k
    | .inc x n _ persistent k =>
      unless persistent do out := out ++ emit s!"RT.inc({ctx.value x}, {n})"
      b := k
    | .dec x n _ persistent k =>
      unless persistent do out := out ++ emit s!"RT.dec({ctx.value x}, {n})"
      b := k
    | .del _ k => b := k
    | .case _ x t alts =>
      let arg := ctx.arg (.var x)
      let scrut := if (ctx.vars.getD x.idx t).isScalar then arg else s!"RT.tag({arg})"
      let mut first := true
      let mut fallback := emit "  raise 'unreachable'"
      for alt in alts do
        let code ← bodyCode ctx (level + 1) alt.body
        match alt with
        | .ctor info _ =>
          if first then out := out ++ emit s!"case {scrut}"
          first := false
          out := out ++ emit s!"when {info.cidx}" ++ code
        | .default _ => fallback := code
      if first then return out ++ fallback
      return out ++ emit "else" ++ fallback ++ emit "end"
    | .ret a => return out ++ emit s!"return {ctx.arg a}"
    | .jmp j ys =>
      let some (ps, _, _) := ctx.joins[j.idx]? | throw s!"unknown join point {j.idx}"
      return out ++ ctx.jump level (j.idx + 1) ps ys
    | .unreachable => return out ++ emit "raise 'unreachable'"
  return out

def renderBody (ctx : Ctx) (b : FnBody) (info : BodyInfo) : Except String String := do
  let joins := info.joins.toList.mergeSort (fun a b => a.1 ≤ b.1)
  if joins.isEmpty && !info.selfTail then return ← bodyCode ctx 2 b
  -- Declare join parameters before any branch reads them (Ruby parses locals in source order).
  let mut out := ""
  for (idx, t) in info.vars.toList.mergeSort (fun a b => a.1 ≤ b.1) do
    unless t.isVoid || t.isErased do out := out ++ line 2 s!"x{idx} = nil"
  out := out ++ line 2 "pc = 0" ++ line 2 "while true" ++ line 3 "case pc" ++ line 3 "when 0"
  out := out ++ (← bodyCode ctx 4 b)
  for (j, _, body, _) in joins do
    out := out ++ line 3 s!"when {j+1}" ++ (← bodyCode ctx 4 body)
  return out ++ line 3 "end" ++ line 2 "end"

def arguments (ps : Array Param) : String :=
  joinArgs ((ps.filter liveParam).map fun p => s!"x{p.x.idx}")

def externCode (env : Environment) (exports : Std.HashMap String Name) (plan : Plan) (d : Decl) :
    Except String String := do
  let some sym := externSymbol env d.name | throw s!"extern without C symbol: {d.name}"
  if sym.startsWith "ruby:" then
    return line 2 s!"bridge{plan.index[d.name]!}({arguments d.params})"
  let mut callee := s!"RT.{sym}"
  let mut acquire := ""
  let mut release := ""
  if let some target := exports[sym]? then
    callee := plan.method target
    let ps := d.params.filter liveParam
    let qs := plan.decls[target]!.params.filter liveParam
    unless ps.size == qs.size do throw s!"incompatible arity for {sym}"
    for (p, q) in ps.zip qs do
      if p.ty.isPossibleRef && p.borrow != q.borrow then
        if p.borrow then acquire := acquire ++ line 2 s!"RT.inc(x{p.x.idx})"
        else release := release ++ line 2 s!"RT.dec(x{p.x.idx})"
  let call := s!"{callee}({arguments d.params})"
  if release.isEmpty then return acquire ++ line 2 call
  return acquire ++ line 2 s!"value = {call}" ++ release ++ line 2 "value"

def emitDecl (env : Environment) (exports : Std.HashMap String Name) (plan : Plan) (d : Decl) :
    Except String String := do
  let i := plan.index[d.name]!
  let args := arguments d.params
  let header := line 1 s!"def self.f{i}({args})"
  let mut out := ""
  match d with
  | .extern .. => out := header ++ (← externCode env exports plan d) ++ line 1 "end"
  | .fdecl n ps _ b _ =>
    let info := analyzeBody b n skipDel
    let vars := ps.foldl (fun m p => m.insert p.x.idx p.ty) info.vars
    let ctx : Ctx := {plan with self := d, vars, joins := info.joins}
    let mut impl := header
    if ps.isEmpty then
      out := header ++ line 2 s!"@v{i}" ++ line 1 "end"
      impl := line 1 s!"def self.init{i}()"
    else if ctx.core then
      out := header ++ line 2 s!"RT.run(core{i}({args}))" ++ line 1 "end"
      impl := line 1 s!"def self.core{i}({args})"
    out := out ++ impl ++ (← renderBody ctx b info) ++ line 1 "end"
  if plan.closures.contains d.name then
    let mut live := #[]
    let mut borrowed := #[]
    for (param, j) in d.params.zipIdx do
      if liveParam param then
        live := live.push s!"a[{j}]"
        if param.borrow && param.ty.isPossibleRef then borrowed := borrowed.push s!"a[{j}]"
    out := out ++ line 1 s!"def self.apply{i}(*a)"
    out := out ++ line 2 s!"RT::TailCall.new(method(:{plan.entry d.name}), [{joinArgs live}], [{joinArgs borrowed}])"
    out := out ++ line 1 "end"
  return out

structure Init where
  seen : Std.HashSet Name := {}
  lines : Array String := #[]

/-- Evaluate constants only after all constants reachable from their bodies. -/
partial def schedule (env : Environment) (exports : Std.HashMap String Name) (p : Plan)
    (name : Name) (st : Init) : Init := Id.run do
  if st.seen.contains name then return st
  let mut st := {st with seen := st.seen.insert name}
  match p.decls[name]! with
  | .fdecl _ ps ty b _ =>
    for c in Leanfran.Csimp.calls b do st := schedule env exports p c st
    if ps.isEmpty then
      let i := p.index[name]!
      let call := s!"init{i}()"
      let value := if ty.isScalar then call else s!"RT.persistent({call})"
      st := {st with lines := st.lines.push (line 1 s!"@v{i} = {value}")}
  | .extern .. =>
    if let some target := (externSymbol env name).bind (exports[·]?) then
      st := schedule env exports p target st
  return st

structure Output where
  source : String
  init : String
  bridges : Array (Name × Nat × String)
  externs : Array String
  method : Name → String
  original : Name → String
  names : Array Name

/-- Substitution is opt-in. Save unmodified copies of every caller for model tests. -/
def generate (env : Environment) (roots : Array Name)
    (runtimeExterns : Array String) : Except String Output := do
  let exports := exportedFns env
  let base ← collect env exports roots
  let candidates := Leanfran.Csimp.replacements env "ruby"
  let mut subst : Std.HashMap Name Name := {}
  let mut extra : Array Decl := #[]
  let mut hosts := #[]
  for d in base do
    let some target := candidates[d.name]? | continue
    let some (.extern _ _ _ data) := findEnvDecl env target | throw s!"no Ruby extern for {d.name}"
    let some sym := Leanfran.Csimp.target? env "ruby" target | throw s!"invalid Ruby extern {target}"
    hosts := hosts.push (d.name, target, (sym.drop 5).toString)
    subst := subst.insert d.name target
    extra := extra.push (.extern target d.params d.resultType data)
  let reached := Leanfran.Csimp.reaches base subst
  let copies := Leanfran.Csimp.specDecls base reached
  let decls := ((base.map (Leanfran.Csimp.substDecl subst)) ++ extra ++ copies).qsort (fun a b => Name.lt a.name b.name)
  let externs := (← externsOf (·.startsWith "ruby:") env exports decls).qsort (· < ·)
  let missing := externs.filter (!runtimeExterns.contains ·)
  unless missing.isEmpty do throw s!"externs not in the runtime: {joinArgs missing}"
  let mut edges : Std.HashMap Name TailEdges := {}
  let mut closures : Std.HashSet Name := {}
  let mut index : Std.HashMap Name Nat := {}
  let mut declMap : Std.HashMap Name Decl := {}
  for (d, i) in decls.zipIdx do
    index := index.insert d.name i
    declMap := declMap.insert d.name d
    if let .fdecl n ps t b _ := d then
      let calls := tailEdges tailReturns b {}
      for target in calls.closures do closures := closures.insert target
      unless ps.isEmpty || t.isVoid || t.isErased do edges := edges.insert n calls
  let (targets, cores) := tailPlan edges false
  let plan : Plan := { index, decls := declMap, targets, cores, closures }
  let mut source := "module Internal\n  RT = ::Leanfran::RT\n"
  let mut st : Init := {}
  for d in decls do
    source := source ++ (← emitDecl env exports plan d)
    if let .fdecl n ps .. := d then
      if ps.isEmpty then st := schedule env exports plan n st
  let init := String.join st.lines.toList ++ "end\n"
  let bridges := hosts.map fun (n, target, sym) => (n, index[target]!, sym)
  return {source, init, bridges, externs, names := decls.map (·.name)
          method := fun n => plan.method (subst.getD n n)
          original := fun n => plan.method (if reached.contains n then Leanfran.Csimp.specName n else n)}

end Emit

end LeanRuby
