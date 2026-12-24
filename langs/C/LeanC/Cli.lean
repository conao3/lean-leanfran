import LeanC
import LeanC.Embed.Backend
import LeanC.Verify.Command
import Leanfran.Check
import Leanfran.Generate.Backend
import Leanfran.Module
import Leanfran.Version

open Lean LeanC Leanfran System
open Leanfran.Cli (Parsed)
open Leanfran.Module (Job Language Summary)

namespace LeanC.Cli

def generatorVersion : String := "3"

structure Data where
  prefix? : Option String
  renames : Renames
  checks : Checks

def targetOf (job : Job Data) : Target := {
  moduleName := job.module.toString
  cPrefix := job.data.prefix?.getD (cSnakeCase (lastComponent job.module)) }

def renamesOf (entries : Array (String × String)) : Except String Renames :=
  entries.foldlM (init := {}) fun renames (leanName, cName) => do
    let some name := Module.leanName leanName | throw s!"'{leanName}' is not a Lean name"
    unless cIdentifier cName do throw s!"'{cName}' is not a C identifier"
    if renames.contains name then throw s!"'{leanName}' is listed twice"
    return renames.insert name cName

def optionRename (text : String) : Except String (String × String) :=
  match text.splitOn "=" with
  | [leanName, cName] =>
    if leanName.isEmpty || cName.isEmpty then throw (expected text) else pure (leanName, cName)
  | _ => throw (expected text)
where
  expected (text : String) : String := s!"expected '--rename <Name>=<c_name>', got '--rename {text}'"

def emit (lean : Lake.LeanInstall) (job : Job Data) : CoreM Summary := do
  let target := targetOf job
  let some out := job.output? | return .failure job.module Leanfran.Cli.Exit.usage "--output-dir is required"
  match ← (generateFiles generatorVersion (← getEnv) lean target out.path job.roots job.data.checks job.data.renames).run with
  | .error message => return .failure job.module Leanfran.Cli.Exit.content message
  | .ok generated => return {
      module := target.moduleName
      files := generated.files.map (·.toString)
      functions := generated.exports.map fun e => {lean := e.name.toString, name := e.symbol}
      externs := generated.externs
      skipped := generated.skipped
      data := Json.mkObj [("prefix", target.cPrefix)] }

def moduleGenerate : Language Data := {
  lang := "c"
  summary := "Generate a C API for functions of a Lean module."
  shape := {namespaces := false, path := false, outputFile := false, outputDir := true, typeModules := false}
  csimp := ""
  jobOptions := #[
    {name := "--prefix", metavar := "<prefix>"
     description := "Prefix of the C names (default: the last component of the module name in snake case)."},
    {name := "--rename", arity := .many, metavar := "<Name>=<c_name>"
     description := "C names of Lean functions, types, constructors and fields."},
    {name := "--allow-sorry", arity := .flag, description := "Warn about definitions that depend on sorryAx."},
    {name := "--allow-lean-import", arity := .flag, description := "Allow a module that imports the Lean compiler."}]
  details := "The keys of a --batch job are module, output_dir, roots, type_group, prefix, rename (an object of Lean\n" ++
    "names and C names), allow_sorry, and allow_lean_import."
  keys := #["prefix", "rename", "allow_sorry", "allow_lean_import"]
  read := fun _ fields => do
    let entries ← match ← fields.object? "rename" with
      | none => pure #[]
      | some rename => rename.entries.mapM fun (leanName, value) => match value with
        | .str cName => pure (leanName, cName)
        | _ => throw "'rename' must be an object of strings"
    return {
      prefix? := ← fields.string? "prefix"
      renames := ← (renamesOf entries).mapError (s!"'rename': {·}")
      checks := {
        allowSorry := (← fields.bool? "allow_sorry").getD false
        allowLeanImport := (← fields.bool? "allow_lean_import").getD false } }
  parse := fun parsed => return {
    prefix? := parsed.get? "--prefix"
    renames := ← (renamesOf (← (parsed.many "--rename").mapM optionRename)).mapError (s!"'--rename': {·}")
    checks := {allowSorry := parsed.flag "--allow-sorry", allowLeanImport := parsed.flag "--allow-lean-import"} }
  check := fun job => do
    let target := targetOf job
    unless validModule target.moduleName do throw s!"invalid module name '{target.moduleName}'"
    unless validPrefix target.cPrefix do throw s!"invalid C prefix '{target.cPrefix}'"
  emit := fun _ => return emit (← Lake.LeanInstall.get (← Lean.findSysroot)) }

def buildCommand : Leanfran.Cli.Command := {
  name := "build"
  summary := "Build the library of generated C in the Lake workspace of the working directory."
  options := #[
    {name := "--output-dir", metavar := "<dir>", required := true, description := "Directory of the generated C."},
    {name := "--shared", arity := .flag, description := "Build a shared library (default: a static library)."}]
  run := fun parsed => do
    match ← build generatorVersion (← IO.currentDir) (parsed.getD "--output-dir" "") (parsed.flag "--shared") with
    | .ok () => return Leanfran.Cli.Exit.ok
    | .error message => Leanfran.Cli.Exit.fail Leanfran.Cli.Exit.content message }

def policy : Check.Policy := {library := #[`LeanCLib], models := #[`LeanCModel]}

def generateBackend : Leanfran.Generate.Backend := {
  lang := "c"
  pathPolicy := .rejected "the name of a module is the prefix of its C names"
  bindPolicy := .rejected "each generated module defines its own C types"
  allowTagKey := false
  caseInsensitiveOutput := true
  constant? := none
  validateEntry := fun _ => pure ()
  defaultOutput := fun module => cSnakeCase (lastComponent module)
  validateOutput := fun m => unless validPrefix m.output do
    throw s!"'{m.output}' is not a C prefix; supply one with 'as' for module '{m.name}'"
  outputOf := fun e m => .dir (e.outDir / m.output)
  jobPath? := fun _ _ => none
  jobFields := fun _ _ m => [("prefix", toJson m.output)] }

unsafe def program (operands : Verify.Operands) : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := #[Leanfran.Module.command moduleGenerate, buildCommand] ++
    Leanfran.Embed.commands (Embed.backend generatorVersion) ++
    #[Verify.translateCommand moduleGenerate.place operands, Check.command "c" policy, Check.theoremsCommand "c" policy] }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | "translate" :: rest =>
    let (operands, rest) := Verify.takeOperands rest
    Leanfran.Cli.dispatch (program operands) ("translate" :: rest)
  | _ => Leanfran.Cli.dispatch (program {}) args

end LeanC.Cli
