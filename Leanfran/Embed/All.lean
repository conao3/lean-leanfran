import Leanfran.Embed.Cli

open Lean System Leanfran

namespace Leanfran.Embed.All

private def captured (action : IO UInt32) : IO (UInt32 × String) := do
  let buffer ← IO.mkRef {}
  let code ← IO.withStdout (.ofBuffer buffer) action
  return (code, (String.fromUTF8? (← buffer.get).data).getD "")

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
    let status ← if json then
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
