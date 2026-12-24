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

/-- The text of the test program after its first line. -/
def modelTest (config : Config) (specs : Std.HashMap String (Array String)) (models : Array Model) : String := Id.run do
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
      let testing := "::leanfran::testing::"
      let requires := match spec.requires with
        | some name => s!"{testing}requires_({ref name})"
        | none => s!"{testing}NoRequires()"
      let checks := spec.checks.filter (·.label == "refines") ++ spec.checks.filter (·.label != "refines")
      let checks := checks.map fun c =>
        if c.label == "refines" then s!"{testing}refines({ref c.predicate})"
        else s!"{testing}ensures({quoted c.label}, {quoted c.predicate}, {ref c.predicate})"
      let type := s!"{s.result.global} (*)({", ".intercalate (s.params.toList.map (·.2.global))})"
      let inputs := "{" ++ ", ".intercalate (s.params.toList.map (quoted ·.1)) ++ "}"
      calls := calls ++ s!"    tests.run({quoted m.id}, {index}U, {inputs},\n" ++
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
