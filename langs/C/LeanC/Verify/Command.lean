import LeanC.Verify.Translate
import Leanfran.Cli
import Leanfran.Module.Run

open Lean System Leanfran
open LeanC.ClangAst
open Leanfran.Cli (Opt Parsed)

namespace LeanC.Verify

private def supportHeader := include_str "../../support/leanfran.h"

structure Operands where
  source? : Option String := none
  clangArgs : Array String := #[]

private def options : Array Opt := #[
  {name := "--block", metavar := "<name>", required := true, description := "Name of the block of the translated functions."},
  {name := "--out", metavar := "<file.lean>", required := true, description := "Write the Lean module here."},
  {name := "--import", arity := .many, metavar := "<Name>", description := "Lean modules that the module imports."}]

private partial def takeSource : List String → Option String × List String
  | [] => (none, [])
  | arg :: rest =>
    let values := match options.find? (·.name == arg) with
      | some {arity := .one, ..} => 1
      | some {arity := .many, ..} => (rest.takeWhile fun value => !value.startsWith "--").length
      | _ => 0
    if values == 0 && !arg.isEmpty && !arg.startsWith "-" then (some arg, rest)
    else
      let (source?, others) := takeSource (rest.drop values)
      (source?, arg :: rest.take values ++ others)

def takeOperands (args : List String) : Operands × List String :=
  let (source?, others) := takeSource (args.takeWhile (· != "--"))
  ({source?, clangArgs := ((args.dropWhile (· != "--")).drop 1).toArray}, others)

private def lineOf (source : ByteArray) (offset : Nat) : Nat :=
  1 + (source.extract 0 offset).data.countP (· == 10)

private def parseOptions (operands : Operands) (parsed : Parsed) :
    Except String (String × String × Array String × String) := do
  let block := parsed.getD "--block" ""
  unless cIdentifier block do throw s!"'--block': '{block}' is not a C identifier"
  let imports := parsed.many "--import"
  for name in imports do discard (Leanfran.Module.optionName "--import" name)
  let some source := operands.source? | throw "<file.c> is required"
  return (block, parsed.getD "--out" "", imports, source)

private def run (place : String) (operands : Operands) (parsed : Parsed) : IO UInt32 := do
  let (block, out, imports, source) ← match parseOptions operands parsed with
    | .ok options => pure options
    | .error message => return ← Cli.Exit.usageError s!"{place} translate" message
  let cwd ← IO.currentDir
  let file := absolute cwd ⟨source⟩
  unless ← file.pathExists do return ← Cli.Exit.fail Cli.Exit.content s!"{source}: no such file"
  if let some dir := (FilePath.mk out).parent then
    unless dir.toString.isEmpty || (← dir.isDir) do return ← Cli.Exit.fail Cli.Exit.content s!"not a directory: {dir}"
  unless ← ClangAst.found do return ← Cli.Exit.fail Cli.Exit.environment "translate requires clang on PATH"
  let file ← IO.FS.realPath file
  try
    IO.FS.withTempDir fun tmp => do
      IO.FS.writeFile (tmp / "leanfran.h") supportHeader
      let command : CompileCommand := {directory := cwd, file, flags := operands.clangArgs}
      let extra := #["-I", tmp.toString, "-x", "c"]
      let root ← dump command extra
      let macros ← predefined command extra
      let output := translate root file cwd (targetProblem macros) (floatProblem operands.clangArgs macros)
      let bytes ← IO.FS.readBinFile file
      for (name, problem) in output.unextracted do
        let line := lineOf bytes problem.location.offset
        IO.eprintln s!"{source}:{line}:{problem.location.column}: error: unextracted {name}: {problem.reason}"
      for fn in output.functions do
        IO.println s!"translated {fn.name}"
      IO.FS.writeFile ⟨out⟩ (emitModule block imports output.functions)
    return Cli.Exit.ok
  catch
    | .userError text =>
      let lines := text.splitOn "\n"
      let output := "\n".intercalate lines.tail
      unless output.isEmpty do IO.eprintln output.trimAsciiEnd
      Cli.Exit.fail Cli.Exit.content (lines.headD "")
    | error => Cli.Exit.fail Cli.Exit.environment (toString error)

def translateCommand (place : String) (operands : Operands) : Cli.Command := {
  name := "translate"
  summary := "Translate the functions of a C file to a Lean module."
  options
  details := s!"The C file is an argument, and the arguments after `--` go to clang:\n" ++
    s!"{place} translate <file.c> [options] [-- <clang-arg> ...]"
  run := run place operands }

end LeanC.Verify
