import LeanZig.Marshal.Inspect

/-! # Public Zig types and functions

A generated type has its fields and the descriptor `leanfran_desc`, with which the runtime checks and converts its
values. A public function converts its arguments, calls the function of the IR and copies the result into memory of
the caller. -/

open Lean Lean.IR Leanfran.Marshal

namespace LeanZig

private structure Context where
  module : PublicModule
  ir : Emit.Output
  /-- The index of each type of this module. -/
  index : Std.HashMap String Nat
  /-- The groups of types that refer to each other, by type. -/
  cycles : Std.HashMap String Nat
  /-- The groups of types that contain each other without a slice between them. Such an occurrence is a pointer. -/
  nested : Std.HashMap String Nat

/-! ## Recursion -/

/-- The types of this module in `d`; without `slices`, those that a value of it contains itself. -/
private def Desc.types (slices : Bool) : Desc → List String
  | .named none ident => [ident]
  | .list a | .array a => if slices then a.types slices else []
  | .option a | .refined a .. => a.types slices
  | .prod a b | .except a b => a.types slices ++ b.types slices
  | _ => []

/-- The types on a cycle, each with the number of its group. -/
private def cyclesOf (types : Array TypeDef) (slices : Bool) : Std.HashMap String Nat := Id.run do
  let mut edges : Std.HashMap String (List String) := {}
  for t in types do
    edges := edges.insert t.ident
      ((t.kind.variants.flatMap (·.fields)).toList.flatMap fun f => f.desc.types slices)
  let mut out := {}
  for (group, i) in (SCC.scc (types.map (·.ident)).toList (edges.getD · [])).zipIdx do
    let cyclic := match group with
      | [a] => (edges.getD a []).contains a
      | _ => true
    if cyclic then for a in group do out := out.insert a i
  return out

private def sameGroup (groups : Std.HashMap String Nat) (owner? : Option String) (ident : String) : Bool :=
  match owner?.bind (groups[·]?), groups[ident]? with
  | some a, some b => a == b
  | _, _ => false

/-! ## Types and descriptors -/

private def typeRef (file? : Option String) (name : String) : String :=
  match file? with
  | some file => s!"@import({quoteZig file}).{ident name}"
  | none => ident name

/-- The type of a value in a field of `owner?`, or in a signature. -/
private def Context.type (c : Context) (owner? : Option String) : Desc → String
  | .nat => "lf.Nat" | .int => "lf.Int" | .bool => "bool" | .string => "[]const u8" | .char => "lf.Char"
  | .float => "f64" | .float32 => "f32" | .unit => "void" | .bytes => "lf.Bytes"
  | .uint w => s!"u{w}" | .sint w => s!"i{w}"
  | .fin n => s!"lf.Fin({n})"
  | .list a | .array a => "[]const " ++ c.type none a
  | .option a => "?" ++ c.type owner? a
  | .prod a b => "struct { " ++ c.type owner? a ++ ", " ++ c.type owner? b ++ " }"
  | .except e a => s!"lf.Except({c.type owner? e}, {c.type owner? a})"
  | .named file? name =>
    (if file?.isNone && sameGroup c.nested owner? name then "*const " else "") ++ typeRef file? name
  | .refined a .. => c.type owner? a

private def braces (x : String) : String := ".{ " ++ x ++ " }"

private def boundKeys : List (String × String) := [
  ("minimum", "min"), ("maximum", "max"), ("exclusiveMinimum", "exclusive_min"), ("exclusiveMaximum", "exclusive_max"),
  ("minLength", "min_len"), ("maxLength", "max_len"), ("minItems", "min_items"), ("maxItems", "max_items")]

private def Desc.hasBound (key : String) : Desc → Bool
  | .refined a .. => a.hasBound key
  | .string => key.endsWith "Length"
  | .list _ | .array _ => key.endsWith "Items"
  | .nat | .int | .fin _ | .uint _ | .sint _ => key.endsWith "imum"
  | _ => false

/-- The strictest limit of each kind. The runtime has no limits of floats and characters, for which the propositions
    alone count. -/
private def boundsCode (d : Desc) (bounds : Array (String × Int)) : Option String := do
  let entries := boundKeys.filterMap fun (key, field) => do
    guard (d.hasBound key)
    let limits := (bounds.filter (·.1 == key)).map (·.2)
    let first ← limits[0]?
    let upper := key.startsWith "max" || key == "exclusiveMaximum"
    let limit := limits.foldl (fun a b => if upper then min a b else max a b) first
    if key.endsWith "imum" then return s!".{field} = \"{limit}\""
    guard (0 ≤ limit && limit < 2 ^ 64)
    return s!".{field} = {limit}"
  guard !entries.isEmpty
  return braces (", ".intercalate entries)

private def Context.decider (c : Context) (i : Nat) : String :=
  let d := c.module.state.deciders[i]!
  let field := if d.anonymous then "" else s!".field = {quoteZig d.invariant.field}, "
  let message := " ".intercalate ((d.invariant.prop.split Char.isWhitespace).toStringList.filter (!·.isEmpty))
  braces (field ++ s!".message = {quoteZig s!"the proposition '{message}' is false"}, " ++
    s!".args = {Emit.fields (d.invariant.args.map toString)}, .decide = &decide_{i}")

private def Context.deciders (c : Context) (ids : Array Nat) : String :=
  if ids.isEmpty then "" else s!", .deciders = {Emit.fields (ids.map c.decider)}"

/-- The descriptor of a value in `owner?`. A type of the same cycle is a function, which the runtime calls late. -/
private def Context.desc (c : Context) (owner? : Option String) : Desc → String
  | .nat => ".nat" | .int => ".int" | .bool => ".bool_" | .string => ".string" | .char => ".char"
  | .float => ".float" | .float32 => ".float32" | .unit => ".unit" | .bytes => ".bytes"
  | .uint w => s!".uint{w}" | .sint w => s!".int{w}"
  | .fin n => braces (".fin = " ++ braces s!".bound = {n}")
  | .list a => braces (".list = &" ++ c.desc owner? a)
  | .array a => braces (".array = &" ++ c.desc owner? a)
  | .option a => braces (".option = &" ++ c.desc owner? a)
  | .prod a b => braces (".prod = " ++ braces s!".fst = &{c.desc owner? a}, .snd = &{c.desc owner? b}")
  | .except e a => braces (".except = " ++ braces s!".err = &{c.desc owner? e}, .ok = &{c.desc owner? a}")
  | .named file? name =>
    if file?.isNone && sameGroup c.cycles owner? name then braces s!".ref = &desc_{c.index[name]!}"
    else typeRef file? name ++ ".leanfran_desc"
  | .refined a i bounds =>
    let limits := ((boundsCode a bounds).map (", .bounds = " ++ ·)).getD ""
    braces (".subtype = " ++ braces (s!".inner = &{c.desc owner? a}{limits}" ++ c.deciders #[i]))

private def Context.field (c : Context) (owner : String) (f : Field) : String :=
  let slot := if f.slot.isEmpty then ".none" else braces s!".{f.slot} = {f.pos}"
  let bounds := ((boundsCode f.desc f.bounds).map (", .bounds = " ++ ·)).getD ""
  let indirect := if (c.type owner f.desc).startsWith "*" then ", .indirect = true" else ""
  braces <| s!".zig_name = {quoteZig f.ident}, .json_name = {quoteZig f.lean}, " ++
    s!".desc = {c.desc owner f.desc}, .slot = {slot}{bounds}{indirect}"

/-- The entries of a constructor in a descriptor, each on a line. -/
private def Context.layout (c : Context) (owner indent : String) (v : Variant) : String :=
  let entry (key value : String) := s!"{indent}.{key} = {value},\n"
  let rows (key : String) (xs : Array String) := if xs.isEmpty then "" else
    entry key ("&.{\n" ++ String.join (xs.toList.map fun x => s!"{indent}    {x},\n") ++ indent ++ "}")
  (if v.objCount == 0 then "" else entry "num_objs" (toString v.objCount)) ++
    (if v.scalarSize == 0 then "" else entry "scalar_size" (toString v.scalarSize)) ++
    (v.trivial?.map fun i => entry "trivial" (toString i)).getD "" ++
    rows "fields" (v.fields.map (c.field owner)) ++ rows "deciders" (v.deciders.map c.decider)

private def Context.typeCode (c : Context) (docs : Std.HashMap Name String) (t : TypeDef) : String := Id.run do
  let member (f : Field) := s!"{ident f.ident}: {c.type t.ident f.desc}"
  let name := s!"            .lean_name = {quoteZig t.schema},\n"
  let tag (v : Variant) := s!".zig_name = {quoteZig v.ident}, .json_name = {quoteZig v.lean}, .tag = {v.tag}"
  let variants (xs : Array String) :=
    "            .variants = &.{\n" ++ String.join (xs.toList.map (s!"                {·},\n")) ++ "            },\n"
  let (keyword, members, kind, entries) : String × Array String × String × String := match t.kind with
    | .record v => ("struct", v.fields.map member, "record", c.layout t.ident "            " v)
    | .enumeration vs => ("enum", vs.map (fun v => ident v.ident), "enum_", variants (vs.map fun v => braces (tag v)))
    | .sum vs => ("union(enum)", vs.map fun v => ident v.ident ++
          (if v.fields.isEmpty then "" else ": struct { " ++ Emit.commas (v.fields.map member) ++ " }"),
        "sum", variants <| vs.map fun v =>
          ".{\n                    " ++ tag v ++ ",\n" ++ c.layout t.ident "                    " v ++ "                }")
  let late := if c.cycles.contains t.ident then
      s!"\nfn desc_{c.index[t.ident]!}() lf.Desc \{\n    return {ident t.ident}.leanfran_desc;\n}\n"
    else ""
  return s!"\n/// `{commentText (t.lean.toString)}`\n{docs.getD t.lean ""}pub const {ident t.ident} = {keyword} \{\n" ++
    String.join (members.toList.map (s!"    {·},\n")) ++
    s!"\n    pub const leanfran_desc: lf.Desc = .\{\n        .{kind} = .\{\n{name}{entries}        },\n    };\n};\n{late}"

/-! ## Functions -/

/-- The function of a decider, which takes boxed objects that it owns. -/
private def Context.deciderCode (c : Context) (d : Decider) (i : Nat) : Except String String := do
  let mut args := #["h"]
  let mut drops := ""
  for (p, j) in d.params.zipIdx do
    let x := s!"args_[{j}]"
    if Emit.isLive p.ty then args := args.push (← Emit.unboxExpr p.ty x)
    else if !p.ty.isVoid then args := args.push "rt.box(0)"
    if !Emit.isLive p.ty || p.borrow || p.ty.isScalar then drops := drops ++ s!"    h.dec({x});\n"
  return s!"\nfn decide_{i}(h: *rt.Heap, args_: [*]const V) lf.Error!V \{\n" ++
    (if d.params.isEmpty then "    _ = args_;\n" else "") ++
    s!"    const r = try {c.ir.method d.invariant.decider}({Emit.commas args});\n{drops}    return rt.box(r);\n}\n"

private def Context.function (c : Context) (docs : Std.HashMap Name String) (names : Std.HashSet String) (f : PublicFn) (name : String)
    (method : String) : String := Id.run do
  let effect := f.effect
  let mut used := names
  let mut params := #[]
  let mut convert := ""
  let mut args := #["&h"]
  let mut drops := ""
  for ((param, p), i) in (f.params.zip f.target.params).zipIdx do
    let .value lean d := param | do
      unless p.ty.isVoid do args := args.push "rt.box(0)"
      continue
    let taken := used
    let x := choose (memberName lean) "_" fun s => isFileName s || taken.contains s
    used := used.insert x
    params := params.push s!"{ident x}: {c.type none d}"
    convert := convert ++ s!"    _ = t_0.push({quoteZig lean});\n" ++
      s!"    const a_{i} = try lf.toRepr(&h, {c.desc none d}, {ident x}, &t_0);\n    t_0.pop(1);\n"
    let live := Emit.isLive p.ty
    if live then args := args.push s!"a_{i}" else unless p.ty.isVoid do args := args.push "rt.box(0)"
    if !live then drops := drops ++ s!"    lf.drop(&h, a_{i});\n"
    else if p.borrow && !p.ty.isScalar then drops := drops ++ s!"    h.dec(a_{i});\n"
  let context := if effect == .pure then "lf.Call" else "lf.IoCall"
  let error := if effect == .io then "lf.IoError" else "lf.Error"
  let type := c.type none f.result
  let failure := if effect != .io then "" else
    "    if (rt.object.lean_obj_tag(t_1) != 0) {
        const t_2 = try rt.io.errorToString(&h, rt.object.lean_ctor_get(t_1, 0));
        if (cx.diag) |t_3| t_3.set(" ++ quoteZig (f.source.toString (escape := false)) ++ ", rt.string.bytes(t_2));
        h.dec(t_2);
        h.dec(t_1);
        h.checkLiveZero();
        return error.LeanIo;
    }\n"
  let result := if effect == .io || effect == .total then
      s!"lf.fromLean(&h, cx.gpa, {type}, {c.desc none f.result}, rt.object.lean_ctor_get(t_1, 0))"
    else s!"lf.fromRepr(&h, cx.gpa, {type}, {c.desc none f.result}, t_1)"
  return s!"\n/// `{commentText (f.source.toString)}`\n" ++
    s!"{docs.getD f.source ""}pub fn {ident name}({Emit.commas (#[s!"cx: {context}"] ++ params)}) {error}!{type} \{\n" ++
    s!"    var h: rt.Heap = {if effect == .pure then ".init(cx)" else ".initIo(cx)"};\n    defer h.deinit();\n" ++
    (if params.isEmpty then "" else "    var t_0: lf.PathBuf = .init();\n") ++ convert ++
    s!"    const t_1 = try {method}({Emit.commas args});\n{drops}{failure}" ++
    s!"    const t_4 = try {result};\n" ++ (if f.target.resultType.isScalar then "" else "    h.dec(t_1);\n") ++
    "    h.checkLiveZero();\n    return t_4;\n}\n"

/-- The declarations of the public types and functions. A function that a host function replaces, or that calls one,
    also has a copy `_spec_<name>`, which runs only Lean code. The array has the Lean and the Zig names of the copies. -/
def publicCode (module : PublicModule) (ir : Emit.Output) (docs : Std.HashMap Name String) : Except String (String × Array (Name × String)) := do
  let types := module.state.types
  let index := types.zipIdx.foldl (fun m (t, i) => m.insert t.ident i) {}
  let c : Context := {module, ir, index, cycles := cyclesOf types true, nested := cyclesOf types false}
  let mut names := module.functions.foldl (fun s f => s.insert f.ident) module.state.typeNames
  let mut functions := #[]
  let mut specs := #[]
  for f in module.functions do
    functions := functions.push (f, f.ident, ir.method f.source)
    if ir.replaced f.source then
      let taken := names
      let name := choose s!"_spec_{f.ident}" "_" taken.contains
      names := names.insert name
      functions := functions.push (f, name, ir.original f.source)
      specs := specs.push (f.source, name)
  let deciders ← module.state.deciders.mapIdxM fun i d => c.deciderCode d i
  let all := names
  let code := String.join <| (types.map (c.typeCode docs) ++
    functions.map (fun (f, name, method) => c.function docs all f name method) ++ deciders).toList
  return (code, specs)

/-! ## Functions of the host -/

/-- The types of a function of `Bool` and integers with a fixed size, with one entry for each parameter of the IR
    and none for a parameter that is no value. -/
structure ScalarSignature where
  params : Array (Option Desc)
  result : Desc

private def Desc.isScalar : Desc → Bool
  | .bool | .uint _ | .sint _ => true
  | _ => false

/-- The signature of `n`, if the host can have a function of the same type. -/
def scalarSignature? (n : Name) : MetaM (Option ScalarSignature) := withoutModifyingEnv do
  let env ← getEnv
  let some idx := env.getModuleIdxFor? n | return none
  let mod := env.header.moduleNames[idx.toNat]!
  let .ok api ← collectPublic mod mod #[] #[n] "" #[] {} | return none
  let #[f] := api.functions | return none
  let params := f.params.map fun | .value _ d => some d | _ => none
  unless f.effect == .pure && api.state.deciders.isEmpty && f.result.isScalar &&
    params.all (·.all Desc.isScalar) do return none
  return some {params, result := f.result}

/-- The code of the functions of the host with the signatures `signatures`. `output?` is the path of the generated
    file in the project, without which the paths of the host are those of `@import`. The IR has every integer as an
    unsigned one and a `Bool` as a byte. -/
def typedBridge (signatures : Std.HashMap Name ScalarSignature) (output? : Option String) : Emit.BridgeCode := fun name b => do
  let some s := signatures[b.spec]?
    | throw s!"the host function {b.file}#{b.function} cannot replace {b.spec}, which must be a pure function of Bool and integers with a fixed size"
  unless s.params.size == b.decl.params.size do
    throw s!"the host function {b.file}#{b.function} and {b.spec} have different numbers of parameters"
  let mut args := #[]
  let mut discards := ""
  for (d?, p) in s.params.zip b.decl.params do
    if p.ty.isVoid then continue
    let x := Emit.varName p.x
    match d? with
    | some .bool => args := args.push s!"{x} != 0"
    | some (.sint w) => args := args.push s!"@as(i{w}, @bitCast({x}))"
    | some _ => args := args.push x
    | none => discards := discards ++ s!"    _ = {x};\n"
  let file := (output?.map (relativeImport · b.file)).getD b.file
  let call := s!"@import({quoteZig file}).{ident b.function}({Emit.commas args})"
  let value := match s.result with
    | .bool => s!"@intFromBool({call})"
    | .sint w => s!"@as(u{w}, @bitCast({call}))"
    | _ => call
  return s!"fn {name}(h: *rt.Heap{Emit.params b.decl.params}) lf.Error!{Emit.zigType b.decl.resultType} \{\n" ++
    s!"    _ = h;\n{discards}    return {value};\n}\n"

end LeanZig
