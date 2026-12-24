import Leanfran.IR.Analysis
import Lean
import Leanfran.Csimp
import Leanfran.Names
import LeanRust.RuntimeExterns

/-! # leanfran: a Lean IR -> Rust backend

IR `Decl`s are read from the environment with `Lean.IR.findEnvDecl`, collected
transitively from a set of root functions, and emitted as Rust functions that
call into the hand-written runtime `leanfran-runtime`. The emitted code follows
the C backend (`Lean.Compiler.LCNF.EmitC`): reference counting, `reset`/`reuse`
and `isShared` run as in C, so the in-place updates of the C backend happen in
the same places. `goto` is replaced by a state machine over the join points. -/

open Lean Lean.IR
open Leanfran (csimpTarget)
open Leanfran.Csimp (calls reaches specDecls specName substDecl)

namespace LeanRust

open Leanfran.IRAnalysis (externSymbol exportedFns analyzeBody isSelfTailCall externsOf collect)

/-! ## Names -/

/-- Rust identifier of a collected Lean function (the C backend's mangling). -/
def fnName (n : Name) : String := n.mangle "l_"

def varName (x : VarId) : String := s!"x_{x.idx}"

private def needsUnicodeEscape (n : Nat) : Bool :=
  n < 0x20 || (0x7F ≤ n && n ≤ 0x9F) || n == 0x00AD ||
  (0x0600 ≤ n && n ≤ 0x0605) || n == 0x061C || n == 0x06DD || n == 0x070F ||
  (0x0890 ≤ n && n ≤ 0x0891) || n == 0x08E2 || n == 0x180E ||
  (0x200B ≤ n && n ≤ 0x200F) || (0x2028 ≤ n && n ≤ 0x202E) ||
  (0x2060 ≤ n && n ≤ 0x2064) || (0x2066 ≤ n && n ≤ 0x206F) ||
  n == 0xFEFF || (0xFFF9 ≤ n && n ≤ 0xFFFB) ||
  n == 0x110BD || n == 0x110CD || (0x13430 ≤ n && n ≤ 0x1343F) ||
  (0x1BCA0 ≤ n && n ≤ 0x1BCA3) || (0x1D173 ≤ n && n ≤ 0x1D17A) ||
  n == 0xE0001 || (0xE0020 ≤ n && n ≤ 0xE007F)

def quoteString (s : String) : String := Id.run do
  let mut acc := "\""
  for c in s.toList do
    acc := acc ++ match c with
      | '"' => "\\\""
      | '\\' => "\\\\"
      | '\n' => "\\n"
      | '\t' => "\\t"
      | '\r' => "\\r"
      | c =>
        if needsUnicodeEscape c.toNat then
          let h := String.ofList (Nat.toDigits 16 c.toNat)
          "\\u{" ++ h ++ "}"
        else c.toString
  return acc ++ "\""

/-! ## Types -/

def rsType : IRType → String
  | .float => "f64"
  | .float32 => "f32"
  | .uint8 => "u8"
  | .uint16 => "u16"
  | .uint32 => "u32"
  | .uint64 => "u64"
  | .usize => "usize"
  | _ => "Obj"

def defaultValue : IRType → String
  | .float => "0.0f64"
  | .float32 => "0.0f32"
  | .uint8 | .uint16 | .uint32 | .uint64 | .usize => "0"
  | _ => "rt::lean_box(0)"

def isObjType (t : IRType) : Bool := !t.isScalar

/-! ## Emission context -/

structure Ctx where
  env : Environment
  decls : Std.HashMap Name Decl
  /-- Lean functions implementing externs, by C name. -/
  exports : Std.HashMap String Name := {}
  self : Name
  selfParams : Array Param
  /-- Join points with a single `jmp`, expanded at that site. -/
  inlineJps : Std.HashMap Nat (Array Param × FnBody) := {}
  /-- Join points emitted as states of the state machine, by index. -/
  stateOf : Std.HashMap Nat (Nat × Array Param) := {}
  /-- Types of the local variables. -/
  varTypes : Std.HashMap Nat IRType := {}
  /-- Path of the runtime module. -/
  rt : String := "rt"

abbrev EmitM := ReaderT Ctx (StateT String (Except String))

def emit (s : String) : EmitM Unit := modify (· ++ s)

def emitLn (s : String) : EmitM Unit := emit (s ++ "\n")

def argStr : Arg → String
  | .var x => varName x
  | .erased => "rt::lean_box(0)"

/-- An extern implemented by a Rust function of the crate (`@[extern "rs:crate::f(_)"]`). -/
def isRustExtern (sym : String) : Bool := sym.startsWith "rs:"

def isConst (d : Decl) : Bool :=
  match d with
  | .fdecl _ xs .. => xs.isEmpty
  | _ => false

/-- Largest number of parameters a closure function takes separately (`closureMaxArgs`). -/
def closureMaxArgs : Nat := 16

/-- A boxed function with more than `closureMaxArgs` parameters takes them as an array
    `*mut Obj`, as in the C backend (`lean_apply_m` calls it that way). -/
def takesArgArray (d : Decl) : Bool :=
  let name := if d.name == specName d.name.getPrefix then d.name.getPrefix else d.name
  (d.params.filter (!·.ty.isVoid)).size > closureMaxArgs && Lean.Compiler.LCNF.isBoxedName name

def varType (x : VarId) : EmitM IRType := do
  return (← read).varTypes.getD x.idx .object

/-- Call of a collected function or an extern. Erased and void parameters are
    dropped for externs, as in the C backend. -/
def callStr (c : Name) (ys : Array Arg) : EmitM String := do
  let ctx ← read
  match ctx.decls[c]? with
  | some d@(.extern _ ps _ _) =>
    let some sym := externSymbol ctx.env c | throw s!"extern without a C symbol: {d.name}"
    if isRustExtern sym then
      let args := (ps.zip ys).filter (fun (p, _) => !p.ty.isVoid) |>.map (argStr ·.2)
      return s!"{fnName c}({", ".intercalate args.toList})"
    if let some t := ctx.exports[sym]? then
      if let some td := ctx.decls[t]? then
        if td.params.size == ps.size then
          -- an owned parameter of the Lean implementation receives a borrowed argument
          let args := (td.params.zip (ps.zip ys)).filter (fun (tp, _) => !tp.ty.isVoid) |>.map fun (tp, p, y) =>
            if p.borrow && !tp.borrow && isObjType tp.ty then
              match y with
              | .var x => s!"\{ rt::lean_inc({varName x}); {varName x} }"
              | .erased => argStr y
            else argStr y
          if isConst td then return s!"{fnName t}()"
          return s!"{fnName t}({", ".intercalate args.toList})"
    let args := (ps.zip ys).filter (fun (p, _) => !(p.ty.isErased || p.ty.isVoid)) |>.map (argStr ·.2)
    return s!"rt::{sym}({", ".intercalate args.toList})"
  | some d =>
    if isConst d then return s!"{fnName c}()"
    let args := (d.params.zip ys).filter (fun (p, _) => !p.ty.isVoid) |>.map (argStr ·.2)
    if takesArgArray d then
      return s!"\{ let mut __aargs: [Obj; {args.size}] = [{", ".intercalate args.toList}]; {fnName c}(__aargs.as_mut_ptr()) }"
    return s!"{fnName c}({", ".intercalate args.toList})"
  | none => throw s!"function was not collected: {c}"

def ctorAlloc (i : CtorInfo) : String :=
  s!"rt::lean_alloc_ctor({i.cidx}, {i.size}, {i.usize} * core::mem::size_of::<usize>() as u32 + {i.ssize})"

def ctorSets (x : String) (ys : Array Arg) : String := Id.run do
  let mut acc := ""
  for h : i in [0:ys.size] do
    acc := acc ++ s!" rt::lean_ctor_set({x}, {i}, {argStr ys[i]});"
  return acc

def litStr (ty : IRType) : LitVal → String
  | .str s => s!"rt::lean_mk_string_unchecked({quoteString s}, {s.utf8ByteSize}, {s.length})"
  | .num v =>
    match ty with
    | .uint8 => s!"{v}u8"
    | .uint16 => s!"{v}u16"
    | .uint32 => s!"{v}u32"
    | .uint64 => s!"{v}u64"
    | .usize => s!"{v}usize"
    | .float => s!"{v}.0f64"
    | .float32 => s!"{v}.0f32"
    | _ => if v < 2 ^ 32 then s!"rt::lean_unsigned_to_nat({v}u32)" else s!"rt::lean_cstr_to_nat({quoteString (toString v)})"

def boxFn : IRType → String
  | .usize => "lean_box_usize"
  | .uint32 => "lean_box_uint32"
  | .uint64 => "lean_box_uint64"
  | .float => "lean_box_float"
  | .float32 => "lean_box_float32"
  | _ => "lean_box"

def sprojFn : IRType → Except String String
  | .float => .ok "lean_ctor_get_float"
  | .float32 => .ok "lean_ctor_get_float32"
  | .uint8 => .ok "lean_ctor_get_uint8"
  | .uint16 => .ok "lean_ctor_get_uint16"
  | .uint32 => .ok "lean_ctor_get_uint32"
  | .uint64 => .ok "lean_ctor_get_uint64"
  | t => .error s!"sproj of type {repr t}"

def ssetFn : IRType → Except String String
  | .float => .ok "lean_ctor_set_float"
  | .float32 => .ok "lean_ctor_set_float32"
  | .uint8 => .ok "lean_ctor_set_uint8"
  | .uint16 => .ok "lean_ctor_set_uint16"
  | .uint32 => .ok "lean_ctor_set_uint32"
  | .uint64 => .ok "lean_ctor_set_uint64"
  | t => .error s!"sset of type {repr t}"

def offsetStr (n offset : Nat) : String :=
  s!"{n} * core::mem::size_of::<usize>() as u32 + {offset}"

def transfer (a : Arg) : EmitM Unit := do
  if let .var x := a then
    if isObjType (← varType x) then
      emitLn s!"__frame.transfer({varName x});"

def ownedParams (ps : Array Param) : String :=
  String.join (ps.toList.filterMap fun p =>
    if !p.borrow && isObjType p.ty && !p.ty.isVoid then
      some s!"__frame.own({varName p.x}, 1);\n"
    else none)

/-- Ownership of extern results follows the C ABI, not the IR return type. -/
def borrowedExternResult (sym : String) : Bool :=
  ["lean_array_fget_borrowed", "lean_array_get_borrowed", "lean_array_get_core", "lean_array_uget_borrowed",
   "lean_ctor_get", "lean_closure_get", "lean_thunk_get", "lean_thunk_get_core",
   "lean_task_get", "lean_io_wait_any_core", "lean_io_result_get_value",
   "lean_io_result_get_error"].contains sym

/-- One `let` binding: statements assigning `x`. -/
def emitVDecl (x : VarId) (ty : IRType) (e : IR.Expr) : EmitM Unit := do
  let xs := varName x
  let mut ownsResult := isObjType ty && !ty.isVoid
  let mut check := false
  match e with
  | .ctor i ys =>
    for y in ys do transfer y
    if i.size == 0 && i.usize == 0 && i.ssize == 0 then emitLn s!"{xs} = rt::lean_box({i.cidx});"
    else emitLn s!"{xs} = {ctorAlloc i};{ctorSets xs ys}"
  | .reset n y =>
    transfer (.var y)
    let ys := varName y
    let mut rel := ""
    for i in [0:n] do rel := rel ++ s!" rt::lean_ctor_release({ys}, {i});"
    emitLn s!"if !rt::spec_panics_enabled() && rt::lean_is_exclusive({ys}) \{{rel} {xs} = {ys}; } else \{ rt::lean_dec_ref({ys}); {xs} = rt::lean_box(0); }"
  | .reuse y i upd ys =>
    transfer (.var y)
    for arg in ys do transfer arg
    let yv := varName y
    let tag := if upd then s!" rt::lean_ctor_set_tag({xs}, {i.cidx});" else ""
    emitLn s!"if rt::lean_is_scalar({yv}) \{ {xs} = {ctorAlloc i}; } else \{ {xs} = {yv};{tag} }{ctorSets xs ys}"
  | .proj i y =>
    ownsResult := false
    emitLn s!"{xs} = rt::lean_ctor_get({varName y}, {i});"
  | .uproj i y => emitLn s!"{xs} = rt::lean_ctor_get_usize({varName y}, {i});"
  | .sproj n off y => emitLn s!"{xs} = rt::{← liftExcept (sprojFn ty)}({varName y}, {offsetStr n off});"
  | .fap c ys =>
    let ctx ← read
    let some d := ctx.decls[c]? | throw s!"function was not collected: {c}"
    for (p, y) in d.params.zip ys do
      if !p.borrow && !p.ty.isVoid && !p.ty.isErased then transfer y
    if isConst d then
      ownsResult := false
    else if let .extern .. := d then
      ownsResult := ownsResult && !(externSymbol ctx.env c |>.any borrowedExternResult)
    emitLn s!"{xs} = {← callStr c ys};"
    check := true
  | .pap c ys =>
    for y in ys do transfer y
    let ctx ← read
    let some d := ctx.decls[c]? | throw s!"function was not collected: {c}"
    emit s!"{xs} = rt::lean_alloc_closure({fnName c} as *const (), {d.params.size}, {ys.size});"
    for h : i in [0:ys.size] do emit s!" rt::lean_closure_set({xs}, {i}, {argStr ys[i]});"
    emitLn ""
  | .ap f ys =>
    transfer (.var f)
    for y in ys do transfer y
    check := true
    if ys.size > 16 then
      emitLn s!"\{ let mut aargs: [Obj; {ys.size}] = [{", ".intercalate (ys.toList.map argStr)}]; {xs} = rt::lean_apply_m({varName f}, {ys.size}, aargs.as_mut_ptr()); }"
    else
      emitLn s!"{xs} = rt::lean_apply_{ys.size}({varName f}, {", ".intercalate (ys.toList.map argStr)});"
  | .box t y =>
    let fn := boxFn t
    let arg := if fn == "lean_box" then s!"{varName y} as usize" else varName y
    emitLn s!"{xs} = rt::{fn}({arg});"
  | .unbox y =>
    match ty with
    | .usize => emitLn s!"{xs} = rt::lean_unbox_usize({varName y});"
    | .uint32 => emitLn s!"{xs} = rt::lean_unbox_uint32({varName y});"
    | .uint64 => emitLn s!"{xs} = rt::lean_unbox_uint64({varName y});"
    | .float => emitLn s!"{xs} = rt::lean_unbox_float({varName y});"
    | .float32 => emitLn s!"{xs} = rt::lean_unbox_float32({varName y});"
    | t => emitLn s!"{xs} = rt::lean_unbox({varName y}) as {rsType t};"
  | .lit v => emitLn s!"{xs} = {litStr ty v};"
  | .isShared y =>
    -- Expanded reset/reuse temporarily leaves freed fields in the constructor on the
    -- exclusive path. Use the allocating path when a spec may unwind.
    emitLn s!"{xs} = (rt::spec_panics_enabled() || !rt::lean_is_exclusive({varName y})) as u8;"
  if ownsResult then emitLn s!"__frame.own({xs}, 1);"
  if check then emitLn "rt::check_pending_panic();"

/-! ## Join points -/

/-- Parallel assignment through temporaries. -/
def assignAll (targets : Array String) (vals : Array String) : String := Id.run do
  let mut a := ""
  let mut b := ""
  for h : i in [0:targets.size] do
    a := a ++ s!"let t_{i} = {vals[i]!}; "
    b := b ++ s!"{targets[i]} = t_{i}; "
  return "{ " ++ a ++ b ++ "}"

partial def emitBody (b : FnBody) : EmitM Unit := do
  let ctx ← read
  if let some ys := isSelfTailCall ctx.self b then
    let ps := ctx.selfParams
    let pairs := (ps.zip ys).filter fun (p, _) => !p.ty.isVoid
    emitLn (assignAll (pairs.map (varName ·.1.x)) (pairs.map (argStr ·.2)))
    emitLn "__blk = 0; continue 'body;"
    return
  match b with
  | .vdecl x ty e k => emitVDecl x ty e; emitBody k
  | .jdecl _ _ _ k => emitBody k
  | .set x i y k =>
    transfer y
    emitLn s!"rt::lean_ctor_set({varName x}, {i}, {argStr y});"
    emitBody k
  | .uset x i y k => emitLn s!"rt::lean_ctor_set_usize({varName x}, {i}, {varName y});"; emitBody k
  | .sset x n off y ty k =>
    emitLn s!"rt::{← liftExcept (ssetFn ty)}({varName x}, {offsetStr n off}, {varName y});"; emitBody k
  | .setTag x cidx k => emitLn s!"rt::lean_ctor_set_tag({varName x}, {cidx});"; emitBody k
  | .inc x n c p k =>
    unless p do
      let f := if c then "lean_inc" else "lean_inc_ref"
      if n == 1 then emitLn s!"rt::{f}({varName x});" else emitLn s!"rt::{f}_n({varName x}, {n});"
      emitLn s!"__frame.own({varName x}, {n});"
    emitBody k
  | .dec x _ c p k =>
    unless p do
      transfer (.var x)
      let f := if c then "lean_dec" else "lean_dec_ref"
      emitLn s!"rt::{f}({varName x});"
    emitBody k
  | .del x k =>
    transfer (.var x)
    emitLn s!"rt::lean_del_object({varName x});"
    emitBody k
  | .case _ x xType alts =>
    let xt ← varType x
    let scrut := if isObjType xType && isObjType xt then s!"rt::lean_obj_tag({varName x})"
      else s!"{varName x} as u32"
    emitLn s!"match {scrut} \{"
    let mut hasDefault := false
    for alt in alts do
      match alt with
      | .ctor info body =>
        emitLn s!"{info.cidx} => \{"
        emitBody body
        emitLn "}"
      | .default body =>
        hasDefault := true
        emitLn "_ => {"
        emitBody body
        emitLn "}"
    unless hasDefault do emitLn "_ => rt::lean_internal_panic_unreachable(),"
    emitLn "}"
  | .ret y =>
    transfer y
    emitLn s!"return {argStr y};"
  | .jmp j ys =>
    match ctx.inlineJps[j.idx]? with
    | some (xs, v) =>
      emitLn (assignAll (xs.map (varName ·.x)) (ys.map argStr))
      emitBody v
    | none =>
      let some (st, xs) := ctx.stateOf[j.idx]? | throw s!"unknown join point {j.idx}"
      emitLn (assignAll (xs.map (varName ·.x)) (ys.map argStr))
      emitLn s!"__blk = {st}; continue 'body;"
  | .unreachable => emitLn "rt::lean_internal_panic_unreachable();"

/-! ## Declarations -/

def paramList (ps : Array Param) : String :=
  ", ".intercalate (ps.filter (!·.ty.isVoid) |>.map (fun p => s!"mut {varName p.x}: {rsType p.ty}")).toList

def fnHeader (d : Decl) (f : Name) (ps : Array Param) (ty : IRType) : String :=
  if takesArgArray d then
    let unpack := (ps.filter (!·.ty.isVoid)).mapIdx fun i p => s!"let mut {varName p.x}: {rsType p.ty} = *__args.add({i});\n"
    s!"#[allow(dead_code, non_snake_case, unused_mut, unused_assignments, unused_variables, unreachable_code, unused_unsafe, clippy::all)]\npub(crate) unsafe fn {fnName f}(__args: *mut Obj) -> {rsType ty} \{\n" ++ String.join unpack.toList
  else
    s!"#[allow(dead_code, non_snake_case, unused_mut, unused_assignments, unused_variables, unreachable_code, unused_unsafe, clippy::all)]\npub(crate) unsafe fn {fnName f}({paramList ps}) -> {rsType ty} \{\n"

/-- The function of the constant `f`: the value of `_init`, evaluated once on first use and marked persistent. -/
def constantFn (f : Name) (ty : IRType) : String :=
  let cell := if isObjType ty then "Obj" else rsType ty
  let mark := if isObjType ty then "rt::lean_mark_persistent(v); " else ""
  s!"#[allow(dead_code, non_snake_case, clippy::all)]\npub(crate) unsafe fn {fnName f}() -> {rsType ty} \{\n  thread_local! \{ static CELL: core::cell::OnceCell<{cell}> = const \{ core::cell::OnceCell::new() }; }\n  if let Some(v) = CELL.with(|c| c.get().copied()) \{ return v; }\n  let v = {fnName f}_init();\n  {mark}CELL.with(|c| *c.get_or_init(|| v))\n}\n"

def emitDecl (env : Environment) (decls : Std.HashMap Name Decl) (exports : Std.HashMap String Name) (d : Decl) : Except String String := do
  let .fdecl f ps ty body _ := d | return ""
  let info := analyzeBody body f
  let mut inlineJps : Std.HashMap Nat (Array Param × FnBody) := {}
  let mut stateOf : Std.HashMap Nat (Nat × Array Param) := {}
  let mut states : Array (Nat × FnBody) := #[]
  for (i, (xs, v, n)) in info.joins.toList.mergeSort (fun a b => a.1 ≤ b.1) do
    if n == 1 then inlineJps := inlineJps.insert i (xs, v)
    else
      let st := states.size + 1
      stateOf := stateOf.insert i (st, xs)
      states := states.push (st, v)
  let machine := !states.isEmpty || info.selfTail
  let varTypes := ps.foldl (fun m p => m.insert p.x.idx p.ty) info.vars
  let ctx : Ctx := { env, decls, exports, self := f, selfParams := ps, inlineJps, stateOf, varTypes }
  let run (b : FnBody) : Except String String := do
    let ((), s) ← ((emitBody b).run ctx).run ""
    return s
  let mut out := ""
  let frame := "let mut __frame = rt::PanicFrame::new();\n" ++ ownedParams ps
  if ps.isEmpty then
    let inner ← run body
    out := out ++ s!"#[allow(dead_code, non_snake_case, unused_mut, unused_assignments, unused_variables, unreachable_code, clippy::all)]\nunsafe fn {fnName f}_init() -> {rsType ty} \{\n"
    out := out ++ frame
    for (i, t) in info.vars.toList.mergeSort (fun a b => a.1 ≤ b.1) do
      out := out ++ s!"let mut x_{i}: {rsType t} = {defaultValue t};\n"
    if machine then
      out := out ++ "let mut __blk: u32 = 0;\n'body: loop { match __blk {\n0 => {\n" ++ inner ++ "}\n"
      for (st, v) in states do out := out ++ s!"{st} => \{\n" ++ (← run v) ++ "}\n"
      out := out ++ "_ => rt::lean_internal_panic_unreachable(),\n} }\n"
    else out := out ++ inner
    out := out ++ "}\n"
    return out ++ constantFn f ty
  out := out ++ fnHeader d f ps ty
  out := out ++ frame
  for (i, t) in info.vars.toList.mergeSort (fun a b => a.1 ≤ b.1) do
    out := out ++ s!"let mut x_{i}: {rsType t} = {defaultValue t};\n"
  let inner ← run body
  if machine then
    out := out ++ "let mut __blk: u32 = 0;\n'body: loop { match __blk {\n0 => {\n" ++ inner ++ "}\n"
    for (st, v) in states do out := out ++ s!"{st} => \{\n" ++ (← run v) ++ "}\n"
    out := out ++ "_ => rt::lean_internal_panic_unreachable(),\n} }\n"
  else out := out ++ inner
  out := out ++ "}\n"
  return out

/-! ## Collection -/

structure Output where
  /-- The emitted items (a Rust module body without `use` of the runtime). -/
  items : String
  externs : Array String
  decls : Array Decl
  /-- The definitions that have a copy under `specName`, which keeps the Lean bodies. -/
  specs : Std.HashSet Name := {}

/-- The definition that runs in place of the public function `root`: a Rust function only if it is in `subst`. -/
def replacement (env : Environment) (subst : Std.HashMap Name Name) (root : Name) : Name :=
  let target := subst.getD root (csimpTarget env root)
  if (Leanfran.Csimp.target? env "rs" target).isSome && !subst.contains root then root else target

/-- The functions that `roots` need. The calls of the keys of `subst` are calls of their values,
    Rust functions (`rs:` externs) that take and return what the definitions in their place do. -/
def generateInternal (env : Environment) (subst : Std.HashMap Name Name) (roots : Array Name) : Except String Output := do
  let targets := roots.map (replacement env subst)
  let exports := exportedFns env
  let back : Std.HashMap Name Name := subst.fold (fun m n target => m.insert target n) {}
  let original ← if subst.isEmpty then pure #[] else collect env exports roots back
  let specs := reaches original subst
  let replaced ← collect env exports (roots.filter (!subst.contains ·) ++ targets) subst
  let known : Std.HashSet Name := .ofArray (replaced.map (·.name))
  let bridges := replaced.map fun
    | d@(.extern f _ _ data) => match (back[f]?).bind (findEnvDecl env) with
      | some s => .extern f s.params s.resultType data
      | none => d
    | d => d
  let decls := bridges ++ original.filter (fun d => !known.contains d.name && !specs.contains d.name) ++
    specDecls original specs
  let declMap := decls.foldl (fun m d => m.insert d.name d) ({} : Std.HashMap Name Decl)
  let externs ← externsOf isRustExtern env exports decls
  let mut items := ""
  for d in decls do
    items := items ++ (← emitDecl env declMap exports d) ++ "\n"
  return { items, externs, decls, specs }

end LeanRust
