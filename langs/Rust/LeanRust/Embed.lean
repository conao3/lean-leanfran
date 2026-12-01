import Leanfran.Embed
import Leanfran.Version

open Lean System Leanfran.Embed

namespace LeanRust.Embed

def instancesSource : String := include_str "Instances.lean"

def aeneasModelSource : String := include_str "AeneasModel.lean"

def lakefile : String :=
  "name = \"leanfran-rust-workspace\"\n" ++
  "defaultTargets = [\"LeanRustEmbed\", \"LeanRustCsimp\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanRustEmbed\"\nroots = [\"LeanRustGen.Embed\"]\nglobs = [\"LeanRustGen.Embed.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanRustCsimp\"\nroots = [\"LeanRustGen.Csimp\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanRustLib\"\nroots = [\"LeanRustGen.Lib\"]\nglobs = [\"LeanRustGen.Lib.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanRustModel\"\n" ++
  "roots = [\"LeanRustGen.Model\", \"LeanRustGen.Alias\", \"LeanRustGen.Extern\", \"LeanRustGen.Obligation\", \"LeanRustGen.All\"]\n" ++
  "\n[[lean_lib]]\nname = \"Proofs\"\nglobs = [\"Proofs.+\"]\n"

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

/-- `true` for the model of a `#[leanfran::opaque]` function, which `scan` returns as a block. Its
    roots are the two names that the model may have. -/
def isOpaque (block : String) : Bool := block.endsWith " [opaque]"

/-- Names the model of a `#[leanfran::opaque]` function in its generated module, for its test. -/
def nameModel (g : Generated) : IO Unit := do
  let functions := (g.summary.getObjValAs? (Array Json) "public").toOption.getD #[]
  let name? := functions[0]?.bind fun f => (f.getObjValAs? String "name").toOption
  match name? with
  | none => Leanfran.Cli.Exit.message s!"{g.block}: lean/Proofs/External.lean has no computable model to test the function against"
  | some name =>
    for file in g.files do
      let text ← IO.FS.readFile (g.stage / file)
      IO.FS.writeFile (g.stage / file) (text ++ s!"\n#[doc(hidden)]\npub use self::{name} as __leanfran_model;\n")

def generate (ctx : Context) (blocks : Array Block) : IO (Except Failure (Array Generated)) := do
  match ← Batch.run #["--import", "LeanRustGen.Csimp"] ctx blocks (!isOpaque ·.name) with
  | .error failure => return .error failure
  | .ok generated =>
    for g in generated do
      if isOpaque g.block then nameModel g
      for file in g.files do
        if let .error failure ← rustfmt (g.stage / file) then return .error failure
    return .ok generated

/-- `true` when no item of the crates that the model of the function depends on changed. The lock has
    no items of a function without a model. -/
def fresh (scan : Scan) (l : LockFunction) : Bool := Id.run do
  let .ok items := l.data.getObjValAs? (Array Rust.Item) "items" | return true
  let .ok current := scan.data.getObjVal? "items" | return false
  return items.all fun item => (current.getObjValAs? String item.rust).toOption == some item.hash

/-- The module `LeanRustGen.Csimp`: a spec that a proved `refines` replaces by the Rust function. -/
def supportModules (header : String) (lock : LockSection) (scan : Scan) : Array WorkspaceFile := Id.run do
  let saved : Std.HashMap String LockFunction := .ofList (lock.functions.toList.map fun f => (f.id, f))
  let mut modules := #[]
  let mut replaced := #[]
  let mut text := ""
  for f in scan.functions do
    let some l := saved[f.id]? | continue
    unless l.hash == f.hash && fresh scan l do continue
    let cases := (l.data.getObjValAs? (Array Rust.Csimp) "csimp").toOption.getD #[]
    for c in cases do
      unless l.obligations.any (fun o => o.label == c.label && o.status == .proved) do continue
      if replaced.contains c.spec then continue
      let present := !c.module.startsWith "LeanRustGen.Embed." || scan.blocks.any (·.module == c.module)
      unless present do continue
      replaced := replaced.push c.spec
      unless modules.contains c.module do modules := modules.push c.module
      text := text ++
        s!"\n/-- `{c.spec}` runs the Rust function `{f.id}`: `{l.model}.proof.{c.label}` proves that it computes the spec. -/\n" ++
        s!"@[extern {(Json.str c.extern).compress}]\n" ++
        s!"def {l.model}.impl{c.suffix} : type_of% @_root_.{c.spec} := @_root_.{c.spec}\n\n" ++
        s!"@[csimp] theorem {l.model}.csimp{c.suffix} : @_root_.{c.spec} = @{l.model}.impl{c.suffix} := rfl\n"
  let imports := String.join ((modules.qsort (· < ·)).toList.map (s!"import {·}\n"))
  return #[{path := "LeanRustGen/Csimp.lean", text := header ++ imports ++ text}]

def backend (generatorVersion : String) : Backend := {
  lang := "rust", generatorVersion, State := Unit
  projectFile? := some "Cargo.toml", ready
  scan := Host.scan launch Leanfran.version generatorVersion
  translate := Host.translate launch Leanfran.version generatorVersion
  fresh := fun scan _ l => fresh scan l
  lakefile
  supportFiles := #[{path := "LeanRustGen/Lib/Instances.lean", text := instancesSource},
    {path := "LeanRustGen/Lib/AeneasModel.lean", text := aeneasModelSource}]
  ownedDirs := #["LeanRustGen/Embed"], verificationDir := "."
  ignored := #["/rust/*", "!/rust/cache/"]
  columnUnit := .codePoint
  generate := fun ctx _ _ blocks => generate ctx blocks
  supportModules := supportModules s!"-- {({lang := "rust", generator := generatorVersion, module? := none} : Leanfran.Header).text}\n"
  extraOutputs := fun _ _ _ _ => pure (.ok #[])}

end LeanRust.Embed
