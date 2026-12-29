import Lean.CoreM
import Leanfran.Cli
import Leanfran.Module.Job
import Leanfran.Module.SearchPath
import Leanfran.Module.Summary

open Lean System

namespace Leanfran.Module

open Leanfran.Cli (Opt Parsed)

structure Language (α : Type) where
  lang : String
  summary : String
  shape : Shape := {}
  pathOption? : Option Opt := none
  target : String := "<target>"
  jobOptions : Array Opt := #[]
  runOptions : Array Opt := #[]
  csimp : String := " (their @[csimp] lemmas apply)"
  details : String := ""
  keys : Array String := #[]
  read : Parsed → Fields → Except String α
  parse : Parsed → Except String α
  check : Job α → Except String Unit := fun _ => pure ()
  loadExts : Array (Job α) → Bool := fun _ => true
  emit : Parsed → IO (Job α → CoreM Summary)

namespace Language

private def when (condition : Bool) (opt : Opt) : Array Opt :=
  if condition then #[opt] else #[]

private def ownOptions (l : Language α) : Array Opt :=
  #[
    {name := "--module-name", metavar := "<Name>"
     description := "Lean module to generate from (required unless --batch)."},
    {name := "--roots", arity := .many, metavar := "<Name>"
     description := "Definitions to generate (default: the public definitions of the module)."}] ++
  when l.shape.namespaces
    {name := "--namespace", metavar := "<Name>"
     description := "Lean namespace removed from the public names (default: the module name)."} ++
  l.pathOption?.toArray ++
  when l.shape.outputFile
    {name := "--output-file", metavar := "<path>"
     description := "Write the generated module here (default: the standard output)."} ++
  when l.shape.outputDir
    {name := "--output-dir", metavar := "<dir>", description := "Write the generated files in this directory."} ++
  when l.shape.typeModules
    {name := "--type-module", arity := .many, metavar := s!"<Name>={l.target}"
     description := "Types in the Lean namespace are those of the target."} ++
  l.jobOptions

def options (l : Language α) : Array Opt :=
  ownOptions l ++
  #[
    {name := "--batch", metavar := "<file>", description := "Run the jobs of a JSON array."},
    {name := "--import", arity := .many, metavar := "<Name>"
     description := s!"More modules to import{l.csimp}."},
    {name := "--search-path", arity := .many, metavar := "<dir>", description := "More .olean search directories."}] ++
  l.runOptions ++
  #[{name := "--output", choices := #["json", "text"], default? := some "json", description := "Format of the summary."}]

def place (l : Language α) : String := s!"leanfran --lang {l.lang}"

end Language

def optionName (option text : String) : Except String Name :=
  match leanName text with
  | some name => pure name
  | none => throw s!"'{option}': '{text}' is not a Lean name"

def optionTypeModule (option text : String) : Except String TypeModule :=
  match text.splitOn "=" with
  | [ns, target] =>
    match leanName ns with
    | some ns => if target.isEmpty then throw (expected option text) else pure {ns, target}
    | none => throw (expected option text)
  | _ => throw (expected option text)
where
  expected (option text : String) : String := s!"expected '{option} <Name>=<target>', got '{option} {text}'"

def optionJob (l : Language α) (parsed : Parsed) : Except String (Job α) := do
  let some module := parsed.get? "--module-name" | throw "--module-name is required"
  let module ← optionName "--module-name" module
  let roots ← (parsed.many "--roots").mapM (optionName "--roots")
  let namespace? := (parsed.get? "--namespace").map String.toName
  let path? := l.pathOption?.bind fun opt => parsed.get? opt.name
  let output? ← match parsed.get? "--output-file", parsed.get? "--output-dir" with
    | some _, some _ => throw "'--output-dir' cannot be used with '--output-file'"
    | some path, none => pure (some (Output.file path))
    | none, some path => pure (some (Output.dir path))
    | none, none =>
      if l.shape.outputFile then pure none else throw "--output-dir is required"
  let entries ← (parsed.many "--type-module").mapM (optionTypeModule "--type-module")
  let typeModules ← (typeModules entries).mapError (s!"'--type-module': {·}")
  let job : Job α := {module, roots, namespace?, output?, path?, typeModules, data := ← l.parse parsed}
  l.check job
  return job

def batchConflict? (l : Language α) (parsed : Parsed) : Option String :=
  (Language.ownOptions l).findSome? fun opt => if parsed.flag opt.name then some opt.name else none

private def batchJobs (l : Language α) (parsed : Parsed) (file : String) : IO (Except (UInt32 × String) (Array (Job α))) := do
  match ← (IO.FS.readFile file).toBaseIO with
  | .error error => return .error (Cli.Exit.content, Cli.Exit.fileError file error)
  | .ok text =>
    let cwd ← IO.currentDir
    return (do
      let jobs ← Json.parse text >>= readJobs l.shape l.keys (l.read parsed) l.check
      let mut files : Std.HashSet (List String) := {}
      for job in jobs do
        if let some (.file path) := job.output? then
          let key := destinationKey (if path.isAbsolute then path else cwd / path)
          if files.contains key then throw s!"duplicate output file '{path}'"
          files := files.insert key
      return jobs : Except String _).mapError fun message => (Cli.Exit.usage, s!"{file}: {message}")

private def emitJob (env : Environment) (emit : Job α → CoreM Summary) (job : Job α) : IO Summary := do
  let ctx : Core.Context := {fileName := "<leanfran>", fileMap := default, maxHeartbeats := 0}
  try return (← (emit job).toIO ctx {env}).1
  catch error => return .failure job.module Cli.Exit.environment (toString error)

def runJobs (l : Language α) (parsed : Parsed) (jobs : Array (Job α)) : IO UInt32 := do
  let imports ← match (parsed.many "--import").mapM (optionName "--import") with
    | .ok imports => pure imports
    | .error message => return ← Cli.Exit.usageError s!"{l.place} module generate" message
  let searchPath := (parsed.many "--search-path").map FilePath.mk
  let env ← match ← importAll searchPath (jobs.map (·.module) ++ imports) (l.loadExts jobs) with
    | .ok env => pure env
    | .error module => return ← Cli.Exit.fail Cli.Exit.content (missingOlean module)
  let emit ← l.emit parsed
  let index (module : Name) := (env.getModuleIdx? module).map (·.toNat)
  let mut summaries := jobs.map fun job => ({module := job.module.toString} : Summary)
  for i in order index (jobs.map (·.toCommon)) do
    if let some job := jobs[i]? then summaries := summaries.set! i (← emitJob env emit job)
  let outputs := jobs.map fun job => job.output?.map (·.path.toString)
  printSummaries (parsed.getD "--output" "json" == "json") (outputs.all (·.isNone)) (summaries.zip outputs)
  return exitCode summaries

def run (l : Language α) (parsed : Parsed) : IO UInt32 := do
  match parsed.get? "--batch" with
  | some file =>
    if let some option := batchConflict? l parsed then
      return ← Cli.Exit.usageError s!"{l.place} module generate" s!"'{option}' cannot be used with '--batch'"
    match ← batchJobs l parsed file with
    | .ok jobs => runJobs l parsed jobs
    | .error (code, message) => Cli.Exit.fail code message
  | none =>
    match optionJob l parsed with
    | .ok job => runJobs l parsed #[job]
    | .error message => Cli.Exit.usageError s!"{l.place} module generate" message

def command (l : Language α) : Cli.Command := {
  name := "module generate"
  summary := l.summary
  options := l.options
  details := l.details
  run := run l }

end Leanfran.Module
