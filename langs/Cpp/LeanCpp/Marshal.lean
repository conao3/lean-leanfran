import LeanCpp.EmitCpp
import LeanCpp.Marshal.Convert
import LeanCpp.Marshal.Schema
import LeanCpp.RuntimeExterns

/-! The public header and the source of a C++ module. -/

open Lean Lean.IR Meta
open Leanfran.Marshal
open LeanCpp.Emit (rt joinArgs line liveParam)

namespace LeanCpp.Marshal

/-! ## Declarations of types -/

private def jsonMembers (type : String) : String :=
  lines #["", "[[nodiscard]] ::std::string to_json() const;",
    s!"[[nodiscard]] static {type} from_json(::std::string_view json);",
    "[[nodiscard]] static ::std::string",
    s!"json_schema({leanfran "SchemaDialect"} dialect = {leanfran "SchemaDialect"}::Draft2020_12);",
    s!"// Throws `{leanfran "ValidationError"}` when Lean would reject the value.", "void validate() const;"]

private def equality (type : String) (level := 1) : String :=
  line level s!"friend bool operator==(const {type} &, const {type} &) = default;"

/-- Whether a public value of the type has the size of a register. -/
private def Context.small (c : Context) : Desc → Bool
  | .refined a .. => c.small a
  | .named ns ident => (c.type? (ns, ident)).any (·.kind matches .enumeration _)
  | .unit => true
  | d => d.word?.isSome

private def Context.structFields (c : Context) (v : Variant) (level : Nat) (defaults : Bool) : String :=
  lines (level := level) <| v.fields.map fun f =>
    s!"{f.desc.cpp} {f.ident}{if defaults && c.small f.desc then "{}" else ""};"

private def params (v : Variant) : String := joinArgs (v.fields.map fun f => s!"{f.desc.cpp} {f.ident}")

private def Context.moved (c : Context) (f : Field) : String :=
  if c.small f.desc then f.ident else s!"::std::move({f.ident})"

private def friendAccess : String := line 1 s!"friend struct {access};"

private def Context.declaration (c : Context) (docs : Std.HashMap Name String) (t : TypeDef) : String :=
  let type := t.ident
  let comment := s!"// Lean: {t.lean}\n" ++ docs.getD t.lean ""
  comment ++ match t.kind with
  | .enumeration vs =>
    let width := if vs.size ≤ 256 then 8 else if vs.size ≤ 65536 then 16 else 32
    s!"enum class {type} : ::std::uint{width}_t \{\n" ++ lines (vs.map (·.ident ++ ",")) ++ "};\n"
  | .record v =>
    if v.proofs.isEmpty then
      s!"struct {type} \{\n" ++ c.structFields v 1 true ++ jsonMembers type ++ "\n" ++ equality type ++ "};\n"
    else
      let explicit := if v.fields.size == 1 then "explicit " else ""
      let accessor (f : Field) :=
        let result := if c.small f.desc then f.desc.cpp ++ " " else s!"const {f.desc.cpp} &"
        s!"[[nodiscard]] {result}{f.ident}() const noexcept \{ return {f.ident}_; }"
      s!"class {type} \{\n  public:\n" ++
        (if v.fields.isEmpty then "" else line 1 s!"{type}() = delete;") ++
        lines #[s!"// Throws `{leanfran "ValidationError"}` when Lean would reject the value.",
          s!"{explicit}{type}({params v});", ""] ++
        lines (v.fields.map accessor) ++ jsonMembers type ++ "\n" ++ equality type ++ "\n  private:\n" ++ friendAccess ++
        line 1 s!"{type}({joinArgs (#[detail "Raw"] ++ v.fields.map fun f => s!"{f.desc.cpp} {f.ident}")});" ++
        (if v.fields.isEmpty then "" else "\n") ++ lines (v.fields.map fun f => s!"{f.desc.cpp} {f.ident}_;") ++ "};\n"
  | .sum vs =>
    let alternative (v : Variant) :=
      line 1 s!"struct {v.type} \{" ++ c.structFields v 2 false ++ equality v.type 2 ++ line 1 "};"
    let state := "::std::variant<" ++ joinArgs (vs.map (·.type)) ++ ">"
    s!"class {type} \{\n  public:\n" ++ String.join (vs.map alternative).toList ++
      lines (#["", s!"{type}() = delete;"] ++
        vs.map (fun v => s!"[[nodiscard]] static {type} {v.ident}({params v});") ++
        #["", "// Calls `visitor` with the struct of the constructor.",
          "template <class Visitor> decltype(auto) visit(Visitor &&visitor) const {",
          "    return ::std::visit(::std::forward<Visitor>(visitor), state_);", "}",
          "template <class Alternative> [[nodiscard]] bool is() const noexcept {",
          "    return ::std::holds_alternative<Alternative>(state_);", "}",
          "// Null for another constructor.",
          "template <class Alternative>", "[[nodiscard]] const Alternative *get_if() const noexcept {",
          "    return ::std::get_if<Alternative>(&state_);", "}",
          "[[nodiscard]] bool valueless_by_exception() const noexcept {", "    return state_.valueless_by_exception();", "}"]) ++
      jsonMembers type ++ "\n" ++ equality type ++ "\n  private:\n" ++ friendAccess ++
      lines #["template <::std::size_t Index, class Alternative>",
        s!"{type}({detail "Raw"}, ::std::in_place_index_t<Index> index, Alternative &&value)",
        "    : state_(index, ::std::forward<Alternative>(value)) {}", "", state ++ " state_;"] ++ "};\n"

/-- The members of a class that are not in the header. -/
private def Context.members (c : Context) (t : TypeDef) : String :=
  let type := t.ident
  let json :=
    s!"::std::string {type}::to_json() const \{ return {leanfran "to_json"}(*this); }\n" ++
    s!"{type} {type}::from_json(::std::string_view json) \{\n    return {leanfran "from_json"}<{type}>(json);\n}\n" ++
    s!"::std::string {type}::json_schema({leanfran "SchemaDialect"} dialect) \{\n" ++
    s!"    return {leanfran "json_schema"}<{type}>(dialect);\n}\n" ++
    s!"void {type}::validate() const \{ {leanfran "validate"}(*this); }\n\n"
  match t.kind with
  | .enumeration _ => ""
  | .record v =>
    if v.proofs.isEmpty then json else
      let fields := joinArgs (v.fields.map fun f => s!"{f.ident}_({c.moved f})")
      let init := if fields.isEmpty then "" else "\n    : " ++ fields
      let raw := joinArgs (#[detail "Raw"] ++ v.fields.map fun f => s!"{f.desc.cpp} {f.ident}")
      s!"{type}::{type}({raw}){init} \{}\n" ++
        s!"{type}::{type}({params v}){init} \{\n    {leanfran "validate"}(*this);\n}\n" ++ json
  | .sum vs =>
    let own := qualified t.origin.ns type
    let factory (v : Variant) (i : Nat) :=
      let value := s!"{access}::make<{own}>(::std::in_place_index<{i}>, {own}::{v.type}\{{joinArgs (v.fields.map c.moved)}})"
      let value := if v.proofs.isEmpty then value else s!"{detail "checked"}({value})"
      s!"{type} {type}::{v.ident}({params v}) \{\n    return {value};\n}\n"
    String.join (vs.mapIdx fun i v => factory v i).toList ++ json

/-! ## Functions -/

/-- The constructors of `IO.Error` with a code of the operating system: their tags and the position of the
    code. -/
def ioErrorCodes : MetaM (Array (Nat × Nat)) := do
  let some (.inductInfo type) := (← getEnv).find? ``IO.Error | throwError "unknown type IO.Error"
  let mut codes := #[]
  for ctor in type.ctors do
    let (layout, fields) ← constructor ctor #[]
    let names ← forallTelescope fields fun xs _ => xs.mapM (·.fvarId!.getUserName)
    for (name, info) in names.zip layout.fieldInfo do
      let (slot, pos) := slotOf info
      if name == `osCode && slot == "u32" then
        codes := codes.push (layout.ctorInfo.cidx, (layout.ctorInfo.size + layout.ctorInfo.usize) * 8 + pos)
  return codes

private def raiseIo (codes : Array (Nat × Nat)) : String × String :=
  let name := "[[noreturn]] void raise_io(" ++ rt "Obj"
  (name ++ ");\n", name ++ " error) {\n" ++ lines #["::std::uint32_t code = 0;",
    s!"switch ({rt "lean_obj_tag"}(error)) \{"] ++
    lines ((codes.foldl (init := (#[] : Array Nat)) fun ps (_, p) => if ps.contains p then ps else ps.push p).flatMap fun pos =>
      (codes.filter (·.2 == pos)).map (fun (tag, _) => s!"case {tag}:") ++
        #[s!"    code = {rt "ctor_scalar"}<::std::uint32_t>(error, {pos});", "    break;"]) ++
    lines #["default:", "    break;", "}", s!"throw {leanfran "IoError"}({rt "io_error_to_string"}(error), code);"] ++ "}\n")

private def functionPlaceholder (i : Nat) : String := s!"«function {i}»"

private def Context.prototype (c : Context) (f : PublicFn) (names : Array String) : String :=
  let params := (f.sig.params.filterMap fun | .value _ d => some (c.param d) | .world => none).zip names
  s!"{f.sig.result.cpp} {f.ident}({joinArgs (params.map fun (t, x) => if x.isEmpty then t else declare t x)})"

private def functionSource (f : PublicFn) (index : Nat) : Gen String := do
  let c ← read
  let mut body := #[]
  let mut args := #[]
  let mut names := #[]
  for ((arg, p), i) in (f.sig.params.zip f.target.params).zipIdx do
    let .value name d := arg | do
      if liveParam p then args := args.push (rt "lean_box(0)")
      continue
    let x := s!"a{i}"
    match d.word? with
    | some w =>
      names := names.push (if liveParam p then x else "")
      if liveParam p then args := args.push (if p.ty.isScalar then w.lower x else boxWord w.type (w.lower x))
    | none =>
      if d == .unit && !liveParam p then names := names.push ""; continue
      names := names.push x
      let value ← box d x (field "root" name)
      unless liveParam p do body := body.push s!"static_cast<void>({value});"; continue
      body := body.push s!"{rt "Owned"} x{i} = {value};"
      args := args.push (if p.ty.isScalar then unboxWord p.ty s!"x{i}.get()"
        else if p.borrow then s!"x{i}.get()" else s!"x{i}.release()")
  let call := s!"{impl (functionPlaceholder index)}({joinArgs args})"
  let type := f.target.resultType
  let d := f.sig.result
  match if type.isScalar then d.word? else none with
  | some w => body := body.push s!"return {w.raise call};"
  | none =>
    body := body.push s!"const {rt "Owned"} result({boxWord type call});"
    if f.sig.io then
      body := body ++ #[s!"if (!{rt "lean_io_result_is_ok"}(result.get())) \{",
        s!"    {impl "raise_io"}({rt "lean_ctor_get"}(result.get(), 0));", "}"]
    let value := if f.sig.est then rt "lean_ctor_get(result.get(), 0)" else "result.get()"
    body := body.push s!"return {← unbox d value "root"};"
  let usesRoot := body.any fun s => (s.splitOn "root").length > 1
  let start := if usesRoot then #[s!"const {detail "Path"} root;"] else #[]
  return c.prototype f names ++ " {\n" ++ lines (start ++ body) ++ "}\n\n"

/-! ## Files -/

structure PublicSource where
  /-- The header after its first line, with the text of an embedded block. -/
  header : String → String
  /-- The placeholders of the used deciders and their Lean functions. -/
  deciders : Array (String × Name)
  source : Emit.Output → String

/-- The macro of a header. Different files never share one, and a digit after every `_` of the parts keeps it free of
    `__`, which C++ reserves. -/
private def includeGuard (origin : Origin) : String :=
  let escape (s : String) := s.foldl (init := "") fun out c =>
    out ++ if c.isAlphanum then c.toString else if c == '_' then "_0" else s!"_2{c.toNat}_3"
  s!"LEANFRAN_HPP_4{"_1".intercalate ((origin.ns.splitOn "::").map escape)}_4{escape origin.header}"

def publicSource (generator : String) (origin : Origin) (m : PublicModule)
    (ioCodes : Array (Nat × Nat)) (docs : Std.HashMap Name String) : PublicSource := Id.run do
  let c := Context.make origin m.state
  let types := m.state.types.filter (!·.external)
  let byName : Std.HashMap (String × String) TypeDef :=
    m.state.types.foldl (fun h t => h.insert (t.origin.ns, t.ident) t) {}
  let schemas (t : TypeDef) := Dialect.all.map fun d => (d.cpp, schema byName (t.origin.ns, t.ident) d)
  let generated : Gen (String × String) := do
    let hooks ← types.mapM fun t => hooks t (schemas t)
    let functions ← m.functions.mapIdxM fun i f => functionSource f i
    return (String.join hooks.toList, String.join functions.toList)
  let ((hookText, functionText), state) := (generated.run c).run {}
  let ns := origin.ns
  let own := types.flatMap fun t => t.kind.variants.flatMap fun v => v.fields.flatMap (·.desc.names)
  let used := own ++ m.functions.flatMap fun f =>
    f.sig.result.names ++ f.sig.params.flatMap fun | .value _ d => d.names | .world => #[]
  let imports := used.foldl (init := (#[] : Array String)) fun xs n =>
    match m.state.origins[n]? with
    | some o => if o == origin || xs.contains o.header then xs else xs.push o.header
    | none => xs
  let forward (t : TypeDef) := match t.kind with
    | .enumeration _ => ""
    | .record v => s!"{if v.proofs.isEmpty then "struct" else "class"} {t.ident};\n"
    | .sum _ => s!"class {t.ident};\n"
  let values (f : PublicFn) := f.sig.params.filterMap fun | .value n _ => some n | .world => none
  let api (f : PublicFn) :=
    let start := if f.sig.result == .unit then "" else "[[nodiscard]] "
    s!"// Lean: {f.source}\n{docs.getD f.source ""}{start}{c.prototype f (values f)};\n"
  let guard := includeGuard origin
  let header (block : String) :=
    s!"#ifndef {guard}\n#define {guard}\n\n" ++
    "#include <leanfran/json.hpp>\n#include <leanfran/types.hpp>\n#include <leanfran/version.hpp>\n\n" ++
    String.join (["cstddef", "cstdint", "optional", "string", "string_view", "utility", "variant", "vector"].map
      (s!"#include <{·}>\n")) ++
    String.join ((imports.qsort (· < ·)).map (s!"\n#include \"{·}\"")).toList ++
    (if imports.isEmpty then "" else "\n") ++
    s!"\nstatic_assert(LEANFRAN_CPP_ABI_VERSION == 1 && LEANFRAN_CPP_GENERATOR_VERSION >= {generator},\n" ++
    s!"              \"this file requires a compatible leanfran-cpp runtime (ABI 1, generator >= {generator})\");\n\n" ++
    block ++
    s!"namespace {ns} \{\n\n" ++ String.join (types.map forward).toList ++
    String.join (types.map fun t => "\n" ++ c.declaration docs t).toList ++
    (if types.isEmpty then "" else "\n// For generated files and `leanfran/json.hpp`.\n") ++
    String.join (types.flatMap fun t => (hookPrototypes c t).map (·.2 ++ ";\n")).toList ++
    String.join (m.functions.map ("\n" ++ api ·)).toList ++ s!"\n} // namespace {ns}\n\n#endif\n"
  let deciders := (state.deciders.toArray.qsort (· < ·)).filterMap fun i =>
    (m.state.proofBodies[i]?).map fun d => (decidePlaceholder i, d.invariant.decider)
  let raise? := if m.functions.any (·.sig.io) then some (raiseIo ioCodes) else none
  let prototypes := state.prototypes ++ (raise?.map (·.1)).toArray
  let definitions := state.definitions ++ (raise?.map (·.2)).toArray
  let members := String.join (types.map c.members).toList
  let source (ir : Emit.Output) :=
    let helpers := if definitions.isEmpty then "" else
      "\nnamespace {\n\n" ++ String.join prototypes.toList ++ String.join (definitions.map ("\n" ++ ·)).toList ++
        "\n} // namespace\n"
    let text := helpers ++ s!"\n} // namespace {implNamespace}\n\n" ++ hookText ++ members ++ functionText
    let text := deciders.foldl (fun s (p, n) => s.replace p (ir.method n)) text
    let text := m.functions.zipIdx.foldl (fun s (f, i) => s.replace (functionPlaceholder i) (ir.method f.target.name)) text
    "\n" ++ Emit.preamble.replace "\"leanfran/rt.hpp\"" "<leanfran/rt.hpp>" ++
      s!"\n#include \"{origin.header}\"\n\n#include <stdexcept>\n\nnamespace {ns} \{\nnamespace {implNamespace} \{\n\n" ++
      ir.source ++ text ++ s!"} // namespace {ns}\n"
  return { header, deciders, source }

end LeanCpp.Marshal
