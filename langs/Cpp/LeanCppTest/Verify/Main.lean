import LeanCpp.Verify.Translate

/-! Runs the translator on the file `<file>` of the project `<root>`.

`--config <json>` has the settings of `[embed.cpp]`, `--limit <bytes>` and `--timeout <ms>` the limits of a run of clang.
`--module <path>` receives the models, `--oracle <path>` a program that evaluates them on lines `<function> <argument>...`,
and `--driver <path>` a header that calls the functions of C++. `--hashes` writes the hash of each function. -/

open Lean System LeanCpp LeanCpp.Verify

namespace LeanCppTest.Verify

private structure Options where
  config : Json := Json.mkObj []
  positional : Array String := #[]
  module? : Option FilePath := none
  oracle? : Option FilePath := none
  driver? : Option FilePath := none
  hashes : Bool := false
  limit? : Option Nat := none
  timeout? : Option Nat := none

private partial def parse (options : Options) : List String → Except String Options
  | "--config" :: value :: rest => do parse {options with config := ← Json.parse value} rest
  | "--module" :: value :: rest => parse {options with module? := some value} rest
  | "--oracle" :: value :: rest => parse {options with oracle? := some value} rest
  | "--driver" :: value :: rest => parse {options with driver? := some value} rest
  | "--limit" :: value :: rest => parse {options with limit? := value.toNat?} rest
  | "--timeout" :: value :: rest => parse {options with timeout? := value.toNat?} rest
  | "--hashes" :: rest => parse {options with hashes := true} rest
  | value :: rest => parse {options with positional := options.positional.push value} rest
  | [] => return options

private def oracle (functions : Array Function) : String := Id.run do
  let mut out := "import LeanCppModel.Fixture\n\n" ++
    "class Value (α : Type) where\n  read : Int → α\n  write : α → Int\n\n" ++
    "instance [Cpp.IntType α] : Value α := ⟨Cpp.IntType.ofInt, Cpp.IntType.toInt⟩\n" ++
    "instance : Value Bool := ⟨(· != 0), fun b => if b then 1 else 0⟩\n\n" ++
    "def result [Value α] : Cpp.M α → String\n  | .ok a => toString (Value.write a)\n" ++
    "  | .error .signedOverflow => \"!signedOverflow\"\n  | .error .divisionByZero => \"!divisionByZero\"\n" ++
    "  | .error .invalidShift => \"!invalidShift\"\n  | .error .missingReturn => \"!missingReturn\"\n" ++
    "  | .error .emptyOptional => \"!emptyOptional\"\n" ++
    "  | .error .fuelExhausted => \"!fuelExhausted\"\n\n" ++
    "def evaluate (name : String) (a : Array Int) : String :=\n  match name with\n"
  for f in functions do
    if f.marks.isEmpty then continue
    let arguments := String.join ((List.range f.params.size).map fun i => s!" (Value.read a[{i}]!)")
    let call := s!"{f.lean}{arguments}"
    out := out ++ s!"  | \"{f.id}\" => result {if f.fallible then s!"({call})" else s!"(.ok ({call}))"}\n"
  return out ++ "  | _ => \"unknown\"\n\n" ++
    "partial def main : IO Unit := do\n  let line := (← (← IO.getStdin).getLine).trimAscii.toString\n" ++
    "  if line.isEmpty then return\n  let name :: arguments := line.splitOn \" \" | return\n" ++
    "  IO.println s!\"{line} = {evaluate name (arguments.map (·.toInt!)).toArray}\"\n  main\n"

private def driver (functions : Array Function) : String :=
  "#define MODEL_FUNCTIONS(USE)" ++ String.join ((functions.filter (!·.marks.isEmpty)).toList.map fun f =>
    s!" \\\n    USE(\"{f.id}\", {f.id})") ++ "\n"

def main (args : List String) : IO UInt32 := do
  let options ← IO.ofExcept (parse {} args)
  let #[root, file] := options.positional | throw <| IO.userError "expected <root> <file>"
  let settings := Clang.Settings.ofJson options.config
  let settings := {settings with outputLimit := options.limit?.getD settings.outputLimit, timeout := options.timeout?.getD settings.timeout}
  let root ← Clang.realPath root
  let sources ← root.walkDir
  let sources := sources.filter fun path => ["cpp", "hpp"].contains (path.extension.getD "")
  let database? ← Clang.readDatabase root settings
  let output ← translateFile root (root / file) settings database? (sources.qsort (·.toString < ·.toString))
  for f in output.functions do
    let kind := if f.marks.isEmpty then "called" else "translated"
    IO.println s!"{kind} {f.id}{if options.hashes then " " ++ f.hash else ""}"
  for (id, problem) in output.unextracted do
    let {file, line, column} := problem.position
    let file := (Leanfran.Embed.relativeTo root file).getD file.toString
    IO.eprintln s!"{file}:{line}:{column}: error: unextracted {id}: {problem.reason}"
  if let some path := options.module? then IO.FS.writeFile path (emitModule output.functions)
  if let some path := options.oracle? then IO.FS.writeFile path (oracle output.functions)
  if let some path := options.driver? then IO.FS.writeFile path (driver output.functions)
  return 0

end LeanCppTest.Verify

def main (args : List String) : IO UInt32 := do
  try LeanCppTest.Verify.main args
  catch e =>
    IO.eprintln e
    return 254
