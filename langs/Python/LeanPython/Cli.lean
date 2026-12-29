import Leanfran.Generate.Backend
import Leanfran.Header
import LeanPython
import LeanPython.Embed
import Leanfran.Check
import Leanfran.Module
import Leanfran.Version

open Lean LeanPython Leanfran
open Leanfran.Cli (Parsed)
open Leanfran.Module (Job Language Summary TypeModule)

namespace LeanPython.Cli

/-- Version of the generated code. Raise it when the emitted code changes; `leanfran --lang python sync`
    checks it and puts it into its cache keys. -/
def generatorVersion : String := "10"

structure Data where
  modelModules : Array TypeModule

def generatedLine (mod : Name) : String :=
  let line := ({lang := "python", generator := generatorVersion, module? := some mod.toString} : Leanfran.Header).text
  s!"# {line}\n"

def header (mod : Name) : String :=
  generatedLine mod ++ s!"# ruff: noqa\n__lean_module__ = \"{mod}\"\n"

/-- The type modules and the model modules, longer namespaces first; the flag marks a model module. -/
def typeModules (job : Job Data) : Array (Name × String × Bool) :=
  (Module.sortTypeModules (job.typeModules ++ job.data.modelModules)).map fun t =>
    (t.ns, t.target, job.data.modelModules.contains t)

def emit (internalOnly : Bool) (groups : IO.Ref (Std.HashMap String SharedTypes)) (job : Job Data) : CoreM Summary := do
  let env ← getEnv
  let failed (message : String) : Summary := .failure job.module Leanfran.Cli.Exit.content message
  let some idx := env.getModuleIdx? job.module | return failed s!"module not imported: {job.module}"
  let roots := if job.roots.isEmpty then Module.defaultRoots env job.module else job.roots
  let declaredTypes := if job.path?.isSome || job.roots.isEmpty then Module.declaredTypes env idx else #[]
  let shared ← match job.typeGroup? with
    | some group => pure ((← groups.get).getD group {})
    | none => pure {}
  let result ← try
      generate roots (job.namespace?.getD job.module) internalOnly (typeModules job) declaredTypes job.path? shared
    catch e => pure (.error (← e.toMessageData.toString))
  match result with
  | .error e => return failed e
  | .ok out =>
    let missing := out.externs.filter (!runtimeExterns.contains ·)
    unless missing.isEmpty do
      return failed s!"externs not in the runtime: {", ".intercalate missing.toList}"
    -- A caller names the .py output explicitly. Protect handwritten sibling stubs.
    let stub? := job.output?.bind fun
      | .file path => if !internalOnly && path.extension == some "py" then some (path.withExtension "pyi") else none
      | .dir _ => none
    if let some stub := stub? then
      if ← stub.pathExists then
        let line ← (← IO.FS.Handle.mk stub .read).getLine
        unless (Header.find? line).any (·.lang == "python") do
          return failed s!"refusing to overwrite {stub}, which leanfran did not generate"
    let mut files ← job.write (header job.module ++ moduleHeader out.externs out.bridged ++ "\n" ++ out.items ++ out.publicItems)
    if let some stub := stub? then
      IO.FS.writeFile stub (generatedLine job.module ++ out.stub)
      files := files.push stub.toString
      let marker := (stub.parent.getD ".") / "py.typed"
      unless ← marker.pathExists do
        IO.FS.writeFile marker ""
        files := files.push marker.toString
    if let some group := job.typeGroup? then groups.modify (·.insert group out.shared)
    return {
      module := job.module.toString, files
      functions := out.decls.filterMap fun
        | .fdecl (f := f) .. => some {lean := f.toString, name := fnName f}
        | .extern .. => none
      externs := out.externs
      skipped := out.skipped.map fun s => {name := s.name.toString, reason := s.reason}
      data := Json.mkObj [("public", Json.arr (out.publics.map fun (l, r) =>
        Json.mkObj [("lean", toString l), ("name", r)]))] }

def modelModules (key : String) (entries : Array TypeModule) : Except String Data := do
  return {modelModules := ← (Module.typeModules entries).mapError (s!"'{key}': {·}")}

def moduleGenerate : Language Data := {
  lang := "python"
  summary := "Generate a Python module for functions of a Lean module."
  target := "<module>"
  jobOptions := #[
    {name := "--model-module", arity := .many, metavar := "<Name>=<module>"
     description := "As --type-module, for a module of pydantic models given the layout of the Lean structures."}]
  runOptions := #[
    {name := "--internal-only", arity := .flag, description := "Do not generate public functions and types."}]
  details := "The keys of a --batch job are module, output_file, roots, namespace, type_modules and model_modules\n" ++
    "({\"namespace\", \"target\"}), path (the Python name of the generated module), and type_group (jobs that share types)."
  keys := #["model_modules"]
  read := fun _ fields => do
    modelModules "model_modules" <| ← (← fields.objects "model_modules").mapM fun f =>
      (Module.readTypeModule f).mapError (s!"'model_modules': {·}")
  parse := fun parsed => do
    modelModules "--model-module" <| ← (parsed.many "--model-module").mapM (Module.optionTypeModule "--model-module")
  check := fun job => do
    if job.typeGroup?.isSome && job.path?.isNone then throw "'type_group' requires 'path'"
    for t in job.data.modelModules do
      if job.typeModules.any (·.ns == t.ns) then
        throw s!"namespace '{t.ns}' is listed both as a type module and as a model module"
  emit := fun parsed => return emit (parsed.flag "--internal-only") (← IO.mkRef {}) }

def policy : Check.Policy := {library := #[`LeanPythonLib], models := #[`LeanPythonModel]}

private def validPythonPath (path : String) : Bool :=
  (path.splitOn ".").all fun part => !part.isEmpty && LeanPython.sanitize part == part

/-- The module names of a table are those of Rust, which `Main.lean` passes. -/
def generateBackend (defaultOutput : Name → String) : Leanfran.Generate.Backend := {
  lang := "python"
  pathPolicy := .required
  bindPolicy := .allowed
  allowTagKey := false
  caseInsensitiveOutput := false
  constant? := none
  validateEntry := fun e => do
    unless validPythonPath e.path do
      Config.failAt e.pathRef s!"invalid Python package path '{e.path}'"
    e.checkNames validPythonPath (fun name => s!"invalid Python module name '{name}'")
  defaultOutput := defaultOutput
  validateOutput := fun m =>
    unless validPythonPath m.output do throw s!"invalid Python module name '{m.output}'"
  outputOf := fun e m => .file (e.outDir / s!"{m.output}.py")
  ownedPaths := fun e modules => modules.flatMap fun m =>
    #[e.outDir / s!"{m.output}.py", e.outDir / s!"{m.output}.pyi"]
  jobPath? := fun e m => some s!"{e.path}.{m.output}"
  jobFields := fun _ _ _ => [] }

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := Leanfran.Embed.commands (LeanPython.Embed.backend Leanfran.version generatorVersion) ++
    #[Leanfran.Module.command moduleGenerate, Check.command "python" policy, Check.theoremsCommand "python" policy]
  notes := "sync, check and status run `python3 -m leanfran.cli scan` and `translate` in the Python environment of the project." }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanPython.Cli
