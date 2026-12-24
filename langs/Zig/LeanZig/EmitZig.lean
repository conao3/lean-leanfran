import Lean
import Leanfran.Csimp
import Leanfran.Header
import Leanfran.IR.Analysis
import Leanfran.Names
import LeanZig.Reserved
import LeanZig.RuntimeExterns

/-! # Lean IR to Zig

A declaration of the IR becomes the function `f<id>`, which takes the heap of the call and the values of the
IR. Reference counts, `reset` and `reuse` follow the C backend, so an update happens in place where C does it.

A tail call that can come back to its caller returns a `rt.Step`: the body is then in `s<id>`, and `f<id>` runs
it in the trampoline. All other calls are calls of Zig. -/

open Lean Lean.IR
open Leanfran.IRAnalysis

namespace LeanZig

/-- The other side of a `@[csimp]` lemma, unless it is a function of the host. -/
def leanTarget (env : Environment) (c : Name) : Name :=
  let target := Leanfran.csimpTarget env c
  if (Leanfran.Csimp.target? env "zig" target).isSome then c else target

/-! ## Names and literals -/

private def isIdentStart (c : Char) : Bool := c.isAlpha || c == '_'

def isPlainIdent (s : String) : Bool :=
  !s.isEmpty && isIdentStart s.front && s.toList.all fun c => c.isAlphanum || c == '_'

/-- A type such as `u7`. -/
def isSizedInt (s : String) : Bool :=
  match s.toList with
  | c :: digits => (c == 'i' || c == 'u') && !digits.isEmpty && digits.all (·.isDigit)
  | [] => false

def isReserved (s : String) : Bool :=
  s == "_" || keywords.contains s || primitives.contains s || isSizedInt s

private def hex (n : Nat) : String := String.ofList (Nat.toDigits 16 n)

private def escapeChar (c : Char) : String :=
  match c with
  | '"' => "\\\""
  | '\\' => "\\\\"
  | '\n' => "\\n"
  | '\t' => "\\t"
  | '\r' => "\\r"
  | c => if c.toNat < 32 || c.toNat ≥ 127 then "\\u{" ++ hex c.toNat ++ "}" else c.toString

def quoteZig (s : String) : String := "\"" ++ String.join (s.toList.map escapeChar) ++ "\""

/-- `s` as an identifier of Zig, quoted if it is a word of the language or no plain name. -/
def ident (s : String) : String :=
  if isPlainIdent s && !isReserved s then s else "@" ++ quoteZig s

/-- The text of a line comment that shows `s`. -/
def commentText (s : String) : String :=
  String.join (s.toList.map fun c => if c.toNat < 32 || c.toNat ≥ 127 then escapeChar c else c.toString)

/-- The first lines of a generated file. `key?` identifies the block that the file was made from. -/
def headerLines (generator : String) (mod : Name) (key? : Option String := none) : String :=
  let header : Leanfran.Header := {lang := "zig", generator, module? := some (commentText mod.toString)}
  s!"// {header.text}\n// zig fmt: off\n" ++ (key?.map (s!"// leanfran:key {·}\n")).getD ""

namespace Emit

/-- Externs that a generated module defines itself, each with its Zig function. -/
def moduleExterns : Array (RuntimeExtern × String) := #[
  (⟨"lean_void_mk", "", 1, true, false⟩,
    "fn lean_void_mk(h: *rt.Heap, x: V) V {\n    h.dec(x);\n    return rt.box(0);\n}\n"),
  -- The mark asks compiled Lean to report copies of the array. This runtime has no such report.
  (⟨"lean_array_propagate_mark", "", 2, false, false⟩,
    "fn lean_array_propagate_mark(source_: V, x: V) V {\n    _ = source_;\n    return x;\n}\n"),
  (⟨"lean_io_initializing", "", 0, false, false⟩, "fn lean_io_initializing() u8 {\n    return 0;\n}\n"),
  (⟨"lean_system_platform_linux", "", 1, false, false⟩, platform "linux" ".linux"),
  (⟨"lean_system_platform_windows", "", 1, false, false⟩, platform "windows" ".windows"),
  (⟨"lean_system_platform_osx", "", 1, false, false⟩, platform "osx" ".macos"),
  (⟨"lean_system_platform_emscripten", "", 1, false, false⟩, platform "emscripten" ".emscripten")]
where
  platform (name os : String) :=
    s!"fn lean_system_platform_{name}(unit_: V) u8 \{\n    _ = unit_;\n    return @intFromBool(@import(\"builtin\").os.tag == {os});\n}\n"

/-- The module-level name of the extern `e`. -/
def externFn (e : RuntimeExtern) : String := ident e.name

/-! ## Types -/

/-- Whether a value of the type exists in the generated code. -/
def isLive (t : IRType) : Bool := !(t.isErased || t.isVoid)

def zigType : IRType → String
  | .float => "f64"
  | .float32 => "f32"
  | .uint8 => "u8"
  | .uint16 => "u16"
  | .uint32 => "u32"
  | .uint64 | .usize => "u64"
  | _ => "V"

/-- The name of the type in the accessors of the runtime. -/
def accessor (t : IRType) : Except String String :=
  match t with
  | .float => pure "float"
  | .float32 => pure "float32"
  | .uint8 => pure "uint8"
  | .uint16 => pure "uint16"
  | .uint32 => pure "uint32"
  | .uint64 => pure "uint64"
  | .usize => pure "usize"
  | _ => throw s!"no scalar field has the type {repr t}"

/-- `x` of the type `t` as the word that a step passes. It is no Lean value if `t` is a scalar type. -/
def packWord (t : IRType) (x : String) : String :=
  match t with
  | .float => s!"@fromBackingInt(@as(usize, @bitCast({x})))"
  | .float32 => s!"@fromBackingInt(@as(usize, @as(u32, @bitCast({x}))))"
  | .uint8 | .uint16 | .uint32 | .uint64 | .usize => s!"@fromBackingInt(@as(usize, {x}))"
  | _ => x

def unpackWord (t : IRType) (x : String) : String :=
  match t with
  | .float => s!"@bitCast(@backingInt({x}))"
  | .float32 => s!"@bitCast(@as(u32, @truncate(@backingInt({x}))))"
  | .uint8 | .uint16 | .uint32 => s!"@truncate(@backingInt({x}))"
  | .uint64 | .usize => s!"@backingInt({x})"
  | _ => x

/-- Whether boxing the type allocates. -/
def boxAllocates : IRType → Bool
  | .uint64 | .usize | .float | .float32 => true
  | _ => false

def boxExpr (t : IRType) (x : String) : Except String String := do
  if !t.isScalar then return x
  if boxAllocates t then return s!"try rt.object.lean_box_{← accessor t}(h, {x})"
  return s!"rt.box({x})"

def unboxExpr (t : IRType) (x : String) : Except String String := do
  if !t.isScalar then return x
  if boxAllocates t then return s!"rt.object.lean_unbox_{← accessor t}({x})"
  return s!"@truncate(rt.unbox({x}))"

/-! ## Plan -/

structure Plan where
  env : Environment
  index : Std.HashMap Name Nat := {}
  decls : Std.HashMap Name Decl := {}
  /-- Lean functions that implement externs, by C name. -/
  exports : Std.HashMap String Name := {}
  /-- Functions that a closure refers to. -/
  closures : Std.HashSet Name := {}
  /-- Functions whose body is a step, with the number of their group of tail calls. -/
  steps : Std.HashMap Name Nat := {}
  /-- The group of the tail calls of closures. -/
  applyGroup? : Option Nat := none
  /-- Functions on a cycle of calls, which check the stack. -/
  recursive : Std.HashSet Name := {}
  runtime : Std.HashMap String RuntimeExtern := {}

def isConst : Decl → Bool
  | .fdecl _ xs .. => xs.isEmpty
  | .extern .. => false

/-- The function that runs for a call of `c`: an extern that a Lean function exports is that function if both
    agree on their parameters. -/
def resolve (env : Environment) (exports : Std.HashMap String Name) (decls : Std.HashMap Name Decl) (c : Name) :
    Name := Id.run do
  let some (.extern _ ps t _) := decls[c]? | return c
  let some target := (externSymbol env c).bind (exports[·]?) | return c
  let some d := decls[target]? | return c
  let same := ps.size == d.params.size && t == d.resultType &&
    (ps.zip d.params).all fun (p, q) => p.borrow == q.borrow && p.ty == q.ty
  return if same then target else c

def Plan.resolve (p : Plan) (c : Name) : Name := Emit.resolve p.env p.exports p.decls c

/-- The function with the number `i`. Some of these names are types, such as `f32`. -/
def functionName (i : Nat) : String := ident s!"f{i}"

/-- The name of the Zig function. -/
def Plan.method (p : Plan) (c : Name) : String := functionName p.index[p.resolve c]!

/-- A closure can hold a step itself: it passes all arguments as owned objects. -/
def stepClosure (d : Decl) : Bool :=
  !d.params.isEmpty && !d.resultType.isScalar && d.params.all fun p => !p.ty.isScalar && !p.borrow

/-- A result that the caller returns as it is. -/
def tailReturns (t : IRType) (x : VarId) (k : FnBody) : Bool :=
  isLive t && k matches .ret (.var _) && k == .ret (.var x)

/-- The functions that `b` calls other than by a tail call to `self`. -/
partial def calls (self : Name) (b : FnBody) (acc : Array Name := #[]) : Array Name :=
  match b with
  | .vdecl _ _ e k =>
    if (isSelfTailCall self b).isSome then acc
    else match e with
      | .fap c _ => calls self k (acc.push c)
      | _ => calls self k acc
  | .jdecl _ _ v k => calls self k (calls self v acc)
  | .case _ _ _ alts => alts.foldl (fun acc alt => calls self alt.body acc) acc
  | .ret _ | .jmp .. | .unreachable => acc
  | b => calls self b.body acc

/-- Finds the functions that need the trampoline: those whose tail calls form a cycle, on which the application of a
    closure calls every closure of the program. -/
def Plan.analyze (plan : Plan) (decls : Array Decl) : Plan := Id.run do
  let mut edges : Std.HashMap Name (List Name) := {}
  let mut callees : Std.HashMap Name (List Name) := {}
  let mut closures : Std.HashSet Name := {}
  let mut order : Array Name := #[]
  for d in decls do
    let .fdecl f xs _ b _ := d | continue
    order := order.push f
    let info := tailEdges (fun t x k => tailReturns t x k) b {}
    for c in info.closures do closures := closures.insert (plan.resolve c)
    callees := callees.insert f ((calls f b).map plan.resolve).toList
    unless xs.isEmpty do
      let direct := (info.direct.toList.map plan.resolve).filter fun c =>
        c != f && (plan.decls[c]?.any fun d => d matches .fdecl .. && !isConst d)
      edges := edges.insert f (if info.apply then .anonymous :: direct else direct)
  let targets := order.filter fun f => closures.contains f && plan.decls[f]!.params.size > 0 && stepClosure plan.decls[f]!
  edges := edges.insert .anonymous targets.toList
  let mut steps : Std.HashMap Name Nat := {}
  let mut applyGroup? := none
  for (group, i) in (SCC.scc (.anonymous :: order.toList) (edges.getD · [])).zipIdx do
    unless group.length > 1 do continue
    for f in group do
      if f.isAnonymous then applyGroup? := some i else steps := steps.insert f i
  let mut recursive : Std.HashSet Name := {}
  for group in SCC.scc order.toList (callees.getD · []) do
    match group with
    | [f] => if (callees.getD f []).contains f then recursive := recursive.insert f
    | _ => recursive := group.foldl (·.insert ·) recursive
  return {plan with closures, steps, applyGroup?, recursive}

/-! ## Bodies -/

/-- What `ret` returns. -/
inductive Result where
  /-- The value. -/
  | value
  /-- The value in a `rt.Step`. -/
  | step
  /-- The boxed value of a constant. -/
  | boxed
  deriving BEq

structure Ctx extends Plan where
  self : Decl
  result : Result
  info : BodyInfo
  vars : Std.HashMap Nat IRType

structure State where
  out : Array String := #[]
  level : Nat := 1
  /-- Variables that the code reads. Zig rejects one that is neither read nor discarded, or both. -/
  used : Std.HashSet Nat := {}
  usesHeap : Bool := false
  /-- Join points with one jump, which is replaced by their body. -/
  inlined : Std.HashMap Nat (Array Param × FnBody) := {}
  /-- Texts and numbers of the module that are persistent objects. -/
  strings : Std.HashMap String Nat := {}
  bigs : Std.HashMap Nat Nat := {}
  statics : Array String := #[]

abbrev EmitM := ReaderT Ctx (StateT State (Except String))

def varName (x : VarId) : String := s!"x_{x.idx}"

def commas (xs : Array String) : String := ", ".intercalate xs.toList

def fields (xs : Array String) : String :=
  match xs with
  | #[] => "&.{}"
  | #[x] => "&.{" ++ x ++ "}"
  | xs => "&.{ " ++ commas xs ++ " }"

/-- Code can be nested so deep that its indentation would be most of the file. -/
def maxIndent := 12

def line (s : String) : EmitM Unit :=
  modify fun st => {st with out := st.out.push ("".pushn ' ' (4 * min st.level maxIndent) ++ s ++ "\n")}

def nested (k : EmitM α) : EmitM α := do
  modify fun st => {st with level := st.level + 1}
  let a ← k
  modify fun st => {st with level := st.level - 1}
  return a

def heap : EmitM String := do
  modify fun st => {st with usesHeap := true}
  return "h"

def useVar (x : VarId) : EmitM String := do
  modify fun st => {st with used := st.used.insert x.idx}
  return varName x

/-- Runs `k` after the declaration of `x` and discards `x` if `k` did not read it. -/
def discardUnused (x : VarId) (k : EmitM Unit) : EmitM Unit := do
  let slot := (← get).out.size
  line s!"_ = {varName x};"
  k
  if (← get).used.contains x.idx then modify fun st => {st with out := st.out.set! slot ""}

def typeOf (x : VarId) : EmitM IRType := return (← read).vars.getD x.idx .object

def arg : Arg → EmitM String
  | .erased => return "rt.box(0)"
  | .var x => do if isLive (← typeOf x) then useVar x else return "rt.box(0)"

def args (ys : Array Arg) : EmitM (Array String) := ys.mapM arg

/-- The module-level object for the text `s`. -/
def stringLit (s : String) : EmitM String := do
  let st ← get
  if let some i := st.strings[s]? then return s!"static(&str{i})"
  let i := st.strings.size
  set {st with
    strings := st.strings.insert s i
    statics := st.statics.push s!"const str{i} = StringLit({s.utf8ByteSize}).init({quoteZig s}, {s.length});\n"}
  return s!"static(&str{i})"

def limbs (n : Nat) : Array String := Id.run do
  let mut out := #[]
  let mut n := n
  while n > 0 do
    out := out.push s!"0x{hex (n % 2 ^ 64)}"
    n := n / 2 ^ 64
  return out

def natLit (n : Nat) : EmitM String := do
  if n < 2 ^ 63 then return s!"rt.box({n})"
  let st ← get
  if let some i := st.bigs[n]? then return s!"static(&nat{i})"
  let i := st.bigs.size
  let words := limbs n
  let list := if words.size == 1 then "." ++ "{" ++ words[0]! ++ "}" else ".{ " ++ commas words ++ " }"
  set {st with
    bigs := st.bigs.insert n i
    statics := st.statics.push s!"const nat{i} = NatLit({words.size}).init({list});\n"}
  return s!"static(&nat{i})"

def lit (ty : IRType) : LitVal → EmitM String
  | .str s => stringLit s
  | .num n =>
    match ty with
    | .uint8 => return toString (n % 2 ^ 8)
    | .uint16 => return toString (n % 2 ^ 16)
    | .uint32 => return toString (n % 2 ^ 32)
    | .uint64 | .usize => return toString (n % 2 ^ 64)
    | .float | .float32 => return s!"{n}.0"
    | _ => natLit n

def scalarSize (i : CtorInfo) : Nat := 8 * i.usize + i.ssize

/-- The text of a call of the runtime. -/
def runtimeCall (d : Decl) (sym : String) (ys : Array Arg) : EmitM String := do
  let some e := (← read).runtime[sym]? | throw s!"externs not in the runtime: {sym}"
  let live := ((d.params.zip ys).filter (isLive ·.1.ty)).map (·.2)
  unless live.size == e.arity do
    throw s!"{d.name}: {sym} takes {e.arity} arguments, not {live.size}"
  let mut values ← args live
  if e.heap then values := #[← heap] ++ values
  return s!"{if e.fallible then "try " else ""}{externFn e}({commas values})"

/-- The arguments of the Zig function of `d`. -/
def callArgs (d : Decl) (ys : Array Arg) : EmitM (Array String) := do
  let values ← args (((d.params.zip ys).filter (!·.1.ty.isVoid)).map (·.2))
  return #[← heap] ++ values

def call (c : Name) (ys : Array Arg) : EmitM String := do
  let ctx ← read
  let c := ctx.resolve c
  let some d := ctx.decls[c]? | throw s!"function was not collected: {c}"
  if let .extern .. := d then
    let some sym := externSymbol ctx.env c | throw s!"extern without a C symbol: {c}"
    unless sym.startsWith "zig:" || ctx.exports.contains sym do return ← runtimeCall d sym ys
  return s!"try {ctx.method c}({commas (← callArgs d ys)})"

/-- The arguments of a step: one for each parameter, so that a closure can hold the step. -/
def stepArgs (d : Decl) (ys : Array Arg) : EmitM (Array String) :=
  (d.params.zip ys).mapM fun (p, y) => do
    if isLive p.ty then return packWord p.ty (← arg y) else return "rt.box(0)"

def closure (c : Name) (ys : Array Arg) : EmitM String := do
  let ctx ← read
  let c := ctx.resolve c
  let some d := ctx.decls[c]? | throw s!"function was not collected: {c}"
  let step := ctx.steps.contains c && stepClosure d
  let make := if step then "stepClosure" else "rt.closure.mkClosure"
  let name := s!"{if step then "s" else "apply"}{ctx.index[c]!}"
  return s!"try {make}({← heap}, {name}, {d.params.size}, {fields (← args ys)})"

/-- The value of `e` and the statements that complete it. -/
def expr (x : VarId) (ty : IRType) (e : IR.Expr) : EmitM (String × Array String) := do
  let sets (ys : Array Arg) : EmitM (Array String) := do
    let mut out := #[]
    for (y, i) in ys.zipIdx do
      out := out.push s!"rt.object.lean_ctor_set({← useVar x}, {i}, {← arg y});"
    return out
  match e with
  | .ctor i ys =>
    if ty.isScalar then return (toString i.cidx, #[])
    if i.size == 0 && scalarSize i == 0 then return (s!"rt.box({i.cidx})", #[])
    if scalarSize i == 0 then
      return (s!"try rt.object.ctor({← heap}, {i.cidx}, {fields (← args ys)})", #[])
    return (s!"try rt.object.lean_alloc_ctor({← heap}, {i.cidx}, {i.size}, {scalarSize i})", ← sets ys)
  | .reset _ y => return (s!"rt.object.reset({← heap}, {← useVar y})", #[])
  | .reuse y i _ ys =>
    return (s!"try rt.object.reuse({← heap}, {← useVar y}, {i.cidx}, {i.size}, {scalarSize i})", ← sets ys)
  | .proj i y => return (s!"rt.object.lean_ctor_get({← useVar y}, {i})", #[])
  | .uproj i y => return (s!"rt.object.lean_ctor_get_usize({← useVar y}, {i})", #[])
  | .sproj n off y => return (s!"rt.object.lean_ctor_get_{← accessor ty}({← useVar y}, {8 * n + off})", #[])
  | .fap c ys => return (← call c ys, #[])
  | .pap c ys => return (← closure c ys, #[])
  | .ap f ys => return (s!"try rt.closure.apply({← heap}, {← useVar f}, {fields (← args ys)})", #[])
  | .box t y =>
    if boxAllocates t then discard heap
    return (← boxExpr t (← useVar y), #[])
  | .unbox y => return (← unboxExpr ty (← useVar y), #[])
  | .lit v => return (← lit ty v, #[])
  | .isShared y => return (s!"1 - rt.object.lean_is_exclusive_obj({← useVar y})", #[])

/-- Assigns all `targets` at once. -/
def assign (ps : Array Param) (ys : Array Arg) : EmitM Unit := do
  let moves := (ps.zip ys).filter fun (p, y) => isLive p.ty && y != .var p.x
  let clash := moves.zipIdx.any fun ((p, _), i) => (moves.extract (i + 1) moves.size).any (·.2 == .var p.x)
  if clash then
    line "{"
    nested do
      for ((_, y), i) in moves.zipIdx do line s!"const t_{i} = {← arg y};"
      for ((p, _), i) in moves.zipIdx do line s!"{varName p.x} = t_{i};"
    line "}"
  else
    for (p, y) in moves do line s!"{varName p.x} = {← arg y};"

def returnValue (y : Arg) : EmitM Unit := do
  let ctx ← read
  let ty := ctx.self.resultType
  let v ← arg y
  match ctx.result with
  | .value => line s!"return {v};"
  | .step => line ("return .{ .done = " ++ packWord ty v ++ " };")
  | .boxed =>
    if boxAllocates ty then discard heap
    line s!"return {← boxExpr ty v};"

/-- The tail call `e` as the next step, if it stays on a cycle. -/
def tailStep? (ty : IRType) (x : VarId) (e : IR.Expr) (k : FnBody) : EmitM (Option String) := do
  let ctx ← read
  unless ctx.result == .step && tailReturns ty x k do return none
  let some group := ctx.steps[ctx.self.name]? | return none
  match e with
  | .fap c ys =>
    let c := ctx.resolve c
    unless ctx.steps[c]? == some group do return none
    return some s!"return h.tailCall(s{ctx.index[c]!}, {fields (← stepArgs ctx.decls[c]! ys)});"
  | .ap f ys =>
    unless ctx.applyGroup? == some group do return none
    return some s!"return rt.closure.applyStep(h, {← useVar f}, {fields (← args ys)});"
  | _ => return none

mutual

partial def body (b : FnBody) : EmitM Unit := do
  let ctx ← read
  if ctx.result != .boxed then
    if let some ys := isSelfTailCall ctx.self.name b then
      assign ctx.self.params ys
      line "continue :loop;"
      return
  match b with
  | .vdecl x ty e k =>
    if let some code ← tailStep? ty x e k then
      discard heap
      line code
      return
    if isLive ty then
      let (value, sets) ← expr x ty e
      line s!"const {varName x}: {zigType ty} = {value};"
      for s in sets do line s
      discardUnused x (body k)
    else
      if e matches .fap .. | .ap .. then line s!"_ = {(← expr x ty e).1};"
      body k
  | .jdecl j xs v k => joinPoint j xs v k
  | .set x i y k => line s!"rt.object.lean_ctor_set({← useVar x}, {i}, {← arg y});"; body k
  | .setTag x i k => line s!"rt.object.lean_ctor_set_tag({← useVar x}, {i});"; body k
  | .uset x i y k => line s!"rt.object.lean_ctor_set_usize({← useVar x}, {i}, {← useVar y});"; body k
  | .sset x n off y ty k =>
    line s!"rt.object.lean_ctor_set_{← accessor ty}({← useVar x}, {8 * n + off}, {← useVar y});"
    body k
  | .inc x n _ persistent k =>
    unless persistent do
      if n == 1 then line s!"rt.object.lean_inc({← useVar x});"
      else line s!"rt.object.lean_inc_n({← useVar x}, {n});"
    body k
  | .dec x n _ persistent k =>
    unless persistent do
      for _ in [0:n] do line s!"{← heap}.dec({← useVar x});"
    body k
  | .del x k => line s!"del({← heap}, {← useVar x});"; body k
  | .case _ x _ alts => cases x alts
  | .ret y => returnValue y
  | .jmp j ys =>
    match (← get).inlined[j.idx]? with
    | some (xs, v) => bindParams ((xs.zip ys).filter (isLive ·.1.ty)).toList v
    | none =>
      let some (xs, _, _) := ctx.info.joins[j.idx]? | throw s!"unknown join point {j.idx}"
      assign xs ys
      line s!"continue :sw{j.idx} 1;"
  | .unreachable => line s!"return rt.heap.lean_internal_panic_unreachable({← heap});"

/-- The body of a join point in place of its only jump. -/
partial def bindParams (moves : List (Param × Arg)) (v : FnBody) : EmitM Unit := do
  match moves with
  | [] => body v
  | (p, y) :: rest =>
    line s!"const {varName p.x}: {zigType p.ty} = {← arg y};"
    discardUnused p.x (bindParams rest v)

/-- A join point with several jumps is the state 1 of a `switch` around the code that jumps to it. Both states see
    the variables before it. -/
partial def joinPoint (j : JoinPointId) (xs : Array Param) (v k : FnBody) : EmitM Unit := do
  let info := (← read).info
  let some (_, _, n) := info.joins[j.idx]? | throw s!"unknown join point {j.idx}"
  if n == 0 then return ← body k
  if n == 1 && !info.recursive.contains j.idx then
    modify fun st => {st with inlined := st.inlined.insert j.idx (xs, v)}
    return ← body k
  for p in xs do
    if isLive p.ty then line s!"var {varName p.x}: {zigType p.ty} = undefined;"
  line s!"sw{j.idx}: switch (@as(u1, 0)) \{"
  nested do
    line "0 => {"
    nested (body k)
    line "},"
    line "1 => {"
    nested (body v)
    line "},"
  line "}"

partial def cases (x : VarId) (alts : Array Alt) : EmitM Unit := do
  if h : alts.size = 1 then return ← body alts[0].body
  let scrutinee ← useVar x
  let scrutinee := if (← typeOf x).isScalar then scrutinee else s!"rt.object.lean_obj_tag({scrutinee})"
  line s!"switch ({scrutinee}) \{"
  nested do
    for (alt, i) in alts.zipIdx do
      -- The last constructor stands for all others, as in the C backend.
      match alt with
      | .ctor info _ => line (if i + 1 == alts.size then "else => {" else s!"{info.cidx} => \{")
      | .default _ => line "else => {"
      nested (body alt.body)
      line "},"
  line "}"

end

/-! ## Declarations -/

/-- The parameters that a self tail call changes. -/
partial def changedParams (d : Decl) (info : BodyInfo) (b : FnBody) (acc : Std.HashSet Nat := {}) :
    Std.HashSet Nat :=
  if let some ys := isSelfTailCall d.name b then
    (d.params.zip ys).foldl (fun acc (p, y) => if y == .var p.x then acc else acc.insert p.x.idx) acc
  else match b with
    | .jdecl j _ v k =>
      let acc := if (info.joins[j.idx]?.map (·.2.2)).getD 0 == 0 then acc else changedParams d info v acc
      changedParams d info k acc
    | .case _ _ _ alts => alts.foldl (fun acc alt => changedParams d info alt.body acc) acc
    | b => if b.isTerminal then acc else changedParams d info b.body acc

/-- Declares the parameters `ps`, each with the code of its value if it is not a parameter of the Zig function. -/
def withParams (ps : List (Param × Option String)) (changed : Std.HashSet Nat) (k : EmitM Unit) : EmitM Unit := do
  match ps with
  | [] => k
  | (p, value?) :: rest =>
    let x := varName p.x
    let mutable := changed.contains p.x.idx && isLive p.ty
    if value?.isSome || mutable then
      line s!"{if mutable then "var" else "const"} {x}: {zigType p.ty} = {value?.getD s!"a_{p.x.idx}"};"
    if mutable then withParams rest changed k
    else discardUnused p.x (withParams rest changed k)

/-- Runs `k` as the body of a function that has the parameter `h`. -/
def function (header : String) (k : EmitM Unit) : EmitM Unit := do
  modify fun st => {st with out := st.out.push (header ++ " {\n"), usesHeap := false, used := {}}
  let slot := (← get).out.size
  line "_ = h;"
  k
  -- Each inline call counts as a branch of the evaluation at compile time, of which Zig allows 1000 by default.
  let size := (← get).out.size - slot
  let quota := if size > 100 then s!"    @setEvalBranchQuota({20 * size});\n" else ""
  modify fun st => {st with out := (st.out.set! slot (quota ++ if st.usesHeap then "" else "    _ = h;\n")).push "}\n"}

def params (ps : Array Param) (changed : Std.HashSet Nat := {}) : String :=
  String.join (ps.toList.filterMap fun p =>
    if p.ty.isVoid then none
    else some s!", {if changed.contains p.x.idx && isLive p.ty then "a" else "x"}_{p.x.idx}: {zigType p.ty}")

/-- A function that the generated module gets from the host in place of the Lean function `spec`. -/
structure Bridge where
  spec : Name
  decl : Decl
  /-- The path of the Zig file and the name of the function in it. -/
  file : String
  function : String

/-- The Zig function `name` that calls the host function of a bridge. -/
abbrev BridgeCode := (name : String) → Bridge → Except String String

/-- A bridge without conversions, for numbers of a fixed size. -/
def rawBridge : BridgeCode := fun name b => do
  let ps := b.decl.params.filter (isLive ·.ty)
  unless b.decl.resultType.isScalar && ps.all (·.ty.isScalar) do
    throw s!"the host function {b.file}#{b.function} needs values that only a typed bridge converts"
  let ps' := b.decl.params.filter (!·.ty.isVoid)
  let discards := ps'.filterMap fun p => if isLive p.ty then none else some s!"    _ = {varName p.x};\n"
  return s!"fn {name}(h: *rt.Heap{params ps'}) lf.Error!{zigType b.decl.resultType} \{\n    _ = h;\n" ++
    String.join discards.toList ++
    s!"    return @import({quoteZig b.file}).{ident b.function}({commas (ps.map (varName ·.x))});\n}\n"

/-- `zig:<file>#<function>`. -/
def parseHost (sym : String) : Except String (String × String) :=
  match (sym.dropPrefix "zig:").toString.splitOn "#" with
  | [file, function] =>
    if file.isEmpty || function.isEmpty then throw s!"invalid Zig host {sym}" else pure (file, function)
  | _ => throw s!"invalid Zig host {sym}"

/-- An extern that a Lean function with other borrowed parameters implements. -/
def exportedCode (d : Decl) (target : Decl) : EmitM Unit := do
  let ctx ← read
  unless d.params.size == target.params.size do throw s!"{d.name}: incompatible arity of {target.name}"
  function s!"fn {functionName ctx.index[d.name]!}(h: *rt.Heap{params d.params}) lf.Error!{zigType d.resultType}" do
    for (p, q) in d.params.zip target.params do
      if p.ty.isVoid && !q.ty.isVoid || p.ty.isScalar != q.ty.isScalar then
        throw s!"{d.name}: incompatible parameters of {target.name}"
      if !p.ty.isVoid && (q.ty.isVoid || !isLive p.ty) then line s!"_ = {varName p.x};"
      if p.borrow && !q.borrow && isLive p.ty && !p.ty.isScalar then line s!"rt.object.lean_inc({varName p.x});"
    let ys := ((d.params.zip target.params).filter (!·.2.ty.isVoid)).map fun (p, _) =>
      if isLive p.ty then varName p.x else "rt.box(0)"
    line s!"const r = try {functionName ctx.index[target.name]!}({commas (#[← heap] ++ ys)});"
    for (p, q) in d.params.zip target.params do
      if !p.borrow && q.borrow && isLive p.ty && !p.ty.isScalar then line s!"h.dec({varName p.x});"
    line "return r;"

/-- The function of a closure of `d`, which owns its arguments. -/
def adapter (d : Decl) : EmitM Unit := do
  let ctx ← read
  let i := ctx.index[d.name]!
  modify fun st => {st with
    out := st.out.push s!"fn apply{i}(h: *rt.Heap, args_: [*]const V) lf.Error!V \{\n", usesHeap := false}
  let slot := (← get).out.size
  line "_ = h;"
  let mut values := #[]
  let mut reads := false
  let mut drops := #[]
  for (p, j) in d.params.zipIdx do
    unless isLive p.ty do
      if !p.ty.isVoid && d matches .fdecl .. then values := values.push "rt.box(0)"
      continue
    reads := true
    if p.ty.isScalar then throw s!"{d.name}: a closure cannot pass the scalar parameter {j + 1}"
    values := values.push s!"args_[{j}]"
    if p.borrow then drops := drops.push s!"args_[{j}]"
  unless reads do line "_ = args_;"
  let sym? := if d matches .extern .. then externSymbol ctx.env d.name else none
  let runtime? := if sym?.any ctx.exports.contains then none else sym?.bind (ctx.runtime[·]?)
  if runtime?.all (·.heap) then values := #[← heap] ++ values
  let value := match runtime? with
    | some e => s!"{if e.fallible then "try " else ""}{externFn e}({commas values})"
    | none => s!"try {functionName i}({commas values})"
  line s!"const r: {zigType d.resultType} = {value};"
  for x in drops do line s!"{← heap}.dec({x});"
  if boxAllocates d.resultType then discard heap
  line s!"return {← boxExpr d.resultType "r"};"
  modify fun st => {st with out := (if st.usesHeap then st.out.set! slot "" else st.out).push "}\n"}

/-- The body of `d` after its parameters. -/
def loopBody (b : FnBody) : EmitM Unit := do
  let ctx ← read
  if ctx.info.selfTail && ctx.result != .boxed then
    line "loop: while (true) {"
    nested (body b)
    line "}"
  else body b

/-- The functions of `d`. A bridge gets its code from `bridge`. -/
def decl (bridges : Std.HashMap Name String) (d : Decl) : EmitM Unit := do
  let ctx ← read
  let i := ctx.index[d.name]!
  let comment := modify fun (st : State) => {st with out := st.out.push s!"\n// {commentText d.name.toString}\n"}
  let checkStack : EmitM Unit := do if ctx.recursive.contains d.name then line s!"try {← heap}.checkStack();"
  match d with
  | .extern .. =>
    if let some code := bridges[d.name]? then
      comment
      modify fun st => {st with out := st.out.push code}
    else if let some target := (externSymbol ctx.env d.name).bind (ctx.exports[·]?) then
      if ctx.resolve d.name != d.name then return
      comment
      exportedCode d ctx.decls[target]!
    else if ctx.closures.contains d.name then comment
  | .fdecl _ ps ty b _ =>
    comment
    let changed := changedParams d ctx.info b
    if ps.isEmpty then
      withReader ({· with result := .boxed}) <|
        function s!"fn init_{i}(h: *rt.Heap) lf.Error!V" do checkStack; loopBody b
      modify fun st => {st with out := st.out.push s!"var lazy_{i}: rt.Lazy = .\{};\n"}
      function s!"fn {functionName i}(h: *rt.Heap) lf.Error!{zigType ty}" do
        let value := s!"try lazy_{i}.getOrInit({← heap}, init_{i})"
        if ty.isScalar then
          line s!"const v = {value};"
          line s!"return {← unboxExpr ty "v"};"
        else line s!"return {value};"
    else if ctx.steps.contains d.name then
      withReader ({· with result := .step}) <| function s!"fn s{i}(h: *rt.Heap) lf.Error!rt.Step" do
        if ps.any (isLive ·.ty) then line s!"const args_ = {← heap}.stepArgs();"
        let bound := ps.zipIdx.filter (isLive ·.1.ty)
        withParams (bound.map fun (p, j) => (p, some (unpackWord p.ty s!"args_[{j}]"))).toList changed (loopBody b)
      function s!"fn {functionName i}(h: *rt.Heap{params ps}) lf.Error!{zigType ty}" do
        for p in ps do
          if !p.ty.isVoid && !isLive p.ty then line s!"_ = {varName p.x};"
        checkStack
        let ys ← stepArgs d (ps.map fun p => .var p.x)
        let value := s!"try {← heap}.runTrampoline(s{i}, {fields ys})"
        line s!"return {unpackWord ty value};"
    else
      function s!"fn {functionName i}(h: *rt.Heap{params ps changed}) lf.Error!{zigType ty}" do
        checkStack
        withParams ((ps.filter (!·.ty.isVoid)).map (·, none)).toList changed (loopBody b)
  if ctx.closures.contains d.name && !(ctx.steps.contains d.name && stepClosure d) then adapter d

/-- The code of `d`, and the state with the objects of its literals. -/
def runDecl (plan : Plan) (bridges : Std.HashMap Name String) (d : Decl) (st : State) :
    Except String State := do
  let info := match d with
    | .fdecl f _ _ b _ => analyzeBody b f
    | .extern .. => {}
  let vars := d.params.foldl (fun m p => m.insert p.x.idx p.ty) info.vars
  let ctx : Ctx := {plan with self := d, result := .value, info, vars}
  let ((), st) ← (decl bridges d).run ctx |>.run {st with inlined := {}}
  return st

/-! ## Modules -/

private def prologue : String := "
const std = @import(\"std\");
const lf = @import(\"leanfran\");
const rt = lf.rt;
const V = rt.V;

/// The generator that this code belongs to.
pub const generator_version = "

private def helpers : String := "
/// The persistent object at `p`, which nothing changes.
inline fn static(p: anytype) V {
    return rt.value.fromPtr(@ptrCast(@constCast(p)));
}

/// A string literal of `n` bytes.
fn StringLit(comptime n: usize) type {
    return extern struct {
        head: rt.object.String,
        text: [n + 1]u8,

        fn init(comptime text_: *const [n:0]u8, comptime chars_: usize) @This() {
            return .{
                .head = .{
                    .header = .{ .rc = 0, .cs_sz = 0, .other = 0, .tag = rt.object.tag_string },
                    .size = n + 1,
                    .capacity = n + 1,
                    .length = chars_,
                },
                .text = text_.* ++ [1]u8{0},
            };
        }
    };
}

/// A literal of `n` limbs.
fn NatLit(comptime n: usize) type {
    return extern struct {
        head: rt.object.Mpz,
        limbs: [n]u64,

        fn init(comptime limbs_: [n]u64) @This() {
            return .{
                .head = .{
                    .header = .{ .rc = 0, .cs_sz = 0, .other = 0, .tag = rt.object.tag_mpz },
                    .len = n,
                    .capacity = n,
                },
                .limbs = limbs_,
            };
        }
    };
}

/// Frees the memory that a `reset` kept, if any.
inline fn del(h: *rt.Heap, x: V) void {
    if (!rt.isScalar(x)) h.free(rt.value.ptr(x));
}

/// `rt.closure.mkClosure` for a function that ends in tail calls.
fn stepClosure(h: *rt.Heap, step_: rt.StepFn, arity_: u16, fixed_: []const V) lf.Error!V {
    const c = try rt.closure.allocStepClosure(h, step_, arity_, @intCast(fixed_.len));
    for (fixed_, 0..) |x, i| rt.closure.lean_closure_set(c, i, x);
    return c;
}
"

/-- What `main` is, from its Lean type. -/
structure Main where
  takesArgs : Bool
  exitCode : Bool

def mainKind? (type : Lean.Expr) : Option Main :=
  match type with
  | .forallE _ t b _ => if t.isAppOfArity ``List 1 then (result? b).map ({takesArgs := true, exitCode := ·}) else none
  | t => (result? t).map ({takesArgs := false, exitCode := ·})
where
  result? (t : Lean.Expr) : Option Bool :=
    if t.isAppOfArity ``IO 1 then
      match t.appArg!.getAppFn.constName? with
      | some ``UInt32 => some true
      | some ``Unit | some ``PUnit => some false
      | _ => none
    else none

def runMain (fn : String) (d : Decl) (kind : Main) : String :=
  let list := if !kind.takesArgs then "    _ = args_;\n" else
    "    var list_ = rt.box(0);
    var i = args_.len;
    while (i > 0) {
        i -= 1;
        list_ = try rt.object.ctor(&h, 1, &.{ try rt.string.mkLossy(&h, args_[i]), list_ });
    }\n"
  let borrowed := kind.takesArgs && d.params.any fun p => isLive p.ty && p.borrow
  let live := d.params.any (isLive ·.ty)
  s!"
/// Runs `main` and returns its exit code. An error that it does not catch goes to the standard error.
pub fn runMain(cx: lf.IoCall, args_: []const []const u8) lf.Error!u8 \{
    var h: rt.Heap = .initIo(cx);
    defer h.deinit();
{list}    const r = try {fn}(&h{if kind.takesArgs then (if live then ", list_" else ", rt.box(0)") else ""});
{if borrowed || (kind.takesArgs && !live) then "    h.dec(list_);\n" else ""}    const v = rt.object.lean_ctor_get(r, 0);
    var code_: u8 = {if kind.exitCode then "@truncate(rt.unbox(v))" else "0"};
    if (rt.object.lean_obj_tag(r) != 0) \{
        code_ = 1;
        const text_ = try rt.io.errorToString(&h, v);
        std.Io.File.stderr().writeStreamingAll(cx.io, \"uncaught exception: \") catch \{};
        std.Io.File.stderr().writeStreamingAll(cx.io, rt.string.bytes(text_)) catch \{};
        std.Io.File.stderr().writeStreamingAll(cx.io, \"\\n\") catch \{};
        h.dec(text_);
    }
    h.dec(r);
    h.checkLiveZero();
    return code_;
}\n"

structure Output where
  /-- The imports, before all other declarations. -/
  head : String
  /-- The rest of the module, which can follow other declarations. -/
  body : String
  /-- The symbols of the runtime that the code uses. -/
  externs : Array String
  names : Array Name
  /-- The Zig function that runs for a Lean function. -/
  method : Name → String
  /-- `method`, without the functions of the host. -/
  original : Name → String
  /-- Whether the function runs functions of the host, so that `original` is another function. -/
  replaced : Name → Bool
  /-- The roots, each with its field of `raw`. -/
  entries : Array (Name × String)
  bridges : Array Bridge

structure Options where
  /-- The Lean namespace that the names of `raw` leave out. -/
  ns : Name := .anonymous
  /-- More functions to generate, which `raw` leaves out. -/
  internal : Array Name := #[]
  generator : String
  bridge : BridgeCode := rawBridge

/-- A declaration that gets its value when a compiled program starts. -/
def initializer? (env : Environment) (decls : Array Decl) : Option Name := Id.run do
  let mut found : Std.HashSet Name := {}
  for i in [0:env.header.moduleNames.size] do
    for attr in [regularInitAttr, builtinInitAttr] do
      for (n, init) in attr.ext.getModuleEntries env i ++ attr.ext.getModuleIREntries env i do
        unless init.isAnonymous do found := found.insert n
  return (decls.find? fun d => found.contains d.name || hasInitAttr env d.name).map (·.name)

def generate (env : Environment) (roots : Array Name) (options : Options) : Except String Output := do
  let exports := exportedFns env
  let targets := roots.map (leanTarget env)
  let base ← collect env exports (targets ++ options.internal.map (leanTarget env)) (checkInits := false)
  if let some n := initializer? env base then
    throw s!"initializer: {n} gets its value from an 'initialize' declaration, which has no counterpart in Zig"
  -- Replaced functions and all their callers keep a copy that runs only Lean code.
  let candidates := Leanfran.Csimp.replacements env "zig"
  let mut subst : Std.HashMap Name Name := {}
  let mut hosts : Array Bridge := #[]
  for d in base do
    let some target := candidates[d.name]? | continue
    let some (.extern _ _ _ data) := findEnvDecl env target | throw s!"no Zig extern for {d.name}"
    let some sym := Leanfran.Csimp.target? env "zig" target | throw s!"invalid Zig extern {target}"
    let (file, function) ← parseHost sym
    subst := subst.insert d.name target
    hosts := hosts.push {spec := d.name, decl := .extern target d.params d.resultType data, file, function}
  for d in base do
    let .extern f .. := d | continue
    let some sym := Leanfran.Csimp.target? env "zig" f | continue
    if hosts.any (·.decl.name == f) then continue
    let (file, function) ← parseHost sym
    hosts := hosts.push {spec := f, decl := d, file, function}
  let reached := Leanfran.Csimp.reaches base subst
  let copies := Leanfran.Csimp.specDecls base reached
  let known : Std.HashSet Name := .ofArray (hosts.map (·.decl.name))
  let kept := (base.map (Leanfran.Csimp.substDecl subst)).filter (!known.contains ·.name)
  let decls := (kept ++ hosts.map (·.decl) ++ copies).qsort (fun a b => Name.lt a.name b.name)
  let runtime := (runtimeExterns ++ moduleExterns.map (·.1)).foldl (fun m e => m.insert e.name e) ({} : Std.HashMap String RuntimeExtern)
  let externs := (← externsOf (·.startsWith "zig:") env exports decls).qsort (· < ·)
  let missing := externs.filter (!runtime.contains ·)
  unless missing.isEmpty do throw s!"externs not in the runtime: {commas missing}"
  let index := decls.zipIdx.foldl (fun m (d, i) => m.insert d.name i) ({} : Std.HashMap Name Nat)
  let declMap := decls.foldl (fun m d => m.insert d.name d) ({} : Std.HashMap Name Decl)
  let plan := Plan.analyze {env, index, decls := declMap, exports, runtime} decls
  let mut bridges : Std.HashMap Name String := {}
  for b in hosts do bridges := bridges.insert b.decl.name (← options.bridge (plan.method b.decl.name) b)
  let mut st : State := {}
  for d in decls do
    st ← (runDecl plan bridges d st).mapError fun message =>
      if (message.splitOn (toString d.name)).length > 1 then message else s!"{d.name}: {message}"
  let method := fun n => plan.method (subst.getD n n)
  let mut entries : Array (Name × String) := #[]
  for (root, target) in roots.zip targets do
    let name := (Leanfran.stripName options.ns root).toString (escape := false)
    if entries.any (·.1 == root) then continue
    if entries.any (·.2 == name) then throw s!"two roots have the name {name}"
    entries := entries.push (root, name)
    if declMap[target]?.any (· matches .extern ..) && !(subst.contains target) &&
        (externSymbol env target).any (fun sym => !exports.contains sym && !sym.startsWith "zig:") then
      throw s!"{root}: a root must be a Lean function, not an extern"
  let original := fun n => plan.method (if reached.contains n then Leanfran.Csimp.specName n else n)
  let table := entries.flatMap fun (n, name) =>
    let target := leanTarget env n
    #[s!"    .{ident name} = {method target},\n"] ++
      (if reached.contains target then #[s!"    .{ident s!"_spec_{name}"} = {original target},\n"] else #[])
  let main := Id.run do
    let some root := roots.find? (· == `main) | return ""
    let some kind := (env.find? root).bind (mainKind? ·.type) | return ""
    let some d := declMap[subst.getD root root]? | return ""
    return runMain (method root) d kind
  let body := "/// The generated functions with their values as in the IR. They take the heap of the call first and\n" ++
    "/// own the arguments that the Lean function owns. `_spec_<name>` runs no function of the host.\n" ++
    "pub const raw = .{\n" ++ String.join table.toList ++ "};\n" ++ main ++ helpers ++
    "\n" ++ String.join ((externs.filter fun sym => !moduleExterns.any (·.1.name == sym)).toList.map fun sym =>
      s!"const {ident sym} = rt.ext({quoteZig sym});\n") ++
    String.join ((moduleExterns.filter (externs.contains ·.1.name)).toList.map ("\n" ++ ·.2)) ++
    (if st.statics.isEmpty then "" else "\n" ++ String.join st.statics.toList) ++ String.join st.out.toList
  return {
    head := s!"{prologue}{options.generator};\n\n", body, externs, entries, method, original
    replaced := fun n => reached.contains (leanTarget env n), bridges := hosts, names := decls.map (·.name)}

end Emit

end LeanZig
