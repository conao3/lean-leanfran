import Lean
import Leanfran.IR.Analysis
import Leanfran.Header
import Leanfran.Names

open Lean Lean.IR
open Leanfran.IRAnalysis

namespace LeanSwift

def leanTarget (env : Environment) (c : Name) : Name :=
  let target := Leanfran.csimpTarget env c
  if (Leanfran.Csimp.target? env "swift" target).isSome then c else target

def liveParam (p : Param) : Bool := !(p.ty.isErased || p.ty.isVoid)

def joinArgs (xs : Array String) : String := ", ".intercalate xs.toList

private def escapeChar (c : Char) : String :=
  if c.toNat < 32 || c.toNat ≥ 127 || ['#', '"', '\\'].contains c then
    "\\u{" ++ String.ofList (Nat.toDigits 16 c.toNat) ++ "}"
  else c.toString

def escape (s : String) := String.join (s.toList.map escapeChar)

def quoteSwift (s : String) := "\"" ++ escape s ++ "\""

def generatedLine (generator : String) (mod : Name) : String :=
  let h : Leanfran.Header := {lang := "swift", generator, module? := some (escape mod.toString)}
  s!"// {h.text}\n"

namespace Emit

def literal (ty : IRType) : LitVal → String
  | .str s => s!"RT.string({quoteSwift s})"
  | .num n =>
    match ty with
    | .uint8 => s!"LeanVal({n % 256})"
    | .uint16 => s!"LeanVal({n % 65536})"
    | .uint32 => s!"LeanVal({n % (2^32)})"
    | .uint64 | .usize => s!"LeanVal({n % (2^64)})"
    | .float => s!"LeanVal(Double({n}).bitPattern)"
    | .float32 => s!"LeanVal(UInt64(Float({n}).bitPattern))"
    | _ => if n < 2^64 then s!"LeanVal({n})" else s!"RT.nat(\"{n}\")"

structure Plan where
  index : Std.HashMap Name Nat
  decls : Std.HashMap Name Decl
  closures : Std.HashSet Name

def Plan.method (p : Plan) (n : Name) : String :=
  let suffix := if Leanfran.componentString n == "_leanfran_spec" then "___leanfran__spec" else ""
  s!"f{p.index[n]!}{suffix}"

structure Ctx extends Plan where
  self : Decl
  vars : Std.HashMap Nat IRType
  joins : Std.HashMap Nat (Array Param × FnBody × Nat)

def Ctx.value (_ : Ctx) (x : VarId) : String := s!"x[{x.idx}]"

def Ctx.arg (ctx : Ctx) (a : Arg) : String := Id.run do
  let .var x := a | return "LeanVal()"
  let actual := ctx.vars.getD x.idx .object
  if actual.isErased || actual.isVoid then return "LeanVal()"
  return ctx.value x

def Ctx.arguments (ctx : Ctx) (c : Name) (ys : Array Arg) : String :=
  joinArgs (((ctx.decls[c]!.params.zip ys).filter (liveParam ·.1)).map fun (_, y) => ctx.arg y)

def Ctx.expression (ctx : Ctx) (ty : IRType) : IR.Expr → Except String String
  | .ctor info ys =>
    if ty.isScalar || info.isScalar then pure s!"LeanVal({info.cidx})"
    else pure s!"RT.ctor({info.cidx}, [{joinArgs (ys.map ctx.arg)}])"
  | .reset n y => pure s!"RT.reset({ctx.value y}, {n})"
  | .reuse y info _ ys =>
    pure s!"RT.reuse({ctx.value y}, {info.cidx}, [{joinArgs (ys.map ctx.arg)}])"
  | .proj i y => pure s!"{ctx.value y}.obj!.fields[{i}]"
  | .uproj i y => pure s!"{ctx.value y}.obj!.scalars[{8 * i}]!"
  | .sproj n off y => pure s!"{ctx.value y}.obj!.scalars[{8 * n + off}]!"
  | .fap c ys => pure s!"{ctx.method c}([{ctx.arguments c ys}])"
  | .pap c ys =>
    pure s!"RT.closure(apply{ctx.index[c]!}, {ctx.decls[c]!.params.size}, [{joinArgs (ys.map ctx.arg)}])"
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
    let rhs := joinArgs (moved.map fun (_, y) => ctx.arg y)
    out := line level s!"let moved = [{rhs}]"
    for ((p, _), i) in moved.zipIdx do
      out := out ++ line level s!"{ctx.value p.x} = moved[{i}]"
  return out ++ line level s!"pc = {pc}" ++ line level "continue"

partial def bodyCode (ctx : Ctx) (level : Nat) (body : FnBody) : Except String String := do
  let mut b := body
  let mut out := ""
  let emit := line level
  repeat
    if let some ys := isSelfTailCall ctx.self.name b skipDel then
      return out ++ ctx.jump level 0 ctx.self.params ys
    match b with
    | .vdecl x ty e k =>
      if tailReturns ty x k then
        match e with
        | .fap c ys =>
          return out ++ emit s!"return .next(core{ctx.index[c]!}, [{ctx.arguments c ys}], [])"
        | .ap f ys =>
          return out ++ emit s!"return RT.tailApply({ctx.value f}, [{joinArgs (ys.map ctx.arg)}])"
        | _ => pure ()
      let rhs ← ctx.expression ty e
      if ty.isVoid || ty.isErased then
        if e matches .fap .. | .ap .. then out := out ++ emit ("_ = " ++ rhs)
      else
        out := out ++ emit s!"{ctx.value x} = {rhs}"
      b := k
    | .jdecl _ _ _ k => b := k
    | .set x i y k =>
      out := out ++ emit s!"{ctx.value x}.obj!.fields[{i}] = {ctx.arg y}"
      b := k
    | .uset x i y k =>
      out := out ++ emit s!"{ctx.value x}.obj!.scalars[{8*i}] = {ctx.value y}"
      b := k
    | .sset x n off y _ k =>
      out := out ++ emit s!"{ctx.value x}.obj!.scalars[{8*n + off}] = {ctx.value y}"
      b := k
    | .setTag x tag k =>
      out := out ++ emit s!"{ctx.value x}.obj!.tag = {tag}"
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
      let scrut := if (ctx.vars.getD x.idx t).isScalar then arg ++ ".scalar" else s!"RT.tag({arg})"
      let mut first := true
      let mut fallback := emit "  fatalError(\"unreachable\")"
      for alt in alts do
        let code ← bodyCode ctx (level + 1) alt.body
        match alt with
        | .ctor info _ =>
          if first then out := out ++ emit ("switch " ++ scrut ++ " {")
          first := false
          out := out ++ emit s!"case {info.cidx}:" ++ code
        | .default _ => fallback := code
      if first then return out ++ fallback
      return out ++ emit "default:" ++ fallback ++ emit "}"
    | .ret a => return out ++ emit s!"return .value({ctx.arg a})"
    | .jmp j ys =>
      let some (ps, _, _) := ctx.joins[j.idx]? | throw s!"unknown join point {j.idx}"
      return out ++ ctx.jump level (j.idx + 1) ps ys
    | .unreachable => return out ++ emit "fatalError(\"unreachable\")"
  return out

def renderBody (ctx : Ctx) (b : FnBody) (info : BodyInfo) : Except String String := do
  let joins := info.joins.toList.mergeSort (fun a b => a.1 ≤ b.1)
  let count := ctx.vars.toList.foldl (fun n (i, t) =>
    if t.isErased || t.isVoid then n else max n (i + 1)) 0
  let mut out := line 2 s!"var x = [LeanVal](repeating: LeanVal(), count: {count})"
  for (p, i) in (ctx.self.params.filter liveParam).zipIdx do
    out := out ++ line 2 s!"{ctx.value p.x} = a[{i}]"
  if count == 0 then out := ""
  if joins.isEmpty && !info.selfTail then
    let code ← bodyCode ctx 2 b
    if !ctx.self.params.any liveParam && !code.contains "x[" then return code
    return out ++ code
  out := out ++ line 2 "var pc = 0" ++ line 2 "while true {" ++ line 3 "switch pc {" ++ line 3 "case 0:"
  out := out ++ (← bodyCode ctx 4 b)
  for (j, _, body, _) in joins do
    out := out ++ line 3 s!"case {j+1}:" ++ (← bodyCode ctx 4 body)
  return out ++ line 3 "default: fatalError(\"unknown join\")" ++ line 3 "}" ++ line 2 "}"

def externCode (env : Environment) (exports : Std.HashMap String Name) (plan : Plan) (d : Decl) :
    Except String String := do
  let some sym := externSymbol env d.name | throw s!"extern without C symbol: {d.name}"
  if sym.startsWith "swift:" then
    return line 2 s!"return .value(bridge{plan.index[d.name]!}(a))"
  let some target := exports[sym]? | return line 2 s!"return .value(RT.{sym}(a))"
  let ps := d.params.filter liveParam
  let qs := plan.decls[target]!.params.filter liveParam
  unless ps.size == qs.size do throw s!"incompatible arity for {sym}"
  let mut acquire := ""
  let mut release := #[]
  for ((p, q), i) in (ps.zip qs).zipIdx do
    if p.ty.isPossibleRef && p.borrow != q.borrow then
      if p.borrow then acquire := acquire ++ line 2 s!"RT.inc(a[{i}])"
      else release := release.push s!"a[{i}]"
  return acquire ++ line 2 s!"return .next(core{plan.index[target]!}, a, [{joinArgs release}])"

def emitDecl (env : Environment) (exports : Std.HashMap String Name) (plan : Plan) (d : Decl) :
    Except String String := do
  let i := plan.index[d.name]!
  let name := plan.method d.name
  let mut out := ""
  let mut call := s!"RT.run(core{i}(a))"
  if let .fdecl _ #[] .. := d then
    out := line 1 s!"private static let v{i} = RT.persistent(RT.run(init{i}([])))"
    out := out ++ line 1 ("private static func core" ++ toString i ++ "(_ a: [LeanVal]) -> TailCall { .value(v" ++ toString i ++ ") }")
    call := s!"v{i}"
  out := out ++ line 1 ("public static func " ++ name ++ "(_ a: [LeanVal]) -> LeanVal { " ++ call ++ " }")
  let entry := if d.params.isEmpty && (d matches .fdecl ..) then "init" else "core"
  out := out ++ line 1 ("private static func " ++ entry ++ toString i ++ "(_ a: [LeanVal]) -> TailCall {")
  match d with
  | .extern .. => out := out ++ (← externCode env exports plan d)
  | .fdecl n ps _ b _ =>
    let info := analyzeBody b n skipDel
    let vars := ps.foldl (fun m p => m.insert p.x.idx p.ty) info.vars
    let ctx : Ctx := {plan with self := d, vars, joins := info.joins}
    out := out ++ (← renderBody ctx b info)
  out := out ++ line 1 "}"
  if plan.closures.contains d.name then
    let mut live := #[]
    let mut borrowed := #[]
    for (param, j) in d.params.zipIdx do
      if liveParam param then
        live := live.push s!"a[{j}]"
        if param.borrow && param.ty.isPossibleRef then borrowed := borrowed.push s!"a[{j}]"
    out := out ++ line 1 ("private static func apply" ++ toString i ++ "(_ a: [LeanVal]) -> TailCall {")
    out := out ++ line 2 s!"return .next(core{i}, [{joinArgs live}], [{joinArgs borrowed}])" ++ line 1 "}"
  return out

structure Output where
  source : String
  bridges : Array (Name × Nat × String)
  externs : Array String
  method : Name → String
  original : Name → String
  names : Array Name

/-- Resolve unqualified functions outside the generated enum, whose public methods
    commonly have the same name as the host function. -/
def Output.hostAliases (ir : Output) : String :=
  let aliases := ir.bridges.filterMap fun (_, i, host) =>
    if host.contains '.' then none else some s!"  static let target{i} = {host}\n"
  if aliases.isEmpty then "" else
    "\nprivate enum _LeanfranHosts {\n" ++ String.join aliases.toList ++ "}\n"

/-- Substitution is opt-in. Save unmodified copies of every caller for model tests. -/
def generate (env : Environment) (roots : Array Name)
    (runtimeExterns : Array String) : Except String Output := do
  let exports := exportedFns env
  let base ← collect env exports roots
  let candidates := Leanfran.Csimp.replacements env "swift"
  let mut subst : Std.HashMap Name Name := {}
  let mut extra : Array Decl := #[]
  let mut hosts := #[]
  for d in base do
    let some target := candidates[d.name]? | continue
    let some (.extern _ _ _ data) := findEnvDecl env target | throw s!"no Swift extern for {d.name}"
    let some sym := Leanfran.Csimp.target? env "swift" target | throw s!"invalid Swift extern {target}"
    hosts := hosts.push (d.name, target, (sym.drop 6).toString)
    subst := subst.insert d.name target
    extra := extra.push (.extern target d.params d.resultType data)
  let reached := Leanfran.Csimp.reaches base subst
  let copies := Leanfran.Csimp.specDecls base reached
  let decls := ((base.map (Leanfran.Csimp.substDecl subst)) ++ extra ++ copies).qsort (fun a b => Name.lt a.name b.name)
  let externs := (← externsOf (·.startsWith "swift:") env exports decls).qsort (· < ·)
  let missing := externs.filter (!runtimeExterns.contains ·)
  unless missing.isEmpty do throw s!"externs not in the runtime: {joinArgs missing}"
  let mut closures : Std.HashSet Name := {}
  let mut index : Std.HashMap Name Nat := {}
  let mut declMap : Std.HashMap Name Decl := {}
  for (d, i) in decls.zipIdx do
    index := index.insert d.name i
    declMap := declMap.insert d.name d
    if let .fdecl _ _ _ b _ := d then
      for target in (tailEdges tailReturns b {}).closures do closures := closures.insert target
  let plan : Plan := { index, decls := declMap, closures }
  let mut source := ""
  for d in decls do source := source ++ (← emitDecl env exports plan d)
  let bridges := hosts.map fun (n, target, sym) => (n, index[target]!, sym)
  return {source, bridges, externs, names := decls.map (·.name)
          method := fun n => plan.method (subst.getD n n)
          original := fun n => plan.method (if reached.contains n then Leanfran.Csimp.specName n else n)}

end Emit

end LeanSwift
