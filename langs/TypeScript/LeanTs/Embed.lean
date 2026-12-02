import Leanfran.Embed

open Lean System Leanfran.Embed

namespace LeanTs.Embed

def tsLibSource : String := include_str "../src/lean/LeanTsLib/Ts.lean"

def lakefile : String :=
  "name = \"leanfran-workspace\"\n" ++
  "defaultTargets = [\"LeanTsModels\", \"LeanTsEmbed\", \"LeanTsCsimp\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanTsModels\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanTsEmbed\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanTsCsimp\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanTsLib\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanTsModel\"\n" ++
  "\n[[lean_lib]]\nname = \"Proofs\"\nglobs = [\"Proofs.+\"]\n"

def launch (version : String) : Host.Launch := fun ctx => do
  let cli := ctx.root / "node_modules" / "leanfran" / "dist" / "cli.js"
  if let .ok text ← (IO.FS.readFile (ctx.root / "node_modules" / "leanfran" / "package.json")).toBaseIO then
    let found := (Json.parse text >>= (·.getObjValAs? String "version")).toOption
    unless found == some version do
      return .error (Host.mismatch "the npm package leanfran" version s!"npm install leanfran@{version}" found)
  unless ← cli.pathExists do
    return .error (.environment
      s!"cannot find the TypeScript package `leanfran` in {ctx.root / "node_modules"}; run `npm install leanfran` or `pnpm add leanfran` in {ctx.root}")
  return .ok ("node", #["--", cli.toString])

def backend (version generatorVersion : String) : Backend := {
  lang := "typescript", generatorVersion, State := Unit
  projectFile? := some "package.json"
  scan := Host.scan (launch version) version generatorVersion
  translate := Host.translate (launch version) version generatorVersion
  lakefile
  supportFiles := #[{path := "LeanTsLib/Ts.lean", text := tsLibSource}, {path := "LeanTsLib.lean", text := "import LeanTsLib.Ts\n"}]
  csimp := "LeanTsCsimp"
  ownedDirs := #["LeanTsEmbed", "LeanTsModels"], verificationDir := "."
  columnUnit := .utf16
  generate := fun ctx _ _ blocks => Batch.run #[] ctx blocks
  extraOutputs := fun _ _ _ _ => pure (.ok #[])}

end LeanTs.Embed
