import Leanfran.Embed.Verify
import Leanfran.Cli

open Lean System Leanfran

namespace Leanfran.Embed

private def ofIO (action : IO (Except Failure α)) : ExceptT Failure IO α := ExceptT.mk action

def statusCommand (backend : Backend) (ctx : Context) (require : Bool) : ExceptT Failure IO UInt32 := do
  let lock ← ofIO (Verify.readLock ctx.root backend.lang)
  let (scan, _) ← ofIO (backend.scan ctx)
  let support ← Sync.supportHash (backend.supportModules ((lock.section? backend.lang).getD {}) scan)
  let blockRows ← Manifest.blockStatus ctx.root backend.lang backend.compiler support (← Manifest.read ctx.root) scan
  for line in blockRows do IO.println line
  let functions ← ofIO (Verify.functionStatus backend ctx.root scan lock)
  for line in functions.rows do IO.println line
  if !blockRows.isEmpty || functions.stale || (require && !functions.proved) then return 1
  return 0

def syncCommand (backend : Backend) (ctx : Context) (check require : Bool) : ExceptT Failure IO UInt32 := do
  let lock ← ofIO (Verify.readLock ctx.root backend.lang)
  let (scan, state) ← ofIO (backend.scan ctx)
  let support := backend.supportModules ((lock.section? backend.lang).getD {}) scan
  let synced ← Sync.sync backend ctx state scan support
  unless check do return 0
  let (scan, state) ← if scan.functionsError.isSome || synced.changed then ofIO (backend.scan ctx)
    else pure (scan, state)
  if let some e := scan.functionsError then
    let place ← display ctx.root e.file
    throw (.content (if e.file.isEmpty then e.message else s!"{place}:{e.line}:{e.column}: {e.message}"))
  if scan.functions.isEmpty && (lock.section? backend.lang).isNone then return 0
  let outcome ← Verify.obligations backend ctx state scan synced require
  let section? := Verify.merge (lock.section? backend.lang) scan outcome.section?
  Verify.writeLock ctx.root lock backend.lang section?
  let next := backend.supportModules (section?.getD {}) scan
  if (← Sync.supportHash next) != (← Sync.supportHash support) then
    discard <| Sync.sync backend ctx state scan next
  return outcome.code

def execute (backend : Backend) (command : String) (parsed : Cli.Parsed) : IO UInt32 := do
  let dir := FilePath.mk (parsed.getD backend.dirOption ".")
  let require := parsed.flag "--require"
  let fail := fun (failure : Failure) => do
    unless failure.message.isEmpty do IO.eprintln failure.message
    return failure.code
  let root ← match ← backend.root dir with
    | .ok root => pure root
    | .error failure => return ← fail failure
  let dir := (← (IO.FS.realPath dir).toBaseIO).toOption.getD dir
  let state := root / ".leanfran" / backend.lang
  let ctx : Context := {
    lang := backend.lang, root, dir, state, workspace := state / "workspace", app := ← IO.appPath
    lake := (← IO.getEnv "LAKE").getD "lake", verbose := parsed.flag "--verbose"}
  let action : ExceptT Failure IO UInt32 := match command with
    | "status" => statusCommand backend ctx require
    | "check" => syncCommand backend ctx true require
    | _ => syncCommand backend ctx false false
  match ← Project.withLock root (command != "status") action.run with
  | .ok code => return code
  | .error failure => fail failure

def commands (backend : Backend) : Array Cli.Command :=
  let dir : Cli.Opt := {
    name := backend.dirOption, metavar := "<dir>", required := backend.dirRequired
    default? := if backend.dirRequired then none else some "."
    description := "The project directory."}
  let verbose : Cli.Opt := {name := "--verbose", arity := .flag, description := "Print the full output of lake."}
  let require : Cli.Opt := {
    name := "--require", choices := #["proved"]
    description := "Exit with 1 unless every function in the lock is proved."}
  #[{name := "sync", summary := "Generate code for the Lean blocks of the project.", options := #[dir, verbose],
      run := execute backend "sync"},
    {name := "check", summary := "Sync, then check the obligations of the functions and write the lock.",
      options := #[dir, verbose, require], run := execute backend "check"},
    {name := "status", summary := "Report out-of-date blocks and the proof status of the functions.",
      options := #[dir, require], run := execute backend "status"}]

def run (backend : Backend) (command : String) (args : List String) : IO UInt32 := do
  let place := s!"leanfran --lang {backend.lang}"
  match (commands backend).find? (·.name == command) with
  | some c => Cli.runCommand place c args
  | none => Cli.Exit.usageError place s!"unknown command '{command}'"

end Leanfran.Embed
