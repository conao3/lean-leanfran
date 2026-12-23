import Leanfran.Embed.Types

open Lean System

namespace Leanfran.Embed.Host

abbrev Launch := Context → IO (Except Failure (String × Array String))

def mismatch (package version install : String) (found : Option String) : Failure :=
  let installed := match found with
    | some found => s!"{package} {found} is installed"
    | none => s!"{package} of an earlier release is installed"
  .environment s!"{installed}, but this compiler is {version}; install the package of this compiler's release with `{install}`"

def environment (ctx : Context) (version generatorVersion : String) : Array (String × Option String) := #[
  ("LEANFRAN_CLI", some ctx.app.toString), ("LEANFRAN_VERSION", some version),
  ("LEANFRAN_GENERATOR_VERSION", some generatorVersion), ("LEANFRAN_LEAN_VERSION", some Lean.versionString),
  ("LEANFRAN_AUTO_SYNC", some "0"),
  ("PYTHONDONTWRITEBYTECODE", some "1")]

def call [FromJson α] (launch : Launch) (version generatorVersion : String) (ctx : Context) (command : String)
    (input : Json) : IO (Except Failure α) := do
  let (cmd, prefixArgs) ← match ← launch ctx with
    | .ok launch => pure launch
    | .error failure => return .error failure
  let spawned ← (IO.Process.spawn {
    cmd, args := prefixArgs.push command, cwd := some ctx.root
    env := environment ctx version generatorVersion
    stdin := .piped, stdout := .piped, stderr := .piped}).toBaseIO
  let child ← match spawned with
    | .ok child => pure child
    | .error error => return .error (.environment s!"could not start {cmd}: {error}")
  let stdout ← IO.asTask child.stdout.readToEnd Task.Priority.dedicated
  let stderr ← IO.asTask child.stderr.readToEnd Task.Priority.dedicated
  let child ← do
    let (stdin, child) ← child.takeStdin
    discard <| (do stdin.putStr input.compress; stdin.flush : IO Unit).toBaseIO
    pure child
  let stdout ← IO.ofExcept stdout.get
  let stderr ← IO.ofExcept stderr.get
  let code ← child.wait
  let name := s!"{cmd} {command}"
  match code with
  | 0 =>
    match Json.parse stdout >>= fromJson? with
    | .ok value =>
      unless stderr.isEmpty do IO.eprint stderr
      return .ok value
    | .error message => return .error (.environment s!"{name} printed output that leanfran cannot read: {message}" stderr)
  | code =>
    let known := code == Cli.Exit.content || code == Cli.Exit.environment
    let message := if known && !stderr.trimAscii.isEmpty then "" else s!"{name} exited with {code}"
    return .error {code := if code == Cli.Exit.content then code else Cli.Exit.environment, message, output := stderr}

def scanInput (ctx : Context) : Json :=
  Json.mkObj [("format", toJson (1 : Nat)), ("root", toJson ctx.root.toString), ("config", ctx.settings.config),
    ("require", toJson ctx.settings.require)]

def scan (launch : Launch) (version generatorVersion : String) (ctx : Context) :
    IO (Except Failure (Scan × Unit)) := do
  let input := scanInput ctx
  return (·, ()) <$> (← call launch version generatorVersion ctx "scan" input)

def translate (launch : Launch) (version generatorVersion : String) (ctx : Context) (_ : Unit)
    (input : TranslateInput) : IO (Except Failure Translation) :=
  let input := ((toJson input).setObjVal! "root" (toJson ctx.root.toString)).setObjVal! "config" ctx.settings.config
  call launch version generatorVersion ctx "translate" input

end Leanfran.Embed.Host
