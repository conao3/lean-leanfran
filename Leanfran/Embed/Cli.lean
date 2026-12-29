import Leanfran.Embed.Theorems
import Leanfran.Cli

open Lean System Leanfran

namespace Leanfran.Embed

private def ofIO (action : IO (Except Failure α)) : ExceptT Failure IO α := ExceptT.mk action

private def scanProject (backend : Backend) (ctx : Context) : ExceptT Failure IO (Scan × backend.State) := do
  let (scan, state) ← ofIO (backend.scan ctx)
  let mut ids : Std.HashSet String := {}
  for f in scan.functions do
    if ids.contains f.id then throw (.environment s!"duplicate scan id {f.id}")
    ids := ids.insert f.id
  let s := ctx.settings
  let packages ← (Workspace.packages ctx.root s.require : IO Packages)
  return ({scan with
    stray := ← (scan.stray.filterM (Install.generated backend ctx.root) : IO (Array String))
    require := s.require ++ scan.require, inputs := ← s.inputs packages scan.inputs
    proofInputs := ← s.proofInputs packages scan.proofInputs
    theoremInputs := ← s.proofInputs packages scan.inputs}, state)

private def currentSupports (backend : Backend) (ctx : Context) (scan : Scan) (saved : LockSection) :
    ExceptT Failure IO (Array (String × String)) := do
  let applied ← ofIO (Csimp.applied backend ctx.root scan saved)
  let modules ← ExceptT.mk (pure (Csimp.modules backend scan applied))
  Csimp.supports scan modules (scan.blocks.qsort (·.name < ·.name))

/-- Generates the blocks again when the replacements of the proved functions are not those of the blocks that
    `synced` generated. -/
private def resync (backend : Backend) (ctx : Context) (state : backend.State) (scan : Scan) (saved : LockSection)
    (synced : Sync.Result) (translation? : Option (Scan × Translation) := none) : ExceptT Failure IO Sync.Result := do
  let supports := (← currentSupports backend ctx scan saved).filter fun (name, _) => synced.supports.any (·.1 == name)
  unless supports == synced.supports.qsort (·.1 < ·.1) do
    let next ← Sync.sync backend ctx state scan saved (scanProject backend ctx) translation?
    return {next with changed := synced.changed || next.changed, removed := synced.removed ++ next.removed}
  return synced

def statusCommand (backend : Backend) (ctx : Context) (require json : Bool) : ExceptT Failure IO UInt32 := do
  let lock ← ofIO (Verify.readLock ctx.root backend.lang)
  let savedSection? ← ExceptT.mk (pure (lock.section? backend.lang))
  let (scan, _) ← scanProject backend ctx
  let saved := savedSection?.getD {}
  let applied ← ofIO (Csimp.applied backend ctx.root scan saved)
  let modules ← Sync.ofExcept (Csimp.modules backend scan applied)
  let supports ← Csimp.supports scan modules scan.blocks
  let manifest ← ofIO (Manifest.read ctx.root)
  for path in ← ExceptT.mk (pure (manifest.files backend.lang)) do ofIO (Project.checkFile ctx.root path)
  let blockRows ← ofIO (Manifest.blockStatus ctx.root backend.lang backend.compiler supports manifest scan ctx.settings.exportDir?)
  unless json do
    for row in blockRows do IO.println row.text
  let stale := (blockRows.filter (·.status == "stale")).map (·.name)
  let theorems := Theorems.status savedSection? (← ofIO (Theorems.blocks backend ctx.root scan)) stale require
  unless json do
    for row in theorems do IO.println row.text
  let functions ← ofIO (Verify.functionStatus backend ctx.root scan lock)
  let mut selected : Std.HashMap (String × String) String := {}
  let mut remaining := applied.filter fun c =>
    modules.any fun m => m.name == s!"{backend.csimp}.{c.module}"
  for f in saved.functions.qsort (fun a b => a.id < b.id) do
    for c in f.csimp do
      if remaining.contains c && functions.rows.any (fun r =>
          r.id == f.id && r.label? == some c.label && r.status == .proved) then
        selected := selected.insert (f.id, c.label) c.spec
        remaining := remaining.filter (fun other => other.spec != c.spec)
  let functionRows := functions.rows.map fun r => {r with replaces? := selected[(r.id, r.label?.getD "")]?}
  if json then
    IO.println (Json.mkObj [("blocks", toJson blockRows), ("theorems", toJson theorems),
      ("functions", toJson functionRows)]).compress
  else
    for row in functionRows do IO.println row.text
  if !blockRows.isEmpty || Theorems.unmet require theorems || functions.stale || functions.unmet || (require && !functions.proved) then return 1
  return 0

def syncCommand (backend : Backend) (ctx : Context) (check require json : Bool) : ExceptT Failure IO UInt32 := do
  let lock ← ofIO (Verify.readLock ctx.root backend.lang)
  let savedSection? ← ExceptT.mk (pure (lock.section? backend.lang))
  let (scan, state) ← scanProject backend ctx
  let saved := savedSection?.getD {}
  let synced ← Sync.sync backend ctx state scan saved (scanProject backend ctx)
  let moved := scan.functionsError.isSome || (synced.changed && (check || saved.functions.any (!·.csimp.isEmpty)))
  let (scan, state) ← if moved then scanProject backend ctx else pure (scan, state)
  unless check do
    let result ← resync backend ctx state scan saved synced
    if json then
      IO.println (Json.mkObj [("blocks", toJson result.generated.size), ("changed", toJson result.changed),
        ("removed", toJson result.removed)]).compress
    return 0
  if let some e := scan.functionsError then throw (← Diagnostics.sourceFailure ctx.root e)
  if scan.blocks.isEmpty && scan.functions.isEmpty && savedSection?.isNone then
    if json then return ← statusCommand backend ctx require true
    return 0
  let blocks ← ofIO (Theorems.blocks backend ctx.root scan)
  let theorems ← Theorems.judge backend ctx scan
  let rows := (theorems.qsort LockTheorem.before).map Theorems.Row.ofTheorem
  unless json do
    for row in rows do IO.println row.text
  let outcome ← Verify.obligations backend ctx state scan synced require json
  let inputs ← Verify.inputs backend scan (← ofIO (Verify.proofSources ctx.root))
  let section? := Verify.merge savedSection? scan outcome.section? inputs blocks theorems
  Verify.writeLock ctx.root lock backend.lang section?
  discard <| resync backend ctx state scan (section?.getD {}) synced outcome.translation?
  if json then discard <| statusCommand backend ctx require true
  unless Theorems.unmet require rows do return outcome.code
  Cli.Exit.message "theorems of the Lean blocks did not pass check"
  return max outcome.code Cli.Exit.unmet

def execute (backend : Backend) (command : String) (parsed : Cli.Parsed) : IO UInt32 := do
  let fail := fun (failure : Failure) => do
    failure.report
    return failure.code
  let find : ExceptT Failure IO (FilePath × FilePath × Settings) := do
    let dir ← ofIO (Project.start (parsed.getD "--dir" "."))
    let root ← ofIO (Project.root backend.lang backend.projectFile? dir)
    return (dir, root, ← ofIO (Project.settings backend root))
  let (dir, root, settings) ← match ← find.run with
    | .ok found => pure found
    | .error failure => return ← fail failure
  let require := parsed.flag "--require" || settings.proved
  let state := root / ".leanfran" / backend.lang
  let ctx : Context := {
    lang := backend.lang, root, dir, state, workspace := state / "workspace", app := ← IO.appPath
    lake := (← IO.getEnv "LAKE").getD "lake", verbose := parsed.flag "--verbose", settings, csimp := backend.csimp
    lakefile := backend.lakefile, support := backend.supportFiles}
  if let .error failure ← Project.checkFile root ".leanfran/lock" then return ← fail failure
  if let .error failure ← backend.ready ctx then return ← fail failure
  let json := parsed.get? "--output" == some "json"
  let action : ExceptT Failure IO UInt32 := do
    unless command == "status" do
      if let .error error ← (Install.recover root).toBaseIO then
        throw (.environment s!"could not recover generated files: {error}")
    for file in #[Manifest.fileName, Verify.lockName] do ofIO (Project.checkFile root file)
    if command == "status" then return ← statusCommand backend ctx require json
    syncCommand backend ctx (command == "check") require json
  match ← (Project.withLock root (command != "status") action.run).toBaseIO with
  | .ok (.ok code) => return code
  | .ok (.error failure) => fail failure
  | .error error => fail (.environment (toString error))

def commandsWith (run : String → Cli.Parsed → IO UInt32) (each : String := "") : Array Cli.Command :=
  let dir : Cli.Opt := {
    name := "--dir", metavar := "<dir>", default? := some ".", description := "The project directory."}
  let verbose : Cli.Opt := {name := "--verbose", arity := .flag, description := "Print the full output of lake."}
  let require : Cli.Opt := {
    name := "--require", choices := #["proved"]
    description := "Exit with 1 unless the theorems of every Lean block and every function in the lock are proved."}
  let output : Cli.Opt := {
    name := "--output", choices := #["json", "text"], default? := some "text", description := "The form of the rows."}
  #[{name := "sync", summary := s!"Generate code for the Lean blocks of the project{each}.", options := #[dir, verbose, output],
      run := run "sync"},
    {name := "check", summary := s!"Sync, then check the theorems of the blocks and the obligations of the functions and write the lock{each}."
     options := #[dir, verbose, require, output], run := run "check"},
    {name := "status", summary := s!"Report out-of-date blocks and the proof status of the blocks and the functions{each}."
     options := #[dir, require, output], run := run "status"}]

def commands (backend : Backend) : Array Cli.Command :=
  commandsWith (execute backend)

def run (backend : Backend) (command : String) (args : List String) : IO UInt32 := do
  let place := s!"leanfran --lang {backend.lang}"
  match (commands backend).find? (·.name == command) with
  | some c => Cli.runCommand place c args
  | none => Cli.Exit.usageError place s!"unknown command '{command}'"

end Leanfran.Embed
