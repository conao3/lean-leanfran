import Leanfran.Header
import Leanfran.Embed
import Leanfran.Version

open Lean System Leanfran.Embed

namespace LeanSwift.Embed

def lakefile : String :=
  "name = \"leanfran-swift-workspace\"\n" ++
  "defaultTargets = [\"LeanSwiftEmbed\", \"LeanSwiftCsimp\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanSwiftEmbed\"\nglobs = [\"LeanSwiftEmbed.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanSwiftModels\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanSwiftCsimp\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanSwiftLib\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanSwiftModel\"\n" ++
  "\n[[lean_lib]]\nname = \"Proofs\"\n"

def launch : Host.Launch := fun ctx => do
  let install := "swift build --product leanfran-swift"
  let mut cmd := (← IO.getEnv "LEANFRAN_SWIFT_CLI").getD ""
  if cmd.isEmpty then
    let paths := (ctx.settings.config.getObjValAs? (Array String) "paths").toOption.getD #[]
    let start := ctx.root / paths[0]?.getD "."
    let some pkg ← Project.findUp "Package.swift" start
      | return .error (.environment "no Package.swift found; set LEANFRAN_SWIFT_CLI")
    for args in #[#["--product", "leanfran-swift"], #["--show-bin-path"]] do
      let build := #["build", "--package-path", pkg.toString] ++ args
      match ← (IO.Process.output {cmd := "swift", args := build}).toBaseIO with
      | .error e => return .error (.environment s!"could not run swift ({e}); put Swift on PATH")
      | .ok out =>
        unless out.exitCode == 0 do
          return .error (.environment s!"could not build leanfran-swift; run '{install}' or set LEANFRAN_SWIFT_CLI" (out.stdout ++ out.stderr))
        cmd := (FilePath.mk out.stdout.trimAscii.toString / "leanfran-swift").toString
  else if cmd.contains '/' && !(FilePath.mk cmd).isAbsolute then
    cmd := ((← IO.currentDir) / cmd).toString
  match ← (IO.Process.output {cmd, args := #["--version"], cwd := some ctx.root}).toBaseIO with
  | .error e => return .error (.environment s!"could not run {cmd} ({e}); set LEANFRAN_SWIFT_CLI")
  | .ok out =>
    let found := out.stdout.trimAscii.toString
    unless out.exitCode == 0 do
      return .error (.environment s!"could not run {cmd}; set LEANFRAN_SWIFT_CLI" out.stderr)
    unless found == Leanfran.version do
      return .error (Host.mismatch "leanfran-swift" Leanfran.version install (some found))
    return .ok (cmd, #[])

private def extraOutputs (version : String) (_ : Context) (_ : Unit) (scan : Scan) (_ : Summaries) :
    IO (Except Failure (Array ProjectFile)) := do
  let mut groups : Array (String × String) := #[]
  for f in scan.functions do
    let .ok dir := f.data.getObjValAs? String "dir" | continue
    let .ok test := f.data.getObjValAs? String "test" | continue
    if test.isEmpty then continue
    match groups.findIdx? (·.1 == dir) with
    | some i => groups := groups.modify i fun (path, body) => (path, body ++ test)
    | none => groups := groups.push (dir, test)
  let header : Leanfran.Header := {lang := "swift", generator := version, module? := some "LeanSwiftModel.Project"}
  return .ok (groups.map fun (dir, tests) =>
    {path := dir ++ "_Lean/LeanfranModelTests.swift"
     text := "// " ++ header.text ++ "\n#if canImport(LeanfranTesting)\nimport LeanfranTesting\n" ++
       "public enum LeanfranModelTests {\n  public static func run() -> Bool {\n    var passed = true\n" ++
       tests ++ "    return passed\n  }\n}\n#endif\n"})

def backend (generatorVersion : String) : Backend := {
  lang := "swift", generatorVersion, State := Unit
  projectFile? := some "Package.swift"
  scan := Host.scan launch Leanfran.version generatorVersion
  translate := Host.translate launch Leanfran.version generatorVersion
  lakefile
  supportFiles := #[{path := "LeanSwiftLib/Swift.lean", text := include_str "../Sources/Leanfran/lean/LeanSwiftLib/Swift.lean"}]
  csimp := "LeanSwiftCsimp"
  ownedDirs := #["LeanSwiftEmbed"], verificationDir := "."
  columnUnit := .codePoint
  generate := fun ctx _ _ blocks => Batch.run #[] ctx blocks
  extraOutputs := extraOutputs generatorVersion}

end LeanSwift.Embed
