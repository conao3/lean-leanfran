import LeanDart.ModelTests
import Leanfran.Embed
import Leanfran.Version

/-! The Lean blocks of a Dart package. The scan and the translation run in the Dart package `leanfran`. -/

open Lean System Leanfran.Embed

namespace LeanDart.Embed

def lakefile : String :=
  "name = \"leanfran-dart-workspace\"\n" ++
  "defaultTargets = [\"LeanDartEmbed\", \"LeanDartCsimp\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanDartEmbed\"\nglobs = [\"LeanDartEmbed.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanDartModels\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanDartCsimp\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanDartLib\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanDartModel\"\n" ++
  "\n[[lean_lib]]\nname = \"Proofs\"\n"

private def add : String := s!"dart pub add leanfran:{Leanfran.version}"

private def setup : String := "set LEANFRAN_DART_CLI or [embed.dart] cli to bin/leanfran.dart of the package leanfran"

/-- `dart pub get` writes `.dart_tool/package_config.json` in the package, or in the root of its workspace. -/
private partial def findConfig (dir : FilePath) : IO (Option FilePath) := do
  let config := dir / ".dart_tool" / "package_config.json"
  if ← config.pathExists then return some config
  match dir.parent with
  | some parent => if parent == dir then return none else findConfig parent
  | none => return none

/-- The directory of the package `leanfran`. A relative `rootUri` starts at the directory of the file. -/
def packageRoot (config : FilePath) (text : String) : Except String (Option FilePath) := do
  let json ← Json.parse text
  unless (json.getObjValAs? Nat "configVersion").toOption == some 2 do throw "configVersion is not 2"
  let packages ← json.getObjValAs? (Array Json) "packages"
  let some package := packages.find? fun p => (p.getObjValAs? String "name").toOption == some "leanfran" | return none
  let uri ← package.getObjValAs? String "rootUri"
  if uri.startsWith "file:" then
    let some path := System.Uri.fileUriToPath? uri | throw s!"invalid rootUri: {uri}"
    return some path
  return some (config.parent.getD "." / System.Uri.unescapeUri uri)

/-- The nearest configuration above each directory that the scan reads, and then above the root. -/
private def configs (ctx : Context) : IO (Array FilePath) := do
  let paths := (ctx.settings.config.getObjValAs? (Array String) "paths").toOption.getD #["lib"]
  let mut found := #[]
  for path in paths.push "." do
    let .ok dir ← (IO.FS.realPath (ctx.root / path)).toBaseIO | continue
    if let some config ← findConfig dir then
      unless found.contains config do found := found.push config
  return found

private def cli (ctx : Context) : IO (Except Failure FilePath) := do
  if let some path ← IO.getEnv "LEANFRAN_DART_CLI" then
    unless path.isEmpty do return .ok ((← IO.currentDir) / path)
  if let .ok path := ctx.settings.config.getObjValAs? String "cli" then
    if path.isEmpty then return .error (.environment s!"[embed.dart] cli is empty; {setup}")
    return .ok (ctx.root / path)
  let configs ← configs ctx
  for config in configs do
    let .ok text ← (IO.FS.readFile config).toBaseIO
      | return .error (.environment s!"could not read {config}; run 'dart pub get', or {setup}")
    match packageRoot config text with
    | .ok (some root) => return .ok (root / "bin" / "leanfran.dart")
    | .ok none => continue
    | .error e => return .error (.environment s!"could not read {config}: {e}; run 'dart pub get', or {setup}")
  match configs[0]? with
  | some config => return .error (.environment s!"{config} has no package leanfran; run '{add}', or {setup}")
  | none => return .error (.environment s!"no .dart_tool/package_config.json in {ctx.root}; run 'dart pub get', or {setup}")

/-- The script runs directly, without the subcommands of `dart`, which need a writable home directory. -/
def launch : Host.Launch := fun ctx => do
  let cli ← match ← cli ctx with
    | .ok cli => pure cli
    | .error failure => return .error failure
  if !(← cli.pathExists) || (← cli.isDir) then
    return .error (.environment s!"no file {cli}; {setup}")
  match ← (IO.Process.output {cmd := "dart", args := #[cli.toString, "--version"], cwd := some ctx.root}).toBaseIO with
  | .error e => return .error (.environment s!"could not run dart ({e}); put the Dart SDK 3.14.3 or later on PATH")
  | .ok out =>
    unless out.exitCode == 0 do
      return .error (.environment s!"could not run {cli} with dart; {setup}" (out.stdout ++ out.stderr))
    let found := out.stdout.trimAscii.toString
    unless found == Leanfran.version do
      return .error (Host.mismatch "the Dart package leanfran" Leanfran.version add (some found))
    return .ok ("dart", #[cli.toString])

def backend (generatorVersion : String) : Backend := {
  lang := "dart", generatorVersion, State := Unit
  projectFile? := some "pubspec.yaml"
  scan := Host.scan launch Leanfran.version generatorVersion
  translate := Host.translate launch Leanfran.version generatorVersion
  lakefile
  supportFiles := #[{path := "LeanDartLib/Dart.lean", text := include_str "../lean/LeanDartLib/Dart.lean"}]
  csimp := "LeanDartCsimp"
  ownedDirs := #["LeanDartEmbed"], verificationDir := "."
  columnUnit := .utf16
  generate := fun ctx _ _ blocks => Batch.run #[] ctx blocks
  extraOutputs := fun _ _ scan summaries => return ModelTests.files generatorVersion scan summaries}

end LeanDart.Embed
