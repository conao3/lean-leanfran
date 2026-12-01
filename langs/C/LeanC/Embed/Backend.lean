import LeanC.Embed.Workspace
import Leanfran.Embed

open Lean System

namespace LeanC.Embed

private def lakefile : String :=
  "name = \"leanfran_project\"\n" ++
  "defaultTargets = [\"LeanfranBlocks\", \"LeanCCsimp\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanfranBlocks\"\nglobs = [\"LeanfranBlocks.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanCCsimp\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanfranExport\"\nglobs = [\"LeanfranExport.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanfranModels\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanfranProject\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanfranC\"\nglobs = [\"LeanfranC.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanCLib\"\nglobs = [\"LeanCLib.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanCModel\"\nglobs = [\"LeanCModel.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"Proofs\"\nglobs = [\"Proofs.+\"]\n"

structure Built where
  stage : FilePath
  files : Array String

structure State where
  config : Config
  blocks : Array Block
  models : Models
  verified : Array FilePath
  functions : Except String (Array ModelFunction)
  built : IO.Ref (Option Built)

private def relative (root path : FilePath) : String :=
  (Leanfran.Embed.relativeTo root path).getD path.toString

private def located (root : FilePath) (message : String) : IO String := do
  let lines ← (message.splitOn "\n").mapM fun line => do
    let file :: rest := line.splitOn ":" | return line
    if rest.isEmpty || file.isEmpty || !(← (root / file).pathExists) then return line
    return ":".intercalate ((← Leanfran.Embed.display root file) :: rest)
  return "\n".intercalate lines

private def outDir (root : FilePath) (config : Config) : String := relative root config.out

private def join (base file : String) : String :=
  if base == "." then file else s!"{base}/{file}"

private def lineMap (block : Block) : Array Leanfran.Embed.MapEntry := Id.run do
  let bytes := block.source.toUTF8
  let mut entries := #[{offset := 0, line := block.bodyLine, column := 1}]
  for i in [0:bytes.size] do
    if bytes[i]! == 10 && i + 1 < bytes.size then
      entries := entries.push {offset := i + 1, line := block.bodyLine + entries.size, column := 1}
  return entries

private def scanProject (ctx : Leanfran.Embed.Context) :
    IO (Except Leanfran.Embed.Failure (Leanfran.Embed.Scan × State)) := do
  let root := ctx.root
  try
    let config := Config.ofJson root ctx.settings.config
    let (blocks, sources, verified) ← scan root config
    if let some src := sources[0]? then
      unless ← ClangAst.found do
        return .error (.environment "" s!"{← Leanfran.Embed.display root src.path.toString}:{src.line}:1: error: LF_STRUCT requires clang on PATH")
    if let some path := verified[0]? then
      unless ← ClangAst.found do
        return .error (.environment "" s!"{← Leanfran.Embed.display root path.toString}: error: LF_MODEL requires clang on PATH")
    let models ← readModels root config blocks sources
    let functions ← (discoverModels root config blocks verified models.source models.blocks config.out).toBaseIO
    let functions ← match functions with
      | .ok models => pure (.ok models)
      | .error error => Except.error <$> located root (toString error)
    let out := outDir root config
    let mut converted := #[]
    for block in blocks do
      let deps := block.uses.map Block.moduleName
      let deps := if models.blocks.contains block.name then deps.push "LeanfranModels" else deps
      let content := if models.blocks.contains block.name then #[block.source, models.source] else #[block.source]
      let hash ← Leanfran.Embed.sha256 (Json.compress (toJson (block.uses, content)))
      let entry : Leanfran.Embed.Block := {
        name := block.name, module := Block.moduleName block.name, path := s!"LeanfranBlocks/{block.name}.lean"
        prelude := imports deps, text := block.source, postlude := "", map := lineMap block
        origin := {file := block.file.toString, line := block.line, column := 1}, uses := block.uses
        hash, job := Json.mkObj [], output := .dir out}
      converted := converted.push entry
    let mut inputs := #[models.source]
    for path in models.inputs do
      inputs := inputs.push s!"{relative root path}:{← Leanfran.Embed.sha256 (← IO.FS.readFile path)}"
    let built ← IO.mkRef none
    let state : State := {config, blocks, models, verified, functions, built}
    let modelHash ← Leanfran.Embed.sha256 (Json.compress (toJson inputs))
    let scan : Leanfran.Embed.Scan := {
      inputs := modelHash
      blocks := converted
      workspace := if models.source.isEmpty then #[] else #[{path := "LeanfranModels.lean", text := models.source}]
      functions := (functions.toOption.getD #[]).map fun m => {
        id := m.id, labels := m.labels, hash := m.hash
        origin := {file := m.file.toString, line := m.line, column := m.column}}
      functionsError := match functions with
        | .ok _ => none
        | .error error => some {file := "", line := 0, column := 0, message := error}}
    return .ok (scan, state)
  catch error =>
    return .error (Leanfran.Embed.Diagnostics.failure 254 (← located root (toString error)))

private unsafe def generateProject (generatorVersion : String) (ctx : Leanfran.Embed.Context) (state : State) (scan : Leanfran.Embed.Scan)
    (_ : Array Leanfran.Embed.Block) : IO (Except Leanfran.Embed.Failure (Array Leanfran.Embed.Generated)) := do
  let stage ← Leanfran.Embed.Batch.stageDir ctx
  let scratch := stage / "build"
  let output := stage / "output"
  let lake := fun (args : Array String) => ExceptT.mk (Leanfran.Embed.Workspace.runLake ctx .codePoint scan args)
  let action : ExceptT Leanfran.Embed.Failure IO (Array Leanfran.Embed.Generated) := do
    let config := state.config
    let models := (state.functions.toOption.getD #[])
    let (exports, types) ← buildProject generatorVersion ctx.root ctx.workspace state.blocks state.models models
      (!state.verified.isEmpty) scratch output config.out lake
    let written ←
      (writeModelTest generatorVersion ctx.root scratch output config.out config state.blocks state.models state.verified exports types).toBaseIO
    if let .error error := written then
      throw (Leanfran.Embed.Diagnostics.failure 254 (← located ctx.root (toString error)))
    writeCheck generatorVersion ctx.root output config.out config state.models
      (!state.verified.isEmpty || !state.models.source.isEmpty)
    state.built.set (some {stage := output, files := ← Leanfran.Embed.Batch.filesUnder output})
    return state.blocks.map fun block => {
      block := block.name, stage := output, files := #[s!"{block.name}.h"]
      summary := Csimp.summary (exports[block.name]?.getD #[]) types}
  try action.run
  catch error => return .error (.environment (toString error))

private def extraOutputs (ctx : Leanfran.Embed.Context) (state : State) (_ : Leanfran.Embed.Scan)
    (_ : Leanfran.Embed.Summaries) : IO (Except Leanfran.Embed.Failure (Array Leanfran.Embed.ProjectFile)) := do
  let some built ← state.built.get | return .ok #[]
  let headers := state.blocks.map (s!"{·.name}.h")
  let out := outDir ctx.root state.config
  return .ok (built.files.filter (!headers.contains ·) |>.map fun file =>
    {path := join out file, source := some (built.stage / file)})

private def translateProject (_ : Leanfran.Embed.Context) (state : State) (input : Leanfran.Embed.TranslateInput) :
    IO (Except Leanfran.Embed.Failure Leanfran.Embed.Translation) :=
  return match state.functions with
    | .ok models =>
      let replaced := fun m => (Csimp.replaced? models (input.blocks.map (·.2.summary)) m).toArray
      .ok (translation models (!state.models.source.isEmpty) replaced)
    | .error message => .error (Leanfran.Embed.Diagnostics.failure 254 message)

unsafe def backend (generatorVersion : String) : Leanfran.Embed.Backend := {
  lang := "c", generatorVersion
  State, projectFile? := none, scan := scanProject, translate := translateProject, lakefile
  supportFiles := #[{path := "LeanfranC/Json.lean", text := jsonSupportSource}, {path := "LeanCLib/C.lean", text := cLibSource}]
  csimp := Csimp.library
  ownedDirs := #["LeanfranBlocks"], verificationDir := "."
  columnUnit := .codePoint
  generate := generateProject generatorVersion, extraOutputs}

end LeanC.Embed
