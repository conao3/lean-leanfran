import LeanCpp.Lex

/-! Prints what `LeanCpp.Lex` reads from each file of the arguments. -/

open Lean LeanCpp.Lex

namespace LeanCppTest.Lex

private def quote (text : String) : String := (Json.str text).compress

private def place (file : File) (offset : Nat) : String :=
  let {line, column} := file.source.position offset
  s!"{line}:{column}"

private def range (file : File) (start stop : Nat) : String := s!"{place file start}-{place file stop}"

private def path (components : Array Component) : String :=
  "::".intercalate (components.toList.map fun c =>
    (if c.inline then "inline " else "") ++ (if c.anonymous then "(anonymous)" else c.name))

def render (file : File) : Array String := Id.run do
  let mut out := #[]
  for t in file.tokens do
    out := out.push s!"token {range file t.start t.stop} {t.kind.name} {quote t.text}"
    if let some (text, map) := file.rawText t then
      out := out.push s!"  raw {quote text} {(toJson map).compress}"
  for d in file.directives do
    out := out.push s!"directive {range file d.start d.stop} {" ".intercalate (d.name :: d.tokens.toList.map (·.text))}"
  for r in file.regions do
    let branches := r.branches.toList.map fun d => s!"#{d.name}@{(file.source.position d.start).line}"
    out := out.push s!"region {range file r.start r.stop} {" ".intercalate branches}{if r.guard then " guard" else ""}"
  for n in file.namespaces do
    out := out.push s!"namespace {range file n.bodyStart n.bodyStop} {path n.path}"
  for d in file.declared do
    out := out.push s!"declared {place file d.start} '{path d.scope}' {"::".intercalate d.name.toList}"
  for c in file.calls do
    let args := match c.arguments? with
      | none => "without arguments"
      | some args => toString (args.map fun (a : Argument) => quote (file.source.slice a.start a.stop))
    let conditional := if (file.regionAt c.start).isSome then " conditional" else ""
    out := out.push s!"call {range file c.start c.stop} {c.name} in '{path (file.namespaceAt c.start)}'{conditional} {args}"
  return out

def main (args : List String) : IO UInt32 := do
  for path in args do
    IO.println s!"=== {(System.FilePath.mk path).fileName.getD path}"
    match scan (← IO.FS.readFile path) with
    | .ok file => for line in render file do IO.println line
    | .error e => IO.println s!"{e.line}:{e.column}: {e.message}"
  return 0

end LeanCppTest.Lex

def main (args : List String) : IO UInt32 := LeanCppTest.Lex.main args
