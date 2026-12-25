import Leanfran.Embed.Types

open Lean System

namespace Leanfran.Embed.Host

abbrev Launch := Context → IO (Except Failure (String × Array String))

def mismatch (package version install : String) (found : Option String) : Failure :=
  let installed := match found with
    | some found => s!"{package} {found} is installed"
    | none => s!"{package} of an earlier release is installed"
  .environment s!"{installed}, but this compiler is {version}; install the package of this compiler's release with `{install}`"

/-- The files, in a directory of the project or above it, that select the package that a launch finds. -/
private def dependencyFiles : Array String := #[
  ".tool-versions", ".cargo/config.toml", "rust-toolchain", "rust-toolchain.toml", ".python-version", "pyproject.toml",
  "uv.lock", "node_modules/leanfran/package.json", ".clojure/deps.edn", "deps.edn", "vendor/composer/installed.json",
  "vendor/conao3/leanfran/src/Lean.php", "go.mod", "go.sum", "go.work", "go.work.sum", "vendor/modules.txt",
  ".ruby-version", "Gemfile", "Gemfile.lock", ".swift-version", "Package.swift", "Package.resolved", "global.json",
  "obj/project.assets.json", "mix.exs", "mix.lock", "pubspec.yaml", "pubspec.lock", ".dart_tool/package_config.json",
  "build.zig", "build.zig.zon"]

private partial def withParents (dir : FilePath) (found : Array FilePath := #[]) : Array FilePath :=
  match dir.parent with
  | some parent => if parent == dir then found.push dir else withParents parent (found.push dir)
  | none => found.push dir

private def realPath (path : FilePath) : IO FilePath :=
  return (← (IO.FS.realPath path).toBaseIO).toOption.getD path

/-- The contents of the `dependencyFiles` of the root and of the configured `paths`. -/
private def dependencies (ctx : Context) : IO (Array (String × ByteArray)) := do
  let paths := (ctx.settings.config.getObjValAs? (Array String) "paths").toOption.getD #[]
  let mut dirs : Array FilePath := #[]
  for dir in #[ctx.root] ++ paths.map (fun (path : String) => ctx.root / path) do
    for dir in withParents (← realPath dir) do
      unless dirs.contains dir do dirs := dirs.push dir
  let mut found := #[]
  for dir in dirs do
    for name in dependencyFiles do
      if let .ok content ← (IO.FS.readBinFile (dir / name)).toBaseIO then
        found := found.push ((dir / name).toString, content)
  return found

/-- The time and the size of every file that a command, which runs in `root`, names, also in a class path. The time
    of a directory is left out, since `sync` writes in the directories of the project. -/
private def installed (root : FilePath) (command : String × Array String) :
    IO (Array (Option (IO.FS.SystemTime × UInt64))) :=
  ((#[command.1] ++ command.2).flatMap (·.splitOn ":" |>.toArray)).mapM fun (path : String) => do
    let info := (← (root / path).metadata.toBaseIO).toOption
    return info.bind fun info => if info.type == .file then some (info.modified, info.byteSize) else none

/-- A launch that succeeded, and what it depended on. -/
structure Launched where
  cwd : FilePath
  config : Json
  dependencies : Array (String × ByteArray)
  installed : Array (Option (IO.FS.SystemTime × UInt64))
  command : String × Array String

/-- The last successful launch for each language, release and root. -/
abbrev Launches := Std.HashMap (String × String × String) Launched

/-- `launch`, which runs again only when it failed before or when the directory, the settings, the dependencies of the
    project or the files of the package differ. The environment variables of a process stay the same. -/
def memoize (launches : IO.Ref Launches) (version : String) (launch : Launch) : Launch := fun ctx => do
  let key := (ctx.lang, version, (← realPath ctx.root).toString)
  let cwd ← IO.currentDir
  let dependencies ← dependencies ctx
  if let some last := (← launches.get)[key]? then
    if last.cwd == cwd && last.config == ctx.settings.config && last.dependencies == dependencies &&
        last.installed == (← installed ctx.root last.command) then
      return .ok last.command
  match ← launch ctx with
  | .ok command =>
    let last := {cwd, config := ctx.settings.config, dependencies, installed := ← installed ctx.root command, command}
    launches.modify (·.insert key last)
    return .ok command
  | .error failure =>
    launches.modify (·.erase key)
    return .error failure

private initialize launches : IO.Ref Launches ← IO.mkRef {}

def environment (ctx : Context) (version generatorVersion : String) : Array (String × Option String) := #[
  ("LEANFRAN_CLI", some ctx.app.toString), ("LEANFRAN_VERSION", some version),
  ("LEANFRAN_GENERATOR_VERSION", some generatorVersion), ("LEANFRAN_LEAN_VERSION", some Lean.versionString),
  ("LEANFRAN_AUTO_SYNC", some "0"),
  ("PYTHONDONTWRITEBYTECODE", some "1")]

def call [FromJson α] (launch : Launch) (version generatorVersion : String) (ctx : Context) (command : String)
    (input : Json) : IO (Except Failure α) := do
  let (cmd, prefixArgs) ← match ← memoize launches version launch ctx with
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
