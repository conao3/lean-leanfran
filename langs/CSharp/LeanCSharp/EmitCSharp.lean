import Lean
import Leanfran.IR.Analysis
import Leanfran.Header
import Leanfran.Names

open Lean Lean.IR
open Leanfran.IRAnalysis

namespace LeanCSharp

def leanTarget (env : Environment) (c : Name) : Name :=
  let target := Leanfran.csimpTarget env c
  if (Leanfran.Csimp.target? env "csharp" target).isSome then c else target

def liveParam (p : Param) : Bool := !(p.ty.isErased || p.ty.isVoid)

def joinArgs (xs : Array String) : String := ", ".intercalate xs.toList

private def hex (width n : Nat) : String :=
  let digits := Nat.toDigits 16 n
  String.ofList (List.replicate (width - digits.length) '0' ++ digits)

/-- Fixed-width escapes keep the source ASCII. `\\x` would absorb the hex digits that follow it. -/
private def escapeChar (c : Char) : String :=
  if c.toNat ≥ 0x10000 then "\\U" ++ hex 8 c.toNat
  else if c.toNat < 32 || c.toNat ≥ 127 || c == '"' || c == '\\' then "\\u" ++ hex 4 c.toNat
  else c.toString

def escape (s : String) := String.join (s.toList.map escapeChar)

def quoteCSharp (s : String) := "\"" ++ escape s ++ "\""

def generatedLine (generator : String) (mod : Name) : String :=
  let h : Leanfran.Header := {lang := "csharp", generator, module? := some (escape mod.toString)}
  s!"// {h.text}\n"

namespace Emit

def word (n : Nat) : String := s!"new global::Leanfran.LeanVal({n})"

def literal (ty : IRType) : LitVal → String
  | .str s => s!"global::Leanfran.RT.String({quoteCSharp s}u8)"
  | .num n =>
    match ty with
    | .uint8 => word (n % 2^8)
    | .uint16 => word (n % 2^16)
    | .uint32 => word (n % 2^32)
    | .uint64 | .usize => word (n % 2^64)
    | .float => word (Float.ofNat n).toBits.toNat
    | .float32 => word (Float32.ofNat n).toBits.toNat
    | _ => if n < 2^64 then word n else s!"global::Leanfran.RT.Nat(\"{n}\")"

/-- Bytes of a scalar constructor field. -/
def scalarSize : IRType → Nat
  | .uint8 => 1
  | .uint16 => 2
  | .uint32 | .float32 => 4
  | _ => 8

structure Plan where
  index : Std.HashMap Name Nat
  decls : Std.HashMap Name Decl
  closures : Std.HashSet Name
  /-- Externs that Lean code implements. -/
  exported : Std.HashSet Name

def Plan.method (p : Plan) (n : Name) : String :=
  let suffix := if Leanfran.componentString n == "_leanfran_spec" then "___leanfran__spec" else ""
  s!"f{p.index[n]!}{suffix}"

structure Ctx extends Plan where
  self : Decl
  vars : Std.HashMap Nat IRType
  joins : Std.HashMap Nat (Array Param × FnBody × Nat)
  /-- The body is a state machine, whose states share the variables. -/
  machine : Bool

def Ctx.value (_ : Ctx) (x : VarId) : String := s!"x{x.idx}"

def Ctx.arg (ctx : Ctx) (a : Arg) : String := Id.run do
  let .var x := a | return "default"
  let actual := ctx.vars.getD x.idx .object
  if actual.isErased || actual.isVoid then return "default"
  return ctx.value x

def Ctx.arguments (ctx : Ctx) (c : Name) (ys : Array Arg) : String :=
  joinArgs (((ctx.decls[c]!.params.zip ys).filter (liveParam ·.1)).map fun (_, y) => ctx.arg y)

def ctorArgs (info : CtorInfo) (fields : String) : String :=
  let scalars := 8 * info.usize + info.ssize
  s!"{info.cidx}, [{fields}]" ++ if scalars == 0 then "" else s!", {scalars}"

def Ctx.expression (ctx : Ctx) (ty : IRType) : IR.Expr → Except String String
  | .ctor info ys =>
    if ty.isScalar || info.isScalar then pure (word info.cidx)
    else pure s!"global::Leanfran.RT.Ctor({ctorArgs info (joinArgs (ys.map ctx.arg))})"
  | .reset n y => pure s!"global::Leanfran.RT.Reset({ctx.value y}, {n})"
  | .reuse y info _ ys => pure s!"global::Leanfran.RT.Reuse({ctx.value y}, {ctorArgs info (joinArgs (ys.map ctx.arg))})"
  | .proj i y => pure s!"{ctx.value y}.Ctor.Fields[{i}]"
  | .uproj i y => pure s!"{ctx.value y}.Ctor.Load({8 * i}, 8)"
  | .sproj n off y => pure s!"{ctx.value y}.Ctor.Load({8 * n + off}, {scalarSize ty})"
  | .fap c ys => pure s!"{ctx.method c}([{ctx.arguments c ys}])"
  | .pap c ys =>
    pure s!"global::Leanfran.RT.Closure(apply{ctx.index[c]!}, {ctx.decls[c]!.params.size}, [{joinArgs (ys.map ctx.arg)}])"
  | .ap f ys => pure s!"global::Leanfran.RT.Apply({ctx.value f}, [{joinArgs (ys.map ctx.arg)}])"
  | .box _ y | .unbox y => pure (ctx.value y)
  | .lit v => pure (literal ty v)
  | .isShared y => pure s!"global::Leanfran.RT.Shared({ctx.value y})"

partial def skipDel : FnBody → FnBody
  | .del _ k => skipDel k
  | b => b

def tailReturns (t : IRType) (x : VarId) (k : FnBody) : Bool :=
  !t.isVoid && !t.isErased && skipDel k == .ret (.var x)

def line (level : Nat) (s : String) : String :=
  String.ofList (List.replicate (4 * level) ' ') ++ s ++ "\n"

/-- Parallel assignment, including swaps and permutations of the arguments. -/
def Ctx.jump (ctx : Ctx) (level pc : Nat) (ps : Array Param) (ys : Array Arg) : String :=
  let moved := (ps.zip ys).filter fun (p, y) => liveParam p && y != .var p.x
  let targets := joinArgs (moved.map fun (p, _) => ctx.value p.x)
  let values := joinArgs (moved.map fun (_, y) => ctx.arg y)
  let assign := match moved.size with
    | 0 => ""
    | 1 => line level s!"{targets} = {values};"
    | _ => line level s!"({targets}) = ({values});"
  assign ++ line level s!"pc = {pc};" ++ line level "continue;"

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
          return out ++ emit s!"return global::Leanfran.TailCall.Next(core{ctx.index[c]!}, [{ctx.arguments c ys}], []);"
        | .ap f ys =>
          return out ++ emit s!"return global::Leanfran.RT.TailApply({ctx.value f}, [{joinArgs (ys.map ctx.arg)}]);"
        | _ => pure ()
      let rhs ← ctx.expression ty e
      if ty.isVoid || ty.isErased then
        if e matches .fap .. | .ap .. then out := out ++ emit s!"{rhs};"
      else
        out := out ++ emit s!"{if ctx.machine then "" else "global::Leanfran.LeanVal "}{ctx.value x} = {rhs};"
      b := k
    | .jdecl _ _ _ k => b := k
    | .set x i y k =>
      out := out ++ emit s!"{ctx.value x}.Ctor.Fields[{i}] = {ctx.arg y};"
      b := k
    | .uset x i y k =>
      out := out ++ emit s!"{ctx.value x}.Ctor.Store({8 * i}, 8, {ctx.value y});"
      b := k
    | .sset x n off y ty k =>
      out := out ++ emit s!"{ctx.value x}.Ctor.Store({8 * n + off}, {scalarSize ty}, {ctx.value y});"
      b := k
    | .setTag x tag k =>
      out := out ++ emit s!"{ctx.value x}.Ctor.Tag = {tag};"
      b := k
    | .inc x n _ persistent k =>
      unless persistent do out := out ++ emit s!"global::Leanfran.RT.Inc({ctx.value x}, {n});"
      b := k
    | .dec x n _ persistent k =>
      unless persistent do out := out ++ emit s!"global::Leanfran.RT.Dec({ctx.value x}, {n});"
      b := k
    | .del _ k => b := k
    | .case _ x t alts =>
      let arg := ctx.arg (.var x)
      let scrut := if (ctx.vars.getD x.idx t).isScalar then arg ++ ".Scalar" else s!"global::Leanfran.RT.Tag({arg})"
      let mut first := true
      let mut fallback := line (level + 1) "throw global::Leanfran.RT.Unreachable;"
      for alt in alts do
        let code ← bodyCode ctx (level + 1) alt.body
        match alt with
        | .ctor info _ =>
          if first then out := out ++ emit ("switch (" ++ scrut ++ ") {")
          first := false
          out := out ++ emit s!"case {info.cidx}:" ++ code
        | .default _ => fallback := code
      if first then return out ++ fallback
      return out ++ emit "default:" ++ fallback ++ emit "}"
    | .ret a => return out ++ emit s!"return global::Leanfran.TailCall.Return({ctx.arg a});"
    | .jmp j ys =>
      let some (ps, _, _) := ctx.joins[j.idx]? | throw s!"unknown join point {j.idx}"
      return out ++ ctx.jump level (j.idx + 1) ps ys
    | .unreachable => return out ++ emit "throw global::Leanfran.RT.Unreachable;"
  return out

/-- A call outside a tail position keeps the frame of its caller. `RT.TailApply` checks the stack for closures. -/
partial def nestsCalls (plan : Plan) : FnBody → Bool
  | .vdecl x ty (.fap c _) k =>
    let calls := match plan.decls[c]! with
      | .fdecl _ ps .. => !ps.isEmpty
      | .extern .. => plan.exported.contains c
    (calls && !tailReturns ty x k) || nestsCalls plan k
  | .jdecl _ _ v k => nestsCalls plan v || nestsCalls plan k
  | .case _ _ _ alts => alts.any (nestsCalls plan ·.body)
  | b => !b.isTerminal && nestsCalls plan b.body

def renderBody (ctx : Ctx) (b : FnBody) (info : BodyInfo) : Except String String := do
  let params := ctx.self.params.filter liveParam
  let mut out := ""
  -- The exception can be caught, unlike a stack overflow, which ends the process.
  if nestsCalls ctx.toPlan b then
    out := line 2 "global::System.Runtime.CompilerServices.RuntimeHelpers.EnsureSufficientExecutionStack();"
  for (p, i) in params.zipIdx do
    out := out ++ line 2 s!"global::Leanfran.LeanVal {ctx.value p.x} = a[{i}];"
  unless ctx.machine do return out ++ (← bodyCode ctx 2 b)
  for (i, t) in ctx.vars.toList.mergeSort (fun a b => a.1 ≤ b.1) do
    unless t.isErased || t.isVoid || params.any (·.x.idx == i) do
      out := out ++ line 2 s!"global::Leanfran.LeanVal {ctx.value ⟨i⟩} = default;"
  let joins := info.joins.toList.mergeSort (fun a b => a.1 ≤ b.1)
  out := out ++ line 2 "int pc = 0;" ++ line 2 "while (true) {" ++ line 3 "switch (pc) {" ++ line 3 "case 0:"
  out := out ++ (← bodyCode ctx 4 b)
  for (j, _, body, _) in joins do
    out := out ++ line 3 s!"case {j + 1}:" ++ (← bodyCode ctx 4 body)
  return out ++ line 3 "default:" ++ line 4 "throw global::Leanfran.RT.Unreachable;" ++ line 3 "}" ++ line 2 "}"

def externCode (env : Environment) (exports : Std.HashMap String Name) (plan : Plan) (d : Decl) :
    Except String String := do
  let some sym := externSymbol env d.name | throw s!"extern without C symbol: {d.name}"
  if sym.startsWith "csharp:" then
    return line 2 s!"return global::Leanfran.TailCall.Return(bridge{plan.index[d.name]!}(a));"
  let some target := exports[sym]? | return line 2 s!"return global::Leanfran.TailCall.Return(global::Leanfran.RT.{sym}(a));"
  let ps := d.params.filter liveParam
  let qs := plan.decls[target]!.params.filter liveParam
  unless ps.size == qs.size do throw s!"incompatible arity for {sym}"
  let mut acquire := ""
  let mut release := #[]
  for ((p, q), i) in (ps.zip qs).zipIdx do
    if p.ty.isPossibleRef && p.borrow != q.borrow then
      if p.borrow then acquire := acquire ++ line 2 s!"global::Leanfran.RT.Inc(a[{i}], 1);"
      else release := release.push s!"a[{i}]"
  return acquire ++ line 2 s!"return global::Leanfran.TailCall.Next(core{plan.index[target]!}, a, [{joinArgs release}]);"

def emitDecl (env : Environment) (exports : Std.HashMap String Name) (plan : Plan) (d : Decl) :
    Except String String := do
  let i := plan.index[d.name]!
  let constant := d matches .fdecl _ #[] ..
  let mut out := ""
  -- A constant may read another one that is declared later, so each is built on first use.
  -- PublicationOnly retries after an exception, such as one of a caller with little stack left.
  if constant then
    out := line 1 s!"private static readonly global::System.Lazy<global::Leanfran.LeanVal> v{i} = new(() => global::Leanfran.RT.Persistent(global::Leanfran.RT.Run(init{i}([]))), global::System.Threading.LazyThreadSafetyMode.PublicationOnly);" ++
      line 1 s!"private static global::Leanfran.TailCall core{i}(global::Leanfran.LeanVal[] a) => global::Leanfran.TailCall.Return(v{i}.Value);"
  let call := if constant then s!"v{i}.Value" else s!"global::Leanfran.RT.Run(core{i}(a))"
  out := out ++ line 1 s!"public static global::Leanfran.LeanVal {plan.method d.name}(global::Leanfran.LeanVal[] a) => {call};"
  let entry := if constant then "init" else "core"
  out := out ++ line 1 ("private static global::Leanfran.TailCall " ++ entry ++ toString i ++ "(global::Leanfran.LeanVal[] a) { unchecked {")
  match d with
  | .extern .. => out := out ++ (← externCode env exports plan d)
  | .fdecl n ps _ b _ =>
    let info := analyzeBody b n skipDel
    let vars := ps.foldl (fun m p => m.insert p.x.idx p.ty) info.vars
    let machine := info.selfTail || !info.joins.isEmpty
    let ctx : Ctx := {plan with self := d, vars, joins := info.joins, machine}
    out := out ++ (← renderBody ctx b info)
  out := out ++ line 1 "} }"
  if plan.closures.contains d.name then
    let mut live := #[]
    let mut borrowed := #[]
    for (param, j) in d.params.zipIdx do
      if liveParam param then
        live := live.push s!"a[{j}]"
        if param.borrow && param.ty.isPossibleRef then borrowed := borrowed.push s!"a[{j}]"
    out := out ++ line 1 s!"private static global::Leanfran.TailCall apply{i}(global::Leanfran.LeanVal[] a) =>" ++
      line 2 s!"global::Leanfran.TailCall.Next(core{i}, [{joinArgs live}], [{joinArgs borrowed}]);"
  return out

structure Output where
  source : String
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
  let candidates := Leanfran.Csimp.replacements env "csharp"
  let mut subst : Std.HashMap Name Name := {}
  let mut extra : Array Decl := #[]
  let mut hosts := #[]
  for d in base do
    let some target := candidates[d.name]? | continue
    let some (.extern _ _ _ data) := findEnvDecl env target | throw s!"no C# extern for {d.name}"
    let some sym := Leanfran.Csimp.target? env "csharp" target | throw s!"invalid C# extern {target}"
    hosts := hosts.push (d.name, target, (sym.drop 7).toString)
    subst := subst.insert d.name target
    extra := extra.push (.extern target d.params d.resultType data)
  let reached := Leanfran.Csimp.reaches base subst
  let copies := Leanfran.Csimp.specDecls base reached
  let decls := ((base.map (Leanfran.Csimp.substDecl subst)) ++ extra ++ copies).qsort (fun a b => Name.lt a.name b.name)
  let externs := (← externsOf (·.startsWith "csharp:") env exports decls).qsort (· < ·)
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
  let exported := decls.foldl (init := {}) fun (acc : Std.HashSet Name) d =>
    if d matches .extern .. && ((externSymbol env d.name).bind (exports[·]?)).isSome then acc.insert d.name else acc
  let plan : Plan := { index, decls := declMap, closures, exported }
  let mut source := ""
  for d in decls do source := source ++ (← emitDecl env exports plan d)
  let bridges := hosts.map fun (n, target, sym) => (n, index[target]!, sym)
  return {source, bridges, externs, names := decls.map (·.name)
          method := fun n => plan.method (subst.getD n n)
          original := fun n => plan.method (if reached.contains n then Leanfran.Csimp.specName n else n)}

end Emit

end LeanCSharp
