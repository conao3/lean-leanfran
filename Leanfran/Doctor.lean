import Leanfran.Cli
import Leanfran.Config
import Leanfran.Embed.Project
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

private def mentions (text part : String) : Bool := (text.splitOn part).length > 1

structure Tool where
  name : String
  version? : Option String
  /-- The version that the compiler needs, when it needs one. -/
  expected? : Option String := none

def Tool.ok (tool : Tool) : Bool :=
  match tool.version?, tool.expected? with
  | none, _ => false
  | some _, none => true
  | some version, some expected => mentions version s!"version {expected}"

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
  error? : Option String := none

instance : ToJson Project where
  toJson project := Json.mkObj <| [("file", toJson project.file.toString), ("embed", toJson project.embed)] ++
    (project.error?.map fun error => ("error", toJson error)).toList

private def project (dir : FilePath) : IO (Option Project) := do
  let some root ← Embed.Project.findUp Config.fileName dir | return none
  let file := root / Config.fileName
  match ← Config.load root Config.languages with
  | .ok config => return some {file, embed := (config.getD {}).embed.map (·.lang)}
  | .error message => return some {file, error? := some message}

def run (parsed : Cli.Parsed) : IO UInt32 := do
  let dir ← match ← Embed.Project.start (parsed.getD "--dir" ".") with
    | .ok dir => pure dir
    | .error failure =>
      failure.report
      return failure.code
  let tools : Array Tool := #[
    {name := "lean", version? := ← probe "lean", expected? := some Lean.versionString},
    {name := "lake", version? := ← probe "lake"}]
  let project? ← project dir
  let ok := tools.all (·.ok) && project?.all (·.error?.isNone)
  if parsed.get? "--output" == some "json" then
    IO.println (Json.mkObj ([("ok", toJson ok), ("leanfran", toJson version), ("builtWith", toJson Lean.versionString)] ++
      tools.toList.map (fun tool => (tool.name, toJson tool)) ++ [("project", toJson project?)])).compress
  else
    IO.println s!"leanfran: {versionLine}"
    for tool in tools do IO.println s!"{tool.name}: {tool.text}"
    IO.println <| "project: " ++ match project? with
      | none => s!"no {Config.fileName} in {dir} or a directory above it"
      | some {file, error? := some error, ..} => s!"{file}: {error}"
      | some {file, embed, ..} =>
        s!"{file} ({if embed.isEmpty then "no [embed.<language>] table" else ", ".intercalate embed.toList})"
  return if ok then Cli.Exit.ok else Cli.Exit.environment

def command : Cli.Command := {
  name := "doctor"
  summary := "Report the Lean toolchain on PATH and the project that the commands would use."
  options := #[
    {name := "--dir", metavar := "<dir>", default? := some ".", description := "Start looking for leanfran.toml here."},
    {name := "--output", choices := #["json", "text"], default? := some "text", description := "Format of the report."}]
  details := "Prints the versions of leanfran, `lean` and `lake`, and the leanfran.toml with its [embed.<language>] tables.\n" ++
    "Exits with 255 when `lean` or `lake` is missing, `lean` is not the version that leanfran was built with, or\n" ++
    "leanfran.toml is invalid. It runs no build and writes no file."
  run }

end Leanfran.Doctor
