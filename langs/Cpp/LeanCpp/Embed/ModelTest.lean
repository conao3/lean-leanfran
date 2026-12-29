import LeanCpp.Embed.Model
import LeanCpp.Generate

/-! The program `leanfran_model_test.cpp`, which compares the functions with their specs for random inputs. -/

open Lean System

namespace LeanCpp.Embed

def modelTestFile : String := "leanfran_model_test.cpp"

private def quoted (text : String) : String := Emit.quote text.toUTF8

/-- The path of a file of the project from the output directory. -/
def fromOutput (config : Config) (path : String) : String :=
  String.join ((pathParts config.outputDir).map fun _ => "../") ++ path

private def openNamespace (path : Array Lex.Component) (body : String) : String :=
  String.join (path.toList.map fun c => s!"{if c.inline then "inline " else ""}namespace {c.name} \{\n") ++ body ++
    String.join (path.toList.reverse.map fun c => s!"} // namespace {c.name}\n")

/-- The declaration of a function that no header declares, with its enumerations. -/
private def declaration (m : Verify.Marked) (s : Verify.Signature) : String :=
  let types := (s.params.map (·.2)).push s.result
  let enums := (types.filterMap (·.enum?)).foldl (init := (#[] : Array String)) fun all (path, name, underlying) =>
    let text := openNamespace path s!"enum class {name} : {underlying};\n"
    if all.contains text then all else all.push text
  let params := ", ".intercalate (s.params.toList.map (·.2.written))
  String.join enums.toList ++
    openNamespace m.path s!"{s.result.written} {m.name}({params}){if s.noexcept then " noexcept" else ""};\n"

/-- The types of the parameters and of the result of a function, as Lean distinguishes them: such as `std::size_t` for
    `USize` and `std::uint64_t` for `UInt64`. -/
structure TestTypes where
  params : Array String
  result : String
  deriving Inhabited

private def TestTypes.cpp (t : TestTypes) : String :=
  s!"::leanfran::testing::Types\{{quoted t.result}, \{{", ".intercalate (t.params.toList.map quoted)}}}"

/-- An enumeration is a number of its underlying type, which is `UInt64` for `std::size_t`. -/
private def hostType (type : Verify.HostType) : String :=
  match type.enum? with
  | none => if type.global.startsWith "::" then (type.global.drop 2).toString else type.global
  | some (_, _, underlying) =>
    match (underlying.splitOn "::").getLast! with
    | "size_t" => "std::uint64_t"
    | "ptrdiff_t" => "std::int64_t"
    | "bool" => "bool"
    | name => s!"std::{name}"

/-- The parts of a list of C++ parameters. -/
private def splitParams (text : String) : Array String := Id.run do
  let mut parts := #[]
  let mut part := ""
  let mut depth := 0
  for c in text.toList do
    if c == ',' && depth == 0 then
      parts := parts.push part
      part := ""
    else
      if c == '<' || c == '(' then depth := depth + 1
      if c == '>' || c == ')' then depth := depth - 1
      part := part.push c
  return (if part.trimAscii.isEmpty then parts else parts.push part).map (·.trimAscii.toString)

private def readable (type : String) : String := (type.replace " ::" " ").dropPrefix "::" |>.toString

/-- The types of `spec_<i>` in the text of the header `leanfran_spec_<block>.hpp`, or `none` for a `NoSpec`. The types
    of Lean are not known otherwise when this program runs. -/
def specTypes (header : String) (i : Nat) : Except String (Option TestTypes) := do
  let lines := header.splitOn "\n"
  let some alias := lines.findSome? fun line => (line.dropPrefix? s!"inline constexpr auto &spec_{i} = ").map (·.toString)
    | if lines.any (·.startsWith s!"inline constexpr ::leanfran::testing::NoSpec spec_{i}\{") then return none
      throw s!"no spec_{i} in the generated header of the specs"
  let name := (alias.dropEnd 1).toString
  let found := lines.findSome? fun line => do
    let line ← (line.dropPrefix? "[[nodiscard]] ").map (·.toString) <|> some line
    guard (line.endsWith ");" && !line.startsWith " " && !line.startsWith "//")
    let before :: after :: rest := line.splitOn s!" {name}(" | none
    let params := (s!" {name}(".intercalate (after :: rest)).dropEnd 2 |>.toString
    let params := (splitParams params).map fun p =>
      -- The name of the parameter is its last word.
      let words := p.splitOn " "
      let type := " ".intercalate (if words.length > 1 then words.dropLast else words)
      if type.startsWith "const ::std::optional<" then (type.drop 6).toString else type
    return {params := params.map readable, result := readable before : TestTypes}
  match found with
  | some types => return some types
  | none => throw s!"no declaration of the spec {name} in its generated header"

/-- The text of the test program after its first line. `specHeaders` are the texts of the headers of the specs, by the
    blocks. -/
def modelTest (config : Config) (specs : Std.HashMap String (Array String)) (specHeaders : Std.HashMap String String)
    (models : Array Model) : Except String String := do
  let mut headers : Array String := #[]
  let mut declarations : Array String := #[]
  let mut calls := ""
  let mut blocks : Array String := #[]
  for (m, index) in models.zipIdx do
    let read : Except String (ModelSpec × Verify.Signature) := return (← m.spec?, ← m.marked.signature)
    match read with
    | .error reason => calls := calls ++ s!"    tests.skip({quoted m.id}, {quoted reason});\n"
    | .ok (spec, s) =>
      match s.header? with
      | some _ =>
        unless headers.contains m.header do headers := headers.push m.header
      | none =>
        let text := declaration m.marked s
        unless declarations.contains text do declarations := declarations.push text
      unless blocks.contains spec.block do blocks := blocks.push spec.block
      let names := (specs[spec.block]?.getD #[])
      let ref := fun (name : String) =>
        s!"::{config.ns}::{spec.block}::leanfran_spec::spec_{(names.findIdx? (· == name)).getD 0}"
      let typed := fun (name : String) => do
        let types? ← specTypes (specHeaders.getD spec.block "") ((names.findIdx? (· == name)).getD 0)
        return ref name ++ (types?.map fun types => s!",\n            {types.cpp}").getD ""
      let testing := "::leanfran::testing::"
      let requires ← match spec.requires with
        | some name => do pure s!"{testing}requires_({← typed name})"
        | none => pure s!"{testing}NoRequires()"
      let checks := spec.checks.filter (·.label == "refines") ++ spec.checks.filter (·.label != "refines")
      let checks ← checks.mapM fun c => do
        if c.label == "refines" then return s!"{testing}refines({← typed c.predicate})"
        return s!"{testing}ensures({quoted c.label}, {quoted c.predicate}, {← typed c.predicate})"
      let type := s!"{s.result.global} (*)({", ".intercalate (s.params.toList.map (·.2.global))})"
      let inputs := "{" ++ ", ".intercalate (s.params.toList.map (quoted ·.1)) ++ "}"
      calls := calls ++ s!"    tests.run({quoted m.id}, {index}U, {inputs},\n" ++
        s!"        {TestTypes.cpp {params := s.params.map (hostType ·.2), result := hostType s.result}},\n" ++
        s!"        static_cast<{type}>(&::{m.id}),\n        " ++
        ",\n        ".intercalate (requires :: checks.toList) ++ ");\n"
  let line := fun (path : String) => s!"#include \"{path}\"\n"
  let group := fun (items : Array String) => if items.isEmpty then "" else "\n" ++ String.join items.toList
  return "\n#include <leanfran/testing.hpp>\n" ++
    group ((blocks.qsort (· < ·)).map fun b => line s!"{specStem b}.hpp") ++
    group ((headers.qsort (· < ·)).map fun path => line (fromOutput config path)) ++
    String.join (declarations.toList.map ("\n" ++ ·)) ++
    "\nint main() {\n    ::leanfran::testing::Tests tests;\n" ++ calls ++ "    return tests.finish();\n}\n"

/-- The sources with the functions that the test calls. -/
def modelSources (models : Array Model) : Array String :=
  models.foldl (init := #[]) fun files m =>
    if m.spec?.toOption.isNone || m.marked.signature.toOption.isNone then files
    else
      let file := m.definition
      if files.contains file || Verify.isHeader file then files else files.push file

end LeanCpp.Embed
