import Leanfran.Cli
import Leanfran.Config
import Leanfran.Generate
import Leanfran.Runtime
import Leanfran.Version

open Lean System

namespace Leanfran.Doctor

/-- What `<command> --version` prints first, or `none` when the command does not run. -/
private def probe (cmd : String) : IO (Option String) := do
  match ← (IO.Process.output {cmd, args := #["--version"]}).toBaseIO with
  | .ok output =>
    if output.exitCode != 0 then return none
    return some ((output.stdout.splitOn "\n").headD "").trimAscii.toString
  | .error _ => return none

structure Tool where
  name : String
  version? : Option String
  /-- The version that the compiler needs, when it needs one. -/
  expected? : Option String := none

def Tool.ok (tool : Tool) : Bool :=
  match tool.version?, tool.expected? with
  | none, _ => false
  | some _, none => true
  | some version, some expected =>
    let marker := if tool.name == "lake" then "Lean version " else "version "
    match version.splitOn marker with
    | [_, rest] => (rest.takeWhile fun c => !c.isWhitespace && c != ',' && c != ')').toString == expected
    | _ => false

instance : ToJson Tool where
  toJson tool := Json.mkObj <| [("ok", toJson tool.ok), ("version", toJson tool.version?)] ++
    (tool.expected?.map fun expected => ("expected", toJson expected)).toList

def Tool.text (tool : Tool) : String :=
  match tool.version?, tool.expected? with
  | none, _ => "not on PATH"
  | some version, some expected => if tool.ok then version else s!"{version} (leanfran needs Lean {expected})"
  | some version, none => version

structure Project where
  file : FilePath
  embed : Array String := #[]
  generate : Array String := #[]
  error? : Option String := none

instance : ToJson Project where
  toJson project := Json.mkObj <| [("file", toJson project.file.toString),
    ("embed", toJson project.embed), ("generate", toJson project.generate)] ++
    (project.error?.map fun error => ("error", toJson error)).toList

def project (root : FilePath) (backends : Array Generate.Backend) : IO Project := do
  let file := root / Config.fileName
  match ← Config.load root with
  | .error message => return {file, error? := some message}
  | .ok config =>
    let config := config.getD {}
    let embed := config.embed.map fun entry => entry.lang
    if backends.isEmpty || config.generate.isEmpty then return {file, embed}
    -- readConfig calls Generate.readTables without starting a build.
    match ← Generate.readConfig backends root with
    | .error (_, message) => return {file, embed, error? := some message}
    | .ok (_, tables) => return {file, embed, generate := tables.map fun t => t.backend.lang}

structure Report where
  project? : Option Project
  toolchainError? : Option String
  runtimes : Array Runtime.Pin

def Report.ok (report : Report) : Bool :=
  report.toolchainError?.isNone && report.project?.all (fun p => p.error?.isNone) &&
    report.runtimes.all (fun pin => pin.ok)

def inspect (dir : FilePath) (backends : Array Generate.Backend := #[]) : IO Report := do
  let root? ← Embed.Project.findUp Config.fileName dir
  let root := root?.getD dir
  let project? ← root?.mapM fun path => project path backends
  let toolchainError? := match ← Embed.Workspace.checkToolchain root with
    | .error failure => some failure.message
    | .ok _ => none
  return {project?, toolchainError?, runtimes := ← Runtime.check root}

def run (parsed : Cli.Parsed) (backends : Array Generate.Backend := #[]) : IO UInt32 := do
  let dir ← match ← Embed.Project.start (parsed.getD "--dir" ".") with
    | .ok dir => pure dir
    | .error failure =>
      failure.report
      return failure.code
  let lake := (← IO.getEnv "LAKE").getD "lake"
  let tools : Array Tool := #[
    {name := "lean", version? := ← probe "lean", expected? := some Lean.versionString},
    {name := "lake", version? := ← probe lake, expected? := some Lean.versionString}]
  let report ← inspect dir backends
  let {project?, toolchainError?, runtimes} := report
  let ok := tools.all (fun tool => tool.ok) && report.ok
  if parsed.get? "--output" == some "json" then
    IO.println (Json.mkObj ([("ok", toJson ok), ("leanfran", toJson version), ("builtWith", toJson Lean.versionString)] ++
      tools.toList.map (fun tool => (tool.name, toJson tool)) ++ [
        ("toolchainError", toJson toolchainError?), ("runtimes", toJson runtimes),
        ("project", toJson project?)])).compress
  else
    IO.println s!"leanfran: {versionLine}"
    for tool in tools do IO.println s!"{tool.name}: {tool.text}"
    if let some message := toolchainError? then IO.println message
    for runtime in runtimes do IO.println runtime.text
    IO.println <| "project: " ++ match project? with
      | none => s!"no {Config.fileName} in {dir} or a directory above it"
      | some {file, error? := some error, ..} => s!"{file}: {error}"
      | some {file, embed, generate, ..} =>
        s!"{file} (embed: [{", ".intercalate embed.toList}], generate: [{", ".intercalate generate.toList}])"
  return if ok then Cli.Exit.ok else Cli.Exit.environment

def command (backends : Array Generate.Backend := #[]) : Cli.Command := {
  name := "doctor"
  summary := "Report the Lean toolchain on PATH and the project that the commands would use."
  options := #[
    {name := "--dir", metavar := "<dir>", default? := some ".", description := "Start looking for leanfran.toml here."},
    {name := "--output", choices := #["json", "text"], default? := some "text", description := "Format of the report."}]
  details := "Prints the versions of leanfran, `lean` and `lake`, and the leanfran.toml with its [embed.<language>] tables.\n" ++
    "Exits with 255 when `lean` or `lake` is missing, `lean` is not the version that leanfran was built with, or\n" ++
    "leanfran.toml is invalid. It runs no build and writes no file."
  run := fun parsed => run parsed backends }

end Leanfran.Doctor
