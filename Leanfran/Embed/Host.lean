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
  ("LEANFRAN_PYTHON_AUTO_SYNC", some "0"), ("LEANFRAN_TS_AUTO_SYNC", some "0"),
  ("PYTHONDONTWRITEBYTECODE", some "1")]

def call [FromJson α] (launch : Launch) (version generatorVersion : String) (ctx : Context) (command : String)
    (args : Array String) (input : Option String) : IO (Except Failure α) := do
  let (cmd, prefixArgs) ← match ← launch ctx with
    | .ok launch => pure launch
    | .error failure => return .error failure
  let spawned ← (IO.Process.spawn {
    cmd, args := prefixArgs ++ #[command] ++ args, cwd := some ctx.root
    env := environment ctx version generatorVersion
    stdin := .piped, stdout := .piped, stderr := .piped}).toBaseIO
  let child ← match spawned with
    | .ok child => pure child
    | .error error => return .error (.environment s!"could not start {cmd}: {error}")
  let (stdin, child) ← child.takeStdin
  stdin.putStr (input.getD "")
  stdin.flush
  let stdout ← IO.asTask child.stdout.readToEnd Task.Priority.dedicated
  let stderr ← child.stderr.readToEnd
  let stdout ← IO.ofExcept stdout.get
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

def scan (launch : Launch) (version generatorVersion : String) (ctx : Context) :
    IO (Except Failure (Scan × Unit)) := do
  return (·, ()) <$> (← call launch version generatorVersion ctx "scan"
    #["--root", ctx.root.toString, "--dir", ctx.dir.toString] none)

def translate (launch : Launch) (version generatorVersion : String) (ctx : Context) (_ : Unit)
    (input : TranslateInput) : IO (Except Failure Translation) :=
  call launch version generatorVersion ctx "translate" #["--root", ctx.root.toString] (some (toJson input).compress)

def scanInput (launch : Launch) (version generatorVersion : String) (ctx : Context) :
    IO (Except Failure (Scan × Unit)) := do
  let input := Json.mkObj [("format", toJson (1 : Nat)), ("root", toJson ctx.root.toString)]
  return (·, ()) <$> (← call launch version generatorVersion ctx "scan" #[] (some input.compress))

def translateInput (launch : Launch) (version generatorVersion : String) (ctx : Context) (_ : Unit)
    (input : TranslateInput) : IO (Except Failure Translation) :=
  let input := (toJson input).setObjVal! "root" (toJson ctx.root.toString)
  call launch version generatorVersion ctx "translate" #[] (some input.compress)

end Leanfran.Embed.Host
