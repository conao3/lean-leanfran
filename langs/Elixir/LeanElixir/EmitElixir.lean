import Lean
import Leanfran.Csimp
import Leanfran.IR.Analysis
import Leanfran.Header
import Leanfran.Names

open Lean Lean.IR
open Leanfran.IRAnalysis

namespace LeanElixir

/-- The scheme of the externs `elixir:<Module>.<function>`, the functions that replace their specs. -/
def scheme : String := "elixir"

def leanTarget (env : Environment) (c : Name) : Name :=
  let target := Leanfran.csimpTarget env c
  if (Leanfran.Csimp.target? env scheme target).isSome then c else target

def erased (t : IRType) : Bool := t.isErased || t.isVoid

def liveParam (p : Param) : Bool := !erased p.ty

def joinArgs (xs : Array String) : String := ", ".intercalate xs.toList

private def escapeChar (c : Char) : String :=
  if c.toNat < 32 || c.toNat ≥ 127 || ['#', '"', '\\'].contains c then
    "\\u{" ++ String.ofList (Nat.toDigits 16 c.toNat) ++ "}"
  else c.toString

def escape (s : String) := String.join (s.toList.map escapeChar)

def quoteElixir (s : String) := "\"" ++ escape s ++ "\""

def generatedLine (generator : String) (mod : Name) : String :=
  let h : Leanfran.Header := {lang := "elixir", generator, module? := some (escape mod.toString)}
  s!"# {h.text}\n"

/-- An extern of the runtime: its C symbol, the module of `Leanfran.RT` and the number of its live arguments. -/
structure RuntimeExtern where
  symbol : String
  module : String
  arity : Nat

namespace Emit

/-- The largest number of arguments of a function of the BEAM. -/
def maxArity : Nat := 255

/-- The arguments of a call or a definition. A tuple holds those beyond the limit. -/
def packed (xs : Array String) : Array String :=
  if xs.size ≤ maxArity then xs
  else (xs.extract 0 (maxArity - 1)).push ("{" ++ joinArgs (xs.extract (maxArity - 1) xs.size) ++ "}")

def packedArgs (xs : Array String) : String := joinArgs (packed xs)

def literal (ty : IRType) : LitVal → String
  | .str s => quoteElixir s
  | .num n =>
    match ty with
    | .uint8 => toString (n % 2^8)
    | .uint16 => toString (n % 2^16)
    | .uint32 => toString (n % 2^32)
    | .uint64 | .usize => toString (n % 2^64)
    | .float => s!"RT.Floating.lean_float_of_bits({(Float.ofNat n).toBits})"
    | .float32 => s!"RT.Floating.lean_float32_of_bits({(Float32.ofNat n).toBits})"
    | _ => toString n

/-- Values are immutable, so no object is exclusive and the BEAM collects the garbage. Removes the
    reference counts and the branches that update an exclusive object in place. -/
partial def simplify (shared : Std.HashSet Nat) : FnBody → FnBody
  | .vdecl x t (.isShared _) k => .vdecl x t (.lit (.num 1)) (simplify (shared.insert x.idx) k)
  | .vdecl x t e k => .vdecl x t e (simplify shared k)
  | .jdecl j ps v k => .jdecl j ps (simplify shared v) (simplify shared k)
  | .inc _ _ _ _ k | .dec _ _ _ _ k | .del _ k => simplify shared k
  | .case tid x t alts =>
    if shared.contains x.idx then
      match alts.find? (fun | .ctor info _ => info.cidx == 1 | .default _ => true) with
      | some alt => simplify shared alt.body
      | none => .unreachable
    else .case tid x t <| alts.map fun
      | .ctor info b => .ctor info (simplify shared b)
      | .default b => .default (simplify shared b)
  | .set x i y k => .set x i y (simplify shared k)
  | .setTag x i k => .setTag x i (simplify shared k)
  | .uset x i y k => .uset x i y (simplify shared k)
  | .sset x i o y t k => .sset x i o y t (simplify shared k)
  | b => b

/-- The variables that `isShared` defines, and the arguments of the jumps to each join point. -/
partial def collectShared (shared : Std.HashSet Nat) (jumps : Std.HashMap Nat (Array (Array Arg))) :
    FnBody → Std.HashSet Nat × Std.HashMap Nat (Array (Array Arg))
  | .vdecl x _ (.isShared _) k => collectShared (shared.insert x.idx) jumps k
  | .jdecl _ _ v k =>
    let (shared, jumps) := collectShared shared jumps v
    collectShared shared jumps k
  | .case _ _ _ alts => alts.foldl (init := (shared, jumps)) fun (shared, jumps) alt => collectShared shared jumps alt.body
  | .jmp j ys => (shared, jumps.alter j.idx fun calls => some ((calls.getD #[]).push ys))
  | .ret _ | .unreachable => (shared, jumps)
  | b => collectShared shared jumps b.body

/-- Simplifies until no parameter of a join point receives only results of `isShared`. -/
partial def simplifyAll (shared : Std.HashSet Nat) (b : FnBody) : FnBody := Id.run do
  let (known, _) := collectShared shared {} b
  let b := simplify known b
  let (_, jumps) := collectShared {} {} b
  let mut next := known
  for (j, ps, _) in (analyzeBody b).joins.toList do
    let calls := jumps.getD j #[]
    for (p, i) in ps.zipIdx do
      let all := calls.all fun ys => match ys[i]? with
        | some (.var y) => known.contains y.idx
        | _ => false
      if all && !calls.isEmpty then next := next.insert p.x.idx
  if next.size == known.size then b else simplifyAll next b

abbrev Vars := Std.HashSet Nat

def addArg (vars : Vars) : Arg → Vars
  | .var x => vars.insert x.idx
  | _ => vars

def addArgs (vars : Vars) (xs : Array Arg) : Vars := xs.foldl addArg vars

def addExpr (vars : Vars) : IR.Expr → Vars
  | .ctor _ ys | .fap _ ys | .pap _ ys => addArgs vars ys
  | .reset _ x | .proj _ x | .uproj _ x | .sproj _ _ x | .box _ x | .unbox x | .isShared x => vars.insert x.idx
  | .reuse x _ _ ys | .ap x ys => addArgs (vars.insert x.idx) ys
  | .lit _ => vars

/-- The free variables of a body. A jump also needs those of its target, which `joins` has. -/
partial def freeVars (joins : Std.HashMap Nat Vars) : FnBody → Vars
  | .vdecl x _ e k => addExpr ((freeVars joins k).erase x.idx) e
  | .jdecl _ _ _ k => freeVars joins k
  | .set x _ y k => addArg ((freeVars joins k).insert x.idx) y
  | .uset x _ y k | .sset x _ _ y _ k => ((freeVars joins k).insert x.idx).insert y.idx
  | .setTag x _ k => (freeVars joins k).insert x.idx
  | .case _ x _ alts =>
    alts.foldl (init := (∅ : Vars).insert x.idx) fun vars alt =>
      (freeVars joins alt.body).fold (·.insert ·) vars
  | .ret y => addArg ∅ y
  | .jmp j ys => addArgs (joins.getD j.idx ∅) ys
  | .unreachable => ∅
  | b => freeVars joins b.body

/-- The free variables of every join point: the least solution, since join points can jump to each other. -/
partial def joinVars (joins : Array (Nat × Array Param × FnBody)) (current : Std.HashMap Nat Vars := {}) :
    Std.HashMap Nat Vars := Id.run do
  let mut next := current
  let mut grown := false
  for (j, ps, body) in joins do
    let vars := ps.foldl (fun vars p => vars.erase p.x.idx) (freeVars next body)
    if vars.size > (next.getD j ∅).size then grown := true
    next := next.insert j vars
  if grown then joinVars joins next else next

structure Plan where
  index : Std.HashMap Name Nat
  decls : Std.HashMap Name Decl
  /-- The function of the runtime or of the module that implements an extern. -/
  externs : Std.HashMap Name String
  /-- The externs that `Output.bridges` has, whose functions are not in `Output.source`. -/
  bridges : Std.HashSet Name

def Plan.method (p : Plan) (n : Name) : String := s!"f{p.index[n]!}"

/-- Calls skip the definition of an extern, which the closures and the callers of the module use. -/
def Plan.callee (p : Plan) (n : Name) : String := p.externs.getD n (p.method n)

structure Ctx extends Plan where
  self : Decl
  vars : Std.HashMap Nat IRType
  joins : Std.HashMap Nat (Array Param × FnBody × Nat)
  /-- The arguments that a lifted join point takes before its parameters. -/
  lifted : Std.HashMap Nat (Array Nat)

def Ctx.arg (ctx : Ctx) : Arg → String
  | .var x => if erased (ctx.vars.getD x.idx .object) then "0" else s!"x{x.idx}"
  | _ => "0"

def Ctx.value (ctx : Ctx) (x : VarId) : String := ctx.arg (.var x)

def Ctx.arguments (ctx : Ctx) (c : Name) (ys : Array Arg) : String :=
  packedArgs (((ctx.decls[c]!.params.zip ys).filter (liveParam ·.1)).map fun (_, y) => ctx.arg y)

/-- A constructor is `{tag, objects..., words..., bytes...}`, and a scalar field is at the position of its
    first byte. A constructor without fields is its tag. -/
def Ctx.ctor (ctx : Ctx) (info : CtorInfo) (ys : Array Arg) : String :=
  if info.isScalar then toString info.cidx
  else
    let scalars := Array.replicate (info.usize + info.ssize) "0"
    "{" ++ joinArgs (#[toString info.cidx] ++ ys.map ctx.arg ++ scalars) ++ "}"

def Ctx.expression (ctx : Ctx) (ty : IRType) : IR.Expr → String
  | .ctor info ys | .reuse _ info _ ys => if ty.isScalar then toString info.cidx else ctx.ctor info ys
  | .reset .. => "0"
  | .proj i y | .uproj i y => s!"elem({ctx.value y}, {i + 1})"
  | .sproj n off y => s!"elem({ctx.value y}, {n + off + 1})"
  | .fap c ys => s!"{ctx.callee c}({ctx.arguments c ys})"
  | .pap c ys =>
    let ps := ctx.decls[c]!.params
    let entry := if ps.all liveParam then ctx.method c else s!"apply{ctx.index[c]!}"
    let target := s!"&__MODULE__.{entry}/{min ps.size maxArity}"
    "{:closure, " ++ target ++ s!", {ps.size}, [{joinArgs (ys.map ctx.arg)}]" ++ "}"
  | .ap f ys => s!"RT.apply({ctx.value f}, [{joinArgs (ys.map ctx.arg)}])"
  | .box _ y | .unbox y => ctx.value y
  | .lit v => literal ty v
  | .isShared _ => "1"

def line (level : Nat) (s : String) : String :=
  String.ofList (List.replicate (2 * level) ' ') ++ s ++ "\n"

/-- Every path ends in a value, a call or a jump, so that a call in a tail position is a tail call of the BEAM. -/
partial def bodyCode (ctx : Ctx) (level : Nat) (body : FnBody) : Except String String := do
  let mut b := body
  let mut out := ""
  let emit := line level
  repeat
    match b with
    | .vdecl x ty e k =>
      let rhs := ctx.expression ty e
      if k == .ret (.var x) && (!erased ty || erased ctx.self.resultType) then return out ++ emit rhs
      if erased ty then
        if e matches .fap .. | .ap .. then out := out ++ emit rhs
      else out := out ++ emit s!"x{x.idx} = {rhs}"
      b := k
    | .jdecl _ _ _ k => b := k
    | .set x i y k =>
      out := out ++ emit s!"x{x.idx} = put_elem(x{x.idx}, {i + 1}, {ctx.arg y})"
      b := k
    | .uset x i y k =>
      out := out ++ emit s!"x{x.idx} = put_elem(x{x.idx}, {i + 1}, {ctx.value y})"
      b := k
    | .sset x n off y _ k =>
      out := out ++ emit s!"x{x.idx} = put_elem(x{x.idx}, {n + off + 1}, {ctx.value y})"
      b := k
    | .setTag x tag k =>
      out := out ++ emit s!"x{x.idx} = put_elem(x{x.idx}, 0, {tag})"
      b := k
    | .case _ x t alts =>
      if h : alts.size = 1 then b := alts[0].body
      else
        if alts.isEmpty then return out ++ emit "RT.unreachable()"
        let scrut := if (ctx.vars.getD x.idx t).isScalar then ctx.value x else s!"RT.tag({ctx.value x})"
        out := out ++ emit s!"case {scrut} do"
        for (alt, i) in alts.zipIdx do
          let pattern := match alt with
            | .ctor info _ => if i + 1 == alts.size then "_" else toString info.cidx
            | .default _ => "_"
          out := out ++ line (level + 1) s!"{pattern} ->" ++ (← bodyCode ctx (level + 2) alt.body)
        return out ++ emit "end"
    | .ret a => return out ++ emit (ctx.arg a)
    | .jmp j ys =>
      let some (ps, body, _) := ctx.joins[j.idx]? | throw s!"unknown join point {j.idx}"
      let live := (ps.zip ys).filter (liveParam ·.1)
      if let some free := ctx.lifted[j.idx]? then
        let args := free.map (s!"x{·}") ++ live.map (ctx.arg ·.2)
        return out ++ emit s!"{ctx.method ctx.self.name}_j{j.idx}({packedArgs args})"
      -- The only jump to this join point.
      for (p, y) in live do out := out ++ emit s!"x{p.x.idx} = {ctx.arg y}"
      b := body
    | .unreachable => return out ++ emit "RT.unreachable()"
    | other => throw s!"unexpected instruction in {ctx.self.name}: {other}"
  return out

def define (name : String) (args : Array String) (body : String) : String :=
  line 2 "@doc false" ++ line 2 s!"def {name}({packedArgs args}) do" ++ body ++ line 2 "end"

def names (ps : Array Param) : Array String := (ps.filter liveParam).map fun p => s!"x{p.x.idx}"

def emitDecl (plan : Plan) (hash : String) (d : Decl) (closure : Bool) : Except String String := do
  let i := plan.index[d.name]!
  let mut out := ""
  match d with
  | .extern .. =>
    unless plan.bridges.contains d.name do out := define s!"f{i}" (names d.params) (line 3 s!"{plan.callee d.name}({packedArgs (names d.params)})")
  | .fdecl n ps _ b _ =>
    let b := simplifyAll ∅ b
    let info := analyzeBody b n
    let vars := ps.foldl (fun m p => m.insert p.x.idx p.ty) info.vars
    let joins := info.joins.toArray.qsort (fun a b => a.1 < b.1)
    let free := joinVars (joins.map fun (j, ps, body, _) => (j, ps, body))
    let shared := joins.filter fun (j, _, _, jumps) => jumps > 1 || info.recursive.contains j
    let lifted := Std.HashMap.ofList <| shared.toList.map fun (j, _) =>
      (j, ((free.getD j ∅).toArray.filter fun x => !erased (vars.getD x .object)).qsort (· < ·))
    let ctx : Ctx := {plan with self := d, vars, joins := info.joins, lifted}
    if ps.isEmpty then
      let key := "{__MODULE__, " ++ quoteElixir hash ++ s!", {i}" ++ "}"
      out := define s!"f{i}" #[] (line 3 s!"RT.constant({key}, &__MODULE__.init{i}/0)")
    out := out ++ define (if ps.isEmpty then s!"init{i}" else s!"f{i}") (names ps) (← bodyCode ctx 3 b)
    for (j, ps, body, _) in shared do
      out := out ++ define s!"f{i}_j{j}" (lifted[j]!.map (s!"x{·}") ++ names ps) (← bodyCode ctx 3 body)
  if closure && !d.params.all liveParam then
    out := out ++ define s!"apply{i}" (d.params.mapIdx fun k _ => s!"a{k}")
      (line 3 s!"f{i}({packedArgs ((d.params.zipIdx.filter (liveParam ·.1)).map fun (_, k) => s!"a{k}")})")
  return out

partial def closuresOf (b : FnBody) (found : Std.HashSet Name) : Std.HashSet Name :=
  match b with
  | .vdecl _ _ e k => closuresOf k (match e with | .pap c _ => found.insert c | _ => found)
  | .jdecl _ _ v k => closuresOf k (closuresOf v found)
  | .case _ _ _ alts => alts.foldl (fun found alt => closuresOf alt.body found) found
  | .ret _ | .jmp .. | .unreachable => found
  | b => closuresOf b.body found

/-- The call of a function of Elixir that replaces the definition `spec`. -/
structure Bridge where
  spec : Name
  module : String
  function : String

structure Output where
  source : String
  externs : Array String
  /-- The functions that the caller defines, by the name of `method`. -/
  bridges : Array Bridge
  method : Name → String
  /-- The function that calls no replacement. -/
  original : Name → String
  names : Array Name

/-- The first root that reaches an extern with the symbol. -/
def rootOf (env : Environment) (exports : Std.HashMap String Name) (roots : Array Name) (sym : String) :
    Option Name :=
  roots.find? fun root =>
    match collect env exports #[root] with
    | .ok decls => decls.any fun d => d matches .extern .. && externSymbol env d.name == some sym
    | .error _ => false

/-- The module and the function of the extern `elixir:<Module>.<function>`. -/
def readBridge (spec : Name) (extern : String) : Except String Bridge := do
  let parts := (extern.drop (scheme.length + 1)).toString.splitOn "."
  let legal := fun (s : String) => !s.isEmpty && s.toList.all fun c => c.isAlphanum || c == '_'
  let function := parts.getLastD ""
  let stem := if function.endsWith "?" || function.endsWith "!" then (function.dropEnd 1).toString else function
  unless parts.length > 1 && parts.dropLast.all (fun s => legal s && s.front.isUpper) && legal stem do
    throw s!"invalid Elixir extern {extern} for {spec}"
  return {spec, module := ".".intercalate parts.dropLast, function}

/-- A copy of every definition that reaches a replaced one keeps the Lean bodies, for the random tests and
    the arguments outside the types of a function. -/
def generate (env : Environment) (roots : Array Name) (runtime : Array RuntimeExtern) :
    Except String Output := do
  let exports := exportedFns env
  let base ← collect env exports roots
  let candidates := Leanfran.Csimp.replacements env scheme
  let mut subst : Std.HashMap Name Name := {}
  let mut hosts : Array Decl := #[]
  let mut bridges := #[]
  for d in base do
    let .fdecl .. := d | continue
    let some target := candidates[d.name]? | continue
    let some (.extern _ _ _ data) := findEnvDecl env target | throw s!"no Elixir extern for {d.name}"
    bridges := bridges.push (← readBridge d.name ((Leanfran.Csimp.target? env scheme target).getD ""))
    subst := subst.insert d.name target
    hosts := hosts.push (.extern target d.params d.resultType data)
  let reached := Leanfran.Csimp.reaches base subst
  let copies := Leanfran.Csimp.specDecls base reached
  let decls := (base.map (Leanfran.Csimp.substDecl subst) ++ hosts ++ copies).qsort (fun a b => Name.lt a.name b.name)
  let bridged : Std.HashSet Name := .ofArray (hosts.map (·.name))
  let externs := (← externsOf (·.startsWith s!"{scheme}:") env exports decls).qsort (· < ·)
  let known : Std.HashMap String RuntimeExtern := runtime.foldl (fun m e => m.insert e.symbol e) {}
  let missing := externs.filter (!known.contains ·)
  unless missing.isEmpty do
    let reasons := missing.map fun sym =>
      match rootOf env exports roots sym with
      | some root => s!"{sym} (used by {root})"
      | none => sym
    throw s!"externs not in the runtime: {joinArgs reasons}"
  let mut index : Std.HashMap Name Nat := {}
  let mut declMap : Std.HashMap Name Decl := {}
  let mut closures : Std.HashSet Name := {}
  for (d, i) in decls.zipIdx do
    index := index.insert d.name i
    declMap := declMap.insert d.name d
    if let .fdecl _ _ _ b _ := d then closures := closuresOf b closures
  let mut targets : Std.HashMap Name String := {}
  for d in decls do
    unless d matches .extern .. do continue
    if bridged.contains d.name then continue
    let some sym := externSymbol env d.name | throw s!"extern without C symbol: {d.name}"
    let arity := (d.params.filter liveParam).size
    let (target, expected) ← match exports[sym]? with
      | some target =>
        let some decl := declMap[target]? | throw s!"no IR for {target}"
        pure (s!"f{index[target]!}", (decl.params.filter liveParam).size)
      | none =>
        let some e := known[sym]? | throw s!"extern not in the runtime: {sym}"
        pure (s!"RT.{e.module}.{sym}", e.arity)
    unless arity == expected do throw s!"{d.name} passes {arity} arguments to {sym}, which takes {expected}"
    targets := targets.insert d.name target
  let plan : Plan := {index, decls := declMap, externs := targets, bridges := bridged}
  -- The hash separates the constants of a module from those of an earlier version in the same VM.
  let hash := toString <| decls.foldl (fun h d => mixHash h (hash (toString d))) 7
  let mut source := ""
  for d in decls do source := source ++ (← emitDecl plan hash d (closures.contains d.name))
  return {source, externs, bridges, names := decls.map (·.name)
          method := fun n => plan.method (subst.getD n n)
          original := fun n => plan.method (if reached.contains n then Leanfran.Csimp.specName n else n)}

end Emit

end LeanElixir
