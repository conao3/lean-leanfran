import Lean
import LeanClj.Sx
import Leanfran.Csimp
import Leanfran.Names

/-! # leanfran: a Lean IR -> Clojure backend

IR `Decl`s are read from the environment with `Lean.IR.findEnvDecl`, collected
transitively from a set of root functions, and emitted as Clojure forms that
call into the hand-written runtime `leanfran.runtime`. Reference counting
(`inc`/`dec`/`del`/`reset`/`reuse`) is dropped because the JVM has a tracing GC,
and `isShared` always answers "shared" so that the compiler's in-place update
branches are never taken on values that Clojure code may alias. -/

open Lean Lean.IR
open Leanfran (csimpTarget)
open Leanfran.Csimp (reaches specDecls specName substDecl)

namespace LeanClj

def rtNs : String := "leanfran.runtime"

def rt (fn : String) : Sx := .atom s!"{rtNs}/{fn}"

def call (fn : Sx) (args : List Sx) : Sx := .list (fn :: args)

def rtCall (fn : String) (args : List Sx) : Sx := call (rt fn) args

/-! ## Names -/

def isPlainChar (c : Char) : Bool :=
  (c.isAlphanum && c.toNat < 128) || c == '_' || c == '?' || c == '!' || c == '\''

/-- Encode a Lean name as a Clojure symbol fragment: `.` separates components
    as `-` (which never occurs in a Lean identifier, so the encoding is
    injective), other non-symbol characters become `_xNN_`. -/
def mangle (n : Name) : String := Id.run do
  let mut acc := ""
  for c in (n.toString (escape := false)).toList do
    if c == '.' then acc := acc.push '-'
    else if isPlainChar c then acc := acc.push c
    else acc := acc ++ s!"_x{c.toNat}_"
  return acc

/-- Internal (private) Clojure name of a collected Lean function. -/
def internalName (n : Name) : String := "lean--" ++ mangle n

def coreName (n : Name) : String := internalName n ++ "-tc"

/-- `isEven?` → `is-even?`, `toJSON` → `to-json`. -/
def kebab (s : String) : String := Id.run do
  let cs := s.toList.toArray
  let mut acc := ""
  for h : i in [0:cs.size] do
    let c := cs[i]
    if c.isUpper then
      let prevLower := i > 0 && (cs[i-1]!.isLower || cs[i-1]!.isDigit)
      let nextLower := i + 1 < cs.size && cs[i+1]!.isLower && i > 0 && cs[i-1]!.isUpper
      if prevLower || nextLower then acc := acc.push '-'
      acc := acc.push c.toLower
    else if isPlainChar c then acc := acc.push c
    else acc := acc ++ s!"_x{c.toNat}_"
  return acc

/-- Public Clojure name of a root function: the components after `strip`,
    kebab-cased and joined by `-` (`Point.add` → `point-add`). -/
def publicName (strip : Name) (n : Name) : String :=
  let rel := if strip.isPrefixOf n && strip != n then n.replacePrefix strip .anonymous else Name.mkSimple n.getString!
  "-".intercalate (rel.componentsRev.reverse.map fun c => kebab (c.toString (escape := false)))

def varName (x : VarId) : String := s!"x_{x.idx}"

def jpName (j : JoinPointId) : String := s!"block_{j.idx}"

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
        if c.toNat < 32 || c.toNat == 127 then
          let h := String.ofList (Nat.toDigits 16 c.toNat)
          "\\u" ++ String.ofList (List.replicate (4 - h.length) '0') ++ h
        else c.toString
  return acc ++ "\""

/-! ## Emission context -/

structure Ctx where
  env : Environment
  /-- Collected declarations by name. -/
  decls : Std.HashMap Name Decl
  /-- Functions on a tail-call cycle of length ≥ 2; they get a `-tc` core that
      returns `TailCall` values and a public wrapper that trampolines. -/
  tcSet : Std.HashSet Name
  self : Name
  selfParams : Array Param
  /-- The body is wrapped in `loop` and self tail calls become `recur`. -/
  loopMode : Bool
  /-- Self tail calls return a `Restart` value that the `loop` around the body
      re-dispatches, because some of them sit inside a `letfn` join point
      where `recur` would target the local function. -/
  restartMode : Bool := false
  /-- Join points with a single `jmp`, expanded at that site. -/
  inlineSet : Std.HashSet Nat := {}
  inlineJps : Std.HashMap Nat (Array Param × FnBody) := {}

abbrev EmitM := ReaderT Ctx (Except String)

def argSx : Arg → Sx
  | .var x => .atom (varName x)
  | .erased => .atom "nil"

def isRelevant (p : Param) : Bool := !p.ty.isErased && !p.ty.isVoid

def externSymbol (env : Environment) (c : Name) : Option String :=
  getExternNameFor env `c c

/-- The var of an extern `clj:<ns>/<name>`, or of an extern `clj&:<ns>/<name>`, which is applied to its last
    argument, the rest arguments. -/
structure CljVar where
  ns : String
  name : String
  variadic : Bool

def cljVar (sym : String) : Option CljVar := do
  let (variadic, var) ← if let some var := sym.dropPrefix? "clj:" then some (false, var.toString)
    else (sym.dropPrefix? "clj&:").map fun var => (true, var.toString)
  let ns :: name := var.splitOn "/" | none
  return {ns, name := "/".intercalate name, variadic}

def cljVarOf (env : Environment) (c : Name) : Option CljVar := (externSymbol env c).bind cljVar

def relevantArgs (ps : Array Param) (ys : Array Arg) : List Sx := Id.run do
  let mut acc := #[]
  for h : i in [0:ys.size] do
    if h' : i < ps.size then
      if isRelevant ps[i] then acc := acc.push (argSx ys[i])
    else acc := acc.push (argSx ys[i])
  return acc.toList

def isConst (d : Decl) : Bool :=
  match d with
  | .fdecl _ xs .. => xs.isEmpty
  | _ => false

def emitFap (c : Name) (ys : Array Arg) : EmitM Sx := do
  let ctx ← read
  match ctx.decls[c]? with
  | some d@(.extern _ ps _ _) =>
    if (cljVarOf ctx.env c).isSome then return call (.atom (internalName c)) (ys.toList.map argSx)
    match externSymbol ctx.env c with
    | some sym => return rtCall sym (relevantArgs ps ys)
    | none => throw s!"extern without a C symbol: {d.name}"
  | some d =>
    if isConst d then return call (.atom "force") [.atom (internalName c)]
    else return call (.atom (internalName c)) (ys.toList.map argSx)
  | none => throw s!"function was not collected: {c}"

def emitLit (ty : IRType) : LitVal → Sx
  | .str s => .atom (quoteString s)
  | .num v =>
    match ty with
    | .uint64 | .usize =>
      if v ≥ 2 ^ 63 then .atom s!"-{2 ^ 64 - v}" else .atom (toString v)
    | .float | .float32 => .atom s!"{v}.0"
    | _ => if v < 2 ^ 63 then .atom (toString v) else .atom s!"{v}N"

def ctorSx (i : CtorInfo) (ys : Array Arg) : Sx :=
  if i.size == 0 && i.usize == 0 && i.ssize == 0 then .atom (toString i.cidx)
  else rtCall "ctor" ([.atom (toString i.cidx), .atom (toString (i.size + i.usize)), .atom (toString i.ssize)] ++ ys.toList.map argSx)

def emitPap (c : Name) (ys : Array Arg) : EmitM Sx := do
  let ctx ← read
  match ctx.decls[c]? with
  | some (.extern _ ps _ _) =>
    if (cljVarOf ctx.env c).isSome then
      return rtCall "closure" [.atom (internalName c), .atom (toString ps.size), .vec (ys.toList.map argSx)]
    let xs := (List.range ps.size).map fun i => Sx.atom s!"a_{i}"
    let some sym := externSymbol ctx.env c | throw s!"extern without a C symbol: {c}"
    let rel := (xs.zip ps.toList).filterMap fun (x, p) => if isRelevant p then some x else none
    return rtCall "closure" [call (.atom "fn") [.vec xs, rtCall sym rel], .atom (toString ps.size), .vec (ys.toList.map argSx)]
  | some d =>
    let fn := Sx.atom (internalName c)
    return rtCall "closure" [fn, .atom (toString d.params.size), .vec (ys.toList.map argSx)]
  | none => throw s!"function was not collected: {c}"

def emitExpr (ty : IRType) : IR.Expr → EmitM Sx
  | .ctor i ys => return ctorSx i ys
  | .reset _ _ => return .atom "nil"
  | .reuse _ i _ ys => return ctorSx i ys
  | .proj i x => return rtCall "proj" [.atom (varName x), .atom (toString i)]
  | .uproj i x => return rtCall "proj" [.atom (varName x), .atom (toString i)]
  | .sproj _ offset x => return rtCall "sproj" [.atom (varName x), .atom (toString offset)]
  | .fap c ys => emitFap c ys
  | .pap c ys => emitPap c ys
  | .ap x ys => return rtCall "apply" (.atom (varName x) :: ys.toList.map argSx)
  | .box _ x => return .atom (varName x)
  | .unbox x => return .atom (varName x)
  | .lit v => return emitLit ty v
  | .isShared _ => return .atom "1"

/-! ## Tail calls -/

partial def skipRc : FnBody → FnBody
  | .inc _ _ _ _ b | .dec _ _ _ _ b | .del _ b => skipRc b
  | b => b

/-- `let x := c ys; (rc ops)*; ret x` -/
def tailCallOf? : FnBody → Option (Name × Array Arg)
  | .vdecl x _ (.fap c ys) b =>
    match skipRc b with
    | .ret (.var r) => if r == x then some (c, ys) else none
    | _ => none
  | _ => none

partial def tailTargets (b : FnBody) : Array Name :=
  match tailCallOf? b with
  | some (c, _) => #[c]
  | none =>
    match b with
    | .jdecl _ _ v k => tailTargets v ++ tailTargets k
    | .case _ _ _ alts => alts.foldl (fun acc a => acc ++ tailTargets a.body) #[]
    | .ret _ | .jmp .. | .unreachable => #[]
    | b => tailTargets b.body

/-- Does the body contain a self tail call, directly or through a jump to an
    inlined join point? Such code must stay in the `loop` frame. -/
partial def hasRecur (self : Name) (inl : Std.HashMap Nat FnBody) (b : FnBody) : Bool :=
  match tailCallOf? b with
  | some (c, _) => c == self
  | none =>
    match b with
    | .jdecl _ _ v k => hasRecur self inl v || hasRecur self inl k
    | .case _ _ _ alts => alts.any fun a => hasRecur self inl a.body
    | .jmp j _ => match inl[j.idx]? with
      | some v => hasRecur self inl v
      | none => false
    | .ret _ | .unreachable => false
    | b => hasRecur self inl b.body

/-- Join point declarations of a body, with the number of `jmp`s to each. -/
partial def joinPoints (b : FnBody) (acc : Std.HashMap Nat (FnBody × Nat)) :
    Std.HashMap Nat (FnBody × Nat) :=
  match b with
  | .jdecl j _ v k =>
    let acc := acc.alter j.idx fun
      | some (_, n) => some (v, n)
      | none => some (v, 0)
    joinPoints k (joinPoints v acc)
  | .case _ _ _ alts => alts.foldl (fun acc a => joinPoints a.body acc) acc
  | .jmp j _ => acc.alter j.idx fun
    | some (v, n) => some (v, n + 1)
    | none => some (.unreachable, 1)
  | .ret _ | .unreachable => acc
  | b => joinPoints b.body acc

/-- Names on a tail-call cycle of length ≥ 2. -/
def tailCycleMembers (decls : Array Decl) : Std.HashSet Name := Id.run do
  let mut edges : Std.HashMap Name (Array Name) := {}
  for d in decls do
    if let .fdecl f _ _ b _ := d then
      edges := edges.insert f ((tailTargets b).filter (· != f))
  let reach (start : Name) (goal : Name) : Bool := Id.run do
    let mut seen : Std.HashSet Name := {}
    let mut stack := #[start]
    let mut fuel := edges.size * edges.size + 10
    while !stack.isEmpty && fuel > 0 do
      fuel := fuel - 1
      let n := stack.back!
      stack := stack.pop
      if n == goal then return true
      if seen.contains n then continue
      seen := seen.insert n
      for m in edges.getD n #[] do stack := stack.push m
    return false
  let mut out : Std.HashSet Name := {}
  for (f, ts) in edges.toList do
    if ts.any (fun t => reach t f) then out := out.insert f
  return out

/-! ## Function bodies -/

def withBindings (bs : Array (Sx × Sx)) (body : Sx) : Sx :=
  if bs.isEmpty then body
  else .list [.atom "let", .vec (bs.toList.flatMap fun (a, b) => [a, b]), body]

/-- Prepend a statement to a body: `(do stmt body)`, flattening nested `do`. -/
def seqDo (stmt : Sx) (body : Sx) : Sx :=
  match body with
  | .list (.atom "do" :: rest) => .list (.atom "do" :: stmt :: rest)
  | _ => .list [.atom "do", stmt, body]

mutual

partial def emitTailCall (c : Name) (ys : Array Arg) : EmitM Sx := do
  let ctx ← read
  if c == ctx.self && ctx.loopMode then
    if ctx.restartMode then return rtCall "restart" (ys.toList.map argSx)
    return .list (.atom "recur" :: ys.toList.map argSx)
  else if ctx.tcSet.contains ctx.self && ctx.tcSet.contains c then
    return rtCall "tail-call" (.atom (coreName c) :: ys.toList.map argSx)
  else
    emitFap c ys

partial def emitBody (b : FnBody) : EmitM Sx := do
  if let some (c, ys) := tailCallOf? b then
    return (← emitTailCall c ys)
  match b with
  | .vdecl .. =>
    -- gather consecutive bindings into one `let`
    let mut bs : Array (Sx × Sx) := #[]
    let mut cur := b
    repeat
      if (tailCallOf? cur).isSome then break
      match cur with
      | .vdecl x ty e k =>
        bs := bs.push (.atom (varName x), ← emitExpr ty e)
        cur := k
      | .inc _ _ _ _ k | .dec _ _ _ _ k | .del _ k => cur := k
      | _ => break
    return withBindings bs (← emitBody cur)
  | .jdecl j xs v k =>
    let ctx ← read
    if ctx.inlineSet.contains j.idx then
      withReader (fun c => { c with inlineJps := c.inlineJps.insert j.idx (xs, v) }) (emitBody k)
    else
      let vSx ← emitBody v
      let kSx ← emitBody k
      let f := Sx.list [.atom (jpName j), .vec (xs.toList.map fun p => .atom (varName p.x)), vSx]
      return .list [.atom "letfn", .vec [f], kSx]
  | .set x i y k =>
    return seqDo (rtCall "set-obj!" [.atom (varName x), .atom (toString i), argSx y]) (← emitBody k)
  | .uset x i y k =>
    return seqDo (rtCall "set-obj!" [.atom (varName x), .atom (toString i), .atom (varName y)]) (← emitBody k)
  | .sset x _ offset y _ k =>
    return seqDo (rtCall "sset!" [.atom (varName x), .atom (toString offset), .atom (varName y)]) (← emitBody k)
  | .setTag x cidx k =>
    return seqDo (rtCall "set-tag!" [.atom (varName x), .atom (toString cidx)]) (← emitBody k)
  | .inc _ _ _ _ k | .dec _ _ _ _ k | .del _ k => emitBody k
  | .case _ x xType alts =>
    let scrut : Sx := if xType.isScalar then call (.atom "long") [.atom (varName x)] else rtCall "tag" [.atom (varName x)]
    let mut clauses : Array Sx := #[]
    let mut dflt : Option Sx := none
    for alt in alts do
      match alt with
      | .ctor info body =>
        clauses := clauses.push (.atom (toString info.cidx))
        clauses := clauses.push (← emitBody body)
      | .default body => dflt := some (← emitBody body)
    match clauses.toList, dflt with
    | [], some d => return d
    | [_, only], none => return only
    | cs, d =>
      let fallback := d.getD (rtCall "unreachable" [])
      return .list (.atom "case" :: scrut :: cs ++ [fallback])
  | .ret y => return argSx y
  | .jmp j ys =>
    let ctx ← read
    match ctx.inlineJps[j.idx]? with
    | some (xs, v) =>
      let bs := (xs.zip ys).map fun (p, y) => (Sx.atom (varName p.x), argSx y)
      return withBindings bs (← emitBody v)
    | none => return .list (.atom (jpName j) :: ys.toList.map argSx)
  | .unreachable => return rtCall "unreachable" []

end

/-! ## Declarations -/

def paramVec (ps : Array Param) : Sx := .vec (ps.toList.map fun p => .atom (varName p.x))

def emitDecl (env : Environment) (decls : Std.HashMap Name Decl) (tcSet : Std.HashSet Name) (d : Decl) :
    Except String (List Sx) := do
  let .fdecl f ps _ body _ := d | return []
  if ps.size > 20 then throw s!"functions with more than 20 parameters are not supported: {f}"
  let loopMode := (tailTargets body).contains f
  let jps := joinPoints body {}
  let inlineSet := jps.fold (fun s i (_, n) => if n == 1 then s.insert i else s) {}
  let inlBodies := jps.fold (fun m i (v, n) => if n == 1 then m.insert i v else m) {}
  let restartMode := loopMode &&
    jps.toList.any fun (i, (v, _)) => !inlineSet.contains i && hasRecur f inlBodies v
  let ctx : Ctx := { env, decls, tcSet, self := f, selfParams := ps, loopMode, restartMode, inlineSet }
  let b ← (emitBody body).run ctx
  let loopVec := Sx.vec (ps.toList.flatMap fun p => [.atom (varName p.x), .atom (varName p.x)])
  let b := if restartMode then
      let r := Sx.atom "r__"
      let again := Sx.list (.atom "recur" :: (List.range ps.size).map fun i => rtCall "restart-arg" [r, .atom (toString i)])
      .list [.atom "loop", loopVec,
        .list [.atom "let", .vec [r, b], .list [.atom "if", rtCall "restart?" [r], again, r]]]
    else if loopMode then .list [.atom "loop", loopVec, b]
    else b
  if ps.isEmpty then
    return [.list [.atom "def", .atom s!"^:private {internalName f}", .list [.atom "delay", b]]]
  if tcSet.contains f then
    let args := ps.toList.map fun p => Sx.atom (varName p.x)
    return [
      .list [.atom "clojure.core/defn-", .atom (coreName f), paramVec ps, b],
      .list [.atom "clojure.core/defn-", .atom (internalName f), paramVec ps,
        rtCall "trampoline" [.list (.atom (coreName f) :: args)]]]
  return [.list [.atom "clojure.core/defn-", .atom (internalName f), paramVec ps, b]]

/-! ## Collection -/

partial def bodyCallees (b : FnBody) (acc : Array Name) : Array Name :=
  match b with
  | .vdecl _ _ e k =>
    let acc := match e with
      | .fap c _ | .pap c _ => acc.push c
      | _ => acc
    bodyCallees k acc
  | .jdecl _ _ v k => bodyCallees k (bodyCallees v acc)
  | .case _ _ _ alts => alts.foldl (fun acc a => bodyCallees a.body acc) acc
  | .ret _ | .jmp .. | .unreachable => acc
  | b => bodyCallees b.body acc

def collect (env : Environment) (roots : Array Name) (subst : Std.HashMap Name Name := {}) :
    Except String (Array Decl) := do
  let mut seen : Std.HashSet Name := {}
  let mut out : Array Decl := #[]
  let mut stack := roots.reverse
  while !stack.isEmpty do
    let n := stack.back!
    stack := stack.pop
    if seen.contains n then continue
    seen := seen.insert n
    let some d := (findEnvDecl env n).map (substDecl subst) | throw s!"no IR for {n} (is it noncomputable?)"
    out := out.push d
    if let .fdecl _ _ _ b _ := d then
      for c in (bodyCallees b #[]).reverse do
        unless seen.contains c do stack := stack.push c
  return out

/-- The module that declares `c`, or the empty string for a declaration of the
    current module. -/
def moduleOf (env : Environment) (c : Name) : String :=
  match env.getModuleIdxFor? c with
  | some idx => toString env.header.moduleNames[idx.toNat]!
  | none => ""

/-! ## Marshalling between Clojure values and Lean values -/

/-- A marshalling descriptor, emitted as Clojure data and interpreted by
    `leanfran.runtime/to-clj` and `from-clj`. -/
inductive Desc where
  | kw (k : String)
  | list (d : Desc)
  | array (d : Desc)
  | option (d : Desc)
  | prod (a b : Desc)
  | ref (key : String)
  /-- A structure with one relevant field, represented at runtime by the field
      and in Clojure by a map with that one key. -/
  | field1 (key : String) (d : Desc)
  | map (k v : Desc)
  | set (d : Desc)
  /-- The result of an `IO` action: the value, or an exception for an error. -/
  | io (d : Desc)
  /-- `Fin n` with a known literal upper bound. -/
  | fin (n : Nat)
  /-- `Subtype` (or single-field invariant) with a compiled runtime decider function. -/
  | subtype (base : Desc) (decider : Name) (prop : String)
  deriving Inhabited

/-- Whether a value may hold a `Char`. -/
def Desc.chars : Desc → Bool
  | .kw k => k == "char"
  | .list d | .array d | .option d | .field1 _ d | .set d | .io d | .subtype d _ _ => d.chars
  | .prod a b | .map a b => a.chars || b.chars
  | .ref _ => true
  | .fin _ => false

partial def Desc.toSx : Desc → Sx
  | .kw k => .atom s!":{k}"
  | .list d => .vec [.atom ":list", d.toSx]
  | .array d => .vec [.atom ":array", d.toSx]
  | .option d => .vec [.atom ":option", d.toSx]
  | .prod a b => .vec [.atom ":prod", a.toSx, b.toSx]
  | .ref k => .vec [.atom ":ref", .atom (quoteString k)]
  | .field1 k d => .vec [.atom ":field1", .atom k, d.toSx]
  | .map k v => .vec [.atom ":map", k.toSx, v.toSx]
  | .set d => .vec [.atom ":set", d.toSx]
  | .io d => .vec [.atom ":io", d.toSx]
  | .fin n => .vec [.atom ":fin", .atom (toString n)]
  | .subtype base decider prop =>
    .vec [.atom ":subtype", base.toSx, .atom s!"#'{internalName decider}", .atom (quoteString prop)]

/-- Whether `s` is a valid simple Clojure keyword name for a sum-type tag key. -/
def validTagKey (s : String) : Bool :=
  match s.toList with
  | c :: cs => (c.isAlpha || c == '_') && c.toNat < 128 && cs.all fun c =>
      (c.isAlphanum && c.toNat < 128) || c == '-' || c == '_' || c == '?' || c == '!'
  | [] => false

structure MarshalState where
  /-- Registered named types (structures, enums, sums) in registration order. -/
  types : Array (String × Sx) := #[]
  seen : Std.HashSet String := {}
  /-- Recursive inductives currently being expanded (guards non-regular recursion). -/
  active : Std.HashSet Name := {}
  /-- The fields of the structures and the constructors. -/
  fields : Array Desc := #[]
  /-- Compiled runtime deciders for `Subtype` and proof-field invariants. -/
  deciders : Array Name := #[]
  /-- Cached `Subtype` descriptors by Lean type expression. -/
  subtypes : Std.HashMap Lean.Expr Desc := {}
  /-- Module namespace prefix used to make decider names unique per module. -/
  strip : Name := .anonymous
  /-- Discriminant keyword name for sum types (default `"tag"`). -/
  tagKey : String := "tag"
  /-- Whether to compile runtime deciders into the environment. -/
  compileDeciders : Bool := true

abbrev MarshalM := StateRefT MarshalState MetaM

open Meta in
private def compileDecider (args : Array Lean.Expr) (prop : Lean.Expr) : MarshalM (Option (Name × String)) := do
  if !(← get).compileDeciders || args.isEmpty || args.size > 20 then return none
  try
    let dec ← mkDecide prop
    let value ← instantiateMVars (← mkLambdaFVars args dec)
    if value.hasFVar || value.hasMVar then return none
    let ty ← inferType value
    let strip := (← get).strip
    let mut k := (← get).deciders.size
    let mkName (i : Nat) : Name := .str (.str strip "_leanfran_dec") s!"d{i}"
    let mut name := mkName k
    while (← getEnv).contains name do
      k := k + 1
      name := mkName k
    addAndCompile (.defnDecl { name, levelParams := [], type := ty, value, hints := .opaque, safety := .safe })
    let some (.fdecl (xs := ps) ..) := IR.findEnvDecl (← getEnv) name | return none
    if ps.size != args.size then return none
    let propStr := toString (← withOptions
      (fun o => o.setBool `pp.piBinderTypes false |>.setBool `pp.funBinderTypes false) (ppExpr prop))
    modify fun s => { s with deciders := s.deciders.push name }
    return some (name, propStr)
  catch _ =>
    return none

open Meta in
/-- Whether the keywords of the constructors and of the fields of `ind` differ from each other, and from `tagKey` for a
    type of several constructors. -/
def distinctKeys (tagKey : String) (ind : InductiveVal) : MetaM Bool := do
  let env ← getEnv
  let distinct (keys : List String) := keys.eraseDups.length == keys.length
  let mut ok := distinct (ind.ctors.map fun c => kebab c.getString!)
  for c in ind.ctors do
    let some (.ctorInfo ctor) := env.find? c | return false
    let names ← forallTelescopeReducing ctor.type fun xs _ => do
      return (← (xs.toList.drop ind.numParams).mapM fun x => x.fvarId!.getUserName).filter (!·.hasMacroScopes)
    let keys := (if isStructure env ind.name then (getStructureFields env ind.name).toList else names).map
      fun n => kebab (n.toString (escape := false))
    ok := ok && distinct keys && (isStructure env ind.name || !keys.contains tagKey)
  return ok

open Meta in
partial def descOf (t : Lean.Expr) : MarshalM Desc := do
  let t ← whnfR (← instantiateMVars t)
  let t := t.consumeMData
  let fn := t.getAppFn
  let args := t.getAppArgs
  let .const c _ := fn | return .kw "raw"
  match c, args with
  | ``Nat, #[] => return .kw "nat"
  | ``Int, #[] => return .kw "int"
  | ``Bool, #[] => return .kw "bool"
  | ``String, #[] => return .kw "string"
  | ``Char, #[] => return .kw "char"
  | ``UInt8, #[] => return .kw "u8"
  | ``UInt16, #[] => return .kw "u16"
  | ``UInt32, #[] => return .kw "u32"
  | ``UInt64, #[] | ``USize, #[] => return .kw "u64"
  | ``Int8, #[] => return .kw "i8"
  | ``Int16, #[] => return .kw "i16"
  | ``Int32, #[] => return .kw "i32"
  | ``Int64, #[] | ``ISize, #[] => return .kw "i64"
  | ``Float, #[] => return .kw "float"
  | ``Float32, #[] => return .kw "float"
  | ``Unit, #[] | ``PUnit, #[] => return .kw "unit"
  | ``List, #[a] => return .list (← descOf a)
  | ``Array, #[a] => return .array (← descOf a)
  | ``Option, #[a] =>
    let inner ← descOf a
    match inner with
    | .option _ => return .kw "raw"
    | _ => return .option inner
  | ``Prod, #[a, b] => return .prod (← descOf a) (← descOf b)
  | ``Subtype, #[a, p] =>
    if let some cached := (← get).subtypes[t]? then return cached
    let base ← descOf a
    match base with
    | .kw "raw" => return base
    | _ =>
      if !(← get).compileDeciders || a.hasFVar || p.hasFVar then return base
      let binderName := match p with
        | .lam n _ _ _ => if n.hasMacroScopes || n.isAnonymous then `x else n
        | _ => `x
      let res? ← withLocalDeclD binderName a fun x => do
        let prop := (Expr.app p x).headBeta
        compileDecider #[x] prop
      match res? with
      | some (decName, propStr) =>
        let d := Desc.subtype base decName propStr
        modify fun s => { s with subtypes := s.subtypes.insert t d }
        return d
      | none => return base
  | ``Fin, #[n] =>
    match ← (evalNat (← instantiateMVars n)).run with
    | some k => return .fin k
    | none => return .kw "nat"
  | `Clj.Map, #[k, v] => return .map (← descOf k) (← descOf v)
  | `Clj.Set, #[a] => return .set (← descOf a)
  | _, _ =>
    let env ← getEnv
    if let some (.defnInfo _) := env.find? c then
      if !(← get).active.contains c then
        if let some u ← unfoldDefinition? t then
          modify fun s => { s with active := s.active.insert c }
          try
            return ← descOf u
          finally
            modify fun s => { s with active := s.active.erase c }
    let some (.inductInfo ind) := env.find? c | return .kw "raw"
    if ind.numIndices != 0 then return .kw "raw"
    let key := toString (← ppExpr t)
    if (← get).seen.contains key then return .ref key
    if ind.isRec && (← get).active.contains c then return .kw "raw"
    let tagKey := (← get).tagKey
    unless ← distinctKeys tagKey ind do return .kw "raw"
    modify fun s => { s with seen := s.seen.insert key, active := if ind.isRec then s.active.insert c else s.active }
    try
      -- enumerations: every constructor is nullary
      let mut allNullary := true
      for ctor in ind.ctors do
        let some (.ctorInfo ci) := env.find? ctor | return .kw "raw"
        if ci.numFields != 0 then allNullary := false
      if allNullary then
        let names := ind.ctors.map fun n => Sx.atom s!":{kebab n.getString!}"
        modify fun s => { s with types := s.types.push (key, .map [.atom ":kind", .atom ":enum", .atom ":module", .atom (quoteString (moduleOf env c)), .atom ":ctors", .vec names]) }
        return .ref key
      if !isStructure env c then
        let mut ctors : Array Sx := #[]
        for ctor in ind.ctors do
          let some (.ctorInfo ci) := env.find? ctor | return .kw "raw"
          let layout ← Compiler.LCNF.getCtorLayout ctor
          let ctorTy ← instantiateForall ci.type args[:ci.numParams]
          let (names, descs, invs) ← forallTelescopeReducing ctorTy fun fs _ => do
            let mut ns : Array Name := #[]
            let mut ds : Array Desc := #[]
            let mut dataFields : Array (Nat × Lean.Expr) := #[]
            let mut dataIdx : Nat := 0
            for h : i in [0:fs.size] do
              let f := fs[i]
              ns := ns.push (← f.fvarId!.getUserName)
              let fty ← f.fvarId!.getType
              if layout.fieldInfo[i]! matches .erased | .void then
                ds := ds.push (.kw "raw")
              else
                ds := ds.push (← descOf fty)
                dataFields := dataFields.push (dataIdx, f)
                dataIdx := dataIdx + 1
            let mut invs : Array Sx := #[]
            for h : i in [0:fs.size] do
              if layout.fieldInfo[i]! matches .erased | .void then
                let fty ← fs[i].fvarId!.getType
                if ← isProp fty then
                  let used := dataFields.filter fun (_, fv) => fty.containsFVar fv.fvarId!
                  if let some (decName, propStr) ← compileDecider (used.map (·.2)) fty then
                    let idxs := used.toList.map fun (idx, _) => Sx.atom (toString idx)
                    invs := invs.push (.vec [.atom s!"#'{internalName decName}", .vec idxs, .atom (quoteString propStr)])
            return (ns, ds, invs)
          let mut fields : Array Sx := #[]
          for h : i in [0:layout.fieldInfo.size] do
            let n := names[i]!
            let fname := if n.hasMacroScopes then (if names.size == 1 then "value" else s!"value{i}")
              else kebab (n.toString (escape := false))
            let name := Sx.atom s!":{fname}"
            let d := descs[i]!.toSx
            unless layout.fieldInfo[i] matches .erased | .void do
              modify fun s => { s with fields := s.fields.push descs[i]! }
            match layout.fieldInfo[i] with
            | .object j _ => fields := fields.push (.vec [name, .vec [.atom ":obj", .atom (toString j)], d])
            | .usize j => fields := fields.push (.vec [name, .vec [.atom ":obj", .atom (toString j)], d])
            | .scalar _ off _ => fields := fields.push (.vec [name, .vec [.atom ":scalar", .atom (toString off)], d])
            | .erased | .void => pure ()
          let info := layout.ctorInfo
          let ctorMap := [.atom ":name", .atom s!":{kebab ctor.getString!}", .atom ":tag", .atom (toString info.cidx),
            .atom ":size", .atom (toString (info.size + info.usize)), .atom ":ssize", .atom (toString info.ssize),
            .atom ":fields", .vec fields.toList] ++
            (if invs.isEmpty then [] else [.atom ":invariants", .vec invs.toList])
          ctors := ctors.push (Sx.map ctorMap)
        let sumMap := [.atom ":kind", .atom ":sum", .atom ":module", .atom (quoteString (moduleOf env c))] ++
          (if tagKey == "tag" then [] else [.atom ":tag-key", .atom s!":{tagKey}"]) ++
          [.atom ":ctors", .vec ctors.toList]
        modify fun s => { s with types := s.types.push (key, .map sumMap) }
        return .ref key
      let [ctor] := ind.ctors | return .kw "raw"
      let some (.ctorInfo ci) := env.find? ctor | return .kw "raw"
      let layout ← Compiler.LCNF.getCtorLayout ctor
      let fieldNames := getStructureFields env c
      let ctorTy ← instantiateForall ci.type args[:ci.numParams]
      let (fieldDescs, invs, rawInvs) ← forallTelescopeReducing ctorTy fun fs _ => do
        let mut ds : Array Desc := #[]
        let mut dataFields : Array (Nat × Lean.Expr) := #[]
        let mut dataIdx : Nat := 0
        for h : i in [0:fs.size] do
          let f := fs[i]
          let fty ← f.fvarId!.getType
          if layout.fieldInfo[i]! matches .erased | .void then
            ds := ds.push (.kw "raw")
          else
            ds := ds.push (← descOf fty)
            dataFields := dataFields.push (dataIdx, f)
            dataIdx := dataIdx + 1
        let mut invs : Array Sx := #[]
        let mut rawInvs : Array (Name × String) := #[]
        for h : i in [0:fs.size] do
          if layout.fieldInfo[i]! matches .erased | .void then
            let fty ← fs[i].fvarId!.getType
            if ← isProp fty then
              let used := dataFields.filter fun (_, fv) => fty.containsFVar fv.fvarId!
              if let some (decName, propStr) ← compileDecider (used.map (·.2)) fty then
                let idxs := used.toList.map fun (idx, _) => Sx.atom (toString idx)
                invs := invs.push (.vec [.atom s!"#'{internalName decName}", .vec idxs, .atom (quoteString propStr)])
                if used.size == 1 then rawInvs := rawInvs.push (decName, propStr)
        return (ds, invs, rawInvs)
      let mut relevant := 0
      let mut fields : Array Sx := #[]
      for h : i in [0:layout.fieldInfo.size] do
        let name := Sx.atom s!":{kebab (fieldNames[i]!.toString (escape := false))}"
        let d := fieldDescs[i]!.toSx
        unless layout.fieldInfo[i] matches .erased | .void do
          modify fun s => { s with fields := s.fields.push fieldDescs[i]! }
        match layout.fieldInfo[i] with
        | .object j _ => relevant := relevant + 1; fields := fields.push (.vec [name, .vec [.atom ":obj", .atom (toString j)], d])
        | .usize j => relevant := relevant + 1; fields := fields.push (.vec [name, .vec [.atom ":obj", .atom (toString j)], d])
        | .scalar _ off _ => relevant := relevant + 1; fields := fields.push (.vec [name, .vec [.atom ":scalar", .atom (toString off)], d])
        | .erased | .void => pure ()
      if relevant == 1 && !ind.isRec then
        for h : i in [0:layout.fieldInfo.size] do
          match layout.fieldInfo[i] with
          | .erased | .void => pure ()
          | _ =>
            modify fun s => { s with seen := s.seen.erase key }
            let d := rawInvs.foldl (fun acc (decName, propStr) => .subtype acc decName propStr) fieldDescs[i]!
            return .field1 s!":{kebab (fieldNames[i]!.toString (escape := false))}" d
      let info := layout.ctorInfo
      let structMap := [.atom ":kind", .atom ":struct", .atom ":module", .atom (quoteString (moduleOf env c)),
        .atom ":tag", .atom (toString info.cidx), .atom ":size", .atom (toString (info.size + info.usize)),
        .atom ":ssize", .atom (toString info.ssize), .atom ":fields", .vec fields.toList] ++
        (if invs.isEmpty then [] else [.atom ":invariants", .vec invs.toList])
      modify fun s => { s with types := s.types.push (key, .map structMap) }
      return .ref key
    finally
      if ind.isRec then
        modify fun s => { s with active := s.active.erase c }

structure PublicSig where
  /-- Per IR parameter: `some desc` for an argument of the public function,
      `none` for an erased one. -/
  params : Array (Option Desc)
  result : Desc

open Meta in
def publicSig (name : Name) (ps : Array Param) : MarshalM PublicSig := do
  let some ci := (← getEnv).find? name | throwError "unknown constant {name}"
  forallBoundedTelescope ci.type ps.size fun xs body => do
    if xs.size != ps.size then
      throwError "{name}: the IR has {ps.size} parameters but the type has {xs.size} binders"
    let body ← whnfR body
    let est? := body.getAppFn.constName? == some `EST.Out
    let io? := est? && body.getAppArgs[0]!.constName? != some ``Empty
    let mut params := #[]
    for h : i in [0:xs.size] do
      let x := xs[i]
      if !isRelevant ps[i]! || (est? && i + 1 == xs.size) then params := params.push none
      else
        let ldecl ← x.fvarId!.getDecl
        if ldecl.binderInfo.isInstImplicit then
          throwError "{name}: instance arguments are not supported in public functions"
        params := params.push (some (← descOf ldecl.type))
    if est? then
      let d ← descOf body.getAppArgs[2]!
      return { params, result := if io? then .io d else d }
    return { params, result := ← descOf body }

/-- A function on Clojure values that runs the internal function of `target`. -/
def emitPublic (head : Sx) (decls : Std.HashMap Name Decl) (target : Name) (sig : PublicSig) (kind : String := "defn") : Sx :=
  let argNames := (sig.params.toList.zipIdx).filterMap fun (d, i) => d.map fun _ => Sx.atom s!"a{i}"
  let callArgs := (sig.params.toList.zipIdx).map fun (d, i) =>
    match d with
    | some desc => rtCall "from-clj" [desc.toSx, .atom s!"a{i}"]
    | none => .atom "nil"
  let inner := if decls[target]?.any isConst then call (.atom "force") [.atom (internalName target)]
    else .list (.atom (internalName target) :: callArgs)
  .list [.atom s!"clojure.core/{kind}", head, .vec argNames, rtCall "to-clj" [sig.result.toSx, inner]]

def specVar (strip name : Name) : String := "lean-spec--" ++ publicName strip name

/-- The internal function of the extern `f` to the Clojure function `var`: it calls `var` on Clojure values, and
    `body?`, the Lean function that `var` replaces, when there is no such function or an argument is a `Char`
    that is no Clojure character. -/
def emitBridge (decls : Std.HashMap Name Decl) (f : Name) (ps : Array Param) (var : CljVar) (sig : PublicSig)
    (body? : Option Name) : Except String Sx := do
  if ps.size > 20 then throw s!"functions with more than 20 parameters are not supported: {f}"
  let quoted (s : String) := Sx.list [.atom "quote", .atom s]
  let fn := Sx.atom "f__"
  let params := sig.params.toList.zip (ps.toList.map fun p => Sx.atom (varName p.x))
  let args := params.filterMap fun (d, x) => d.map fun d => rtCall "to-clj" [d.toSx, x]
  let host := rtCall "from-clj" [sig.result.toSx,
    .list (if var.variadic then .atom "clojure.core/apply" :: fn :: args else fn :: args)]
  let find (runtime : String) := rtCall runtime [quoted var.ns, quoted var.name]
  let body ← match body? with
    | none => pure host
    | some body =>
      let some d := decls[body]? | throw s!"function was not collected: {body}"
      let lean := if isConst d then call (.atom "force") [.atom (internalName body)]
        else call (.atom (internalName body)) (ps.toList.map fun p => .atom (varName p.x))
      let checks := params.filterMap fun (d, x) =>
        d.bind fun d => if d.chars then some (rtCall "clj-chars?" [d.toSx, x]) else none
      let cond := if checks.isEmpty then fn else .list (.atom "clojure.core/and" :: fn :: checks)
      pure (.list [.atom "if", cond, host, lean])
  return .list [.atom "clojure.core/defn-", .atom (internalName f), paramVec ps,
    withBindings #[(fn, find (if body?.isSome then "clj-var" else "clj-function"))] body]

/-- Whether every value comes back from Clojure as it is: a hash map and a hash set do not keep the order of the
    Lean value, and other types have no Clojure values. The fields of a `ref` are those of `MarshalState`. -/
def Desc.roundTrips : Desc → Bool
  | .kw k => k != "raw"
  | .list d | .array d | .option d | .field1 _ d | .subtype d _ _ => d.roundTrips
  | .prod a b => a.roundTrips && b.roundTrips
  | .ref _ | .fin _ => true
  | .map .. | .set _ | .io _ => false

/-- Whether the arguments and the result of `spec` come back from Clojure as they are. -/
def replaces (spec : Name) : MetaM Bool := do
  let some d := findEnvDecl (← getEnv) spec | return false
  let (sig, st) ← (publicSig spec d.params).run { compileDeciders := false }
  return (sig.params.filterMap id).all (·.roundTrips) && sig.result.roundTrips && st.fields.all (·.roundTrips)

/-! ## Rendering -/

structure Output where
  /-- The emitted forms, without an `ns` form. -/
  forms : Array Sx
  /-- Public functions as (Lean name, Clojure name). -/
  publics : Array (Name × String)
  /-- The Lean functions with an emitted body. -/
  functions : Array Name
  externs : Array String

/-- The specifications that Clojure functions replace, with the externs to the functions. -/
def replacements (env : Environment) : Std.HashMap Name Name := Id.run do
  let mut found := {}
  for scheme in ["clj", "clj&"] do
    for (spec, target) in Leanfran.Csimp.replacements env scheme do
      let arity (c : Name) := (findEnvDecl env c).map (·.params.size)
      if (cljVarOf env target).isSome && (arity spec).isSome && arity spec == arity target then
        found := found.insert spec target
  return found

def generate (roots : Array Name) (strip : Name) (tagKey : String := "tag") : MetaM Output := do
  let env ← getEnv
  let subst := replacements env
  -- The Lean functions of the externs, which the compiler has put into the code that it compiled after a `@[csimp]` lemma.
  let bodies : Std.HashMap Name Name := subst.fold (init := {}) fun m spec target =>
    m.alter target fun
      | some other => some (if Name.lt other spec then other else spec)
      | none => some spec
  let leanTargets := roots.map fun r =>
    let t := csimpTarget env r
    if (cljVarOf env t).isSome then r else t
  let targets := (roots.zip leanTargets).map fun (r, t) => subst.getD r (subst.getD t t)
  let collected (env : Environment) (roots : Array Name) (subst : Std.HashMap Name Name) : MetaM (Array Decl) :=
    match collect env roots subst with
    | .ok ds => pure ds
    | .error e => throwError e
  let replaced ← collected env targets subst
  let bridged := replaced.filterMap fun d => (bodies[d.name]?).map fun body => (d.name, body)
  let original ← if bridged.isEmpty then pure #[] else collected env (leanTargets ++ bridged.map (·.2)) bodies
  let specs := reaches original subst
  let known : Std.HashSet Name := replaced.foldl (fun s d => s.insert d.name) {}
  let baseDecls := replaced ++ original.filter (fun d => !known.contains d.name && !specs.contains d.name) ++
    specDecls original specs
  let baseDeclMap := baseDecls.foldl (fun m d => m.insert d.name d) ({} : Std.HashMap Name Decl)
  let (bridges, pubForms, types, deciders) ← (do
      let mut bridges : Std.HashMap Name Sx := {}
      for d in baseDecls do
        if let .extern f ps .. := d then
          if let some var := cljVarOf env f then
            let body? := (bridged.find? (·.1 == f)).map fun (_, body) =>
              if specs.contains body then specName body else body
            match emitBridge baseDeclMap f ps var (← publicSig f ps) body? with
            | .ok sx => bridges := bridges.insert f sx
            | .error e => throwError e
      let mut acc := #[]
      for ((r, lean), t) in (roots.zip leanTargets).zip targets do
        let some d := findEnvDecl env r | throwError "unknown root {r}"
        let sig ← publicSig r d.params
        let hasSpec := subst.contains r || specs.contains lean
        if hasSpec then
          let body := if specs.contains lean then specName lean else lean
          acc := acc.push (emitPublic (.atom (specVar strip r)) baseDeclMap body sig "defn-")
        let spec := if hasSpec then s!" :lean/spec {specVar strip r}" else ""
        let paramsSx := Sx.vec (sig.params.toList.filterMap fun d => d.map Desc.toSx)
        let metaStr := "^{:lean/name " ++ quoteString (toString r) ++ spec ++
          " :lean/params " ++ paramsSx.flat ++
          " :lean/result " ++ sig.result.toSx.flat ++
          " :lean/module " ++ quoteString (moduleOf env r) ++ "} " ++ publicName strip r
        acc := acc.push (emitPublic (.atom metaStr) baseDeclMap t sig)
      let st ← get
      return (bridges, acc, st.types, st.deciders) : MarshalM _).run' { strip, tagKey }
  let env ← getEnv
  let decDecls ← if deciders.isEmpty then pure #[] else collected env deciders {}
  let decls := baseDecls ++ decDecls.filter fun d => !baseDeclMap.contains d.name
  let declMap := decls.foldl (fun m d => m.insert d.name d) ({} : Std.HashMap Name Decl)
  let tcSet := tailCycleMembers decls
  let mut externs : Array String := #[]
  for d in decls do
    if let .extern f .. := d then
      match externSymbol env f with
      | some s => unless (cljVar s).isSome || externs.contains s do externs := externs.push s
      | none => throwError "extern without a C symbol: {f}"
  let mut body : Array Sx := #[]
  let mut names : Array Sx := #[]
  for d in decls do
    match d with
    | .fdecl f ps .. =>
      names := names.push (.atom (internalName f))
      if tcSet.contains f && !ps.isEmpty then names := names.push (.atom (coreName f))
    | .extern f .. => if bridges.contains f then names := names.push (.atom (internalName f))
  for d in decls.reverse do
    if let some bridge := bridges[d.name]? then body := body.push bridge
    match emitDecl env declMap tcSet d with
    | .ok fs => body := body ++ fs.toArray
    | .error e => throwError e
  let header : Array Sx := #[
    rtCall "check-symbols!" [.vec (externs.toList.map fun s => .atom (quoteString s))]] ++
    (if names.isEmpty then #[] else #[.list (.atom "declare" :: names.toList)]) ++
    types.map (fun (k, sx) => rtCall "register-type!" [.atom (quoteString k), sx])
  return {
    forms := header ++ body ++ pubForms
    publics := roots.map fun r => (r, publicName strip r)
    functions := replaced.filterMap fun
      | .fdecl (f := f) .. => some f
      | .extern .. => none
    externs }

def renderForms (forms : Array Sx) : String :=
  "\n\n".intercalate (forms.toList.map (·.render 0)) ++ "\n"

def nsForm (ns : String) (publics : Array String) : Sx :=
  let refer := Sx.list [.atom ":refer-clojure", .atom ":exclude", .vec (publics.toList.map .atom)]
  .list [.atom "ns", .atom ns, refer, .list [.atom ":require", .vec [.atom rtNs]]]

end LeanClj
