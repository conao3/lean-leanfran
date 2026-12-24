import LeanCpp.EmitCpp
import LeanCpp.Marshal.Inspect

/-! The conversions between public C++ values, objects of the runtime and JSON.

Each Lean type has its own conversion functions, which generated code names after the Lean type. An
overload for the C++ type would not do: `UInt64` and `USize` are one C++ type on Linux and two on macOS. -/

open Lean Lean.IR
open Leanfran.Marshal
open LeanCpp.Emit (rt joinArgs line liveParam)

namespace LeanCpp.Marshal

def leanfran (s : String) : String := "::leanfran::" ++ s
def detail (s : String) : String := leanfran "detail::" ++ s
/-- A function of one `.cpp` file. They are in this namespace inside that of the module. -/
def impl (s : String) : String := s!"{implNamespace}::{s}"
def quoted (s : String) : String := Emit.quote s.toUTF8

/-- A name inside a named type or its namespace. -/
def qualified (ns name : String) : String := s!"::{ns}::{name}"

partial def Desc.cpp : Desc → String
  | .nat | .fin _ => leanfran "Nat"
  | .int => leanfran "Int"
  | .bool => "bool"
  | .string => "::std::string"
  | .char => leanfran "Char"
  | .float => "double"
  | .float32 => "float"
  | .unit => leanfran "Unit"
  | .bytes => leanfran "Bytes"
  | .uint w => s!"::std::uint{w}_t"
  | .sint w => s!"::std::int{w}_t"
  | .usize => "::std::size_t"
  | .isize => "::std::ptrdiff_t"
  | .list a | .array a => s!"::std::vector<{a.cpp}>"
  | .option a => s!"::std::optional<{a.cpp}>"
  | .prod a b => s!"::std::pair<{a.cpp}, {b.cpp}>"
  | .except e a => leanfran s!"Except<{e.cpp}, {a.cpp}>"
  | .named ns ident => qualified ns ident
  | .boxed ns ident => leanfran s!"Box<{qualified ns ident}>"
  | .refined a .. => a.cpp

/-- The part of the name of the conversion functions. The parts of a type have a fixed number of parts
    themselves, so two types never share a name. -/
private partial def Desc.mangled (typeIndex : String × String → Nat) : Desc → String
  | .nat => "nat" | .int => "int" | .bool => "bool" | .string => "string" | .char => "char"
  | .float => "float" | .float32 => "float32" | .unit => "unit" | .bytes => "bytes"
  | .uint w => s!"u{w}" | .sint w => s!"i{w}" | .usize => "usize" | .isize => "isize"
  | .list a => "list_" ++ a.mangled typeIndex
  | .array a => "array_" ++ a.mangled typeIndex
  | .option a => "option_" ++ a.mangled typeIndex
  | .prod a b => s!"pair_{a.mangled typeIndex}_{b.mangled typeIndex}"
  | .except e a => s!"except_{e.mangled typeIndex}_{a.mangled typeIndex}"
  | .fin n => s!"fin{n}"
  | .named ns ident => s!"type{typeIndex (ns, ident)}"
  | .boxed ns ident => s!"box{typeIndex (ns, ident)}"
  | .refined _ id _ => s!"subtype{id}"

/-- A Lean type that compiled code passes as a C++ number. -/
structure Word where
  /-- The type in compiled code. -/
  type : IRType
  /-- From and to the public type. -/
  lower : String → String
  raise : String → String

def Desc.word? : Desc → Option Word
  | .bool => some ⟨.uint8, fun x => s!"static_cast<::std::uint8_t>({x} ? 1 : 0)", fun x => s!"{x} != 0"⟩
  | .char => some ⟨.uint32, fun x => s!"static_cast<::std::uint32_t>({x}.value())",
      fun x => leanfran s!"Char(static_cast<char32_t>({x}))"⟩
  | .float => some ⟨.float, canonical "", canonical ""⟩
  | .float32 => some ⟨.float32, canonical "32", canonical "32"⟩
  | .uint 8 => some ⟨.uint8, id, id⟩
  | .uint 16 => some ⟨.uint16, id, id⟩
  | .uint 32 => some ⟨.uint32, id, id⟩
  | .uint _ => some ⟨.uint64, id, id⟩
  | .usize => some ⟨.usize, id, id⟩
  | .sint 8 => signed .uint8 "uint8_t" "int8_t"
  | .sint 16 => signed .uint16 "uint16_t" "int16_t"
  | .sint 32 => signed .uint32 "uint32_t" "int32_t"
  | .sint _ => signed .uint64 "uint64_t" "int64_t"
  | .isize => signed .usize "size_t" "ptrdiff_t"
  | _ => none
where
  /-- Every NaN has one pattern on both sides. -/
  canonical (suffix x : String) : String := rt s!"canonical_float{suffix}({x})"
  signed (type : IRType) (word number : String) : Option Word :=
    some ⟨type, fun x => s!"static_cast<::std::{word}>({x})", fun x => s!"static_cast<::std::{number}>({x})"⟩

/-- The type of a word in compiled code. -/
def wordType (t : IRType) : String := (Emit.typeName t).toOption.getD Emit.objType

def boxWord (t : IRType) (x : String) : String :=
  match t with
  | .uint32 => rt s!"lean_box_uint32({x})"
  | .uint64 => rt s!"lean_box_uint64({x})"
  | .usize => rt s!"lean_box_usize({x})"
  | .float => rt s!"lean_box_float({x})"
  | .float32 => rt s!"lean_box_float32({x})"
  | .uint8 | .uint16 => rt s!"lean_box({x})"
  | _ => x

def unboxWord (t : IRType) (x : String) : String :=
  match t with
  | .uint32 => rt s!"lean_unbox_uint32({x})"
  | .uint64 => rt s!"lean_unbox_uint64({x})"
  | .usize => rt s!"lean_unbox_usize({x})"
  | .float => rt s!"lean_unbox_float({x})"
  | .float32 => rt s!"lean_unbox_float32({x})"
  | .uint8 | .uint16 => s!"static_cast<{wordType t}>({rt "lean_unbox"}({x}))"
  | _ => x

structure Context where
  origin : Origin
  types : Array TypeDef
  index : Std.HashMap (String × String) Nat
  deciders : Array Decider

def Context.make (origin : Origin) (state : MarshalState) : Context :=
  let index := state.types.zipIdx.foldl (fun m (t, i) => m.insert (t.origin.ns, t.ident) i) {}
  { origin, types := state.types, index, deciders := state.proofBodies }

def Context.type? (c : Context) (n : String × String) : Option TypeDef :=
  c.index[n]?.bind (c.types[·]?)

/-- The C++ type of a parameter. -/
partial def Context.param (c : Context) (d : Desc) : String :=
  match d with
  | .string => "::std::string_view"
  | .refined a .. => c.param a
  | .unit => d.cpp
  | .named ns ident =>
    if (c.type? (ns, ident)).any (·.kind matches .enumeration _) then d.cpp else s!"const {d.cpp} &"
  | _ => if d.word?.isSome then d.cpp else s!"const {d.cpp} &"

/-- `<type> <name>` without a space after `&`. -/
def declare (type name : String) : String :=
  if type.endsWith "&" then type ++ name else s!"{type} {name}"

/-- The functions that the public code needs, in the order of their first use. `«decide i»` stands for
    the function of decider `i`, whose name is known after the generation of the functions. -/
structure GenState where
  known : Std.HashSet String := {}
  prototypes : Array String := #[]
  definitions : Array String := #[]
  deciders : Std.HashSet Nat := {}

abbrev Gen := ReaderT Context (StateM GenState)

def decidePlaceholder (i : Nat) : String := s!"«decide {i}»"

/-- Defines a function once. `body` can need further functions, and this one. -/
private def define (name result : String) (params : Array (String × String)) (body : Gen String) : Gen Unit := do
  if (← get).known.contains name then return
  modify fun s => { s with known := s.known.insert name }
  let body ← body
  -- A parameter that the body does not use has no name.
  let used (x : String) := (body.splitOn x).length > 1
  let list (names : Bool) := joinArgs (params.map fun (t, x) => if names && used x then declare t x else t)
  modify fun s => { s with
    prototypes := s.prototypes.push s!"{result} {name}({list false});\n"
    definitions := s.definitions.push s!"{result} {name}({list true}) \{\n{body}}\n" }

private def Desc.key (d : Desc) : Gen String := return d.mangled ((← read).index.getD · 0)

def lines (xs : Array String) (level := 1) : String :=
  String.join (xs.map fun s => if s.isEmpty then "\n" else line level s).toList

def pathType : String := s!"const {detail "Path"} &"
def field (path name : String) : String := s!"{path}.field({quoted name})"

private def hook (ns name : String) : String := qualified ns s!"leanfran_{name}"

/-! ## From C++ to Lean -/

/-- A checked argument of a decider or a constructor: an `Owned` variable, or a word. -/
structure Local where
  name : String
  word? : Option IRType := none

/-- The value as compiled code takes it with the type `t`, borrowed. -/
def Local.pass (x : Local) (t : IRType) : String :=
  match x.word? with
  | some w => if t.isScalar then x.name else boxWord w x.name
  | none => if t.isScalar then unboxWord t (x.name ++ ".get()") else x.name ++ ".get()"

/-- Throws the proposition unless decider `id` accepts the values. -/
private def decide (id : Nat) (xs : Array Local) (path : String) : Gen (Array String) := do
  let some d := (← read).deciders[id]? | return #[]
  modify fun s => { s with deciders := s.deciders.insert id }
  let mut out := #[]
  let mut args := #[]
  for (p, x) in d.params.zip xs do
    unless liveParam p do continue
    if x.word?.isNone && !p.ty.isScalar && !p.borrow then out := out.push (rt s!"lean_inc({x.name}.get());")
    args := args.push (x.pass p.ty)
  return out ++ #[s!"if ({impl (decidePlaceholder id)}({joinArgs args}) == 0) \{",
    s!"    {path}.fail({quoted d.invariant.prop});", "}"]

mutual

/-- An expression of the type `rt::Owned` that throws `ValidationError` for a value that Lean rejects. -/
partial def box (d : Desc) (x path : String) : Gen String := do
  match d with
  | .named ns _ => return rt s!"Owned({rt "Obj"}\{{hook ns "box"}({x}, {path})})"
  | .boxed ns _ => return rt s!"Owned({rt "Obj"}\{{hook ns "box"}({detail "present"}({x}, {path}), {path})})"
  | _ =>
    let name := "box_" ++ (← d.key)
    define name (rt "Owned") #[((← read).param d, "value"), (pathType, "path")] (boxBody d)
    return s!"{impl name}({x}, {path})"

private partial def boxBody (d : Desc) : Gen String := do
  let owned := rt "Owned"
  if let some w := d.word? then return line 1 s!"return {owned}({boxWord w.type (w.lower "value")});"
  let nat := #["const ::std::optional<::std::uint64_t> word = value.to_uint64();",
    s!"return {owned}(word ? {rt "lean_uint64_to_nat"}(*word) : {rt "mk_nat"}(value.magnitude()));"]
  match d with
  | .nat => return lines nat
  | .fin n =>
    let bound := if n < 2 ^ 64 then leanfran s!"Nat(::std::uint64_t\{{n}U})" else leanfran s!"Nat::parse(\"{n}\")"
    return lines (#[s!"if (value >= {bound}) \{", s!"    path.fail(\"expected a natural number below {n}\");", "}"] ++ nat)
  | .int => return lines #["const ::std::optional<::std::int64_t> word = value.to_int64();",
      s!"return {owned}(word ? {rt "int64_to_int"}(*word) : {rt "mk_int"}(value.big()));"]
  | .string => return lines #["::std::size_t length = 0;",
      s!"if (!{rt "validate_utf8"}(value, length)) \{", "    path.fail(\"the text is not UTF-8\");", "}",
      s!"return {owned}({rt "mk_string"}(value, length));"]
  | .bytes => return lines #[
      s!"return {owned}({rt "mk_byte_array"}(\{reinterpret_cast<const char *>(value.data()), value.size()}));"]
  | .unit => return line 1 s!"return {owned}();"
  | .list a | .array a =>
    let item ← box a "value[i]" "path.item(i)"
    let result := if d matches .list _ then s!"return {owned}({rt "lean_array_to_list"}(items.release()));" else "return items;"
    return lines #[s!"{owned} items({rt "alloc_array"}(0, value.size()));",
      "for (::std::size_t i = 0; i < value.size(); ++i) {",
      s!"    {rt "array_data"}(items.get())[i] = {item}.release();",
      s!"    {rt "as"}<{rt "ArrayObject"}>(items.get())->size = i + 1;", "}", result]
  | .option a => return lines #["if (!value) {", s!"    return {owned}();", "}",
      s!"return {owned}({rt "mk_ctor1"}(1, {← box a "*value" (field "path" "value")}.release()));"]
  | .prod a b => return lines #[s!"{owned} fst = {← box a "value.first" (field "path" "fst")};",
      s!"{owned} snd = {← box b "value.second" (field "path" "snd")};",
      s!"return {owned}({rt "mk_ctor2"}(0, fst.release(), snd.release()));"]
  | .except e a => return lines #["if (value.valueless_by_exception()) {", "    path.fail(\"the value was lost in an exception\");", "}",
      "if (value.is_ok()) {",
      s!"    return {owned}({rt "mk_ctor1"}(1, {← box a "value.value()" (field "path" "value")}.release()));", "}",
      s!"return {owned}({rt "mk_ctor1"}(0, {← box e "value.error()" (field "path" "error")}.release()));"]
  | .refined a id _ => return lines (#[s!"{owned} base = {← box a "value" "path"};"] ++
      (← decide id #[{ name := "base" }] "path") ++ #["return base;"])
  | _ => return ""

end

/-! ## From Lean to C++ -/

mutual

/-- The value of a borrowed object. -/
partial def unbox (d : Desc) (x path : String) : Gen String := do
  match d with
  | .named ns _ => return s!"{hook ns "unbox"}({detail "Tag"}<{d.cpp}>(), ({x}).bits, {path})"
  | .boxed ns ident => return s!"{d.cpp}({← unbox (.named ns ident) x path})"
  | .refined a .. => unbox a x path
  | .fin _ => unbox .nat x path
  | _ =>
    if let some w := d.word? then return w.raise (unboxWord w.type x)
    let name := "unbox_" ++ (← d.key)
    define name d.cpp #[(rt "Obj", "object"), (pathType, "path")] (unboxBody d)
    return s!"{impl name}({x}, {path})"

private partial def unboxBody (d : Desc) : Gen String := do
  let get (i : Nat) := rt s!"lean_ctor_get(object, {i})"
  let scalar := rt "lean_is_scalar(object)"
  match d with
  | .nat => return lines #[s!"return {scalar} ? {d.cpp}(::std::uint64_t\{{rt "lean_unbox"}(object)}) : {d.cpp}({rt "nat_value"}(object));"]
  | .int => return lines #[s!"return {scalar} ? {d.cpp}({rt "scalar_to_int64"}(object)) : {d.cpp}({rt "int_value"}(object));"]
  | .string => return lines #[s!"return ::std::string({rt "string_view_of"}(object));"]
  | .bytes => return lines #[s!"return {d.cpp}({d.cpp}::View({rt "byte_data"}(object), {rt "array_size"}(object)));"]
  | .unit => return line 1 "return {};"
  | .list a => return lines #[s!"{d.cpp} items;",
      s!"for (; !{scalar}; object = {get 1}) \{",
      s!"    items.push_back({← unbox a (get 0) "path.item(items.size())"});", "}", "return items;"]
  | .array a => return lines #[s!"{d.cpp} items;", s!"const ::std::size_t size = {rt "array_size"}(object);",
      "items.reserve(size);", "for (::std::size_t i = 0; i < size; ++i) {",
      s!"    items.push_back({← unbox a (rt "array_data(object)[i]") "path.item(i)"});", "}", "return items;"]
  | .option a => return lines #[s!"if ({scalar}) \{", "    return ::std::nullopt;", "}",
      s!"return {d.cpp}(::std::in_place, {← unbox a (get 0) (field "path" "value")});"]
  | .prod a b => return lines #[s!"return {d.cpp}({← unbox a (get 0) (field "path" "fst")}, {← unbox b (get 1) (field "path" "snd")});"]
  | .except e a => return lines #[s!"if ({rt "lean_obj_tag"}(object) == 0) \{",
      s!"    return {d.cpp}::error({← unbox e (get 0) (field "path" "error")});", "}",
      s!"return {d.cpp}::ok({← unbox a (get 0) (field "path" "value")});"]
  | _ => return ""

end

/-! ## JSON -/

/-- A statement that appends `text` to `out`. -/
def append (text : String) : String := s!"out.append({quoted text});"

mutual

/-- A statement that appends the JSON of a checked value to `out`. -/
partial def write (d : Desc) (x path : String) : Gen String := do
  match d with
  | .named ns _ => return s!"{hook ns "write"}(out, {x}, {path});"
  | .boxed ns _ => return s!"{hook ns "write"}(out, *{x}, {path});"
  | .refined a .. => write a x path
  | .nat | .fin _ | .int => return s!"out.append(({x}).to_string());"
  | .bool => return s!"out.append({x} ? \"true\" : \"false\");"
  | .unit => return append "null"
  | .string => return s!"{detail "write_string"}(out, {x});"
  | .char => return s!"{detail "write_char"}(out, {x});"
  | .bytes => return s!"{detail "write_bytes"}(out, {x});"
  | .float => return s!"{detail "write_double"}(out, {x}, {path});"
  | .float32 => return s!"{detail "write_float"}(out, {x}, {path});"
  | .uint _ | .usize => return s!"{detail "write_unsigned"}(out, {x});"
  | .sint _ | .isize => return s!"{detail "write_signed"}(out, {x});"
  | _ =>
    let name := "write_" ++ (← d.key)
    define name "void" #[("::std::string &", "out"), ((← read).param d, "value"), (pathType, "path")] (writeBody d)
    return s!"{impl name}(out, {x}, {path});"

private partial def writeBody (d : Desc) : Gen String := do
  match d with
  | .list a | .array a => return lines #["out.push_back('[');", "for (::std::size_t i = 0; i < value.size(); ++i) {",
      "    if (i != 0) {", "        out.push_back(',');", "    }", s!"    {← write a "value[i]" "path.item(i)"}", "}", "out.push_back(']');"]
  | .option a => return lines #["if (!value) {", s!"    {append "{}"}", "    return;", "}", append "{\"value\":",
      ← write a "*value" (field "path" "value"), "out.push_back('}');"]
  | .prod a b => return lines #[append "{\"fst\":", ← write a "value.first" (field "path" "fst"),
      append ",\"snd\":", ← write b "value.second" (field "path" "snd"), "out.push_back('}');"]
  | .except e a => return lines #["if (value.is_ok()) {", s!"    {append "{\"value\":"}",
      s!"    {← write a "value.value()" (field "path" "value")}", "} else {", s!"    {append "{\"error\":"}",
      s!"    {← write e "value.error()" (field "path" "error")}", "}", "out.push_back('}');"]
  | _ => return ""

end

/-- The reader for the fields of an object. -/
def names (xs : Array String) : String := "{" ++ joinArgs (xs.map quoted) ++ "}"

mutual

/-- The value of a `Json`. Conditions and bounds are checked later, when it is boxed. -/
partial def readJson (d : Desc) (x path : String) : Gen String := do
  let call (method : String) (limits : Array String := #[]) := s!"{x}.read_{method}({joinArgs (#[path] ++ limits)})"
  let narrow (e : String) := s!"static_cast<{d.cpp}>({e})"
  match d with
  | .named ns _ => return s!"{hook ns "read"}({detail "Tag"}<{d.cpp}>(), {x}, {path})"
  | .boxed ns ident => return s!"{d.cpp}({← readJson (.named ns ident) x path})"
  | .refined a .. => readJson a x path
  | .nat | .fin _ => return call "nat"
  | .int => return call "int"
  | .bool => return call "bool"
  | .string => return call "string"
  | .char => return call "char"
  | .bytes => return call "bytes"
  | .float => return call "double"
  | .float32 => return call "float"
  | .uint w => return narrow (call "unsigned" #[s!"UINT{w}_MAX"])
  | .usize => return narrow (call "unsigned" #["UINT64_MAX"])
  | .sint w => return narrow (call "signed" #[s!"INT{w}_MIN", s!"INT{w}_MAX"])
  | .isize => return narrow (call "signed" #["INT64_MIN", "INT64_MAX"])
  | _ =>
    let name := "read_" ++ (← d.key)
    define name d.cpp #[(s!"const {detail "Json"} &", "json"), (pathType, "path")] (readBody d)
    return s!"{impl name}({x}, {path})"

private partial def readBody (d : Desc) : Gen String := do
  match d with
  | .unit => return lines #["json.read_unit(path);", "return {};"]
  | .list a | .array a => return lines #[s!"{d.cpp} items;", s!"for (const {detail "Json"} &item : json.read_array(path)) \{",
      s!"    items.push_back({← readJson a "item" "path.item(items.size())"});", "}", "return items;"]
  | .option a => return lines #[s!"const {detail "Json"} *const item = json.read_option(path);",
      "if (item == nullptr) {", "    return ::std::nullopt;", "}",
      s!"return {d.cpp}(::std::in_place, {← readJson a "(*item)" (field "path" "value")});"]
  | .prod a b => return lines #[s!"const auto fields = json.read_object(path, {names #["fst", "snd"]});",
      s!"return {d.cpp}({← readJson a "(*fields[0])" (field "path" "fst")}, {← readJson b "(*fields[1])" (field "path" "snd")});"]
  | .except e a => return lines #[s!"const auto choice = json.read_choice(path, {names #["error", "value"]});",
      "if (choice.index == 0) {", s!"    return {d.cpp}::error({← readJson e "(*choice.fields)" (field "path" "error")});", "}",
      s!"return {d.cpp}::ok({← readJson a "(*choice.fields)" (field "path" "value")});"]
  | _ => return ""

end

/-! ## Named types -/

/-- The object of a constructor. `path` is that of the fields. -/
private def boxVariant (v : Variant) (get : Field → String) (path : String) (level : Nat) : Gen String := do
  let ctx ← read
  let mut out := #[]
  let mut locals : Array Local := #[]
  for (f, i) in v.fields.zipIdx do
    let name := s!"x{i}"
    let direct := f.slot != "obj" && f.slot != "none" && v.trivial? != some i && v.proofs.all fun p =>
      ((p.id?.bind (ctx.deciders[·]?)).bind (·.params[i]?)).all fun p => !liveParam p || p.ty.isScalar
    match if direct then f.desc.word? else none with
    | some w =>
      out := out.push s!"const {wordType w.type} {name} = {w.lower (get f)};"
      locals := locals.push { name, word? := some w.type }
    | none =>
      out := out.push s!"{rt "Owned"} {name} = {← box f.desc (get f) (field path f.path)};"
      locals := locals.push { name }
  for p in v.proofs do
    if let some id := p.id? then
      let own := if p.invariant.field.isEmpty then path else field path p.invariant.field
      out := out ++ (← decide id locals own)
  if let some i := v.trivial? then return lines (out.push s!"return x{i}.release().bits;") level
  if v.objCount == 0 && v.scalarSize == 0 then return lines (out.push s!"return {rt "lean_box"}({v.tag}).bits;") level
  out := out.push s!"const {rt "Obj"} result = {rt "lean_alloc_ctor"}({v.tag}, {v.objCount}, {v.scalarSize});"
  for i in [0:v.objCount] do
    let value := match v.fields.zipIdx.find? fun (f, _) => f.slot == "obj" && f.pos == i with
      | some (_, j) => s!"x{j}.release()"
      | none => rt "lean_box(0)"
    out := out.push s!"{rt "lean_ctor_set"}(result, {i}, {value});"
  for (f, x) in v.fields.zip locals do
    if let some type := slotType? f.slot then
      out := out.push s!"{rt "set_ctor_scalar"}<{wordType type}>(result, {f.pos}, {x.pass type});"
  return lines (out.push "return result.bits;") level
where
  slotType? : String → Option IRType
    | "u8" => some .uint8 | "u16" => some .uint16 | "u32" => some .uint32 | "u64" => some .uint64
    | "usize" => some .usize | "f64" => some .float | "f32" => some .float32 | _ => none

private def unboxVariant (v : Variant) (path : String) : Gen (Array String) :=
  v.fields.zipIdx.mapM fun (f, i) => do
    let path := field path f.path
    if v.trivial? == some i then return ← unbox f.desc "object" path
    if f.slot == "none" then return ← unbox f.desc (rt "lean_box(0)") path
    let some type := boxVariant.slotType? f.slot | unbox f.desc (rt s!"lean_ctor_get(object, {f.pos})") path
    let value := rt s!"ctor_scalar<{wordType type}>(object, {f.pos})"
    if let some w := f.desc.word? then return w.raise value
    unbox f.desc s!"{rt "Owned"}({boxWord type value}).get()" path

private def writeVariant (v : Variant) (get : Field → String) (path : String) : Gen (Array String) := do
  let mut out := #[]
  for (f, i) in v.fields.zipIdx do
    let key := (Json.str f.path).compress
    out := out.push (append s!"{if i == 0 then "{" else ","}{key}:")
    out := out.push (← write f.desc (get f) (field path f.path))
  return out.push (append (if v.fields.isEmpty then "{}" else "}"))

private def readVariant (v : Variant) (json path : String) : Gen (String × Array String) := do
  let keys := s!"{json}read_object({path}, {names (v.fields.map (·.path))});"
  let start := if v.fields.isEmpty then s!"static_cast<void>({keys.dropEnd 1});" else s!"const auto fields = {keys}"
  return (start, ← v.fields.zipIdx.mapM fun (f, i) => readJson f.desc s!"(*fields[{i}])" (field path f.path))

/-- Compilers are only required to support literals of 65536 bytes. -/
private def longLiteral (s : String) (level : Nat) : String :=
  let bytes := s.toUTF8
  let size := 16384
  let chunks := (Array.range ((bytes.size + size - 1) / size)).map fun i =>
    Emit.quote (bytes.extract (i * size) ((i + 1) * size))
  if chunks.size ≤ 1 then line level s!"return {quoted s};"
  else lines (#["::std::string text;"] ++ chunks.map (s!"text.append({·});") ++ #["return text;"]) level

/-- The declarations of the functions that generated files and `json.hpp` call for a type. -/
def hookPrototypes (c : Context) (t : TypeDef) : Array (String × String) :=
  let d := Desc.named t.origin.ns t.ident
  let value := declare (c.param d) "value"
  let path := pathType ++ "path"
  let tag := s!"{detail "Tag"}<{d.cpp}>"
  #[("box", s!"::std::uintptr_t leanfran_box({value}, {path})"),
    ("unbox", s!"{d.cpp} leanfran_unbox({tag}, ::std::uintptr_t bits, {path})"),
    ("check", s!"void leanfran_check({value}, {path})"),
    ("write", s!"void leanfran_write(::std::string &out, {value}, {path})"),
    ("read", s!"{d.cpp} leanfran_read({tag}, const {detail "Json"} &json, {path})"),
    ("schema", s!"::std::string leanfran_schema({tag}, {leanfran "SchemaDialect"} dialect)")]

def TypeKind.checked (k : TypeKind) : Bool := k.variants.any (!·.proofs.isEmpty)

/-- Whether `text` has the variable `x`, and not only a member, a qualified name or a string literal with this name. -/
private def mentions (text x : String) : Bool :=
  let code := ((text.replace "\\\\" "").replace "\\\"" "").splitOn "\""
  (code.zipIdx.filter fun (_, i) => i % 2 == 0).any fun (part, _) =>
    let pieces := part.splitOn x
    let word (c : Char) := c.isAlphanum || c == '_'
    (pieces.zip (pieces.drop 1)).any fun (before, after) =>
      !(before.toList.getLast?.any fun c => word c || c == '.' || c == ':' || c == '>') &&
        !(after.toList.head?.any fun c => word c || c == ':')

/-- `declaration` of the variable `x`, unless `text` does not use it, and `text`. -/
private def withVariable (x declaration text : String) : String :=
  if mentions text x then declaration ++ text else text

/-- `case` blocks for the variants. -/
private def cases (vs : Array Variant) (f : Variant → Nat → Gen String) : Gen String := do
  let bodies ← vs.zipIdx.mapM fun (v, i) => return line 1 s!"case {i}: \{" ++ (← f v i) ++ line 1 "}"
  return String.join bodies.toList

private def withObject (text : String) : String :=
  withVariable "object" (line 1 s!"const {rt "Obj"} object\{bits};") text
def access : String := detail "Access"

/-- The body of the function `leanfran_<name>` of a structure. -/
private def recordHook (type name : String) (v : Variant) : Gen String := do
  let checked := !v.proofs.isEmpty
  let get (f : Field) := if checked then s!"value.{f.ident}()" else s!"value.{f.ident}"
  let make (xs : Array String) :=
    if checked then s!"return {access}::make<{type}>({joinArgs xs});" else s!"return {type}\{{joinArgs xs}};"
  match name with
  | "box" => boxVariant v get "path" 1
  | "unbox" => return withObject <| line 1 (make (← unboxVariant v "path"))
  | "write" => return lines (← writeVariant v get "path")
  | _ =>
    let (start, read) ← readVariant v "json." "path"
    return lines #[start, make read]

private def enumerationHook (type name : String) (vs : Array Variant) : String :=
  match name with
  | "box" => lines #["const auto tag = static_cast<::std::uint32_t>(value);", s!"if (tag >= {vs.size}U) \{",
      "    path.fail(\"unknown enumerator\");", "}", s!"return {rt "lean_box"}(tag).bits;"]
  | "unbox" => withObject <| line 1 s!"return static_cast<{type}>({rt "lean_obj_tag"}(object));"
  | "write" =>
    let one (v : Variant) := #[s!"case {type}::{v.ident}:", s!"    {append (Json.str v.name).compress}", "    return;"]
    lines (#["switch (value) {"] ++ vs.flatMap one ++ #["}"])
  | _ => line 1 s!"return static_cast<{type}>(json.read_name(path, {names (vs.map (·.name))}));"

/-- The body of the function `leanfran_<name>` of an inductive type whose constructors have fields. -/
private def sumHook (type name : String) (vs : Array Variant) : Gen String := do
  let factory (i : Nat) (v : Variant) (xs : Array String) :=
    s!"return {access}::make<{type}>(::std::in_place_index<{i}>, {type}::{v.type}\{{joinArgs xs}});"
  let state := line 1 s!"const auto &state = {access}::state(value);" ++ line 1 "switch (state.index()) {"
  let get (f : Field) := "fields." ++ f.ident
  let withInner (v : Variant) (level : Nat) (text : String) :=
    withVariable "inner" (line level s!"const {detail "Path"} inner = path.constructor({quoted v.name});") text
  let withFields (v : Variant) (i : Nat) (text : String) :=
    withVariable "fields" (line 2 s!"const auto &fields = *::std::get_if<{i}>(&state);") (withInner v 2 text)
  let otherwise (s : String) := line 1 "default:" ++ line 2 s ++ line 1 "}"
  let unboxed (v : Variant) (i level : Nat) : Gen String := do
    return withInner v level (line level (factory i v (← unboxVariant v "inner")))
  match name with
  | "box" =>
    let body ← cases vs fun v i => return withFields v i (← boxVariant v get "inner" 2)
    return state ++ body ++ otherwise "path.fail(\"the value was lost in an exception\");"
  | "unbox" =>
    if h : vs.size = 1 then return withObject (← unboxed vs[0] 0 1)
    let body ← cases vs fun v i => unboxed v i 2
    return withObject <| line 1 s!"switch ({rt "lean_obj_tag"}(object)) \{" ++ body ++ otherwise (rt "unreachable();")
  | "write" =>
    let body ← cases vs fun v i => do
      let name := (Json.str v.name).compress
      if v.fields.isEmpty then return lines #[append name, "return;"] 2
      let fields ← writeVariant v get "inner"
      return withFields v i <|
        lines (#[append ("{" ++ name ++ ":")] ++ fields ++ #["out.push_back('}');", "return;"]) 2
    return state ++ body ++ otherwise "return;"
  | _ =>
    let bare := String.join (vs.map fun v => if v.fields.isEmpty then "1" else "0").toList
    let body ← cases vs fun v i => do
      if v.fields.isEmpty then return line 2 (factory i v #[])
      let (start, read) ← readVariant v "choice.fields->" "inner"
      return withInner v 2 (lines #[start, factory i v read] 2)
    return line 1 s!"const auto choice = json.read_constructor(path, {names (vs.map (·.name))}, \"{bare}\");" ++
      line 1 "switch (choice.index) {" ++ body ++ otherwise (rt "unreachable();")

private def schemaBody (schema : Array (String × String)) : String :=
  let one := fun (dialect, text) =>
    line 1 s!"case {leanfran "SchemaDialect"}::{dialect}: \{" ++ longLiteral text 2 ++ line 1 "}"
  line 1 "switch (dialect) {" ++ String.join (schema.map one).toList ++ line 1 "}" ++
    line 1 "throw ::std::invalid_argument(\"unknown dialect of JSON Schema\");"

/-- The definitions of `hookPrototypes`, for the namespace of the type. -/
def hooks (t : TypeDef) (schema : Array (String × String)) : Gen String := do
  let type := qualified t.origin.ns t.ident
  let mut out := ""
  for (name, prototype) in hookPrototypes (← read) t do
    let text ← match name with
      | "check" => pure (line 1 s!"static_cast<void>({rt "Owned"}({rt "Obj"}\{leanfran_box(value, path)}));")
      | "schema" => pure (schemaBody schema)
      | _ => match t.kind with
        | .record v => recordHook type name v
        | .enumeration vs => pure (enumerationHook type name vs)
        | .sum vs => sumHook type name vs
    -- A parameter that the function does not use has no name.
    let unused := ["path", "bits", "json", "value"].filter fun x => !mentions text x
    let prototype := unused.foldl (fun p x => ["," , ")"].foldl
      (fun p stop => (p.replace s!" &{x}{stop}" s!" &{stop}").replace s!" {x}{stop}" stop) p) prototype
    out := out ++ prototype ++ " {\n" ++ text ++ "}\n\n"
  return out

end LeanCpp.Marshal
