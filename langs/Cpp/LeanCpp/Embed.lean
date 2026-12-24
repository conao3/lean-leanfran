import LeanCpp.Embed.Build
import Leanfran.Embed

open Lean System

namespace LeanCpp.Embed

private def cppLibSource : String := include_str "../lean/LeanCppLib/Cpp.lean"

private def lakefile : String :=
  "name = \"leanfran_project\"\n" ++
  "defaultTargets = [\"LeanCppEmbed\", \"LeanCppCsimp\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanCppEmbed\"\nglobs = [\"LeanCppEmbed.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanCppCsimp\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanCppModels\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanCppLib\"\nglobs = [\"LeanCppLib.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanCppModel\"\nglobs = [\"LeanCppModel.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"Proofs\"\nglobs = [\"Proofs.+\"]\n"

structure State where
  config : Config
  blocks : Array Block

/-- The hash holds the file, since the files for Make and CMake and the lock name it. -/
private def Block.convert (config : Config) (b : Block) : IO Leanfran.Embed.Block := do
  let hash ← Leanfran.Embed.sha256 (Json.compress (toJson (b.origin.file, b.uses, b.text)))
  return {
    name := b.name, module := s!"LeanCppEmbed.{b.name}", path := s!"LeanCppEmbed/{b.name}.lean"
    prelude := String.join (b.uses.toList.map (s!"import LeanCppEmbed.{·}\n")), text := b.text, postlude := ""
    map := b.map, origin := b.origin, uses := b.uses, hash
    job := Json.mkObj [("path", toJson s!"{config.ns}::{b.name}"), ("as", toJson b.name), ("block", toJson b.name),
      ("block_hash", toJson hash), ("block_source", toJson b.text), ("type_group", "LeanCppEmbed")]
    output := .dir config.outputDir}

private def scanProject (ctx : Leanfran.Embed.Context) :
    IO (Except Leanfran.Embed.Failure (Leanfran.Embed.Scan × State)) := do
  let config ← match Config.ofJson ctx.settings.config with
    | .ok config => pure config
    | .error message => return .error (.content message)
  match ← scanSources ctx.root config with
  | .error error => return .error (← Leanfran.Embed.Diagnostics.sourceFailure ctx.root error)
  | .ok sources =>
    let scan : Leanfran.Embed.Scan := {
      blocks := ← sources.blocks.mapM (·.convert config)
      functionsError := sources.model?.map fun o =>
        {file := o.file, line := o.line, column := o.column
         message := "this version of leanfran does not check LEANFRAN_MODEL functions"}}
    return .ok (scan, {config, blocks := sources.blocks})

private def extraOutputs (generatorVersion : String) (_ : Leanfran.Embed.Context) (state : State)
    (_ : Leanfran.Embed.Scan) (_ : Leanfran.Embed.Summaries) :
    IO (Except Leanfran.Embed.Failure (Array Leanfran.Embed.ProjectFile)) :=
  return .ok <| (buildFiles generatorVersion state.config state.blocks).map fun (name, text) =>
    {path := s!"{state.config.outputDir}/{name}", text}

def backend (generatorVersion : String) : Leanfran.Embed.Backend := {
  lang := "cpp"
  generatorVersion
  State
  projectFile? := some "CMakeLists.txt"
  scan := scanProject
  translate := fun _ _ _ => return .ok {}
  lakefile
  supportFiles := #[{path := "LeanCppLib/Cpp.lean", text := cppLibSource}]
  csimp := "LeanCppCsimp"
  ownedDirs := #["LeanCppEmbed"]
  verificationDir := "."
  columnUnit := .codePoint
  generate := fun ctx _ _ blocks => Leanfran.Embed.Batch.run #[] ctx blocks
  extraOutputs := extraOutputs generatorVersion
}

end LeanCpp.Embed
