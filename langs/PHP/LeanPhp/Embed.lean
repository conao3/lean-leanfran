import Leanfran.Embed
import Leanfran.Version

open Lean System Leanfran.Embed

namespace LeanPhp.Embed

def phpLibSource : String := include_str "../src/lean/LeanPhpLib/Php.lean"

def lakefile : String :=
  "name = \"leanfran-php-workspace\"\n" ++
  "defaultTargets = [\"LeanPhpEmbed\", \"LeanPhpModels\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanPhpEmbed\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanPhpModels\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanPhpLib\"\nsrcDir = \"verification\"\nglobs = [\"LeanPhpLib.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanPhpModel\"\nsrcDir = \"verification\"\nglobs = [\"LeanPhpModel\", \"LeanPhpModel.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"Proofs\"\nsrcDir = \"verification\"\nglobs = [\"Proofs.+\"]\n"

def launch : Host.Launch := fun ctx => do
  let version := Leanfran.version
  let cli := ctx.root / "vendor" / "conao3" / "leanfran" / "bin" / "leanfran"
  if let .ok text ← (IO.FS.readFile (ctx.root / "vendor" / "conao3" / "leanfran" / "src" / "Lean.php")).toBaseIO then
    let found := (text.splitOn "\n").findSome? fun line =>
      ((line.trimAscii.toString.dropPrefix? "public const VERSION = '").bind (·.toString.dropSuffix? "';")).map (·.toString)
    unless found == some version do
      let installed ← (IO.FS.readFile (ctx.root / "vendor" / "composer" / "installed.json")).toBaseIO
      let found := found <|> (installed.toOption.bind fun text => (do
        let packages ← (← Json.parse text).getObjValAs? (Array Json) "packages"
        let some package := packages.find? fun (p : Json) => (p.getObjValAs? String "name").toOption == some "conao3/leanfran"
          | throw "conao3/leanfran is not in installed.json"
        package.getObjValAs? String "version" : Except String String).toOption)
      return .error (Host.mismatch "conao3/leanfran" version s!"composer require conao3/leanfran:{version}" found)
  unless ← cli.pathExists do
    return .error (.environment
      s!"cannot find the PHP package conao3/leanfran in {ctx.root / "vendor"}; run `composer require conao3/leanfran` in {ctx.root}")
  return .ok ("php", #[cli.toString])

def backend (generatorVersion : String) : Backend := {
  lang := "php", generatorVersion, State := Unit
  projectFile? := some "composer.json"
  scan := Host.scan launch Leanfran.version generatorVersion
  translate := Host.translate launch Leanfran.version generatorVersion
  lakefile, supportFiles := #[{path := "verification/LeanPhpLib/Php.lean", text := phpLibSource}]
  ownedDirs := #["LeanPhpEmbed"], verificationDir := "verification"
  columnUnit := .codePoint
  generate := fun ctx _ _ blocks => Batch.run #[] ctx blocks
  supportModules := fun _ _ => #[], extraOutputs := fun _ _ _ _ => pure (.ok #[])}

end LeanPhp.Embed
