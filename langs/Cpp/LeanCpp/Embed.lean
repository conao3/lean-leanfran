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
  sources : Sources
  /-- The functions with `LEANFRAN_MODEL`. `generate` finds those of a source that needs the generated headers. -/
  models : IO.Ref (Except Leanfran.Embed.SourceError Models)
  /-- The headers of the specs that this run has generated, by their blocks. -/
  specHeaders : IO.Ref (Std.HashMap String String)

def State.blocks (state : State) : Array Block := state.sources.blocks

/-- The hash holds the file, since the files for Make and CMake and the lock name it. -/
private def Block.convert (config : Config) (specs : Array String) (hosts : List (String × Json)) (b : Block) :
    IO Leanfran.Embed.Block := do
  let content := toJson (b.origin.file, b.uses, b.text)
  let hash := Leanfran.Embed.sha256 (Json.compress (if specs.isEmpty then content else .arr #[content, toJson specs]))
  return {
    name := b.name, module := s!"LeanCppEmbed.{b.name}", path := s!"LeanCppEmbed/{b.name}.lean"
    prelude := String.join (b.uses.toList.map (s!"import LeanCppEmbed.{·}\n")), text := b.text, postlude := ""
    map := b.map, origin := b.origin, uses := b.uses, hash
    job := Json.mkObj <| [("path", toJson s!"{config.ns}::{b.name}"), ("as", toJson b.name), ("block", toJson b.name),
      ("block_hash", toJson hash), ("block_source", toJson b.text), ("type_group", "LeanCppEmbed")] ++
      (if specs.isEmpty then [] else [("specs", toJson specs)]) ++
      (if hosts.isEmpty then [] else [("hosts", Json.mkObj hosts)])
    output := .dir config.outputDir, needsModels := b.needsModels}

private def scanProject (ctx : Leanfran.Embed.Context) :
    IO (Except Leanfran.Embed.Failure (Leanfran.Embed.Scan × State)) := do
  let config ← match Config.ofJson ctx.settings.config with
    | .ok config => pure config
    | .error message => return .error (.content message)
  match ← scanSources ctx.root config with
  | .error error => return .error (← Leanfran.Embed.Diagnostics.sourceFailure ctx.root error)
  | .ok sources =>
    let models ← match ← (discover ctx.root config sources).toBaseIO with
      | .ok models => pure models
      | .error error => return .error (.environment (toString error))
    let specs := specNames sources
    let functions := (models.toOption.map (·.models)).getD #[]
    -- The generated code calls only functions that `check` has proved, whatever the job offers.
    let hosts := functions.toList.filterMap fun m => m.host?.map fun host =>
      (m.id, toJson {host with header := fromOutput config host.header})
    let scan : Leanfran.Embed.Scan := {
      blocks := ← sources.blocks.mapM fun b => b.convert config (specs.getD b.name #[]) hosts
      functions := functions.map fun m =>
        {id := m.id, labels := m.labels, hash := m.hash, origin := m.origin, data := m.data}
      functionsError := match models with
        | .ok _ => none
        | .error error => some error}
    return .ok (scan, {config, sources, models := ← IO.mkRef models, specHeaders := ← IO.mkRef {}})

/-- Generates the code of the blocks. A source can need a header of a block that this run generates, and the random
    tests need the functions of the source. -/
private def generateBlocks (ctx : Leanfran.Embed.Context) (state : State) (_ : Leanfran.Embed.Scan)
    (blocks : Array Leanfran.Embed.Block) :
    IO (Except Leanfran.Embed.Failure (Array Leanfran.Embed.Generated)) := do
  let generated ← match ← Leanfran.Embed.Batch.run #[] ctx blocks with
    | .ok generated => pure generated
    | .error failure => return .error failure
  for g in generated do
    let path := g.stage / s!"{specStem g.block}.hpp"
    if ← path.pathExists then
      let text ← IO.FS.readFile path
      state.specHeaders.modify (·.insert g.block text)
  if (← state.models.get).toOption.isNone then
    match ← (discover ctx.root state.config state.sources (generated.map (·.stage))).toBaseIO with
    | .ok models => state.models.set models
    | .error error => return .error (.environment (toString error))
  return .ok generated

/-- The header of the specs of a block: that of this run, or the installed one of an earlier stage. -/
private def specHeader (ctx : Leanfran.Embed.Context) (state : State) (block : String) : IO String := do
  if let some text := (← state.specHeaders.get)[block]? then return text
  let path := ctx.root / state.config.outputDir / s!"{specStem block}.hpp"
  if ← path.pathExists then IO.FS.readFile path else return ""

private def extraOutputs (generatorVersion : String) (ctx : Leanfran.Embed.Context) (state : State)
    (_ : Leanfran.Embed.Scan) (_ : Leanfran.Embed.Summaries) :
    IO (Except Leanfran.Embed.Failure (Array Leanfran.Embed.ProjectFile)) := do
  let config := state.config
  let specs := specNames state.sources
  let blocks := (state.blocks.map (·.name)).filter specs.contains
  let first := s!"// {({lang := "cpp", generator := generatorVersion} : Leanfran.Header).text}\n"
  let found ← state.models.get
  let headers ← blocks.mapM fun block => return (block, ← specHeader ctx state block)
  let (test?, texts) ← if state.sources.models.isEmpty then pure (none, #[]) else
    match found with
    | .ok {models, ..} =>
      match modelTest config specs (.ofList headers.toList) models with
      | .ok text => pure (some {blocks, sources := modelSources models}, #[(modelTestFile, first ++ text)])
      | .error message => return .error (.content message)
    | .error error =>
      let message := s!"{error.file}:{error.line}:{error.column}: {(error.message.splitOn "\n").headD ""}"
      pure (some {blocks, sources := #[]}, #[(modelTestFile, first ++ s!"\n#error \"leanfran: {cText message}\"\n")])
  return .ok <| (buildFiles generatorVersion config state.blocks test? ++ texts).map fun (name, text) =>
    {path := s!"{config.outputDir}/{name}", text}
where
  cText (text : String) : String := (text.replace "\\" "/").replace "\"" "'"

def backend (generatorVersion : String) : Leanfran.Embed.Backend := {
  lang := "cpp"
  generatorVersion
  State
  projectFile? := some "CMakeLists.txt"
  scan := scanProject
  translate := fun _ state _ => do
    let models ← state.models.get
    return .ok (translation (models.toOption.getD {}))
  -- The data have the header of the function, which the hash leaves out, for the code that calls the function.
  fresh := fun _ f saved => f.data == saved.data
  lakefile
  supportFiles := #[{path := "LeanCppLib/Cpp.lean", text := cppLibSource}]
  csimp := "LeanCppCsimp"
  ownedDirs := #["LeanCppEmbed"]
  verificationDir := "."
  columnUnit := .codePoint
  generate := generateBlocks
  extraOutputs := extraOutputs generatorVersion
}

end LeanCpp.Embed
