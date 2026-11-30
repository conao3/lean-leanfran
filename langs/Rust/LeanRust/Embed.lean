import Leanfran.Embed
import Leanfran.Version

open Lean System Leanfran.Embed

namespace LeanRust.Embed

def instancesSource : String := include_str "../crates/leanfran-build/lean/Instances.lean"

def lakefile : String :=
  "name = \"leanfran-rust-workspace\"\n" ++
  "defaultTargets = [\"LeanRustEmbed\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanRustEmbed\"\nroots = [\"LeanRustGen.Embed\"]\nglobs = [\"LeanRustGen.Embed.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanRustLib\"\nroots = [\"LeanRustGen.Lib\"]\nglobs = [\"LeanRustGen.Lib.+\"]\n"

def paths (ctx : Context) : Array String :=
  (ctx.settings.config.getObjValAs? (Array String) "paths").toOption.getD #["."]

def ready (ctx : Context) : IO (Except Failure Unit) := do
  for path in paths ctx do
    unless ← (ctx.root / path / "Cargo.toml").pathExists do
      return .error (.content
        s!"no Cargo.toml in {path}; set the paths of [embed.rust] in {Leanfran.Config.fileName} to the directories of the crates")
  return .ok ()

/-- The version in `leanfran <version> (Lean <version>)`, which `cargo leanfran --version` prints. -/
def printedVersion (text : String) : Option String :=
  match text.trimAscii.toString.splitOn " " with
  | "leanfran" :: version :: _ => some version
  | _ => none

def launch : Host.Launch := fun ctx => do
  let version := Leanfran.version
  let install := s!"nix profile install 'github:conao3/lean-leanfran/v{version}#cargo-leanfran'"
  let probe : IO.Process.SpawnArgs := {cmd := "cargo", args := #["leanfran", "--version"], cwd := some ctx.root}
  match ← (IO.Process.output probe).toBaseIO with
  | .error _ => return .error (.environment "`cargo` is not on PATH; leanfran runs `cargo leanfran` to read the crates")
  | .ok out =>
    unless out.exitCode == 0 do
      return .error (.environment s!"could not run `cargo leanfran`; install it with `{install}`" out.stderr)
    let found := printedVersion out.stdout
    unless found == some version do
      return .error (Host.mismatch "the Cargo command cargo-leanfran" version install found)
    return .ok ("cargo", #["leanfran"])

def rustfmt (file : FilePath) : IO (Except Failure Unit) := do
  match ← (IO.Process.output {cmd := "rustfmt", args := #["--edition", "2021", file.toString]}).toBaseIO with
  | .error error => return .error (.environment s!"could not run rustfmt: {error}")
  | .ok out =>
    if out.exitCode == 0 then return .ok ()
    return .error (.environment s!"rustfmt exited with {out.exitCode}" (out.stdout ++ out.stderr))

def generate (ctx : Context) (blocks : Array Block) : IO (Except Failure (Array Generated)) := do
  match ← Batch.run #[] ctx blocks with
  | .error failure => return .error failure
  | .ok generated =>
    for g in generated do
      for file in g.files do
        if let .error failure ← rustfmt (g.stage / file) then return .error failure
    return .ok generated

def translate (input : TranslateInput) : Except Failure Translation :=
  let late := ", ".intercalate (input.scan.late.map (·.name)).toList
  .error (.content (s!"leanfran --lang rust sync does not generate these lean! blocks, which use the model of the crate " ++
    s!"or its @[csimp] replacements (lean/LeanRustGen/Csimp.lean): {late}; run `cargo leanfran extract` and `cargo build`"))

def backend (generatorVersion : String) : Backend := {
  lang := "rust", generatorVersion, State := Unit
  projectFile? := some "Cargo.toml", ready
  scan := Host.scan launch Leanfran.version generatorVersion
  translate := fun _ _ input => return translate input
  lakefile, supportFiles := #[{path := "LeanRustGen/Lib/Instances.lean", text := instancesSource}]
  ownedDirs := #["LeanRustGen/Embed"], verificationDir := "."
  ignored := #["/rust/*", "!/rust/cache/"]
  columnUnit := .codePoint
  generate := fun ctx _ _ blocks => generate ctx blocks
  supportModules := fun _ _ => #[], extraOutputs := fun _ _ _ _ => pure (.ok #[])}

end LeanRust.Embed
