import Lean
import Leanfran.Csimp
import Leanfran.IR.Analysis
import Leanfran.Header
import Leanfran.Names

/-! Lean IR to Dart. The private class `_Ir` has a static method for each function and a static field for each
    constant. The public functions and the invariants of the types call them. -/

open Lean Lean.IR
open Leanfran.IRAnalysis

namespace LeanDart

/-- The Dart types of IR values. The runtime passes every other IR type as `Object?`. -/
inductive DartType where
  | int | double | object
  deriving BEq, Repr, Inhabited

/-- A function of the runtime, with the types of the parameters that are neither erased nor void. -/
structure RuntimeExtern where
  symbol : String
  params : Array DartType
  result : DartType

def dartType : IRType → DartType
  | .uint8 | .uint16 | .uint32 | .uint64 | .usize => .int
  | .float | .float32 => .double
  | _ => .object

/-- The Dart function of a `@[csimp]` lemma is not the implementation of `c`. `Emit.generate` replaces its calls. -/
def leanTarget (env : Environment) (c : Name) : Name :=
  let target := Leanfran.csimpTarget env c
  if (Leanfran.Csimp.target? env "dart" target).isSome then c else target

def liveParam (p : Param) : Bool := !(p.ty.isErased || p.ty.isVoid)

namespace Emit

def joinArgs (xs : Array String) : String := ", ".intercalate xs.toList

def line (level : Nat) (s : String) : String :=
  String.ofList (List.replicate (2 * level) ' ') ++ s ++ "\n"

private def hex (n : Nat) : String := String.ofList (Nat.toDigits 16 n)

/-- The first line of a generated file has ASCII characters only. -/
private def asciiName (n : Name) : String :=
  String.join <| n.toString.toList.map fun c =>
    if c.toNat < 32 || c.toNat ≥ 127 then s!"u\{{hex c.toNat}}" else c.toString

/-- A literal that keeps the source ASCII. -/
def quoteDart (s : String) : String :=
  let escape (c : Char) : String :=
    if c == '\'' || c == '\\' || c == '$' then "\\" ++ c.toString
    else if c.toNat < 32 || c.toNat ≥ 127 then s!"\\u\{{hex c.toNat}}"
    else c.toString
  "'" ++ String.join (s.toList.map escape) ++ "'"

def typeName : DartType → String
  | .int => "$c.int"
  | .double => "$c.double"
  | .object => "$c.Object?"

private def typeOf (ty : IRType) : String := typeName (dartType ty)

/-- The boxed form of a word or a float is the same Dart object, so only the static type changes. -/
def unbox (ty : IRType) (s : String) : String :=
  match dartType ty with
  | .object => s
  | t => s!"{s} as {typeName t}"

/-- An integer literal with the bits of `n`. Dart accepts the numbers from 2^63 to 2^64 in hexadecimal form only. -/
private def word (n : Nat) : String := if n < 2 ^ 63 then toString n else s!"0x{hex n}"

def literal (ty : IRType) : LitVal → String
  | .str s => s!"$rt.leanString({quoteDart s})"
  | .num n =>
    match ty with
    | .uint8 => word (n % 2 ^ 8)
    | .uint16 => word (n % 2 ^ 16)
    | .uint32 => word (n % 2 ^ 32)
    | .uint64 | .usize => word (n % 2 ^ 64)
    | .float =>
      if n < 2 ^ 53 then s!"{n}.0" else s!"$rt.lean_float_of_bits({word (Float.ofNat n).toBits.toNat})"
    | .float32 =>
      if n < 2 ^ 24 then s!"{n}.0" else s!"$rt.lean_float32_of_bits({word (Float32.ofNat n).toBits.toNat})"
    | _ => if n < 2 ^ 63 then toString n else s!"$rt.number('{n}')"

/-- The value of an erased argument, and of a variable before its first assignment. -/
private def zero (ty : IRType) : String := if dartType ty == .double then "0.0" else "0"

/-- The suffix of the runtime functions that access a scalar field. -/
private def fieldKind : IRType → Except String String
  | .uint8 => pure "Uint8"
  | .uint16 => pure "Uint16"
  | .uint32 => pure "Uint32"
  | .uint64 | .usize => pure "Uint64"
  | .float => pure "Float64"
  | .float32 => pure "Float32"
  | t => throw s!"unsupported type of a scalar field: {repr t}"

structure Plan where
  /-- The position of a declaration, which its Dart names contain. -/
  index : Std.HashMap Name Nat
  decls : Std.HashMap Name Decl
  /-- The symbols of the runtime functions that calls of an extern use without a method of their own. -/
  direct : Std.HashMap Name String
  /-- Functions that a tail call of another function reaches. -/
  targets : Std.HashSet Name
  /-- Functions that return their tail calls to a loop. -/
  cores : Std.HashSet Name
  closures : Std.HashSet Name
  /-- The members that call the Dart functions of the project, by the names of their externs. -/
  bridges : Std.HashMap Name String := {}

private def isConstant : Decl → Bool
  | .fdecl _ #[] .. => true
  | _ => false

/-- The member of `_Ir` that callers use: `c` for a constant, `f` for a function and `b` for a function of the project. -/
def Plan.member (p : Plan) (n : Name) : String :=
  p.bridges.getD n s!"{if isConstant p.decls[n]! then "c" else "f"}{p.index[n]!}"

def Plan.call (p : Plan) (c : Name) (args : Array String) : String :=
  if let some symbol := p.direct[c]? then s!"$rt.{symbol}({joinArgs args})"
  else if isConstant p.decls[c]! then s!"_Ir.{p.member c}"
  else s!"_Ir.{p.member c}({joinArgs args})"

private structure Ctx extends Plan where
  self : Decl
  vars : Std.HashMap Nat IRType
  /-- The parameters and the state of each join point. -/
  joins : Std.HashMap Nat (Array Param × Nat)
  /-- Variables that live across the states of the function. -/
  hoisted : Std.HashSet Nat

private def Ctx.core (ctx : Ctx) : Bool := ctx.cores.contains ctx.self.name

private def value (x : VarId) : String := s!"x{x.idx}"

private def Ctx.arg (ctx : Ctx) (a : Arg) (expected := IRType.object) : String := Id.run do
  let .var x := a | return zero expected
  let actual := ctx.vars.getD x.idx .object
  if actual.isErased || actual.isVoid then return zero expected
  return value x

private def Ctx.arguments (ctx : Ctx) (c : Name) (ys : Array Arg) : Array String :=
  ((ctx.decls[c]!.params.zip ys).filter (liveParam ·.1)).map fun (p, y) => ctx.arg y p.ty

private def Ctx.list (ctx : Ctx) (ys : Array Arg) : String := s!"[{joinArgs (ys.map (ctx.arg ·))}]"

private def Ctx.ctorArgs (ctx : Ctx) (info : CtorInfo) (ys : Array Arg) : String :=
  let scalars := 8 * info.usize + info.ssize
  s!"{info.cidx}, {ctx.list ys}" ++ if scalars == 0 then "" else s!", {scalars}"

private def Ctx.expression (ctx : Ctx) (ty : IRType) : IR.Expr → Except String String
  | .ctor info ys =>
    pure <| if ty.isScalar || info.isScalar then toString info.cidx else s!"$rt.LeanCtor({ctx.ctorArgs info ys})"
  | .reset n y => pure s!"$rt.reset({value y}, {n})"
  | .reuse y info _ ys => pure s!"$rt.reuse({value y}, {ctx.ctorArgs info ys})"
  | .proj i y => pure s!"$rt.proj({value y}, {i})"
  | .uproj i y => pure s!"$rt.getUint64({value y}, {8 * i})"
  | .sproj n offset y => return s!"$rt.get{← fieldKind ty}({value y}, {8 * n + offset})"
  | .fap c ys => pure (ctx.call c (ctx.arguments c ys))
  | .pap c ys => pure s!"$rt.LeanClosure(_Ir.a{ctx.index[c]!}, {ctx.decls[c]!.params.size}, {ctx.list ys})"
  | .ap f ys => pure s!"$rt.apply({value f}, {ctx.list ys})"
  | .box _ y => pure (value y)
  | .unbox y => pure (unbox ty (value y))
  | .lit v => pure (literal ty v)
  | .isShared y => pure s!"$rt.isShared({value y})"

private partial def skipDel : FnBody → FnBody
  | .del _ k => skipDel k
  | b => b

private def tailReturns (t : IRType) (x : VarId) (k : FnBody) : Bool :=
  !t.isVoid && !t.isErased && skipDel k == .ret (.var x)

/-- Continues at the state `pc` with the arguments `ys`. A permutation of the parameters needs temporary variables. -/
private def Ctx.jump (ctx : Ctx) (level pc : Nat) (ps : Array Param) (ys : Array Arg) : String := Id.run do
  let mut out := ""
  let moved := (ps.zip ys).filter fun (p, y) => liveParam p && y != .var p.x
  if let #[(p, y)] := moved then
    out := line level s!"{value p.x} = {ctx.arg y p.ty};"
  else
    for (p, y) in moved do
      out := out ++ line level s!"final {typeOf p.ty} t{p.x.idx} = {ctx.arg y p.ty};"
    for (p, _) in moved do
      out := out ++ line level s!"{value p.x} = t{p.x.idx};"
  return out ++ line level s!"pc = {pc};" ++ line level "continue loop;"

/-- The statements of `body`. Every path ends with `return`, `continue` or `throw`. -/
private partial def bodyCode (ctx : Ctx) (level : Nat) (body : FnBody) : Except String String := do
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
            return out ++ emit s!"return $rt.TailCall(_Ir.t{ctx.index[c]!}, [{joinArgs (ctx.arguments c ys)}]);"
        | .ap f ys => return out ++ emit s!"return $rt.tailApply({value f}, {ctx.list ys});"
        | _ => pure ()
      let rhs ← ctx.expression ty e
      if ty.isVoid || ty.isErased then
        if e matches .fap .. | .ap .. then out := out ++ emit s!"{rhs};"
      else if ctx.hoisted.contains x.idx then out := out ++ emit s!"{value x} = {rhs};"
      else out := out ++ emit s!"final {typeOf ty} {value x} = {rhs};"
      b := k
    | .jdecl _ _ _ k | .del _ k => b := k
    | .set x i y k =>
      out := out ++ emit s!"$rt.setField({value x}, {i}, {ctx.arg y});"
      b := k
    | .uset x i y k =>
      out := out ++ emit s!"$rt.setUint64({value x}, {8 * i}, {value y});"
      b := k
    | .sset x n offset y ty k =>
      out := out ++ emit s!"$rt.set{← fieldKind ty}({value x}, {8 * n + offset}, {value y});"
      b := k
    | .setTag x tag k =>
      out := out ++ emit s!"$rt.setTag({value x}, {tag});"
      b := k
    | .inc x n _ persistent k =>
      unless persistent do out := out ++ emit s!"$rt.inc({value x}{if n == 1 then "" else s!", {n}"});"
      b := k
    | .dec x n _ persistent k =>
      unless persistent do out := out ++ emit s!"$rt.dec({value x}{if n == 1 then "" else s!", {n}"});"
      b := k
    | .case _ x t alts =>
      let scrutinee := if dartType (ctx.vars.getD x.idx t) == .int then value x else s!"$rt.tag({ctx.arg (.var x)})"
      out := out ++ emit s!"switch ({scrutinee}) \{"
      let mut total := false
      for alt in alts do
        unless total do
          let label := match alt with
            | .ctor info _ => s!"case {info.cidx}:"
            | .default _ => "default:"
          total := alt matches .default _
          out := out ++ line (level + 1) label ++ (← bodyCode ctx (level + 2) alt.body)
      unless total do out := out ++ line (level + 1) "default:" ++ line (level + 2) "throw $rt.unreachable();"
      return out ++ emit "}"
    | .ret a => return out ++ emit s!"return {ctx.arg a ctx.self.resultType};"
    | .jmp j ys =>
      let some (ps, pc) := ctx.joins[j.idx]? | throw s!"unknown join point {j.idx}"
      return out ++ ctx.jump level pc ps ys
    | .unreachable => return out ++ emit "throw $rt.unreachable();"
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

/-- A function with a loop or a join point is a state machine. State 0 is the start, and each join point has one more. -/
private def functionCode (plan : Plan) (d : Decl) (b : FnBody) : Except String String := do
  let info := analyzeBody b d.name skipDel
  let vars := d.params.foldl (fun m p => m.insert p.x.idx p.ty) info.vars
  let joins := (info.joins.toList.mergeSort (·.1 ≤ ·.1)).toArray
  -- The parameters of a join point, and the variables that a block uses and another one defines.
  let assigned := joins.foldl (init := {}) fun (s : Std.HashSet Nat) (_, ps, _, _) => ps.foldl (·.insert ·.x.idx) s
  let assigned := (#[b] ++ joins.map (·.2.2.1)).foldl (init := assigned) fun s body =>
    let u := usage body {}
    u.used.fold (fun s x => if u.defined.contains x then s else s.insert x) s
  let hoisted := d.params.foldl (·.erase ·.x.idx) assigned
  let states := joins.zipIdx.foldl (init := {}) fun (m : Std.HashMap ..) ((j, ps, _, _), k) => m.insert j (ps, k + 1)
  let ctx : Ctx := {plan with self := d, vars, joins := states, hoisted}
  if joins.isEmpty && !info.selfTail then return ← bodyCode ctx 2 b
  let mut out := ""
  for (x, ty) in vars.toList.mergeSort (·.1 ≤ ·.1) do
    if hoisted.contains x && !ty.isErased && !ty.isVoid then
      out := out ++ line 2 s!"{typeOf ty} x{x} = {zero ty};"
  out := out ++ line 2 "$c.int pc = 0;" ++ line 2 "loop:" ++ line 2 "while (true) {" ++ line 3 "switch (pc) {"
  out := out ++ line 4 "case 0:" ++ (← bodyCode ctx 5 b)
  for ((_, _, body, _), k) in joins.zipIdx do
    out := out ++ line 4 s!"case {k + 1}:" ++ (← bodyCode ctx 5 body)
  return out ++ line 4 "default:" ++ line 5 "throw $rt.unreachable();" ++ line 3 "}" ++ line 2 "}"

/-- The identifiers and the numbers of generated code outside of its string literals. -/
def words (code : String) : Array String := Id.run do
  let mut out := #[]
  let mut word := ""
  let mut quoted := false
  let mut escaped := false
  for c in code.toList do
    if quoted then
      if escaped then escaped := false
      else if c == '\\' then escaped := true
      else if c == '\'' then quoted := false
    else if c.isAlphanum || c == '_' || c == '$' then word := word.push c
    else
      unless word.isEmpty do
        out := out.push word
        word := ""
      quoted := c == '\''
  return if word.isEmpty then out else out.push word

/-- Whether the generated code has the name for a local variable. -/
private def localName (name : String) : Bool :=
  (name.startsWith "x" || name.startsWith "t") && (name.drop 1).isNat

/-- An assignment to a local variable of the generated code. -/
private structure Assignment where
  name : String
  /-- Whether the statement declares the variable. -/
  declares : Bool
  value : String

private def assignment? (statement : String) : Option Assignment := do
  let head :: rest@(_ :: _) := statement.splitOn " = " | none
  let (name, declares) ← match head.splitOn " " with
    | [name] => some (name, false)
    | [type, name] => if type.startsWith "$c." then some (name, true) else none
    | ["final", _, name] => some (name, true)
    | _ => none
  guard (localName name)
  return {name, declares, value := " = ".intercalate rest}

/-- Whether the expression only reads values. -/
private def pureValue (value : String) : Bool :=
  if value.contains '(' then
    ["proj", "getUint8", "getUint16", "getUint32", "getUint64", "getFloat32", "getFloat64", "isShared", "LeanCtor",
      "LeanClosure", "leanString", "number"].any fun f => value.startsWith s!"$rt.{f}("
  else !value.startsWith "_Ir."

/-- The code without the variables that no statement reads, which Lean's IR can have. Their values stay if they have an
    effect. -/
private def dropUnused (code : String) : String := Id.run do
  let mut lines := ((code.splitOn "\n").map fun s => (s, assignment? s.trimAscii.toString)).toArray
  let mut changed := true
  while changed do
    changed := false
    let mut read : Std.HashSet String := {}
    for (text, assignment?) in lines do
      for word in words ((assignment?.map (·.value)).getD text) do read := read.insert word
    let declared := lines.foldl (init := ({} : Std.HashSet String)) fun s (_, a?) =>
      match a? with
      | some a => if a.declares then s.insert a.name else s
      | none => s
    let mut kept := #[]
    for (text, a?) in lines do
      match a? with
      | some a =>
        if declared.contains a.name && !read.contains a.name then
          changed := true
          unless pureValue a.value do
            kept := kept.push ((text.takeWhile (· == ' ')).toString ++ a.value, none)
        else kept := kept.push (text, a?)
      | none => kept := kept.push (text, a?)
    lines := kept
  return "\n".intercalate (lines.map (·.1)).toList

/-- The code without the casts of a variable that an earlier cast in the same or an enclosing block promotes. An
    assignment ends the promotion, and so does a loop with one. A literal has no `$` without a backslash, so the text of a
    cast is one. -/
private def dropCasts (code : String) : String := Id.run do
  let lines := code.splitOn "\n"
  let assigned := lines.foldl (init := ({} : Std.HashSet String)) fun s text =>
    match assignment? text.trimAscii.toString with
    | some a => if a.declares then s else s.insert a.name
    | none => s
  -- The indentation, the variable and the type of each cast.
  let mut promoted : List (Nat × String × String) := []
  let mut out := #[]
  for text in lines do
    let indent := (text.takeWhile (· == ' ')).toString.length
    unless text.length == indent do promoted := promoted.filter (·.1 ≤ indent)
    let isLoop := text.trimAscii.toString.startsWith "while "
    let target? := (assignment? text.trimAscii.toString).map (·.name)
    promoted := promoted.filter fun (_, name, _) =>
      !(isLoop && assigned.contains name) && some name != target?
    match text.splitOn " as $c." with
    | [] => pure ()
    | first :: rest =>
      let mut result := first
      for part in rest do
        let name := ((words result).back?).getD ""
        let type := (part.takeWhile Char.isAlphanum).toString
        if localName name && result.endsWith name then
          if promoted.any (·.2 == (name, type)) then
            result := result ++ (part.drop type.length).toString
            continue
          unless some name == target? do promoted := (indent, name, type) :: promoted
        result := result ++ " as $c." ++ part
      out := out.push result
  return "\n".intercalate out.toList

private def method (result name params code : String) : String :=
  line 1 s!"static {result} {name}({params}) \{" ++ code ++ line 1 "}"

private def parameters (d : Decl) : String :=
  joinArgs ((d.params.filter liveParam).map fun p => s!"{typeOf p.ty} {value p.x}")

private def names (d : Decl) : Array String := (d.params.filter liveParam).map (value ·.x)

/-- A function from a list, for a closure (every parameter) or a tail call (the live ones). -/
private def adapter (p : Plan) (d : Decl) (tail : Bool) : String := Id.run do
  let i := p.index[d.name]!
  let mut args := #[]
  let mut release := ""
  for (param, j) in (if tail then d.params.filter liveParam else d.params).zipIdx do
    if liveParam param then
      args := args.push (unbox param.ty s!"a[{j}]")
      -- A closure owns its arguments, and the function borrows this one.
      if !tail && param.borrow && param.ty.isPossibleRef then release := release ++ line 2 s!"$rt.dec(a[{j}]);"
  let core := p.cores.contains d.name && release.isEmpty
  let call := if core then s!"_Ir.k{i}({joinArgs args})" else p.call d.name args
  let code := if release.isEmpty then line 2 s!"return {call};"
    else line 2 s!"final $c.Object? value = {call};" ++ release ++ line 2 "return value;"
  return method "$c.Object?" (if tail then s!"t{i}" else s!"a{i}") "$c.List<$c.Object?> a" code

/-- An extern that Lean code implements. The implementation can have another convention for the ownership. -/
private def exportedCode (plan : Plan) (d : Decl) (target : Name) : Except String String := do
  let ps := d.params.filter liveParam
  let qs := plan.decls[target]!.params.filter liveParam
  unless ps.map (dartType ·.ty) == qs.map (dartType ·.ty) do throw s!"incompatible types of {d.name} and {target}"
  let mut acquire := ""
  let mut release := ""
  for (p, q) in ps.zip qs do
    if p.ty.isPossibleRef && p.borrow != q.borrow then
      if p.borrow then acquire := acquire ++ line 2 s!"$rt.inc({value p.x});"
      else release := release ++ line 2 s!"$rt.dec({value p.x});"
  let call := plan.call target (names d)
  if release.isEmpty then return acquire ++ line 2 s!"return {call};"
  return acquire ++ line 2 s!"final {typeOf d.resultType} value = {call};" ++ release ++ line 2 "return value;"

/-- The members of `_Ir` for a declaration. -/
private def emitDecl (env : Environment) (exports : Std.HashMap String Name) (plan : Plan) (d : Decl) :
    Except String (Array (String × String)) := do
  let i := plan.index[d.name]!
  let result := typeOf d.resultType
  let mut out := #[]
  match d with
  | .extern .. =>
    if let some target := (externSymbol env d.name).bind (exports[·]?) then
      out := out.push (s!"f{i}", method result s!"f{i}" (parameters d) (← exportedCode plan d target))
  | .fdecl _ ps ty b _ =>
    let code := dropCasts (dropUnused (← functionCode plan d b))
    if ps.isEmpty then
      -- Dart computes a static field at its first use. An exception leaves it unset, so the next use computes it again.
      let init := if dartType ty == .object then s!"$rt.persistent(_Ir.i{i}())" else s!"_Ir.i{i}()"
      out := #[(s!"c{i}", line 1 s!"static final {result} c{i} = {init};"), (s!"i{i}", method result s!"i{i}" "" code)]
    else if plan.cores.contains d.name then
      let call := unbox ty s!"$rt.run(_Ir.k{i}({joinArgs (names d)}))"
      out := #[(s!"f{i}", method result s!"f{i}" (parameters d) (line 2 s!"return {call};")),
        (s!"k{i}", method "$c.Object?" s!"k{i}" (parameters d) code)]
    else out := #[(s!"f{i}", method result s!"f{i}" (parameters d) code)]
  if plan.targets.contains d.name then out := out.push (s!"t{i}", adapter plan d true)
  if plan.closures.contains d.name then out := out.push (s!"a{i}", adapter plan d false)
  return out

/-- A member of `_Ir` that calls the Dart function `host` in place of the definition `spec`. -/
structure Bridge where
  spec : Name
  ident : String
  /-- `<library>#<function>`. -/
  host : String

structure Output where
  /-- The names and the code of the members of `_Ir`. -/
  members : Array (String × String)
  /-- Each definition with its member. -/
  functions : Array (Name × String)
  externs : Array String
  plan : Plan
  /-- The replaced definitions and their externs. -/
  replaced : Std.HashMap Name Name
  bridges : Array Bridge
  /-- The declarations that reach a replaced definition. Each has a copy without replacements. -/
  reached : Std.HashSet Name

/-- The call of a definition, or of the function of the project that replaces it. -/
def Output.call (ir : Output) (c : Name) (args : Array String) : String :=
  ir.plan.call (ir.replaced.getD c c) args

/-- The call of the Lean definition, also when a function of the project replaces it. -/
def Output.callSpec (ir : Output) (c : Name) (args : Array String) : String :=
  ir.plan.call (if ir.reached.contains c then Leanfran.Csimp.specName c else c) args

/-- The IR code of `roots` and of the declarations that they reach. The functions of the project in `replacements` run
    in place of their keys. `librarySource` adds the code of their bridges. -/
def generate (env : Environment) (roots : Array Name) (runtimeExterns : Array RuntimeExtern)
    (replacements : Std.HashMap Name Name := {}) : Except String Output := do
  let exports := exportedFns env
  let base ← collect env exports roots
  let mut replaced : Std.HashMap Name Name := {}
  let mut bridges := #[]
  let mut hosts : Std.HashMap Name String := {}
  let mut extra := #[]
  for d in base.qsort (Name.lt ·.name ·.name) do
    let some target := replacements[d.name]? | continue
    let some symbol := Leanfran.Csimp.target? env "dart" target | throw s!"invalid Dart extern: {target}"
    let some (.extern _ _ _ data) := findEnvDecl env target | throw s!"no IR for the Dart extern {target}"
    unless d matches .fdecl .. do throw s!"{target} replaces {d.name}, which has no Lean body"
    let ident := s!"b{bridges.size}"
    bridges := bridges.push {spec := d.name, ident, host := (symbol.drop "dart:".length).toString}
    hosts := hosts.insert target ident
    replaced := replaced.insert d.name target
    -- The callers keep the ownership of the arguments that they have for the definition.
    extra := extra.push (.extern target d.params d.resultType data)
  let reached := Leanfran.Csimp.reaches base replaced
  let decls := (base.map (Leanfran.Csimp.substDecl replaced) ++ extra ++ Leanfran.Csimp.specDecls base reached).qsort
    (Name.lt ·.name ·.name)
  let externs := (← externsOf (·.startsWith "dart:") env exports decls).qsort (· < ·)
  let known := runtimeExterns.foldl (fun (s : Std.HashSet String) e => s.insert e.symbol) {}
  let missing := externs.filter (!known.contains ·)
  unless missing.isEmpty do throw s!"externs not in the runtime: {joinArgs missing}"
  let mut index : Std.HashMap Name Nat := {}
  let mut declMap : Std.HashMap Name Decl := {}
  let mut direct : Std.HashMap Name String := {}
  let mut closures : Std.HashSet Name := {}
  let mut edges : Std.HashMap Name TailEdges := {}
  for (d, i) in decls.zipIdx do
    index := index.insert d.name i
    declMap := declMap.insert d.name d
    match d with
    | .extern n .. =>
      if let some symbol := externSymbol env n then
        unless exports.contains symbol || hosts.contains n do direct := direct.insert n symbol
    | .fdecl n ps t b _ =>
      let calls := tailEdges tailReturns b {}
      closures := calls.closures.fold (·.insert ·) closures
      unless ps.isEmpty || t.isVoid || t.isErased do edges := edges.insert n calls
  let (targets, cores) := tailPlan edges false
  let plan : Plan := {index, decls := declMap, direct, targets, cores, closures, bridges := hosts}
  let mut members := #[]
  let mut functions := #[]
  for d in decls do
    let code ← (← pure (emitDecl env exports plan d)).mapError (s!"{d.name}: {·}")
    members := members ++ code
    unless code.isEmpty || hosts.contains d.name do functions := functions.push (d.name, plan.member d.name)
  return {members, functions, externs, plan, replaced, bridges, reached}

/-- A private class with the members that `source` reaches, directly or through other members. -/
def privateClass (name : String) (members : Array (String × String)) (source : String) : String := Id.run do
  let code := Std.HashMap.ofList members.toList
  let mut used : Std.HashSet String := {}
  let mut pending := #[source]
  while !pending.isEmpty do
    let text := pending.back!
    pending := pending.pop
    let mut previous := ""
    for word in words text do
      if previous == name && !used.contains word then
        if let some next := code[word]? then
          used := used.insert word
          pending := pending.push next
      previous := word
  if used.isEmpty then return ""
  let body := members.filter fun (member, _) => used.contains member
  return s!"\nabstract final class {name} \{\n{String.join (body.map (·.2)).toList}}\n"

/-- The imports whose prefixes `body` uses. Every import has a prefix, also the implicit one of `dart:core`, so that no
    name of Lean code can hide one that the generated code uses. -/
def imports (libraries : List (String × String)) (body : String) : String :=
  let used := (words body).foldl (fun (s : Std.HashSet String) w => if w.startsWith "$" then s.insert w else s) {}
  let lines := (libraries.filter (used.contains ·.2)).map fun (uri, as) => s!"import {quoteDart uri} as {as};\n"
  if lines.isEmpty then "" else String.join lines ++ "\n"

/-- A generated library with the lines that every one starts with. -/
def library (generator : String) (mod : Name) (body : String) : String :=
  let header : Leanfran.Header := {lang := "dart", generator, module? := asciiName mod}
  s!"// {header.text}\n" ++
  "// @dart=3.7\n" ++
  "// dart format off\n" ++
  "// ignore_for_file: type=lint, type=warning\n\n" ++ body

end Emit

end LeanDart
