import LeanCpp.Emit.Body

/-! C++ source of the IR of a set of functions. -/

open Lean Lean.IR
open Leanfran.IRAnalysis

namespace LeanCpp.Emit

/-- A function of the generated code. Only the functions that the roots reach are printed, because an
    unused function in an anonymous namespace is a warning. -/
structure Item where
  name : String
  prototype : String
  /-- Empty for the bridges, which the caller of `generate` defines. -/
  definition : String := ""
  references : Array String := #[]

private def signature (result name : String) (params : Array String) : String :=
  s!"{result} {name}({joinArgs params}) noexcept"

private def item (result name : String) (types : Array String) (params : Array String) (body : String)
    (references : Array String := #[]) : Item :=
  { name, references
    prototype := signature result name types ++ ";\n"
    definition := signature result name params ++ " {\n" ++ body ++ "}\n" }

private def callType : String := rt "TailCall &"

private def stepItem (name : String) (body : String) (references : Array String) : Item :=
  item "void" name #[callType] #[callType ++ "call"] body references

/-- The function of an extern whose conventions differ from those of the function that implements it. -/
private def externItem (plan : Plan) (d : Decl) (sym : String) (impl? : Option Name) : Except String Item := do
  let ps := d.params.filter liveParam
  let types ← ps.mapM (typeName ·.ty)
  let result ← typeName d.resultType
  let args := (Array.range ps.size).map fun i => s!"a_{i}"
  let mut before := ""
  let mut after := ""
  match impl? with
  | some impl =>
    let qs := (plan.decl impl).params.filter liveParam
    unless ps.size == qs.size do throw s!"incompatible arity for {sym}"
    for ((p, q), i) in (ps.zip qs).zipIdx do
      if p.ty.isPossibleRef && p.borrow != q.borrow then
        if p.borrow then before := before ++ line 1 (rt s!"lean_inc(a_{i});")
        else after := after ++ line 1 (rt s!"lean_dec(a_{i});")
  | none =>
    for i in unreleasedParams sym d do after := after ++ line 1 (rt s!"lean_dec(a_{i});")
  let callee := match impl? with
    | some impl => plan.callee impl
    | none => rt sym
  let call := s!"{callee}({joinArgs args})"
  let body := before ++
    if after.isEmpty then line 1 s!"return {call};"
    else line 1 s!"const {result} r = {call};" ++ after ++ line 1 "return r;"
  return item result (plan.callee d.name) types ((types.zip args).map fun (t, a) => s!"{t} {a}") body #[callee]

private def constantItems (env : Environment) (plan : Plan) (d : Decl) (body : FnBody) : Except String (Array Item) := do
  let i := plan.number d.name
  let type ← typeName d.resultType
  let (value, references, items) ← match getInitFnNameFor? env d.name with
    | some init =>
      let f := plan.callee init
      let value := rt s!"init_value({f}())"
      let value := match d.resultType with
        | .uint8 | .uint16 => s!"static_cast<{type}>({rt "lean_unbox"}({value}))"
        | .uint32 => rt s!"lean_unbox_uint32({value})"
        | .uint64 => rt s!"lean_unbox_uint64({value})"
        | .usize => rt s!"lean_unbox_usize({value})"
        | .float => rt s!"lean_unbox_float({value})"
        | .float32 => rt s!"lean_unbox_float32({value})"
        | _ => value
      pure (value, #[f], #[])
    | none =>
      let ctx := Ctx.make plan d .value #[] body
      let init := item type s!"init{i}" #[] #[] (← ctx.function #[] body) (ctx.references body)
      pure (s!"init{i}()", #[init.name], #[init])
  let value := if type == objType then rt s!"persistent({value})" else value
  let get := line 1 s!"static const {type} value = {value};" ++ line 1 "return value;"
  return items.push (item type s!"f{i}" #[] #[] get references)

private def functionItems (plan : Plan) (d : Decl) (body : FnBody) : Except String (Array Item) := do
  let i := plan.number d.name
  let ps := d.params.filter liveParam
  let types ← ps.mapM (typeName ·.ty)
  let result ← typeName d.resultType
  if plan.cores.contains d.name then
    let ctx := Ctx.make plan d .step d.params body
    let args := (Array.range ps.size).map fun i => s!"a_{i}"
    let start := rt s!"start<{result}>({joinArgs (#[s!"core{i}"] ++ args)})"
    return #[stepItem s!"core{i}" (← ctx.function ps body) (ctx.references body),
      item result s!"f{i}" types ((types.zip args).map fun (t, a) => s!"{t} {a}") (line 1 s!"return {start};")
        #[s!"core{i}"]]
  let ctx := Ctx.make plan d .value d.params body
  let params := (types.zip ps).map fun (t, p) =>
    if !ctx.isUsed p.x then t else if ctx.labels then s!"{t} {var p.x}" else s!"const {t} {var p.x}"
  return #[item result s!"f{i}" types params (← ctx.function ps body) (ctx.references body)]

/-- The step that runs `d` with the arguments of a closure, which are owned objects. -/
private def closureItem (plan : Plan) (d : Decl) : Except String Item := do
  let i := plan.number d.name
  let many := d.params.size > maxStepArgs
  let mut out := if many then line 1 s!"const {objType} all = {rt s!"arg<{objType}>(call, 0)"};" else ""
  let mut args := #[]
  let mut after := ""
  for (p, j) in d.params.zipIdx do
    unless liveParam p do continue
    if p.ty.isScalar then throw s!"closure of a function with unboxed parameters: {d.name}"
    let value := if many then rt s!"closure_args(all)[{j}]" else rt s!"arg<{objType}>(call, {j})"
    out := out ++ line 1 s!"const {objType} a_{j} = {value};"
    args := args.push s!"a_{j}"
    if p.borrow then after := after ++ line 1 (rt s!"lean_dec(a_{j});")
  if many then out := out ++ line 1 (rt "lean_free_object(all);")
  if plan.cores.contains d.name && after.isEmpty then
    out := out ++ line 1 (rt s!"jump({joinArgs (#["call", s!"core{i}"] ++ args)});")
    return stepItem s!"apply{i}" out #[s!"core{i}"]
  let f := plan.callee d.name
  let call := s!"{f}({joinArgs args})"
  if d.resultType.isScalar then throw s!"closure of a function with an unboxed result: {d.name}"
  out := out ++ if after.isEmpty then line 1 (rt s!"finish(call, {call});")
    else line 1 s!"const {objType} r = {call};" ++ after ++ line 1 (rt "finish(call, r);")
  return stepItem s!"apply{i}" out #[f]

private def declItems (env : Environment) (exports : Std.HashMap String Name) (plan : Plan) (d : Decl) :
    Except String (Array Item) := do
  let own ← match d with
    | .fdecl _ #[] _ b _ => constantItems env plan d b
    | .fdecl _ _ _ b _ => functionItems plan d b
    | .extern .. =>
      let some sym := externSymbol env d.name | throw s!"extern without a C symbol: {d.name}"
      match plan.target[d.name]? with
      | some .host =>
        let types ← (d.params.filter liveParam).mapM (typeName ·.ty)
        pure #[{ name := plan.callee d.name
                 prototype := signature (← typeName d.resultType) (plan.callee d.name) types ++ ";\n" }]
      | some (.runtime _) => pure #[]
      | _ => pure #[← externItem plan d sym exports[sym]?]
  let boxed := d.params.all (fun p => !p.ty.isScalar) && !d.resultType.isScalar
  if d.params.isEmpty || !boxed then return own
  return own.push (← closureItem plan d)

/-- The items that `roots` reach, in the order of `items`. -/
private def reachedItems (items : Array Item) (roots : Array String) : Array Item := Id.run do
  let byName : Std.HashMap String Item := items.foldl (fun m i => m.insert i.name i) {}
  let mut seen : Std.HashSet String := {}
  let mut stack := roots
  while !stack.isEmpty do
    let n := stack.back!
    stack := stack.pop
    if seen.contains n then continue
    seen := seen.insert n
    if let some i := byName[n]? then stack := stack ++ i.references
  return items.filter (seen.contains ·.name)

/-- The start of a source file with generated functions, before its other `#include` lines. Lean's
    arithmetic does not contract a multiplication and an addition. -/
def preamble : String :=
  "#ifdef __FAST_MATH__\n" ++
  "#error \"leanfran-cpp requires IEEE 754 arithmetic; compile without -ffast-math\"\n" ++
  "#endif\n" ++
  "#if defined(__clang__)\n#pragma STDC FP_CONTRACT OFF\n" ++
  "#elif defined(__GNUC__)\n#pragma GCC optimize(\"fp-contract=off\")\n#endif\n\n" ++
  "#include \"leanfran/rt.hpp\"\n"

structure Output where
  /-- The functions in an anonymous namespace. `preamble` goes first. -/
  source : String
  /-- The replaced function or the extern, the number of its `bridge<i>`, and the host function. The
      caller defines the bridges, whose prototypes are in `source`, after it. -/
  bridges : Array (Name × Nat × String)
  externs : Array String
  method : Name → String
  /-- The function that runs the Lean bodies of the replaced functions. -/
  original : Name → String
  names : Array Name

/-- Substitution is opt-in. Unmodified copies of every caller are kept for the model tests: `original`
    names them, and `specs` adds those of the roots to the source. Without `methods` the source has only the copies. -/
def generate (env : Environment) (roots : Array Name) (runtimeExterns : Array String)
    (specs : Bool := false) (methods : Bool := true) : Except String Output := do
  let exports := exportedFns env
  let base ← collectWith roots (findEnvDecl env) (fun f => (externSymbol env f).bind (exports[·]?))
    (getInitFnNameFor? env)
  let candidates := Leanfran.Csimp.replacements env "cpp"
  let mut subst : Std.HashMap Name Name := {}
  let mut extra : Array Decl := #[]
  let mut replaced : Std.HashMap Name Name := {}
  for d in base do
    let some target := candidates[d.name]? | continue
    let some (.extern _ _ _ data) := findEnvDecl env target | throw s!"no C++ extern for {d.name}"
    replaced := replaced.insert target d.name
    subst := subst.insert d.name target
    extra := extra.push (.extern target d.params d.resultType data)
  let reached := Leanfran.Csimp.reaches base subst
  let copies := Leanfran.Csimp.specDecls base reached
  let decls := (base.map (Leanfran.Csimp.substDecl subst) ++ extra ++ copies).qsort fun a b => Name.lt a.name b.name
  let externs := (← externsOf (·.startsWith "cpp:") env exports decls).qsort (· < ·)
  let missing := externs.filter (!runtimeExterns.contains ·)
  unless missing.isEmpty do throw s!"externs not in the runtime: {joinArgs missing}"
  let mut plan : Plan := {index := {}, decls := {}}
  for (d, i) in decls.zipIdx do
    plan := {plan with index := plan.index.insert d.name i, decls := plan.decls.insert d.name d}
  for d in decls do
    unless d.isExtern do continue
    let some sym := externSymbol env d.name | throw s!"extern without a C symbol: {d.name}"
    if sym.startsWith "cpp:" then plan := {plan with target := plan.target.insert d.name .host}
    else match exports[sym]? with
    | none =>
      if (unreleasedParams sym d).isEmpty then
        plan := {plan with target := plan.target.insert d.name (.runtime sym)}
    | some impl =>
      let conventions (d : Decl) := (d.params.filter liveParam).map fun p => p.ty.isPossibleRef && p.borrow
      if plan.decls[impl]?.any (fun i => !i.isExtern && conventions i == conventions d &&
          i.params.size == d.params.size) then
        plan := {plan with alias := plan.alias.insert d.name impl}
  plan := plan.withTailCalls
  let current := plan
  let method (n : Name) := current.callee (subst.getD n n)
  let original (n : Name) := current.callee (if reached.contains n then Leanfran.Csimp.specName n else n)
  let mut items := #[]
  for d in decls do
    unless plan.alias.contains d.name do
      items := items ++ (← (declItems env exports plan d).mapError fun e => s!"{d.name}: {e}")
  let entries := (if methods then roots.map method else #[]) ++ if specs then roots.map original else #[]
  let printed := reachedItems items entries
  let definitions := printed.filter (!·.definition.isEmpty)
  let source := "namespace {\n\n" ++ String.join (printed.map (·.prototype)).toList ++
    String.join (definitions.map ("\n" ++ ·.definition)).toList ++ "\n} // namespace\n"
  let mut bridges := #[]
  for d in decls do
    if printed.any (·.name == plan.callee d.name) && plan.target[d.name]? matches some .host then
      let some sym := Leanfran.Csimp.target? env "cpp" d.name | throw s!"invalid C++ extern {d.name}"
      bridges := bridges.push (replaced.getD d.name d.name, plan.number d.name, (sym.drop 4).toString)
  return {source, bridges, externs, method, original, names := decls.map (·.name)}

end LeanCpp.Emit
