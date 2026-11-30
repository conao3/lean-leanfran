import Leanfran.Embed.Cli

open Lean System Leanfran

namespace Leanfran.Embed.All

private def cargo (root : FilePath) (command : String) (proved json : Bool) : IO UInt32 := do
  let args := #["leanfran", command] ++ if proved then #["--require", "proved"] else #[]
  let probe ← (IO.Process.output {cmd := "cargo", args := #["leanfran", "--version"], cwd := some root}).toBaseIO
  unless probe.toOption.any (·.exitCode == 0) do
    return ← Cli.Exit.fail Cli.Exit.environment "could not run `cargo leanfran`; put cargo and cargo-leanfran on PATH"
  let spawn : IO.Process.SpawnArgs := {
    cmd := "cargo", args, cwd := some root, env := #[("LEANFRAN_CLI", some (← IO.appPath).toString)]}
  let code ← if json then do
      let out ← IO.Process.output spawn
      IO.eprint (out.stdout ++ out.stderr)
      pure out.exitCode
    else (← IO.Process.spawn spawn).wait
  if [Cli.Exit.ok, Cli.Exit.unmet, Cli.Exit.usage, Cli.Exit.content, Cli.Exit.environment].contains code then return code
  Cli.Exit.fail Cli.Exit.environment s!"cargo leanfran {command} exited with {code}"

private def captured (action : IO UInt32) : IO (UInt32 × String) := do
  let buffer ← IO.mkRef {}
  let code ← IO.withStdout (.ofBuffer buffer) action
  return (code, String.fromUTF8! (← buffer.get).data)

def execute (languages : Array Config.Language) (run : String → List String → IO UInt32) (command : String)
    (parsed : Cli.Parsed) : IO UInt32 := do
  let fail := fun (failure : Failure) => do
    failure.report
    return failure.code
  let dir ← match ← Project.start (parsed.getD "--dir" ".") with
    | .ok dir => pure dir
    | .error failure => return ← fail failure
  let some root ← Project.findUp Config.fileName dir
    | Cli.Exit.fail Cli.Exit.usage s!"no {Config.fileName} in {dir} or a directory above it"
  let config ← match ← Config.load root languages with
    | .ok config => pure (config.getD {})
    | .error message => return ← fail (.content "" message)
  if config.embed.isEmpty then
    return ← Cli.Exit.fail Cli.Exit.usage s!"{root / Config.fileName} has no [embed.<language>] table"
  let flag (name : String) := if parsed.flag name then #[name] ++ parsed.many name else #[]
  let args := #["--dir", dir.toString] ++ flag "--verbose" ++ flag "--require"
  let json := parsed.get? "--output" == some "json"
  let args := args ++ if json then flag "--output" else #[]
  let mut code := Cli.Exit.ok
  let mut rows := #[]
  for embed in config.embed do
    let status ← if embed.lang == "rust" then
        if command == "sync" then pure Cli.Exit.ok
        else cargo root command (parsed.flag "--require" || config.proved) json
      else if json then
        let (status, printed) ← captured (run embed.lang (command :: args.toList))
        if let .ok value := Json.parse printed then rows := rows.push (embed.lang, value)
        pure status
      else run embed.lang (command :: args.toList)
    code := max code status
  if json then IO.println (Json.mkObj rows.toList).compress
  return code

def commands (run : String → List String → IO UInt32) (languages : Array Config.Language := Config.languages) :
    Array Cli.Command :=
  commandsWith (execute languages run) ", for every [embed.<language>] table of leanfran.toml"

end Leanfran.Embed.All
