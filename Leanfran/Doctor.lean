import Leanfran.Cli
import Leanfran.Config
import Leanfran.Embed.Project
import Leanfran.Generate
import Leanfran.Runtime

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

def probeTool (name cmd : String) : IO Tool := do
  return {name, version? := ← probe cmd}

def Tool.ok (tool : Tool) : Bool := Id.run do
  let some text := tool.version? | return false
  let marker := if tool.name == "lake" then "Lean version " else "version "
  let [_, tail] := text.splitOn marker | return false
  let token := tail.takeWhile fun c => !c.isWhitespace && c != ',' && c != ')'
  return token.toString == Lean.versionString

instance : ToJson Tool where
  toJson tool := Json.mkObj [("ok", toJson tool.ok), ("version", toJson tool.version?),
    ("expected", toJson Lean.versionString)]

def Tool.text (tool : Tool) : String :=
  match tool.version? with
  | none => "could not run --version"
  | some value => if tool.ok then value else s!"{value} (leanfran needs Lean {Lean.versionString})"

structure Project where
  file : FilePath
  embed : Array String := #[]
  generate : Array String := #[]
  error? : Option String := none

instance : ToJson Project where
  toJson project := Json.mkObj <| [("file", toJson project.file.toString), ("embed", toJson project.embed),
    ("generate", toJson project.generate)] ++
    (project.error?.map fun error => ("error", toJson error)).toList

def project (backends : Array Generate.Backend) (root : FilePath) : IO (Option Project) := do
  let file := root / Config.fileName
  match ← Config.load root with
  | .error message => return some {file, error? := some message}
  | .ok none => return none
  | .ok (some config) =>
    let embed := config.embed.map fun entry => entry.lang
    if config.generate.isEmpty then return some {file, embed}
    match ← Generate.readConfig backends root with
    | .error (_, message) => return some {file, embed, error? := some message}
    | .ok (_, tables) => return some {file, embed, generate := tables.map fun t => t.backend.lang}

def Project.text (p : Project) : String :=
  match p.error? with
  | some message => s!"{p.file}: {message}"
  | none => s!"{p.file} (embed: [{", ".intercalate p.embed.toList}], generate: [{", ".intercalate p.generate.toList}])"

def run (backends : Array Generate.Backend) (parsed : Cli.Parsed) : IO UInt32 := do
  let dir ← match ← Embed.Project.start (parsed.getD "--dir" ".") with
    | .ok dir => pure dir
    | .error failure =>
      failure.report
      return failure.code
  let lake := (← IO.getEnv "LAKE").getD "lake"
  let tools := #[← probeTool "lean" "lean", ← probeTool "lake" lake]
  let root := (← Embed.Project.findUp Config.fileName dir).getD dir
  let project? ← project backends root
  let toolchainError? := match ← Embed.Workspace.checkToolchain root with
    | .error failure => some failure.message
    | .ok _ => none
  let runtimes ← Runtime.inspect root
  let ok := tools.all (fun tool => tool.ok) && project?.all (fun p => p.error?.isNone) &&
    toolchainError?.isNone && runtimes.all (fun pin => pin.error?.isNone)
  if parsed.get? "--output" == some "json" then
    IO.println (Json.mkObj ([("ok", toJson ok), ("leanfran", toJson version), ("builtWith", toJson Lean.versionString)] ++
      tools.toList.map (fun tool => (tool.name, toJson tool)) ++ [("project", toJson project?),
        ("toolchainError", toJson toolchainError?), ("runtimes", toJson runtimes)])).compress
  else
    IO.println s!"leanfran: {versionLine}"
    for tool in tools do IO.println s!"{tool.name}: {tool.text}"
    IO.println <| "project: " ++ match project? with
      | none => s!"no {Config.fileName} in {dir} or a directory above it"
      | some p => p.text
    if let some message := toolchainError? then IO.println s!"toolchain: {message}"
    for pin in runtimes do
      IO.println ("runtime: " ++ pin.error?.getD s!"{pin.file} pins leanfran {pin.version}")
  return if ok then Cli.Exit.ok else Cli.Exit.environment

def command (backends : Array Generate.Backend) : Cli.Command := {
  name := "doctor"
  summary := "Report the Lean toolchain on PATH and the project that the commands would use."
  options := #[
    {name := "--dir", metavar := "<dir>", default? := some ".", description := "Start looking for leanfran.toml here."},
    {name := "--output", choices := #["json", "text"], default? := some "text", description := "Format of the report."}]
  details := "Checks Lean, Lake (LAKE), lean-toolchain, [embed.<language>] and [[generate]] tables, and pinned runtimes.\n" ++
    "Exits with 255 for missing tools, version mismatches or invalid configuration. It runs no build and writes no file."
  run := run backends }

end Leanfran.Doctor
