import Lean
import Leanfran.IR.Analysis
import Leanfran.Names

/-! Lean IR to private Kotlin objects. `LeanKotlin.Generate` writes the public functions that call them. -/

open Lean Lean.IR
open Leanfran.IRAnalysis

namespace LeanKotlin

def leanTarget (env : Environment) (c : Name) : Name :=
  let target := Leanfran.csimpTarget env c
  if (Leanfran.Csimp.target? env "kotlin" target).isSome then c else target

def liveParam (p : Param) : Bool := !(p.ty.isErased || p.ty.isVoid)

def joinArgs (xs : Array String) : String := ", ".intercalate xs.toList

def line (level : Nat) (s : String) : String :=
  String.ofList (List.replicate (4 * level) ' ') ++ s ++ "\n"

private def utf16Escape (n : Nat) : String :=
  let digits := Nat.toDigits 16 n
  "\\u" ++ String.ofList (List.replicate (4 - digits.length) '0' ++ digits)

private def escapeChar (c : Char) : String :=
  match c with
  | '\n' => "\\n"
  | '\r' => "\\r"
  | '\t' => "\\t"
  | '"' => "\\\""
  | '\\' => "\\\\"
  | '$' => "\\$"
  | _ =>
    let n := c.toNat
    if n ≥ 65536 then
      utf16Escape (55296 + (n - 65536) / 1024) ++ utf16Escape (56320 + (n - 65536) % 1024)
    else if n < 32 || n ≥ 127 then utf16Escape n
    else c.toString

/-- An ASCII expression for `s`. The class file limits a constant to 65,535 bytes, so the parts of a long string
    are joined when the program runs. -/
def quoteKotlin (s : String) : String := Id.run do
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
  return "Lf_StringBuilder()" ++ String.join ((pieces.push piece).toList.map (s!".append({·})")) ++ ".toString()"

namespace Emit

/-- The names that the IR code uses, and their aliases without the prefix `Lf_`. -/
def imports : List (String × String) :=
  [("io.github.conao3.leanfran.rt.Fn", "Fn"), ("io.github.conao3.leanfran.rt.Rt", "Rt"),
    ("java.lang.StringBuilder", "StringBuilder"), ("kotlin.Any", "Any"), ("kotlin.Array", "Array"),
    ("kotlin.AssertionError", "AssertionError"), ("kotlin.Boolean", "Boolean"), ("kotlin.Double", "Double"),
    ("kotlin.Float", "Float"), ("kotlin.Int", "Int"), ("kotlin.Long", "Long"), ("kotlin.Suppress", "Suppress"),
    ("kotlin.arrayOf", "arrayOf"), ("kotlin.jvm.JvmField", "JvmField"), ("kotlin.jvm.JvmStatic", "JvmStatic"),
    ("kotlin.jvm.Volatile", "Volatile"), ("kotlin.synchronized", "synchronized")]

/-- Unsigned integers up to 32 bits are zero-extended or bit patterns in an `Int`, as in the shared runtime. -/
def kotlinType : IRType → String
  | .uint8 | .uint16 | .uint32 => "Lf_Int"
  | .uint64 | .usize => "Lf_Long"
  | .float => "Lf_Double"
  | .float32 => "Lf_Float"
  | _ => "Lf_Any?"

def box (ty : IRType) (s : String) : String :=
  match ty with
  | .float => s!"Lf_Rt.boxFloat({s})"
  | .float32 => s!"Lf_Rt.boxFloat32({s})"
  | .uint32 => s!"Lf_Rt.box({s}.toLong().and(0xffffffffL))"
  | .uint8 | .uint16 => s!"Lf_Rt.box({s}.toLong())"
  | .uint64 | .usize => s!"Lf_Rt.box({s})"
  | _ => s

def unbox (ty : IRType) (s : String) : String :=
  match ty with
  | .float => s!"Lf_Rt.unboxFloat({s})"
  | .float32 => s!"Lf_Rt.unboxFloat32({s})"
  | .uint64 | .usize => s!"Lf_Rt.unbox({s})"
  | .uint8 | .uint16 | .uint32 => s!"Lf_Rt.unbox({s}).toInt()"
  | _ => s

private def scalarSuffix : IRType → Except String String
  | .uint8 => pure "Scalar8"
  | .uint16 => pure "Scalar16"
  | .uint32 => pure "Scalar32"
  | .uint64 | .usize => pure "Scalar64"
  | .float => pure "Float"
  | .float32 => pure "Float32"
  | t => throw s!"unsupported scalar IR type {repr t}"

/-- The signed literal with the low `bits` of `n`. Kotlin has no negative hexadecimal literals, and the literal of
    the least value is out of range. -/
private def signed (bits n : Nat) (type suffix : String) : String :=
  let n := n % 2 ^ bits
  let half := 2 ^ (bits - 1)
  if n < half then s!"{n}{suffix}"
  else if n == half then s!"{type}.MIN_VALUE"
  else s!"-{2 ^ bits - n}{suffix}"

/-- `overflow` is the least number that rounds to infinity, which Kotlin rejects in a literal. -/
private def floating (n overflow : Nat) (type suffix : String) : String :=
  if n < overflow then s!"{n}.0{suffix}" else s!"{type}.POSITIVE_INFINITY"

def literal (ty : IRType) : LitVal → String
  | .str s => s!"Lf_Rt.string({quoteKotlin s})"
  | .num n =>
    match ty with
    | .uint8 => toString (n % 2 ^ 8)
    | .uint16 => toString (n % 2 ^ 16)
    | .uint32 => signed 32 n "Lf_Int" ""
    | .uint64 | .usize => signed 64 n "Lf_Long" "L"
    | .float => floating n (2 ^ 1024 - 2 ^ 970) "Lf_Double" ""
    | .float32 => floating n (2 ^ 128 - 2 ^ 103) "Lf_Float" "f"
    | _ => if n < 2 ^ 63 then s!"Lf_Rt.box({n}L)" else s!"Lf_Rt.integer({quoteKotlin (toString n)})"

/-- The value of an erased argument, and of a variable that the control flow assigns later. -/
private def zero (ty : IRType) : String :=
  if ty.isScalar then literal ty (.num 0) else "Lf_Rt.box(0L)"

private def initial (ty : IRType) : String :=
  if ty.isScalar then literal ty (.num 0) else "null"

private def slots (d : Decl) : Nat :=
  (d.params.filter liveParam).foldl (init := 0) fun sum p =>
    sum + (if p.ty matches .uint64 | .usize | .float then 2 else 1)

/-- A JVM method takes at most 255 argument slots. Functions near the limit take their arguments in an array. -/
private def packed (d : Decl) : Bool := slots d > 200

structure Plan where
  /-- The position of a function among the functions. -/
  index : Std.HashMap Name Nat
  decls : Std.HashMap Name Decl
  /-- The position of a constant among the constants. -/
  constants : Std.HashMap Name Nat
  /-- Functions that a tail call of another function reaches. -/
  targets : Std.HashSet Name
  /-- Functions that return their tail calls to a trampoline. -/
  cores : Std.HashSet Name
  closures : Std.HashSet Name
  /-- The functions of the facade that replace a Lean definition. -/
  host : Std.HashMap Name String

/-- The JVM limits the constant pool of a class, so an object has at most 200 functions. -/
private def owner (i : Nat) : String := s!"Ir{i / 200}"

private def constOwner (i : Nat) : String := s!"Const{i / 200}"

/-- The function with one Kotlin parameter for each live parameter, or the packed one when the JVM allows no other. -/
def Plan.method (p : Plan) (n : Name) : String := Id.run do
  if let some i := p.constants[n]? then return s!"{constOwner i}.c{i}"
  let i := p.index[n]!
  if slots p.decls[n]! > 254 then s!"{owner i}.p{i}" else s!"{owner i}.f{i}"

private def Plan.closure (p : Plan) (n : Name) (adapter : String) : String :=
  let i := p.index[n]!
  s!"Lf_Fn \{ a: Lf_Array<Lf_Any?> -> {owner i}.{adapter}{i}(a) }"

/-- A call of `name` in the object of `d`, whose live arguments are `args`. -/
private def callOf (d : Decl) (name : String) (args : Array String) : String :=
  if packed d then
    let boxed := ((d.params.filter liveParam).zip args).map fun (p, a) => box p.ty a
    s!"{name}(Lf_arrayOf<Lf_Any?>({joinArgs boxed}))"
  else s!"{name}({joinArgs args})"

private def Plan.call (p : Plan) (c : Name) (args : Array String) : String := Id.run do
  let d := p.decls[c]!
  if packed d then
    let i := p.index[c]!
    return callOf d s!"{owner i}.p{i}" args
  return callOf d (p.method c) args

private structure Ctx extends Plan where
  self : Decl
  vars : Std.HashMap Nat IRType
  /-- The parameters and the state of each join point. -/
  joins : Std.HashMap Nat (Array Param × Nat)
  /-- Variables that live across the states of the function. -/
  hoisted : Std.HashSet Nat
  framed : Bool

private def Ctx.value (ctx : Ctx) (x : VarId) : String :=
  if ctx.framed then s!"r.x{x.idx}" else s!"x{x.idx}"

private def Ctx.core (ctx : Ctx) : Bool := ctx.cores.contains ctx.self.name

private def Ctx.arg (ctx : Ctx) (a : Arg) (expected := IRType.object) : String := Id.run do
  let .var x := a | return zero expected
  let actual := ctx.vars.getD x.idx .object
  if actual.isErased || actual.isVoid then return zero expected
  return ctx.value x

private def Ctx.arguments (ctx : Ctx) (c : Name) (ys : Array Arg) (boxed : Bool) : Array String :=
  ((ctx.decls[c]!.params.zip ys).filter (liveParam ·.1)).map fun (p, y) =>
    let v := ctx.arg y p.ty
    if boxed then box p.ty v else v

private def size (info : CtorInfo) : String := s!"{info.cidx}, {info.size}, {8 * info.usize + info.ssize}"

private def Ctx.expression (ctx : Ctx) (ty : IRType) : IR.Expr → Except String String
  | .ctor info _ =>
    if ty.isScalar then pure (literal ty (.num info.cidx))
    else if info.isScalar then pure s!"Lf_Rt.box({info.cidx}L)"
    else pure s!"Lf_Rt.ctor({size info})"
  | .reset n y => pure s!"Lf_Rt.reset({ctx.value y}, {n})"
  | .reuse y info _ _ => pure s!"Lf_Rt.reuse({ctx.value y}, {size info})"
  | .proj i y => pure s!"Lf_Rt.getObj({ctx.value y}, {i})"
  | .uproj i y => pure s!"Lf_Rt.getScalar64({ctx.value y}, Lf_Rt.scalarOffset({ctx.value y}, {8 * i}))"
  | .sproj n offset y => do
    return s!"Lf_Rt.get{← scalarSuffix ty}({ctx.value y}, Lf_Rt.scalarOffset({ctx.value y}, {8 * n + offset}))"
  | .fap c ys => pure (ctx.call c (ctx.arguments c ys false))
  | .pap c ys =>
    let args := #[ctx.closure c "a", toString ctx.decls[c]!.params.size] ++ ys.map fun a => ctx.arg a
    pure s!"Lf_Rt.closure({joinArgs args})"
  | .ap f ys => pure s!"Lf_Rt.apply({joinArgs (#[ctx.value f] ++ ys.map fun a => ctx.arg a)})"
  | .box t y => pure (box t (ctx.value y))
  | .unbox y => pure (unbox ty (ctx.value y))
  | .lit v => pure (literal ty v)
  | .isShared y => pure s!"Lf_Rt.isShared({ctx.value y})"

private partial def skipDel : FnBody → FnBody
  | .del _ k => skipDel k
  | b => b

private def tailReturns (t : IRType) (x : VarId) (k : FnBody) : Bool :=
  !t.isVoid && !t.isErased && skipDel k == .ret (.var x)

/-- Continue at the state `pc` with the arguments `ys`, which can be a permutation of the parameters `ps`. -/
private def Ctx.jump (ctx : Ctx) (level pc : Nat) (ps : Array Param) (ys : Array Arg) : String := Id.run do
  let mut out := ""
  let moved := (ps.zip ys).filter fun (p, y) => liveParam p && y != .var p.x
  if let #[(p, y)] := moved then
    out := line level s!"{ctx.value p.x} = {ctx.arg y p.ty}"
  else
    for (p, y) in moved do
      out := out ++ line level s!"val t{p.x.idx}: {kotlinType p.ty} = {ctx.arg y p.ty}"
    for (p, _) in moved do
      out := out ++ line level s!"{ctx.value p.x} = t{p.x.idx}"
  if ctx.framed then return out ++ line level s!"return {pc}"
  return out ++ line level s!"pc = {pc}" ++ line level "continue@loop"

private def Ctx.finish (ctx : Ctx) (level : Nat) (result : String) : String :=
  if ctx.framed then line level s!"r.result = {result}" ++ line level "return -1"
  else line level s!"return {result}"

private structure Blocks where
  pending : Array (Nat × FnBody) := #[]
  next : Nat := 0

private abbrev EmitM := StateT Blocks (Except String)

private def enqueue (b : FnBody) : EmitM Nat := modifyGet fun st =>
  (st.next, {pending := st.pending.push (st.next, b), next := st.next + 1})

/-- The statements of `body`. A function with a frame continues long blocks and branches in further states. -/
private partial def bodyCode (ctx : Ctx) (level : Nat) (body : FnBody) : EmitM String := do
  let mut b := body
  let mut out := ""
  let emit := line level
  repeat
    if ctx.framed && out.utf8ByteSize > 12000 then
      return out ++ emit s!"return {← enqueue b}"
    if let some ys := isSelfTailCall ctx.self.name b skipDel then
      return out ++ ctx.jump level 0 ctx.self.params ys
    match b with
    | .vdecl x ty e k =>
      if ctx.core && tailReturns ty x k then
        match e with
        | .fap c ys =>
          if ctx.targets.contains c then
            let args := #[ctx.closure c "t"] ++ ctx.arguments c ys true
            return out ++ ctx.finish level s!"Lf_Rt.tail({joinArgs args})"
        | .ap f ys =>
          let args := #[ctx.value f] ++ ys.map fun a => ctx.arg a
          return out ++ ctx.finish level s!"Lf_Rt.tailApply({joinArgs args})"
        | _ => pure ()
      let rhs ← liftExcept (ctx.expression ty e)
      if ty.isVoid || ty.isErased then
        if e matches .fap .. | .ap .. then out := out ++ emit rhs
      else
        out := out ++ emit (if ctx.framed || ctx.hoisted.contains x.idx then s!"{ctx.value x} = {rhs}"
          else s!"val x{x.idx}: {kotlinType ty} = {rhs}")
        match e with
        | .ctor _ ys | .reuse _ _ _ ys =>
          for (y, i) in ys.zipIdx do
            out := out ++ emit s!"Lf_Rt.setObj({ctx.value x}, {i}, {ctx.arg y})"
        | _ => pure ()
      b := k
    | .jdecl _ _ _ k | .del _ k => b := k
    | .set x i y k =>
      out := out ++ emit s!"Lf_Rt.setObj({ctx.value x}, {i}, {ctx.arg y})"
      b := k
    | .uset x i y k =>
      out := out ++
        emit s!"Lf_Rt.setScalar64({ctx.value x}, Lf_Rt.scalarOffset({ctx.value x}, {8 * i}), {ctx.value y})"
      b := k
    | .sset x n offset y ty k =>
      let kind ← liftExcept (scalarSuffix ty)
      out := out ++
        emit s!"Lf_Rt.set{kind}({ctx.value x}, Lf_Rt.scalarOffset({ctx.value x}, {8 * n + offset}), {ctx.value y})"
      b := k
    | .setTag x tag k =>
      out := out ++ emit s!"Lf_Rt.setTag({ctx.value x}, {tag})"
      b := k
    | .inc x n _ persistent k =>
      unless persistent do out := out ++ emit s!"Lf_Rt.inc({ctx.value x}, {n})"
      b := k
    | .dec x n _ persistent k =>
      unless persistent do out := out ++ emit s!"Lf_Rt.dec({ctx.value x}, {n})"
      b := k
    | .case _ x t alts =>
      let arg := ctx.arg (.var x) t
      let scrutinee := match ctx.vars.getD x.idx t with
        | .uint64 | .usize => s!"{arg}.toInt()"
        | ty => if ty.isScalar then arg else s!"Lf_Rt.tag({arg})"
      out := out ++ emit s!"when ({scrutinee}) \{"
      let mut total := false
      for alt in alts do
        let label := match alt with
          | .ctor info _ => toString info.cidx
          | .default _ => "else"
        total := total || label == "else"
        let code ← if ctx.framed then pure (line (level + 2) s!"return {← enqueue alt.body}")
          else bodyCode ctx (level + 2) alt.body
        out := out ++ line (level + 1) (label ++ " -> {") ++ code ++ line (level + 1) "}"
      unless total do out := out ++ line (level + 1) "else -> throw Lf_AssertionError()"
      return out ++ emit "}"
    | .ret a =>
      let result := ctx.arg a ctx.self.resultType
      return out ++ ctx.finish level (if ctx.core then box ctx.self.resultType result else result)
    | .jmp j ys =>
      let some (ps, pc) := ctx.joins[j.idx]? | throw s!"unknown join point {j.idx}"
      return out ++ ctx.jump level pc ps ys
    | .unreachable => return out ++ emit "throw Lf_AssertionError()"
  return out

/-- The variables that a block defines and uses, without the bodies of its join points. -/
private structure Usage where
  defined : Std.HashSet Nat := {}
  used : Std.HashSet Nat := {}

private partial def usage (b : FnBody) (u : Usage) : Usage :=
  let use (u : Usage) (x : VarId) : Usage := {u with used := u.used.insert x.idx}
  let args (u : Usage) (ys : Array Arg) : Usage :=
    ys.foldl (init := u) fun u y => match y with | .var x => use u x | .erased => u
  match b with
  | .vdecl x _ e k =>
    let u := match e with
      | .ctor _ ys | .fap _ ys | .pap _ ys => args u ys
      | .reuse x _ _ ys | .ap x ys => args (use u x) ys
      | .reset _ x | .proj _ x | .uproj _ x | .sproj _ _ x | .box _ x | .unbox x | .isShared x => use u x
      | .lit _ => u
    usage k {u with defined := u.defined.insert x.idx}
  | .jdecl _ _ _ k => usage k u
  | .set x _ y k => usage k (args (use u x) #[y])
  | .uset x _ y k | .sset x _ _ y _ k => usage k (use (use u x) y)
  | .setTag x _ k | .inc x _ _ _ k | .dec x _ _ _ k | .del x k => usage k (use u x)
  | .case _ x _ alts => alts.foldl (fun u alt => usage alt.body u) (use u x)
  | .ret y => args u #[y]
  | .jmp _ ys => args u ys
  | .unreachable => u

/-- The nesting of branches in the Kotlin source, which the compiler visits recursively. -/
private partial def nesting : FnBody → Nat
  | .case _ _ _ alts => alts.foldl (fun n alt => max n (nesting alt.body)) 0 + 1
  | .jdecl _ _ v k => max (nesting v) (nesting k)
  | b => if b.isTerminal then 0 else nesting b.body

/-- The bytecode follows the source text without its indentation. -/
private def codeSize (s : String) : Nat :=
  s.foldl (fun n c => if c == ' ' then n else n + 1) 0

/-- The parameter list of `d` with the names `<prefix><index>`, and the statements that unpack an array. -/
private def parameters (d : Decl) (named : String) : String × String :=
  let live := d.params.filter liveParam
  if packed d then
    ("a: Lf_Array<Lf_Any?>", String.join <| live.toList.zipIdx.map fun (p, i) =>
      line 3 s!"val {named}{p.x.idx}: {kotlinType p.ty} = {unbox p.ty s!"a[{i}]"}")
  else (joinArgs (live.map fun p => s!"{named}{p.x.idx}: {kotlinType p.ty}"), "")

private def renderBody (ctx : Ctx) (b : FnBody) (info : BodyInfo) (i : Nat) : Except String (String × String) := do
  let joins := info.joins.toList.mergeSort (·.1 ≤ ·.1)
  let blocks := #[(0, b)] ++ (joins.toArray.zipIdx.map fun ((_, _, body, _), k) => (k + 1, body))
  let params := ctx.self.params.filter liveParam
  let assigned (x : Nat) (ty : IRType) := s!"var x{x}: {kotlinType ty} = "
  let mut helpers := ""
  let mut out := ""
  if ctx.framed then
    let field (name : String) (ty : IRType) :=
      line 3 s!"@Lf_JvmField var {name}: {kotlinType ty} = {initial ty}"
    helpers := "\n" ++ line 2 s!"private class Frame{i} \{" ++
      field "result" (if ctx.core then .object else ctx.self.resultType)
    for (x, ty) in ctx.vars.toList.mergeSort (·.1 ≤ ·.1) do
      unless ty.isErased || ty.isVoid do helpers := helpers ++ field s!"x{x}" ty
    helpers := helpers ++ line 2 "}"
    out := line 3 s!"val r: Frame{i} = Frame{i}()"
    for p in params do out := out ++ line 3 s!"r.x{p.x.idx} = p{p.x.idx}"
  else
    if joins.isEmpty && !info.selfTail then return ((← (bodyCode ctx 3 b).run {}).1, "")
    if info.selfTail then
      for p in params do out := out ++ line 3 (assigned p.x.idx p.ty ++ s!"p{p.x.idx}")
    for (x, ty) in ctx.vars.toList.mergeSort (·.1 ≤ ·.1) do
      if ctx.hoisted.contains x && !ty.isErased && !ty.isVoid then
        out := out ++ line 3 (assigned x ty ++ initial ty)
  out := out ++ line 3 "var pc: Lf_Int = 0" ++ line 3 "loop@ while (true) {" ++ line 4 "when (pc) {"
  let mut st : Blocks := {next := blocks.size, pending := blocks.reverse}
  repeat
    let some (id, block) := st.pending.back? | break
    let (code, next) ← (bodyCode ctx (if ctx.framed then 3 else 6) block).run {st with pending := st.pending.pop}
    st := next
    if ctx.framed then
      helpers := helpers ++ "\n" ++ line 2 "@Lf_JvmStatic" ++
        line 2 s!"private fun s{i}_{id}(r: Frame{i}): Lf_Int \{" ++ code ++ line 2 "}"
      out := out ++ line 5 s!"{id} -> pc = s{i}_{id}(r)"
    else out := out ++ line 5 (toString id ++ " -> {") ++ code ++ line 5 "}"
  if ctx.framed then out := out ++ line 5 "-1 -> return r.result"
  return (out ++ line 5 "else -> throw Lf_AssertionError()" ++ line 4 "}" ++ line 3 "}", helpers)

private def function (name params result code : String) : String :=
  line 2 "@Lf_JvmStatic" ++ line 2 s!"fun {name}({params}): {result} \{" ++ code ++ line 2 "}"

/-- A function from boxed arguments, for a closure (every parameter) or a tail call (the live ones). -/
private def adapter (p : Plan) (d : Decl) (i : Nat) (tail : Bool) : String := Id.run do
  let ps := if tail then d.params.filter liveParam else d.params
  let mut args := #[]
  let mut release := ""
  for (param, j) in ps.zipIdx do
    if liveParam param then
      args := args.push (unbox param.ty s!"a[{j}]")
      if !tail && param.borrow && param.ty.isPossibleRef then
        release := release ++ line 3 s!"Lf_Rt.dec(a[{j}])"
  let core := p.cores.contains d.name && release.isEmpty
  let callee := if core then s!"k{i}" else if packed d then s!"p{i}" else s!"f{i}"
  let call := if tail && packed d then s!"{callee}(a)" else callOf d callee args
  let result := if core then call else box d.resultType call
  let code := if release.isEmpty then line 3 s!"return {result}"
    else line 3 s!"val value: Lf_Any? = {result}" ++ release ++ line 3 "return value"
  return "\n" ++ function (if tail then s!"t{i}" else s!"a{i}") "a: Lf_Array<Lf_Any?>" "Lf_Any?" code

private def externCode (env : Environment) (exports : Std.HashMap String Name) (plan : Plan) (d : Decl) :
    Except String String := do
  let some symbol := externSymbol env d.name | throw "extern without a C symbol"
  let args := (d.params.filter liveParam).map fun p => s!"x{p.x.idx}"
  if let some bridge := plan.host[d.name]? then return line 3 s!"return {bridge}({joinArgs args})"
  if symbol.startsWith "kotlin:" then throw s!"no verified Kotlin function for {symbol}"
  let mut call := s!"Lf_Rt.{symbol}({joinArgs args})"
  let mut acquire := ""
  let mut release := ""
  if let some target := exports[symbol]? then
    let ps := d.params.filter liveParam
    let qs := plan.decls[target]!.params.filter liveParam
    unless ps.size == qs.size do throw s!"incompatible arity for {symbol}"
    for (p, q) in ps.zip qs do
      if p.ty.isPossibleRef && p.borrow != q.borrow then
        if p.borrow then acquire := acquire ++ line 3 s!"Lf_Rt.inc(x{p.x.idx})"
        else release := release ++ line 3 s!"Lf_Rt.dec(x{p.x.idx})"
    call := plan.call target args
  if d.resultType.isVoid || d.resultType.isErased then
    return acquire ++ line 3 call ++ release ++ line 3 "return Lf_Rt.box(0L)"
  if release.isEmpty then return acquire ++ line 3 s!"return {call}"
  return acquire ++ line 3 s!"val value: {kotlinType d.resultType} = {call}" ++ release ++ line 3 "return value"

/-- The body of the function `i`, the declarations that it needs, and the prefix of its Kotlin parameters: a loop and
    a frame assign the variables of the parameters, so the parameters have other names. -/
private def renderFunction (plan : Plan) (d : Decl) (b : FnBody) (info : BodyInfo) (i : Nat) :
    Except String (String × String × String) := do
  let ps := d.params
  let vars := ps.foldl (fun m p => m.insert p.x.idx p.ty) info.vars
  let blocks := info.joins.fold (fun bs _ (_, body, _) => bs.push body) #[b]
  let shared := blocks.foldl (init := info.joins.fold (init := {}) fun s _ (ps, _, _) =>
      ps.foldl (·.insert ·.x.idx) s) fun s body =>
    let u := usage body {}
    u.used.fold (fun s x => if u.defined.contains x then s else s.insert x) s
  let hoisted := ps.foldl (·.erase ·.x.idx) shared
  let joins := (info.joins.toList.mergeSort (·.1 ≤ ·.1)).zipIdx.foldl (init := {})
    fun m ((j, ps, _, _), k) => m.insert j (ps, k + 1)
  let ctx : Ctx := {plan with
    self := d, vars, joins, hoisted, framed := vars.size > 500 || nesting b > 40 }
  let named framed := if framed || info.selfTail then "p" else "x"
  let (code, helpers) ← renderBody ctx b info i
  if ctx.framed || codeSize code ≤ 36000 then return (code, helpers, named ctx.framed)
  let (code, helpers) ← renderBody {ctx with framed := true} b info i
  return (code, helpers, named true)

/-- The members that compute a constant at its first use. A failed computation leaves it unset, so that the next use
    fails in the same way. An object is never null, and `Lf_Rt.persistent` makes it safe to share between threads. -/
private def constant (i : Nat) (ty : IRType) (code : String) : String :=
  let type := kotlinType ty
  let (state, unset, set) := if ty.isScalar then
      (line 2 s!"private var v{i}: {type} = {initial ty}" ++
        line 2 s!"@Lf_Volatile private var r{i}: Lf_Boolean = false",
        s!"!r{i}", line 5 s!"v{i} = i{i}()" ++ line 5 s!"r{i} = true")
    else (line 2 s!"@Lf_Volatile private var v{i}: {type} = null",
      s!"v{i} == null", line 5 s!"v{i} = Lf_Rt.persistent(i{i}())")
  state ++ "\n" ++ function s!"c{i}" "" type (
    line 3 s!"if ({unset}) Lf_synchronized(ConstLock) \{" ++ line 4 s!"if ({unset}) \{" ++ set ++ line 4 "}" ++
      line 3 "}" ++ line 3 s!"return v{i}") ++ "\n" ++ function s!"i{i}" "" type code

/-- The members for a declaration, in an object of constants or of functions. -/
private def emitDecl (env : Environment) (exports : Std.HashMap String Name) (plan : Plan) (d : Decl) :
    Except String String := do
  if let .fdecl n #[] ty b _ := d then
    let i := plan.constants[n]!
    let info := analyzeBody b n skipDel
    let (code, helpers, _) ← renderFunction plan d b info i
    return constant i ty code ++ helpers
  let i := plan.index[d.name]!
  let ty := kotlinType d.resultType
  let name := if packed d then s!"p{i}" else s!"f{i}"
  let mut out := ""
  match d with
  | .extern .. =>
    let (params, unpack) := parameters d "x"
    out := function name params ty (unpack ++ (← externCode env exports plan d))
  | .fdecl n ps _ b _ =>
    let info := analyzeBody b n skipDel
    let (code, helpers, named) ← renderFunction plan d b info i
    let (params, unpack) := parameters d named
    let code := unpack ++ code
    if plan.cores.contains n then
      let live := ps.filter liveParam
      let args := if packed d then "a" else joinArgs (live.map fun p => s!"x{p.x.idx}")
      let outer := if packed d then params else (parameters d "x").1
      out := function name outer ty (line 3 s!"return {unbox d.resultType s!"Lf_Rt.trampoline(k{i}({args}))"}") ++
        "\n" ++ function s!"k{i}" params "Lf_Any?" code ++ helpers
    else out := function name params ty code ++ helpers
  if packed d && slots d ≤ 254 then
    let live := d.params.filter liveParam
    let params := joinArgs (live.map fun p => s!"x{p.x.idx}: {kotlinType p.ty}")
    out := out ++ "\n" ++ function s!"f{i}" params ty
      (line 3 s!"return {callOf d name (live.map fun p => s!"x{p.x.idx}")}")
  if plan.targets.contains d.name then out := out ++ adapter plan d i true
  if plan.closures.contains d.name then out := out ++ adapter plan d i false
  return out

/-- Diagnostics about dead stores that the lowering of the control flow leaves, besides those of the file. -/
private def objectHeader (name : String) : String :=
  "\n" ++ line 1 ("@Lf_Suppress(\"ASSIGNED_VALUE_IS_NEVER_READ\", \"UNUSED_VALUE\", " ++
    "\"VARIABLE_INITIALIZER_IS_REDUNDANT\", \"VARIABLE_NEVER_READ\")") ++ line 1 s!"private object {name} \{"

/-- Private objects of at most 200 members each. -/
private def objects (owner : Nat → String) (members : Array String) : String := Id.run do
  let mut out := ""
  for (text, i) in members.zipIdx do
    out := out ++ (if i % 200 == 0 then objectHeader (owner i) else "\n") ++ text
    if i % 200 == 199 || i + 1 == members.size then out := out ++ line 1 "}"
  return out

/-- A call of the Kotlin function `host` that replaces `spec`. The facade defines `ident` with the IR types. -/
structure Bridge where
  spec : Name
  ident : String
  host : String

structure Output where
  /-- The private objects that hold the IR functions, indented as members of the facade. -/
  code : String
  functions : Array (Name × String)
  externs : Array String
  /-- The qualified name of the function of a declaration, inside the facade. -/
  method : Name → String
  /-- Whether `method` takes its boxed arguments in one array, because the JVM has too few argument slots. -/
  packed : Name → Bool
  bridges : Array Bridge
  /-- The function that runs the Lean definition when `method` reaches a replacement. -/
  original : Name → Option String

/-- The IR code of `roots`. The Kotlin functions of `replacements` run instead of their keys, and every declaration
    that reaches one keeps a copy without replacements. -/
def generateWith (env : Environment) (roots : Array Name) (runtimeExterns : Array String)
    (replacements : Std.HashMap Name Name) : Except String Output := do
  let exports := exportedFns env
  let base ← collect env exports roots
  let mut subst : Std.HashMap Name Name := {}
  let mut bridges := #[]
  let mut host : Std.HashMap Name String := {}
  let mut extra : Array Decl := #[]
  for d in base do
    let some target := replacements[d.name]? | continue
    let some (.extern _ _ _ data) := findEnvDecl env target | throw s!"no Kotlin extern for {d.name}"
    let some symbol := Leanfran.Csimp.target? env "kotlin" target | throw s!"invalid Kotlin extern {target}"
    let ident := s!"_host{bridges.size}"
    bridges := bridges.push {spec := d.name, ident, host := (symbol.drop 7).toString}
    host := host.insert target ident
    subst := subst.insert d.name target
    -- Keep the ownership convention of the callers, not the default convention of the extern.
    extra := extra.push (.extern target d.params d.resultType data)
  let reached := Leanfran.Csimp.reaches base subst
  let copies := Leanfran.Csimp.specDecls base reached
  let decls := (base.map (Leanfran.Csimp.substDecl subst) ++ extra ++ copies).qsort (Name.lt ·.name ·.name)
  let externs := (← externsOf (·.startsWith "kotlin:") env exports decls).qsort (· < ·)
  let missing := externs.filter (!runtimeExterns.contains ·)
  unless missing.isEmpty do throw s!"externs not in the runtime: {joinArgs missing}"
  let mut edges : Std.HashMap Name TailEdges := {}
  let mut closures : Std.HashSet Name := {}
  let mut index : Std.HashMap Name Nat := {}
  let mut declMap : Std.HashMap Name Decl := {}
  let mut constants : Std.HashMap Name Nat := {}
  for d in decls do
    declMap := declMap.insert d.name d
    if d matches .fdecl _ #[] .. then constants := constants.insert d.name constants.size
    else index := index.insert d.name index.size
    if let .fdecl n ps t b _ := d then
      let calls := tailEdges tailReturns b {}
      for target in calls.closures do closures := closures.insert target
      unless ps.isEmpty || t.isVoid || t.isErased do edges := edges.insert n calls
  let (targets, cores) := tailPlan edges false
  let plan : Plan := {index, decls := declMap, constants, targets, cores, closures, host}
  let mut functions := #[]
  let mut holders := #[]
  for d in decls do
    let members ← (emitDecl env exports plan d).mapError (s!"{d.name}: {·}")
    if constants.contains d.name then holders := holders.push members else functions := functions.push members
  let lock := if holders.isEmpty then "" else
    -- One reentrant lock, because the constants of two holders can use each other.
    "\n" ++ line 1 "private object ConstLock"
  let slotsOf := fun n => (declMap[n]?.map slots).getD 0
  return {
    code := objects owner functions ++ objects constOwner holders ++ lock
    functions := decls.filterMap fun
      | .fdecl n .. => some (n, plan.method n)
      | _ => none
    externs, bridges
    method := fun n => plan.method (subst.getD n n)
    packed := fun n => slotsOf n > 254
    original := fun n => if reached.contains n then some (plan.method (Leanfran.Csimp.specName n)) else none }

/-- The IR code of `roots` without replacements. -/
def generate (env : Environment) (roots : Array Name) (runtimeExterns : Array String) : Except String Output :=
  generateWith env roots runtimeExterns {}

end Emit

end LeanKotlin
