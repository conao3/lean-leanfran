import Leanfran.Embed.Workspace
import Leanfran.Embed.Models
import Leanfran.Embed.Install
import Leanfran.Embed.Project
import Leanfran.Embed.Batch
import Leanfran.Embed.Csimp

open Lean System

namespace Leanfran.Embed.Sync

private def join (base : String) (file : String) : String :=
  if base == "." || base.isEmpty then file else s!"{base}/{file}"

def removeStages (ctx : Context) : IO Unit := do
  unless ← ctx.state.isDir do return
  for entry in ← ctx.state.readDir do
    if entry.fileName.startsWith "stage-" && (entry.fileName.drop 6).toString.toNat?.isSome &&
        (← entry.path.symlinkMetadata).type == .dir then IO.FS.removeDirAll entry.path

structure Result where
  generated : Array Generated := #[]
  changed : Bool := false
  placed : Bool := false
  blockFiles : Array (String × Array String) := #[]
  languageFiles : Array String := #[]
  removed : Array String := #[]
  supports : Array (String × String) := #[]
  translation? : Option (Scan × Translation) := none
  deriving Inhabited

def ofExcept (result : Except Failure α) : ExceptT Failure IO α := ExceptT.mk (pure result)

def ofIO (action : IO (Except Failure α)) : ExceptT Failure IO α := ExceptT.mk action

def checkOutputs (ctx : Context) (scan : Scan) : IO (Except Failure Unit) := do
  for block in scan.blocks do
    if let .error failure ← Project.checkDirectory ctx.root (ctx.root / block.output.dirPath) then
      return .error failure
  for file in scan.files do
    let dir := (FilePath.mk file.path).parent.getD "."
    if let .error failure ← Project.checkDirectory ctx.root (ctx.root / dir) then return .error failure
  return .ok ()

private def sorted (files : Array String) : Array String :=
  files.toList.eraseDups.toArray.qsort (· < ·)

private def claim (owners : Std.HashMap String String) (path owner : String) :
    Except Failure (Std.HashMap String String) := do
  let key := "/".intercalate ((path.splitOn "/").filter (fun part => part != "."))
  if let some previous := owners[key]? then
    throw (.content s!"duplicate destination {path} from {previous} and {owner}")
  return owners.insert key owner

private def install (backend : Backend) (ctx : Context) (state : backend.State) (scan : Scan)
    (supports : Array (String × String)) (done : Result) (blocks later : Array Block) : ExceptT Failure IO Result := do
  let isLater := fun (name : String) => later.any (·.name == name)
  let generated ← ofIO (backend.generate ctx state scan blocks)
  let all := done.generated ++ generated
  let summaries : Summaries := all.map fun g => (g.block, g.summary)
  let extra ← if later.isEmpty then ofIO (backend.extraOutputs ctx state scan summaries) else pure #[]
  let mut placements : Array Install.Placement := #[]
  let mut blockFiles : Std.HashMap String (Array String) := .ofList done.blockFiles.toList
  let mut languageFiles : Array String := #[]
  let mut owners : Std.HashMap String String := {}
  owners ← ofExcept (claim owners Manifest.fileName "manifest")
  owners ← ofExcept (claim owners Verify.lockName "lock")
  for g in all do
    let some block := scan.blocks.find? (fun b => b.name == g.block)
      | throw (.environment s!"unknown generated block {g.block}")
    for file in g.files do
      owners ← ofExcept (claim owners (join block.output.dirPath file) s!"block {block.name}")
  for g in generated do
    let some block := scan.blocks.find? (·.name == g.block) | continue
    for file in g.files do
      let path := join block.output.dirPath file
      placements := placements.push {path, content := .file (g.stage / file)}
      blockFiles := blockFiles.insert block.name ((blockFiles.getD block.name #[]).push path)
  let mut exports : Std.HashMap String String := {}
  if let some dir := ctx.settings.exportDir? then
    for block in scan.blocks do
      let path := Manifest.exportPath dir block
      owners ← ofExcept (claim owners path s!"Lean export of {block.name}")
      if isLater block.name then continue
      let header : Header := {lang := backend.lang, generator := backend.generatorVersion, module? := some block.module}
      let text := s!"-- {header.text}\n" ++ block.prelude ++ block.text ++ block.postlude
      exports := exports.insert block.name (sha256 text)
      placements := placements.push {path, content := .text text}
      let files := blockFiles.getD block.name #[]
      unless files.contains path do blockFiles := blockFiles.insert block.name (files.push path)
  for (file, i) in (scan.files ++ extra).zipIdx do
    let source := if i < scan.files.size then "scan.files" else "extra"
    owners ← ofExcept (claim owners file.path s!"{source} ({file.block.getD backend.lang})")
    if file.block.any isLater then continue
    let content := match file.source with
      | some source => Install.Content.file source
      | none => .text file.text
    placements := placements.push {path := file.path, content}
    match file.block with
    | some name =>
      let files := blockFiles.getD name #[]
      unless files.contains file.path do blockFiles := blockFiles.insert name (files.push file.path)
    | none => languageFiles := languageFiles.push file.path
  let manifest ← ofIO (Manifest.read ctx.root)
  let previous ← ofExcept (manifest.section? backend.lang)
  let mut current : Std.HashSet String := .ofList (placements.toList.map (·.path) ++ done.languageFiles.toList ++
    (done.blockFiles.flatMap (·.2)).toList)
  let mut removals : Array String := #[]
  if let some s := previous then
    current := current.insertMany ((s.blocks.filter (isLater ·.name)).flatMap (·.files))
    for entry in s.blocks do
      if inScope scan.scope entry.source || scan.blocks.any (·.name == entry.name) then
        removals := removals ++ entry.files.filter (!current.contains ·)
    if later.isEmpty then
      removals := removals ++ s.files.filter fun f => inScope scan.scope f && !current.contains f
  if later.isEmpty then removals := removals ++ scan.stray.filter (!current.contains ·)
  removals := sorted removals
  for path in placements.map (·.path) ++ removals do
    ofIO (Project.checkFile ctx.root path)
  let changedPlacements ← (placements.filterM (Install.changed ctx.root) : IO (Array Install.Placement))
  let known : Std.HashSet String := .ofList (← ofExcept (manifest.files backend.lang)).toList
  for placement in changedPlacements do
    unless ← Install.owned backend ctx.root known placement.path (← placement.headed) do
      throw (.content s!"refusing to overwrite {placement.path}, which leanfran did not generate")
  for path in removals do
    unless ← Install.owned backend ctx.root known path (Install.headedPath path) do
      throw (.content s!"refusing to remove {path}, which leanfran did not generate")
  let late := scan.late
  let entries ← (scan.blocks.filter (!isLater ·.name)).mapM fun block => (do
    return {
      name := block.name, source := block.origin.file, hash := ← Manifest.recordedHash scan late block
      exportHash := exports.getD block.name ""
      support := ((supports.find? (·.1 == block.name)).map (·.2)).getD ""
      files := sorted (blockFiles.getD block.name #[])} : IO Manifest.BlockEntry)
  let kept := (previous.map (·.blocks)).getD #[] |>.filter fun entry =>
    !inScope scan.scope entry.source && !scan.blocks.any (·.name == entry.name)
  let head : Manifest.Section := {
    compiler := backend.compiler, require := scan.require, inputs := scan.inputs}
  let same := changedPlacements.isEmpty && removals.isEmpty && previous.any fun p =>
    {p with blocks := #[], files := #[]} == head && entries.all p.blocks.contains
  let retained := (previous.map (·.blocks)).getD #[] |>.filter (isLater ·.name) |>.map fun entry =>
    if same then entry else {entry with hash := ""}
  languageFiles := sorted (languageFiles ++ done.languageFiles)
  let otherFiles := ((previous.map (·.files)).getD #[]).filter fun f => !later.isEmpty || !inScope scan.scope f
  let s := {head with
    blocks := (entries ++ retained ++ kept).qsort (·.name < ·.name)
    files := sorted (languageFiles ++ otherFiles)}
  let text := Manifest.render manifest backend.lang (some s)
  let manifestPlacement : Install.Placement := {path := Manifest.fileName, content := .text text}
  let manifestChanged ← Install.changed ctx.root manifestPlacement
  if let .error error ← (Install.install ctx.root changedPlacements removals (if manifestChanged then some manifestPlacement else none)).toBaseIO then
    throw (.environment s!"could not install the generated files: {error}")
  return {
    generated := all, changed := done.changed || !changedPlacements.isEmpty || !removals.isEmpty || manifestChanged
    placed := !changedPlacements.isEmpty || !removals.isEmpty
    blockFiles := blockFiles.toArray, languageFiles, supports, removed := sorted (done.removed ++ removals)}

private def stage (backend : Backend) (ctx : Context) (state : backend.State) (scan : Scan) (saved : LockSection)
    (done : Result) (blocks later : Array Block) (models : Array WorkspaceFile := #[]) : ExceptT Failure IO Result := do
  let isRedone := fun (name : String) => blocks.any (·.name == name)
  let done := {done with
    generated := done.generated.filter (!isRedone ·.block), blockFiles := done.blockFiles.filter (!isRedone ·.1)}
  let applied ← ofIO (Csimp.applied backend ctx.root scan saved)
  let scanModules ← ofExcept (Csimp.modules backend scan applied)
  let supports := done.supports.filter (!isRedone ·.1) ++
    (← Csimp.supports scan scanModules blocks)
  let present := {scan with blocks := scan.blocks.filter fun block => !later.any (·.name == block.name)}
  let presentModules ← ofExcept (Csimp.modules backend present applied)
  ofIO (Workspace.write backend ctx present (Csimp.files backend presentModules) later)
  ofIO (Workspace.build backend ctx {scan with workspace := scan.workspace ++ models})
  removeStages ctx
  try install backend ctx state scan supports done blocks later
  finally removeStages ctx

private def sameInputs (a b : Scan) : Bool :=
  a.proofInputs == b.proofInputs && toJson a.functions == toJson b.functions

def translate (backend : Backend) (ctx : Context) (state : backend.State) (scan : Scan) (synced : Result) :
    ExceptT Failure IO Translation := do
  if let some (translated, translation) := synced.translation? then
    if sameInputs translated scan then
      return translation
  let early := scan.early
  let blocks := synced.generated.filterMap fun g => do
    let block ← early.find? (·.name == g.block)
    let files := ((synced.blockFiles.find? (·.1 == g.block)).map (·.2)).getD #[]
    return (g.block, ({module := block.module, files, summary := g.summary} : TranslateBlock))
  let translation ← ofIO (backend.translate ctx state {workspace := ctx.workspace, scan, blocks})
  let mut ids : Std.HashSet String := {}
  for f in translation.functions do
    if ids.contains f.id then throw (.environment s!"duplicate translate id {f.id}")
    ids := ids.insert f.id
  return translation

private def modelFiles (scan : Scan) (translation : Translation) : Array WorkspaceFile :=
  translation.modules.filterMap fun m => do
    let f ← m.functions.findSome? fun id => scan.functions.find? (·.id == id)
    return {path := m.path, text := m.source, origin := f.origin}

/-- The blocks of `blocked` and the late blocks that they use, unless all of `blocked` were generated before. -/
private def unblocked (late : Array Block) (blocked generated : Array String) : Array Block := Id.run do
  if blocked.all generated.contains then return #[]
  let mut names : Std.HashSet String := .ofList blocked.toList
  for _ in late do
    for block in late do
      if names.contains block.name then names := names.insertMany block.uses
  return late.filter (names.contains ·.name)

private def syncLate (backend : Backend) (ctx : Context) (state : backend.State) (scan : Scan) (saved : LockSection)
    (rescan : ExceptT Failure IO (Scan × backend.State)) (early : Result) (late : Array Block) :
    ExceptT Failure IO Result := do
  let mut scan := scan
  let mut state := state
  let mut done := early
  let mut generated : Array String := #[]
  let mut rounds := 0
  repeat
    if rounds > late.size + 1 then
      throw (.content "the code of the Lean blocks changes with every translation of the functions that use it")
    if let some error := scan.functionsError then throw (← Diagnostics.sourceFailure ctx.root error)
    let translation ← translate backend ctx state scan done
    done := {done with translation? := none}
    ofIO (Workspace.writeModels backend ctx translation (translation.modules ++ translation.aggregates))
    let blocked := !translation.blocked.isEmpty
    let blocks := if blocked then unblocked late translation.blocked generated else late
    if blocks.isEmpty then
      throw (.content s!"the code of the Lean blocks {", ".intercalate translation.blocked.toList} is not the one that the functions need")
    generated := generated ++ blocks.map (·.name)
    let later := if blocked then late.filter (!generated.contains ·.name) else #[]
    let report := fun (failure : Failure) => do
      for f in translation.functions do
        if let some error := f.error then IO.eprintln (← Diagnostics.unextracted ctx.root f.id error)
      throw failure
    let synced := done
    let generate := stage backend ctx state scan saved synced blocks later (modelFiles scan translation)
    done ← ExceptT.tryCatch generate fun failure => do
      let divided := translation.modules.any (!·.parts.isEmpty)
      let models ← if divided then ofIO (Models.build backend ctx translation translation.modules) else pure {}
      if models.rejected.isEmpty then report failure else ExceptT.tryCatch generate report
    unless blocked do
      rounds := rounds + 1
      unless done.placed do return {done with translation? := some (scan, translation)}
    let (now, next) ← rescan
    let current := scan.refresh now
    if !blocked && sameInputs scan current then return {done with translation? := some (scan, translation)}
    scan := current
    state := next
  return done

def sync (backend : Backend) (ctx : Context) (state : backend.State) (scan : Scan) (saved : LockSection)
    (rescan : ExceptT Failure IO (Scan × backend.State)) (translation? : Option (Scan × Translation) := none) :
    ExceptT Failure IO Result := do
  ofIO (checkOutputs ctx scan)
  discard <| ofExcept (Batch.order scan.blocks)
  ofIO (Workspace.checkVersions ctx)
  ofIO (Project.prepare backend ctx)
  let late := scan.late
  let early ← stage backend ctx state scan saved {} scan.early late
  let models := (← (IO.getEnv "LEANFRAN_SYNC_MODELS" : IO (Option String))) != some "0"
  let result ← if late.isEmpty || !models then pure early else do
    let (now, state) ← if scan.functionsError.isSome || early.changed then rescan else pure (scan, state)
    let scan := scan.refresh now
    syncLate backend ctx state scan saved rescan {early with translation?} late
  IO.eprintln s!"leanfran: {if models then scan.blocks.size else scan.early.size} blocks checked and generated"
  unless result.removed.isEmpty do IO.eprintln s!"leanfran: removed {", ".intercalate result.removed.toList}"
  return result

end Leanfran.Embed.Sync
