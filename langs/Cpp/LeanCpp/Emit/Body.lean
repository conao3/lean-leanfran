import LeanCpp.Emit.Plan

/-! The statements of one function. -/

open Lean Lean.IR
open Leanfran.IRAnalysis

namespace LeanCpp.Emit

/-- How a function returns: with `return`, or through the state of the trampoline. -/
inductive Mode where
  | value
  | step
  deriving BEq

structure JoinInfo where
  params : Array Param
  body : FnBody
  /-- The reachable jumps. The body of a join with one jump replaces the jump. -/
  jumps : Nat

structure Ctx extends Plan where
  self : Decl
  mode : Mode
  vars : Std.HashMap Nat IRType
  joins : Std.HashMap Nat JoinInfo
  used : Std.HashSet Nat := {}
  /-- With a label, all variables are declared at the top, so that no `goto` skips one. -/
  labels : Bool

def Ctx.isUsed (ctx : Ctx) (x : VarId) : Bool := ctx.used.contains x.idx

def Ctx.liveVar (ctx : Ctx) (x : VarId) : Bool := liveType (ctx.vars.getD x.idx .object)

def var (x : VarId) : String := s!"x_{x.idx}"

def Ctx.arg (ctx : Ctx) : Arg → String
  | .var x => if ctx.liveVar x then var x else rt "lean_box(0)"
  | .erased => rt "lean_box(0)"

/-- The arguments of a call without those of erased parameters. -/
def Ctx.liveArgs (ctx : Ctx) (c : Name) (ys : Array Arg) : Array Arg :=
  ((ctx.decl c).params.zip ys).filterMap fun (p, y) => if liveParam p then some y else none

def Ctx.selfTail? (ctx : Ctx) (b : FnBody) : Option (Array Arg) := isSelfTailCall ctx.self.name b

/-- The next step for a call in tail position. -/
def Ctx.nextStep? (ctx : Ctx) (ty : IRType) (x : VarId) (e : IR.Expr) (k : FnBody) : Bool :=
  ctx.mode == .step && tailReturns ty x k && match e with
    | .fap c _ => (ctx.steps.getD ctx.self.name {}).contains (ctx.resolve c)
    | .ap .. => ctx.applies.contains ctx.self.name
    | _ => false

/-! ## Reachable joins -/

private partial def countJumps (known : Std.HashMap Nat (Array Param × FnBody × Nat)) (b : FnBody)
    (joins : Std.HashMap Nat JoinInfo) : Std.HashMap Nat JoinInfo :=
  match b with
  | .jmp j _ =>
    match joins[j.idx]? with
    | some i => joins.insert j.idx {i with jumps := i.jumps + 1}
    | none =>
      let (params, body, _) := known.getD j.idx (#[], .unreachable, 0)
      countJumps known body (joins.insert j.idx {params, body, jumps := 1})
  | .case _ _ _ alts => alts.foldl (fun acc a => countJumps known a.body acc) joins
  | .ret _ | .unreachable => joins
  | b => countJumps known b.body joins

/-! ## Used variables

A declaration that no reachable statement reads would be a warning. An unused result of a call is
discarded, and an unused value without effects is not computed. -/

private def Ctx.use (ctx : Ctx) (x : VarId) (used : Std.HashSet Nat) : Std.HashSet Nat :=
  if ctx.liveVar x then used.insert x.idx else used

private def Ctx.useArg (ctx : Ctx) (used : Std.HashSet Nat) : Arg → Std.HashSet Nat
  | .var x => ctx.use x used
  | .erased => used

private def Ctx.useArgs (ctx : Ctx) (ys : Array Arg) (used : Std.HashSet Nat) : Std.HashSet Nat :=
  ys.foldl ctx.useArg used

/-- An assignment to a parameter that is not read is left out. -/
private def Ctx.useMoves (ctx : Ctx) (ps : Array Param) (ys : Array Arg) (used : Std.HashSet Nat) :
    Std.HashSet Nat :=
  (ps.zip ys).foldl (fun s (p, y) => if used.contains p.x.idx then ctx.useArg s y else s) used

private def Ctx.useExpr (ctx : Ctx) (x : VarId) (ty : IRType) (e : IR.Expr) (used : Std.HashSet Nat) :
    Std.HashSet Nat :=
  let whenUsed (y : VarId) := if used.contains x.idx then ctx.use y used else used
  match e with
  | .proj _ y | .uproj _ y | .sproj _ _ y | .box _ y | .unbox y | .isShared y => whenUsed y
  | .lit _ => used
  | .ctor info ys => if ty.isScalar || info.isScalar then used else ctx.useArgs ys (used.insert x.idx)
  | .reset _ y => ctx.use y used
  | .reuse y _ _ ys => ctx.use y (ctx.useArgs ys (used.insert x.idx))
  | .fap c ys => ctx.useArgs (ctx.liveArgs c ys) used
  | .pap _ ys => ctx.useArgs ys (if ys.isEmpty then used else used.insert x.idx)
  | .ap f ys => ctx.use f (ctx.useArgs ys used)

private partial def Ctx.scan (ctx : Ctx) (b : FnBody) (used : Std.HashSet Nat) : Std.HashSet Nat :=
  if let some ys := ctx.selfTail? b then ctx.useMoves ctx.self.params ys used
  else match b with
  | .vdecl x ty e k => ctx.useExpr x ty e (if ctx.nextStep? ty x e k then used else ctx.scan k used)
  | .jdecl _ _ _ k => ctx.scan k used
  | .set x _ y k => ctx.use x (ctx.useArg (ctx.scan k used) y)
  | .uset x _ y k | .sset x _ _ y _ k => ctx.use x (ctx.use y (ctx.scan k used))
  | .setTag x _ k | .inc x _ _ _ k | .dec x _ _ _ k | .del x k => ctx.use x (ctx.scan k used)
  | .case _ x _ alts =>
    let used := alts.foldl (fun s a => ctx.scan a.body s) used
    if alts.any (fun a => !a.isDefault) && alts.size > 1 then ctx.use x used else used
  | .ret a => ctx.useArg used a
  | .jmp j ys => match ctx.joins[j.idx]? with
    | none => used
    | some i =>
      if i.jumps == 1 then ctx.useMoves i.params ys (ctx.scan i.body used)
      else ctx.useMoves i.params ys used
  | .unreachable => used

private partial def Ctx.withUsed (ctx : Ctx) (body : FnBody) : Ctx :=
  let used := ctx.joins.fold (fun s _ i => if i.jumps > 1 then ctx.scan i.body s else s) ctx.used
  let used := ctx.scan body used
  if used.size == ctx.used.size then ctx else {ctx with used}.withUsed body

def Ctx.make (plan : Plan) (self : Decl) (mode : Mode) (ps : Array Param) (body : FnBody) : Ctx :=
  let info := analyzeBody body self.name
  let vars := ps.foldl (fun m p => m.insert p.x.idx p.ty) info.vars
  let joins := countJumps info.joins body {}
  let labels := info.selfTail || joins.any fun _ i => i.jumps > 1
  ({plan with self, mode, vars, joins, labels} : Ctx).withUsed body

/-- The statements that the code of the function can run. -/
partial def Ctx.reachable (ctx : Ctx) (body : FnBody) : Array FnBody :=
  ctx.joins.fold (fun acc _ i => go i.body acc) (go body #[])
where
  go (b : FnBody) (acc : Array FnBody) : Array FnBody :=
    match b with
    | .case _ _ _ alts => alts.foldl (fun acc a => go a.body acc) (acc.push b)
    | .ret _ | .jmp .. | .unreachable => acc.push b
    | _ => go b.body (acc.push b)

/-- The generated functions that the code of the function names. -/
def Ctx.references (ctx : Ctx) (body : FnBody) : Array String :=
  (ctx.reachable body).filterMap fun
    | b@(.vdecl x ty e k) =>
      if (ctx.selfTail? b).isSome then none
      else match e with
      | .fap c _ => some (if ctx.nextStep? ty x e k then s!"core{ctx.number c}" else ctx.callee c)
      | .pap c _ => if ctx.isUsed x then some (ctx.entry c) else none
      | _ => none
    | _ => none

/-! ## Statements -/

def line (level : Nat) (s : String) : String :=
  "".pushn ' ' (4 * level) ++ s ++ "\n"

/-- The statement that gives `x` its value. -/
def Ctx.bind (ctx : Ctx) (level : Nat) (x : VarId) (ty : IRType) (value : String) : Except String String := do
  if ctx.labels then return line level s!"{var x} = {value};"
  return line level s!"const {← typeName ty} {var x} = {value};"

private def Ctx.setFields (ctx : Ctx) (level : Nat) (setter : String) (x : VarId) (ys : Array Arg) : String :=
  String.join (ys.zipIdx.map fun (y, i) => line level s!"{rt setter}({var x}, {i}, {ctx.arg y});").toList

private def boxed (ty : IRType) (y : String) : Except String String :=
  match ty with
  | .uint8 | .uint16 => pure (rt s!"lean_box({y})")
  | .uint32 => pure (rt s!"lean_box_uint32({y})")
  | .uint64 => pure (rt s!"lean_box_uint64({y})")
  | .usize => pure (rt s!"lean_box_usize({y})")
  | .float => pure (rt s!"lean_box_float({y})")
  | .float32 => pure (rt s!"lean_box_float32({y})")
  | .struct .. | .union .. => throw "struct and union values are not supported"
  | _ => pure y

private def unboxed (ty : IRType) (y : String) : Except String String :=
  match ty with
  | .uint8 | .uint16 => return s!"static_cast<{← typeName ty}>({rt "lean_unbox"}({y}))"
  | .uint32 => pure (rt s!"lean_unbox_uint32({y})")
  | .uint64 => pure (rt s!"lean_unbox_uint64({y})")
  | .usize => pure (rt s!"lean_unbox_usize({y})")
  | .float => pure (rt s!"lean_unbox_float({y})")
  | .float32 => pure (rt s!"lean_unbox_float32({y})")
  | .struct .. | .union .. => throw "struct and union values are not supported"
  | _ => pure y

private def scalarSize (info : CtorInfo) : Nat := 8 * info.usize + info.ssize

def Ctx.expression (ctx : Ctx) (ty : IRType) : IR.Expr → Except String String
  | .ctor info _ =>
    if ty.isScalar then literal ty (.num info.cidx)
    else if info.isScalar then pure (rt s!"lean_box({info.cidx}U)")
    else pure (rt s!"lean_alloc_ctor({info.cidx}, {info.size}, {scalarSize info})")
  | .reset n y => pure (rt s!"reset({var y}, {n})")
  | .reuse y info _ _ => pure (rt s!"reuse({var y}, {info.cidx}, {info.size}, {scalarSize info})")
  | .proj i y => pure (rt s!"lean_ctor_get({var y}, {i})")
  | .uproj i y => return rt s!"ctor_scalar<{← typeName .usize}>({var y}, {8 * i})"
  | .sproj n off y => return rt s!"ctor_scalar<{← typeName ty}>({var y}, {8 * n + off})"
  | .fap c ys => pure s!"{ctx.callee c}({joinArgs ((ctx.liveArgs c ys).map ctx.arg)})"
  | .pap c ys => pure (rt s!"alloc_closure({ctx.entry c}, {(ctx.decl c).params.size}, {ys.size})")
  | .ap f ys => pure (rt ("apply(" ++ var f ++ ", {" ++ joinArgs (ys.map ctx.arg) ++ "})"))
  | .box src y => boxed src (var y)
  | .unbox y => unboxed ty (var y)
  | .lit v => literal ty v
  | .isShared y => return s!"static_cast<{← typeName ty}>(!{rt "lean_is_exclusive"}({var y}))"

private def hasEffect : IR.Expr → Bool
  | .fap .. | .ap .. | .reset .. => true
  | _ => false

def Ctx.declaration (ctx : Ctx) (level : Nat) (x : VarId) (ty : IRType) (e : IR.Expr) : Except String String := do
  if !liveType ty || !ctx.isUsed x then
    if !hasEffect e then return ""
    return line level s!"static_cast<void>({← ctx.expression ty e});"
  let start ← ctx.bind level x ty (← ctx.expression ty e)
  match e with
  | .ctor info ys | .reuse _ info _ ys =>
    return if ty.isScalar || info.isScalar then start else start ++ ctx.setFields level "lean_ctor_set" x ys
  | .pap _ ys => return start ++ ctx.setFields level "lean_closure_set" x ys
  | _ => return start

/-- Parallel assignment of the arguments of a jump. An argument that an earlier assignment changes
    is copied first. -/
def Ctx.moves (ctx : Ctx) (level : Nat) (ps : Array Param) (ys : Array Arg) : Except String String := do
  let moved := (ps.zip ys).filter fun (p, y) => liveParam p && ctx.isUsed p.x && y != .var p.x
  if !ctx.labels then
    return String.join (← moved.mapM fun (p, y) => ctx.bind level p.x p.ty (ctx.arg y)).toList
  let mut copies := #[]
  let mut assignments := #[]
  for ((p, y), i) in moved.zipIdx do
    let mut value := ctx.arg y
    if (moved.extract 0 i).any fun (q, _) => y == .var q.x then
      copies := copies.push s!"const {← typeName p.ty} next_{i} = {value};"
      value := s!"next_{i}"
    assignments := assignments.push s!"{var p.x} = {value};"
  let lines (level : Nat) (xs : Array String) := String.join (xs.map (line level)).toList
  if copies.isEmpty then return lines level assignments
  return line level "{" ++ lines (level + 1) (copies ++ assignments) ++ line level "}"

def Ctx.returns (ctx : Ctx) (level : Nat) (value : String) : String :=
  match ctx.mode with
  | .value => line level s!"return {value};"
  | .step => line level (rt s!"finish(call, {value});") ++ line level "return;"

partial def Ctx.code (ctx : Ctx) (level : Nat) (body : FnBody) : Except String String := do
  let mut b := body
  let mut out := ""
  let emit := line level
  repeat
    if let some ys := ctx.selfTail? b then
      return out ++ (← ctx.moves level ctx.self.params ys) ++ emit "goto start;"
    match b with
    | .vdecl x ty e k =>
      if ctx.nextStep? ty x e k then
        match e with
        | .fap c ys =>
          let args := (ctx.liveArgs c ys).map ctx.arg
          return out ++ emit (rt s!"jump({joinArgs (#["call", s!"core{ctx.number c}"] ++ args)});") ++ emit "return;"
        | .ap f ys =>
          return out ++ emit (rt ("tail_apply(call, " ++ var f ++ ", {" ++ joinArgs (ys.map ctx.arg) ++ "});")) ++
            emit "return;"
        | _ => pure ()
      out := out ++ (← ctx.declaration level x ty e)
      b := k
    | .jdecl _ _ _ k => b := k
    | .set x i y k =>
      out := out ++ emit (rt s!"lean_ctor_set({var x}, {i}, {ctx.arg y});")
      b := k
    | .uset x i y k =>
      out := out ++ emit (rt s!"set_ctor_scalar<{← typeName .usize}>({var x}, {8 * i}, {var y});")
      b := k
    | .sset x n off y ty k =>
      out := out ++ emit (rt s!"set_ctor_scalar<{← typeName ty}>({var x}, {8 * n + off}, {var y});")
      b := k
    | .setTag x tag k =>
      out := out ++ emit (rt s!"lean_ctor_set_tag({var x}, {tag});")
      b := k
    | .inc x n check _ k =>
      if ctx.liveVar x then
        let f := if check then "lean_inc" else "lean_inc_ref"
        out := out ++ emit (rt (if n == 1 then s!"{f}({var x});" else s!"{f}_n({var x}, {n});"))
      b := k
    | .dec x n check _ k =>
      if ctx.liveVar x then
        for _ in [0:n] do
          out := out ++ emit (rt s!"{if check then "lean_dec" else "lean_dec_ref"}({var x});")
      b := k
    | .del x k =>
      out := out ++ emit (rt s!"lean_del_object({var x});")
      b := k
    | .case _ x _ alts =>
      if alts.isEmpty then return out ++ emit (rt "unreachable();")
      -- The largest alternative follows the others, so that the nesting of blocks stays logarithmic.
      let codes ← alts.mapM fun a => return (a, ← ctx.code level a.body)
      let mut last := 0
      for ((_, code), i) in codes.zipIdx do
        if code.utf8ByteSize > codes[last]!.2.utf8ByteSize then last := i
      let rest := codes.eraseIdxIfInBounds last
      let (lastAlt, lastCode) := codes[last]!
      if rest.isEmpty then return out ++ lastCode
      let ty := ctx.vars.getD x.idx .object
      let tag := if ty.isScalar then var x else rt s!"lean_obj_tag({var x})"
      let indent (n : Nat) (code : String) := String.join ((code.splitOn "\n").map fun s =>
        if s.isEmpty then "" else "".pushn ' ' (4 * n) ++ s ++ "\n")
      match rest, lastAlt with
      | #[(.ctor info _, code)], _ =>
        return out ++ emit s!"if ({tag} == {info.cidx}U) \{" ++ indent 1 code ++ emit "}" ++ lastCode
      | #[(.default _, code)], .ctor info _ =>
        return out ++ emit s!"if ({tag} != {info.cidx}U) \{" ++ indent 1 code ++ emit "}" ++ lastCode
      | _, _ =>
        out := out ++ emit s!"switch ({tag}) \{"
        for (a, code) in rest do
          let label := match a with
            | .ctor info _ => s!"case {info.cidx}:"
            | .default _ => "default:"
          out := out ++ emit (label ++ " {") ++ indent 1 code ++ emit "}"
        let label := match lastAlt with
          | .ctor info _ => if rest.any (·.1.isDefault) then s!"case {info.cidx}:" else "default:"
          | .default _ => "default:"
        return out ++ emit label ++ line (level + 1) "break;" ++ emit "}" ++ lastCode
    | .ret a => return out ++ ctx.returns level (ctx.arg a)
    | .jmp j ys =>
      let some i := ctx.joins[j.idx]? | throw s!"unknown join point {j.idx}"
      out := out ++ (← ctx.moves level i.params ys)
      if i.jumps > 1 then return out ++ emit s!"goto block_{j.idx};"
      b := i.body
    | .unreachable => return out ++ emit (rt "unreachable();")
  return out

/-- The body of `self` with `ps`, its live parameters. -/
def Ctx.function (ctx : Ctx) (ps : Array Param) (body : FnBody) : Except String String := do
  let mut out := ""
  let paramIds : Std.HashSet Nat := Std.HashSet.ofArray (ps.map (·.x.idx))
  if ctx.mode == .step then
    for (p, i) in ps.zipIdx do
      if ctx.isUsed p.x then
        let type ← typeName p.ty
        out := out ++ line 1 s!"{if ctx.labels then "" else "const "}{type} {var p.x} = {rt s!"arg<{type}>(call, {i})"};"
  if ctx.labels then
    for x in ctx.used.toArray.qsort (· < ·) do
      unless paramIds.contains x do
        out := out ++ line 1 s!"{← typeName (ctx.vars.getD x .object)} x_{x}\{};"
  if ctx.reachable body |>.any fun b => (ctx.selfTail? b).isSome then out := out ++ "start:\n"
  out := out ++ (← ctx.code 1 body)
  for (j, i) in ctx.joins.toArray.qsort (fun a b => a.1 < b.1) do
    if i.jumps > 1 then
      let code ← ctx.code 1 i.body
      out := out ++ s!"block_{j}:\n" ++ code
  return out

end LeanCpp.Emit
