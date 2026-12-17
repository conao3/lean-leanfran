import Lean
import Leanfran.IR.Analysis
import Leanfran.Header
import Leanfran.Names

open Lean Lean.IR
open Leanfran.IRAnalysis

namespace LeanJava

def leanTarget (env : Environment) (c : Name) : Name :=
  let target := Leanfran.csimpTarget env c
  if (Leanfran.Csimp.target? env "java" target).isSome then c else target

def liveParam (p : Param) : Bool := !(p.ty.isErased || p.ty.isVoid)

def joinArgs (xs : Array String) : String := ", ".intercalate xs.toList

private def utf16Escape (n : Nat) : String :=
  let digits := Nat.toDigits 16 n
  "\\u" ++ String.ofList (List.replicate (4 - digits.length) '0' ++ digits)

private def escapeChar (c : Char) : String :=
  match c with
  | '\n' => "\\n"
  | '\r' => "\\r"
  | '\t' => "\\t"
  | '"' => "\\\""
  | '\\' => "\\134"
  | _ =>
    let n := c.toNat
    if n ≥ 65536 then
      utf16Escape (55296 + (n - 65536) / 1024) ++ utf16Escape (56320 + (n - 65536) % 1024)
    else if n < 32 || n ≥ 127 then utf16Escape n
    else c.toString

/-- Split before the JVM modified UTF-8 limit, without constant folding the chunks. -/
def quoteJava (s : String) : String := Id.run do
  let mut pieces := #[]
  let mut piece := "\""
  let mut bytes := 0
  for c in s.toList do
    if bytes + c.utf8Size > 16000 then
      pieces := pieces.push (piece ++ "\"")
      piece := "\""
      bytes := 0
    piece := piece ++ escapeChar c
    bytes := bytes + c.utf8Size
  piece := piece ++ "\""
  if pieces.isEmpty then return piece
  return "String.join(\"\", new String[]{" ++ joinArgs (pieces.push piece) ++ "})"

def generatedLine (generator : String) (module? : Option Name := none) : String :=
  let module? := module?.map fun n => String.join ((toString n).toList.map escapeChar)
  s!"// {({lang := "java", generator, module?} : Leanfran.Header).text}\n"

def javaType : IRType → String
  | .uint8 | .uint16 | .uint32 => "int"
  | .uint64 | .usize => "long"
  | .float => "double"
  | .float32 => "float"
  | _ => "Object"

def box (ty : IRType) (s : String) : String :=
  match ty with
  | .float => s!"Rt.boxFloat({s})"
  | .float32 => s!"Rt.boxFloat32({s})"
  | .uint32 => s!"Rt.box(Integer.toUnsignedLong({s}))"
  | .uint8 | .uint16 | .uint64 | .usize => s!"Rt.box({s})"
  | _ => s

def unbox (ty : IRType) (s : String) : String :=
  match ty with
  | .float => s!"Rt.unboxFloat({s})"
  | .float32 => s!"Rt.unboxFloat32({s})"
  | .uint64 | .usize => s!"Rt.unbox({s})"
  | .uint8 | .uint16 | .uint32 => s!"(int) Rt.unbox({s})"
  | _ => s

namespace Emit

def zero (ty : IRType) : String := if ty.isScalar then "0" else "Rt.box(0)"

def scalarSuffix : IRType → Except String String
  | .uint8 => pure "Scalar8"
  | .uint16 => pure "Scalar16"
  | .uint32 => pure "Scalar32"
  | .uint64 | .usize => pure "Scalar64"
  | .float => pure "Float"
  | .float32 => pure "Float32"
  | t => throw s!"unsupported scalar IR type {repr t}"

def literal (ty : IRType) : LitVal → String
  | .str s => s!"Rt.string({quoteJava s})"
  | .num n =>
    match ty with
    | .uint8 => toString (n % 256)
    | .uint16 => toString (n % 65536)
    | .uint32 => "0x" ++ String.ofList (Nat.toDigits 16 (n % (2^32)))
    | .uint64 | .usize => "0x" ++ String.ofList (Nat.toDigits 16 (n % (2^64))) ++ "L"
    | .float => s!"{n}.0"
    | .float32 => s!"{n}.0f"
    | _ => if n < 2^63 then s!"Rt.box({n}L)" else s!"Rt.integer({quoteJava (toString n)})"

structure Plan where
  index : Std.HashMap Name Nat
  decls : Std.HashMap Name Decl
  targets : Std.HashSet Name
  cores : Std.HashSet Name
  closures : Std.HashSet Name
  host : Std.HashMap Name String

def owner (i : Nat) : String := s!"Internal_{i / 200}"

def Plan.method (p : Plan) (n : Name) : String :=
  let i := p.index[n]!
  s!"{owner i}.f{i}"

def Plan.ref (p : Plan) (n : Name) (adapter : String) : String :=
  let i := p.index[n]!
  s!"{owner i}::{adapter}{i}"

structure Ctx extends Plan where
  self : Decl
  vars : Std.HashMap Nat IRType
  joins : Std.HashMap Nat (Array Param × FnBody × Nat)
  framed : Bool

def Ctx.value (ctx : Ctx) (x : VarId) : String :=
  if ctx.framed then s!"r.x{x.idx}" else s!"x{x.idx}"

def Ctx.core (ctx : Ctx) : Bool := ctx.cores.contains ctx.self.name

def Ctx.arg (ctx : Ctx) (a : Arg) (expected := IRType.object) : String := Id.run do
  let .var x := a | return zero expected
  let actual := ctx.vars.getD x.idx .object
  if actual.isErased || actual.isVoid then return zero expected
  return ctx.value x

def Ctx.arguments (ctx : Ctx) (c : Name) (ys : Array Arg) (boxed : Bool) : String :=
  joinArgs (((ctx.decls[c]!.params.zip ys).filter (liveParam ·.1)).map fun (p, y) =>
    let v := ctx.arg y p.ty
    if boxed then box p.ty v else v)

def Ctx.expression (ctx : Ctx) (ty : IRType) : IR.Expr → Except String String
  | .ctor info _ =>
    if ty.isScalar then pure (toString info.cidx)
    else if info.isScalar then pure s!"Rt.box({info.cidx})"
    else pure s!"Rt.ctor({info.cidx}, {info.size}, {8 * info.usize + info.ssize})"
  | .reset n y => pure s!"Rt.reset({ctx.value y}, {n})"
  | .reuse y info _ _ =>
    pure s!"Rt.reuse({ctx.value y}, {info.cidx}, {info.size}, {8 * info.usize + info.ssize})"
  | .proj i y => pure s!"Rt.getObj({ctx.value y}, {i})"
  | .uproj i y => pure s!"Rt.getScalar64({ctx.value y}, Rt.scalarOffset({ctx.value y}, {8 * i}))"
  | .sproj n offset y => do
    let kind ← scalarSuffix ty
    return s!"Rt.get{kind}({ctx.value y}, Rt.scalarOffset({ctx.value y}, {8 * n + offset}))"
  | .fap c ys => pure s!"{ctx.method c}({ctx.arguments c ys false})"
  | .pap c ys =>
    let args := joinArgs (ys.map fun a => ctx.arg a)
    pure s!"Rt.closure({ctx.ref c "apply"}, {ctx.decls[c]!.params.size}, new Object[]\{{args}})"
  | .ap f ys =>
    let args := joinArgs (ys.map fun a => ctx.arg a)
    pure s!"Rt.apply({ctx.value f}, new Object[]\{{args}})"
  | .box t y => pure (box t (ctx.value y))
  | .unbox y => pure (unbox ty (ctx.value y))
  | .lit v => pure (literal ty v)
  | .isShared y => pure s!"Rt.isShared({ctx.value y})"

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
  for (p, y) in moved do
    out := out ++ line level s!"{javaType p.ty} t{p.x.idx} = {ctx.arg y p.ty};"
  for (p, _) in moved do
    out := out ++ line level s!"{ctx.value p.x} = t{p.x.idx};"
  if ctx.framed then return out ++ line level s!"return {pc};"
  return out ++ line level s!"pc = {pc};" ++ line level "continue;"

def Ctx.finish (ctx : Ctx) (level : Nat) (result : String) : String :=
  if ctx.framed then line level s!"r.result = {result};" ++ line level "return -1;"
  else line level s!"return {result};"

structure Blocks where
  pending : Array (Nat × FnBody) := #[]
  next : Nat := 0

abbrev EmitM := StateT Blocks (Except String)

def enqueue (b : FnBody) : EmitM Nat := do
  let st ← get
  set ({pending := st.pending.push (st.next, b), next := st.next + 1} : Blocks)
  return st.next

/-- Ordinary functions keep their locals in Java variables. For very large IR,
    split basic blocks into bounded methods sharing one typed activation record. -/
partial def bodyCode (ctx : Ctx) (level : Nat) (body : FnBody) : EmitM String := do
  let mut b := body
  let mut out := ""
  let emit := line level
  repeat
    if ctx.framed && out.utf8ByteSize > 12000 then
      return out ++ emit s!"return {← enqueue b};"
    if let some ys := isSelfTailCall ctx.self.name b skipDel then
      return out ++ ctx.jump level 0 ctx.self.params ys
    match b with
    | .vdecl x ty e k =>
      if ctx.core && tailReturns ty x k then
        match e with
        | .fap c ys =>
          if ctx.targets.contains c then
            let call := s!"Rt.tail({ctx.ref c "tail"}, new Object[]\{{ctx.arguments c ys true}})"
            return out ++ ctx.finish level call
        | .ap f ys =>
          let args := joinArgs (ys.map fun a => ctx.arg a)
          return out ++ ctx.finish level s!"Rt.tailApply({ctx.value f}, new Object[]\{{args}})"
        | _ => pure ()
      let rhs ← liftExcept (ctx.expression ty e)
      if ty.isVoid || ty.isErased then
        if e matches .fap .. | .ap .. then out := out ++ emit s!"{rhs};"
      else
        out := out ++ emit s!"{ctx.value x} = {rhs};"
        match e with
        | .ctor _ ys | .reuse _ _ _ ys =>
          for (y, i) in ys.zipIdx do
            out := out ++ emit s!"Rt.setObj({ctx.value x}, {i}, {ctx.arg y});"
        | _ => pure ()
      b := k
    | .jdecl _ _ _ k => b := k
    | .set x i y k =>
      out := out ++ emit s!"Rt.setObj({ctx.value x}, {i}, {ctx.arg y});"
      b := k
    | .uset x i y k =>
      out := out ++ emit s!"Rt.setScalar64({ctx.value x}, Rt.scalarOffset({ctx.value x}, {8 * i}), {ctx.value y});"
      b := k
    | .sset x n off y ty k =>
      let kind ← liftExcept (scalarSuffix ty)
      out := out ++ emit s!"Rt.set{kind}({ctx.value x}, Rt.scalarOffset({ctx.value x}, {8 * n + off}), {ctx.value y});"
      b := k
    | .setTag x tag k =>
      out := out ++ emit s!"Rt.setTag({ctx.value x}, {tag});"
      b := k
    | .inc x n _ persistent k =>
      unless persistent do out := out ++ emit s!"Rt.inc({ctx.value x}, {n});"
      b := k
    | .dec x n _ persistent k =>
      unless persistent do out := out ++ emit s!"Rt.dec({ctx.value x}, {n});"
      b := k
    | .del _ k => b := k
    | .case _ x t alts =>
      let arg := ctx.arg (.var x) t
      let scrut := if (ctx.vars.getD x.idx t).isScalar then arg else s!"Rt.tag({arg})"
      out := out ++ emit s!"switch ({scrut}) \{"
      let mut hasDefault := false
      for alt in alts do
        let label := match alt with
          | .ctor info _ => s!"case {info.cidx}"
          | .default _ => "default"
        if label == "default" then hasDefault := true
        out := out ++ emit (label ++ ": {")
        if ctx.framed then
          out := out ++ line (level+1) s!"return {← enqueue alt.body};"
        else
          out := out ++ (← bodyCode ctx (level + 1) alt.body)
        out := out ++ emit "}"
      unless hasDefault do out := out ++ emit "default: throw new AssertionError();"
      return out ++ emit "}"
    | .ret a =>
      let result := ctx.arg a ctx.self.resultType
      return out ++ ctx.finish level (if ctx.core then box ctx.self.resultType result else result)
    | .jmp j ys =>
      let some (ps, _, _) := ctx.joins[j.idx]? | throw s!"unknown join point {j.idx}"
      return out ++ ctx.jump level (j.idx + 1) ps ys
    | .unreachable => return out ++ emit "throw new AssertionError();"
  return out


def params (ps : Array Param) : String :=
  joinArgs ((ps.filter liveParam).map fun p => s!"{javaType p.ty} x{p.x.idx}")

def arguments (ps : Array Param) : String :=
  joinArgs ((ps.filter liveParam).map fun p => s!"x{p.x.idx}")

def renderBody (ctx : Ctx) (b : FnBody) (info : BodyInfo) (i : Nat) :
    Except String (String × String) := do
  let joins := info.joins.toList.mergeSort (fun a b => a.1 ≤ b.1)
  let mut blocks := #[(0, b)]
  for (j, _, body, _) in joins do
    blocks := blocks.push (j+1, body)
  let ty := if ctx.core then "Object" else javaType ctx.self.resultType
  let mut helpers := ""
  let mut out := ""
  if ctx.framed then
    helpers := line 1 s!"private static final class Frame{i} \{" ++ line 2 s!"{ty} result;"
    for (idx, t) in ctx.vars.toList.mergeSort (fun a b => a.1 ≤ b.1) do
      unless t.isErased || t.isVoid do helpers := helpers ++ line 2 s!"{javaType t} x{idx};"
    helpers := helpers ++ line 1 "}"
    out := line 2 s!"Frame{i} r = new Frame{i}();"
    for p in ctx.self.params.filter liveParam do
      out := out ++ line 2 s!"r.x{p.x.idx} = x{p.x.idx};"
  else
    for (idx, t) in info.vars.toList.mergeSort (fun a b => a.1 ≤ b.1) do
      unless t.isErased || t.isVoid do
        out := out ++ line 2 s!"{javaType t} x{idx} = {if t.isScalar then "0" else "null"};"
    if joins.isEmpty && !info.selfTail then
      return (out ++ (← (bodyCode ctx 2 b).run {}).1, "")
  out := out ++ line 2 "int pc = 0;" ++ line 2 "while (true) {" ++ line 3 "switch (pc) {"
  let mut st : Blocks := { next := blocks.back!.1 + 1, pending := blocks.reverse }
  while !st.pending.isEmpty do
    let (id, block) := st.pending.back!
    let (code, next) ← (bodyCode ctx (if ctx.framed then 2 else 5) block).run {st with pending := st.pending.pop}
    st := next
    if ctx.framed then
      let helper := s!"step{i}_{id}"
      helpers := helpers ++ line 1 s!"private static int {helper}(Frame{i} r) \{" ++ code ++ line 1 "}"
      out := out ++ line 4 s!"case {id}: pc = {helper}(r); continue;"
    else
      out := out ++ line 4 s!"case {id}: \{" ++ code ++ line 4 "}"
  if ctx.framed then out := out ++ line 4 "case -1: return r.result;"
  return (out ++ line 4 "default: throw new AssertionError();" ++ line 3 "}" ++ line 2 "}", helpers)

def adapter (p : Plan) (d : Decl) (i : Nat) (tail : Bool) : String := Id.run do
  let ps := if tail then d.params.filter liveParam else d.params
  let mut args := #[]
  let mut release := ""
  for (param, j) in ps.zipIdx do
    if liveParam param then
      args := args.push (unbox param.ty s!"a[{j}]")
      if !tail && param.borrow && param.ty.isPossibleRef then
        release := release ++ line 2 s!"Rt.dec(a[{j}]);"
  let useCore := p.cores.contains d.name && release.isEmpty
  let callee := if useCore then s!"core{i}" else s!"f{i}"
  let call := s!"{callee}({joinArgs args})"
  let result := if useCore then call else box d.resultType call
  let name := if tail then "tail" else "apply"
  return line 1 s!"static Object {name}{i}(Object[] a) \{" ++ line 2 s!"Object value = {result};" ++
    release ++ line 2 "return value;" ++ line 1 "}"

def externCode (env : Environment) (exports : Std.HashMap String Name) (plan : Plan) (d : Decl) :
    Except String String := do
  let some sym := externSymbol env d.name | throw s!"extern without C symbol: {d.name}"
  if let some bridge := plan.host[d.name]? then
    return line 2 s!"return {bridge}({arguments d.params});"
  if sym.startsWith "java:" then throw s!"no verified Java bridge for {sym}"
  let mut callee := s!"Rt.{sym}"
  let mut acquire := ""
  let mut release := ""
  if let some target := exports[sym]? then
    callee := plan.method target
    let ps := d.params.filter liveParam
    let qs := plan.decls[target]!.params.filter liveParam
    unless ps.size == qs.size do throw s!"incompatible arity for {sym}"
    for (p, q) in ps.zip qs do
      if p.ty.isPossibleRef && p.borrow != q.borrow then
        if p.borrow then acquire := acquire ++ line 2 s!"Rt.inc(x{p.x.idx});"
        else release := release ++ line 2 s!"Rt.dec(x{p.x.idx});"
  let call := s!"{callee}({arguments d.params})"
  if d.resultType.isVoid || d.resultType.isErased then
    return acquire ++ line 2 (call ++ ";") ++ release ++ line 2 "return Rt.box(0);"
  return acquire ++ line 2 s!"{javaType d.resultType} value = {call};" ++ release ++ line 2 "return value;"

def emitDecl (env : Environment) (exports : Std.HashMap String Name) (plan : Plan) (d : Decl) :
    Except String String := do
  let i := plan.index[d.name]!
  let ty := javaType d.resultType
  let slots := (d.params.filter liveParam).foldl (fun sum p =>
    sum + (if javaType p.ty == "long" || javaType p.ty == "double" then 2 else 1)) 0
  if slots > 255 then throw s!"{d.name} requires {slots} JVM parameter slots (limit 255)"
  let header := line 1 s!"static {ty} f{i}({params d.params}) \{"
  let mut out := ""
  match d with
  | .extern .. =>
    out := header ++ (← externCode env exports plan d) ++ line 1 "}"
  | .fdecl n ps _ b _ =>
    let info := analyzeBody b n skipDel
    let vars := ps.foldl (fun m p => m.insert p.x.idx p.ty) info.vars
    let ctx : Ctx := {plan with self := d, vars, joins := info.joins, framed := vars.size > 500}
    let mut (code, helpers) ← renderBody ctx b info i
    if !ctx.framed && code.utf8ByteSize > 42000 then
      (code, helpers) ← renderBody {ctx with framed := true} b info i
    let mut impl := header
    if ps.isEmpty then
      out := header ++ line 2 s!"return Internal.v{i};" ++ line 1 "}"
      impl := line 1 s!"static {ty} init{i}() \{"
    else if ctx.core then
      let call := s!"Rt.trampoline(core{i}({arguments ps}))"
      out := header ++ line 2 s!"return {unbox d.resultType call};" ++ line 1 "}"
      impl := line 1 s!"private static Object core{i}({params ps}) \{"
    out := out ++ impl ++ code ++ line 1 "}" ++ helpers
  if plan.targets.contains d.name then out := out ++ adapter plan d i true
  if plan.closures.contains d.name then out := out ++ adapter plan d i false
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
      let call := s!"{owner i}.init{i}()"
      let value := if ty.isScalar then call else s!"Rt.persistent({call})"
      st := {st with lines := st.lines.push (line 2 s!"v{i} = {value};")}
  | .extern .. =>
    if let some target := (externSymbol env name).bind (exports[·]?) then
      st := schedule env exports p target st
  return st

def classSource (header name code : String) : String × String :=
  (name ++ ".java", header ++ "final class " ++ name ++ " {\n" ++ code ++ "}\n")

structure Bridge where
  spec : Name
  ident : String
  host : String

structure Output where
  borrowsError : Bool
  bridges : Array Bridge
  original : Name → Option String
  sources : Array (String × String)
  functions : Array (Name × String)
  externs : Array String
  method : Name → String

def generate (env : Environment) (mod : Name) (pkg version : String) (roots : Array Name)
    (runtimeExterns : Array String) (facade : String) : Except String Output := do
  let exports := exportedFns env
  let base ← collect env exports roots
  let candidates := Leanfran.Csimp.replacements env "java"
  let mut subst : Std.HashMap Name Name := {}
  let mut bridges := #[]
  let mut host : Std.HashMap Name String := {}
  let mut extra : Array Decl := #[]
  for d in base do
    let some target := candidates[d.name]? | continue
    let some (.extern _ _ _ data) := findEnvDecl env target | throw s!"no Java extern for {d.name}"
    let some sym := Leanfran.Csimp.target? env "java" target | throw s!"invalid Java extern {target}"
    let ident := s!"_host{bridges.size}"
    bridges := bridges.push ({spec := d.name, ident, host := (sym.drop 5).toString} : Bridge)
    host := host.insert target s!"{facade}.{ident}"
    subst := subst.insert d.name target
    -- Preserve the caller's IR ownership convention, not the extern's default convention.
    extra := extra.push (.extern target d.params d.resultType data)
  let reached := Leanfran.Csimp.reaches base subst
  let copies := Leanfran.Csimp.specDecls base reached
  let decls := ((base.map (Leanfran.Csimp.substDecl subst)) ++ extra ++ copies).qsort (fun a b => Name.lt a.name b.name)
  let externs := (← externsOf (·.startsWith "java:") env exports decls).qsort (· < ·)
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
  let plan : Plan := { index, decls := declMap, targets, cores, closures, host }
  let header := generatedLine version mod ++ s!"\npackage {pkg};\n\nimport io.github.conao3.leanfran.rt.Rt;\n\n"
  let mut fields := ""
  let mut st : Init := {}
  let mut methods := ""
  let mut sources := #[]
  for (d, i) in decls.zipIdx do
    methods := methods ++ (← emitDecl env exports plan d)
    if i % 200 == 199 || i+1 == decls.size then
      sources := sources.push (classSource header (owner i) methods)
      methods := ""
    if let .fdecl n ps ty .. := d then
      if ps.isEmpty then
        fields := fields ++ line 1 s!"static {javaType ty} v{i};"
        st := schedule env exports plan n st
  let mut init := line 1 "static {"
  let mut blocks := ""
  for (s, i) in st.lines.zipIdx do
    let j := i / 200
    if i % 200 == 0 then
      init := init ++ line 2 s!"init_{j}();"
      blocks := blocks ++ line 1 s!"private static void init_{j}() \{"
    blocks := blocks ++ s
    if i % 200 == 199 || i+1 == st.lines.size then blocks := blocks ++ line 1 "}"
  sources := sources.push (classSource header "Internal" (fields ++ init ++ line 1 "}" ++ blocks))
  let functions := decls.filterMap fun
    | .fdecl n .. => some (n, plan.method n)
    | _ => none
  let borrowsError := declMap[``IO.Error.toString]?.any (fun d => d.params[0]!.borrow)
  return { sources, functions, externs, bridges, borrowsError
           method := fun n => plan.method (subst.getD n n)
           original := fun n => if reached.contains n then some (plan.method (Leanfran.Csimp.specName n)) else none }

end Emit

end LeanJava
