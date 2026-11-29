import Leanfran.Embed.Cli

open Lean System Leanfran

namespace Leanfran.Embed.All

private def cargo (root : FilePath) (command : String) (proved : Bool) : IO UInt32 := do
  let args := #["leanfran", command] ++ if proved then #["--require", "proved"] else #[]
  let probe ← (IO.Process.output {cmd := "cargo", args := #["leanfran", "--version"], cwd := some root}).toBaseIO
  unless probe.toOption.any (·.exitCode == 0) do
    return ← Cli.Exit.fail Cli.Exit.environment "could not run `cargo leanfran`; put cargo and cargo-leanfran on PATH"
  let child ← IO.Process.spawn {
    cmd := "cargo", args, cwd := some root, env := #[("LEANFRAN_CLI", some (← IO.appPath).toString)]}
  let code ← child.wait
  if [Cli.Exit.ok, Cli.Exit.unmet, Cli.Exit.usage, Cli.Exit.content, Cli.Exit.environment].contains code then return code
  Cli.Exit.fail Cli.Exit.environment s!"cargo leanfran {command} exited with {code}"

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
  let mut code := Cli.Exit.ok
  for embed in config.embed do
    let status ← if embed.lang == "rust" then
        if command == "sync" then pure Cli.Exit.ok
        else cargo root command (parsed.flag "--require" || config.proved)
      else run embed.lang (command :: args.toList)
    code := max code status
  return code

def commands (run : String → List String → IO UInt32) (languages : Array Config.Language := Config.languages) :
    Array Cli.Command :=
  commandsWith (execute languages run) ", for every [embed.<language>] table of leanfran.toml"

end Leanfran.Embed.All
