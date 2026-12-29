import Leanfran.Embed.Cli

open Lean System Leanfran

namespace Leanfran.Embed.All

private def text (buffer : IO.Ref IO.FS.Stream.Buffer) : IO String :=
  return (String.fromUTF8? (← buffer.get).data).getD ""

/-- The status of `action` with what it printed and what it wrote to the standard error, which is passed on. -/
private def captured (action : IO UInt32) : IO (UInt32 × String × String) := do
  let out ← IO.mkRef {}
  let err ← IO.mkRef {}
  let code ← IO.withStdout (.ofBuffer out) (IO.withStderr (.ofBuffer err) action)
  let errors ← text err
  IO.eprint errors
  return (code, ← text out, errors)

/-- The value of a language in the JSON of all languages: what its command printed, or
    `{"error": {"code", "message"}}` with its status and the last line of its messages when it printed no JSON. -/
def row (code : UInt32) (printed errors : String) : Json :=
  match Json.parse printed with
  | .ok value => value
  | .error _ =>
    let lines := (errors.splitOn "\n").map (·.trimAscii.toString) |>.filter (!·.isEmpty)
    let last := lines.getLast?.getD "the command printed no JSON"
    let message := ((last.dropPrefix? "leanfran: ").map (·.toString)).getD last
    Json.mkObj [("error", Json.mkObj [("code", toJson code.toNat), ("message", toJson message)])]

private def valid (command : String) (value : Json) : Bool :=
  if command == "sync" then
    (value.getObjValAs? Nat "blocks").isOk && (value.getObjValAs? Bool "changed").isOk &&
      (value.getObjValAs? (Array String) "removed").isOk
  else
    ["blocks", "theorems", "functions"].all fun key =>
      ((value.getObjValAs? (Array Json) key).toOption).any fun rows =>
        rows.all fun r => (r.getObjValAs? String "status").isOk &&
          (r.getObjValAs? String (if key == "blocks" then "name" else if key == "functions" then "id" else "block")).isOk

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
        let (status, printed, errors) ← captured (run embed.lang (command :: args.toList))
        if (status <= 1 || !printed.trimAscii.isEmpty) && !(Json.parse printed).toOption.any (valid command) then
          let message := s!"invalid {command} response for {embed.lang}"
          IO.eprintln message
          rows := rows.push (embed.lang, row 255 "" message)
          pure 255
        else
          rows := rows.push (embed.lang, row status printed errors)
          pure status
      else run embed.lang (command :: args.toList)
    code := max code status
  if json then IO.println (Json.mkObj rows.toList).compress
  return code

def commands (run : String → List String → IO UInt32) (languages : Array Config.Language := Config.languages) :
    Array Cli.Command :=
  commandsWith (execute languages run) ", for every [embed.<language>] table of leanfran.toml"

end Leanfran.Embed.All
