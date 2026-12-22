import Leanfran.Embed
import Leanfran.Header
import Leanfran.Version

open Lean System Leanfran.Embed

namespace LeanCSharp.Embed

def lakefile : String :=
  "name = \"leanfran-csharp-workspace\"\n" ++
  "defaultTargets = [\"LeanCSharpEmbed\", \"LeanCSharpCsimp\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanCSharpEmbed\"\nglobs = [\"LeanCSharpEmbed.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanCSharpModels\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanCSharpCsimp\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanCSharpLib\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanCSharpModel\"\n" ++
  "\n[[lean_lib]]\nname = \"Proofs\"\n"

private def add : String := s!"dotnet add package Leanfran --version {Leanfran.version}"

private def restore : String := "run 'dotnet restore', or set LEANFRAN_CSHARP_CLI or [embed.csharp] cli to Leanfran.Cli.dll"

/-- The CLI in the package that a restore selected. NuGet writes its directory to `project.assets.json`. -/
def packageCli (assets : FilePath) : IO (Except Failure FilePath) := do
  let invalid : Failure := .environment s!"could not read {assets}; {restore}"
  let .ok text ← (IO.FS.readFile assets).toBaseIO | return .error invalid
  let .ok json := Json.parse text | return .error invalid
  let .ok folders := json.getObjVal? "packageFolders" | return .error invalid
  let .ok libraries := json.getObjVal? "libraries" | return .error invalid
  let found := (objFields libraries).findSome? fun (key, library) =>
    match key.splitOn "/" with
    | [name, version] => if name.toLower == "leanfran" then some (version, library) else none
    | _ => none
  let some (version, library) := found
    | return .error (.environment s!"{assets} has no package Leanfran; run '{add}', or set LEANFRAN_CSHARP_CLI or [embed.csharp] cli to Leanfran.Cli.dll")
  unless (library.getObjValAs? String "type").toOption == some "package" do
    return .error (.environment s!"{assets} has Leanfran as a project, not as a package; set LEANFRAN_CSHARP_CLI or [embed.csharp] cli to Leanfran.Cli.dll")
  unless version == Leanfran.version do
    return .error (Host.mismatch "Leanfran" Leanfran.version add (some version))
  let .ok path := library.getObjValAs? String "path" | return .error invalid
  for (folder, _) in objFields folders do
    let cli := FilePath.mk folder / path / "tools" / "net10.0" / "any" / "Leanfran.Cli.dll"
    if ← cli.pathExists then return .ok cli
  return .error (.environment s!"the package Leanfran {version} of {assets} is not in the package folders; {restore}")

/-- The restored project of a scan path: its directory or the nearest one above it, up to the root. -/
private partial def findAssets (root dir : FilePath) : IO (Option FilePath) := do
  let assets := dir / "obj" / "project.assets.json"
  if ← assets.pathExists then return some assets
  if dir == root then return none
  match dir.parent with
  | some parent => if parent.toString.length < root.toString.length then return none else findAssets root parent
  | none => return none

private def cli (ctx : Context) : IO (Except Failure FilePath) := do
  if let some path ← IO.getEnv "LEANFRAN_CSHARP_CLI" then
    unless path.isEmpty do return .ok ((← IO.currentDir) / path)
  if let .ok path := ctx.settings.config.getObjValAs? String "cli" then
    unless path.isEmpty do return .ok (ctx.root / path)
  let paths := (ctx.settings.config.getObjValAs? (Array String) "paths").toOption.getD #["."]
  for path in paths do
    let .ok dir ← (IO.FS.realPath (ctx.root / path)).toBaseIO | continue
    if let some assets ← findAssets ctx.root dir then return ← packageCli assets
  return .error (.environment s!"no obj/project.assets.json in {ctx.root}; {restore}")

def launch : Host.Launch := fun ctx => do
  let cli ← match ← cli ctx with
    | .ok cli => pure cli.toString
    | .error failure => return .error failure
  unless ← FilePath.pathExists cli do
    return .error (.environment s!"no file {cli}; set LEANFRAN_CSHARP_CLI or [embed.csharp] cli to Leanfran.Cli.dll")
  match ← (IO.Process.output {cmd := "dotnet", args := #[cli, "--version"], cwd := some ctx.root}).toBaseIO with
  | .error e => return .error (.environment s!"could not run dotnet ({e}); put the .NET SDK 10 or later on PATH")
  | .ok out =>
    unless out.exitCode == 0 do
      return .error (.environment s!"could not run {cli} with dotnet; install the .NET SDK 10 or later" (out.stdout ++ out.stderr))
    let found := out.stdout.trimAscii.toString
    unless found == Leanfran.version do
      return .error (Host.mismatch "Leanfran" Leanfran.version add (some found))
    return .ok ("dotnet", #[cli])

/-- One class of random tests for each project. It is internal, since a library would publish it otherwise. -/
private def extraOutputs (version : String) (_ : Context) (_ : Unit) (scan : Scan) (_ : Summaries) :
    IO (Except Failure (Array ProjectFile)) := do
  let mut projects : Array (String × String) := #[]
  for f in scan.functions do
    let .ok project := f.data.getObjValAs? String "project" | continue
    let .ok test := f.data.getObjValAs? String "test" | continue
    if test.isEmpty then continue
    match projects.findIdx? (·.1 == project) with
    | some i => projects := projects.modify i fun (path, tests) => (path, tests ++ test)
    | none => projects := projects.push (project, test)
  let header : Leanfran.Header := {lang := "csharp", generator := version, module? := some "LeanCSharpModel.Project"}
  return .ok <| projects.map fun (project, tests) => {
    path := project ++ "_Lean/LeanfranModelTests.g.cs"
    text := s!"// {header.text}\n#nullable enable\n\ninternal static class LeanfranModelTests \{\n" ++
      "    /// <summary>Runs the random tests of the models, and prints the counterexamples to standard error.</summary>\n" ++
      "    public static bool Run() {\n        bool passed = true;\n" ++ tests ++ "        return passed;\n    }\n}\n"}

def backend (generatorVersion : String) : Backend := {
  lang := "csharp", generatorVersion, State := Unit
  projectFile? := some "*.csproj"
  scan := Host.scan launch Leanfran.version generatorVersion
  translate := Host.translate launch Leanfran.version generatorVersion
  lakefile
  supportFiles := #[{path := "LeanCSharpLib/CSharp.lean", text := include_str "../src/Leanfran/lean/LeanCSharpLib/CSharp.lean"}]
  csimp := "LeanCSharpCsimp"
  ownedDirs := #["LeanCSharpEmbed"], verificationDir := "."
  columnUnit := .codePoint
  generate := fun ctx _ _ blocks => Batch.run #[] ctx blocks
  extraOutputs := extraOutputs generatorVersion}

end LeanCSharp.Embed
