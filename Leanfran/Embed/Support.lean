import Lean.Elab.ParseImportsFast
import Leanfran.Embed.Types

open Lean System

/-! The cache of the built support libraries. The support files of a backend are the same in every workspace, so
one build in the cache directory serves all of them: `seed` copies its artifacts to `.lake/build` of a workspace,
where Lake accepts them by their traces. Lake builds the modules itself when the cache is not available. -/

namespace Leanfran.Embed.Support

/-- The name of the file in an entry with the sha256 of every artifact. -/
private def sumsName : String := "SHA256SUMS"

private def nonempty (name : String) : IO (Option String) :=
  return (← IO.getEnv name).filter (!·.isEmpty)

/-- The directory of the entries, unless `LEANFRAN_NO_CACHE` is `1` or no variable names a place for it. -/
def directory? : IO (Option FilePath) := do
  if (← IO.getEnv "LEANFRAN_NO_CACHE") == some "1" then return none
  let base? ← match ← nonempty "LEANFRAN_CACHE_DIR" with
    | some dir => pure (some (FilePath.mk dir))
    | none => match ← nonempty "XDG_CACHE_HOME" with
      | some dir => pure (some (FilePath.mk dir / "leanfran"))
      | none => pure ((← nonempty "HOME").map (FilePath.mk · / ".cache" / "leanfran"))
  let some base := base? | return none
  return some ((← IO.currentDir) / base / "support")

private def moduleName (path : String) : Name :=
  ((path.dropSuffix ".lean").toString.splitOn "/").foldl .str .anonymous

private def imports (path text : String) : IO (Array Name) :=
  return (← parseImports' text path).imports.map (·.module)

/-- The files that import only each other and the modules of the toolchain. A build of the others depends on the
    packages of the project. -/
def closed (files : Array WorkspaceFile) : IO (Array WorkspaceFile) := do
  let mut found ← files.mapM fun file => return (file, ← imports file.path file.text)
  for _ in files do
    let modules := found.map (moduleName ·.1.path)
    found := found.filter fun (_, names) => names.all fun name =>
      modules.contains name || [`Init, `Std, `Lean, `Lake].contains name.getRoot
  return found.map (·.1)

/-- Whether a source of the workspace other than `files` imports a module of `files`. -/
private def used (workspace : FilePath) (files : Array WorkspaceFile) : IO Bool := do
  let modules := files.map (moduleName ·.path)
  for path in ← workspace.walkDir fun dir => return dir.fileName != some ".lake" do
    unless path.extension == some "lean" && !(← path.isDir) do continue
    if files.any fun file => workspace / file.path == path then continue
    -- Lake reports a source whose header does not parse.
    let .ok names ← (do imports path.toString (← IO.FS.readFile path) : IO _).toBaseIO | continue
    if names.any modules.contains then return true
  return false

private def removeFile (path : FilePath) : IO Unit := do
  match ← (IO.FS.removeFile path).toBaseIO with
  | .ok _ | .error (.noFileOrDirectory ..) => pure ()
  | .error error => throw error

private def removeTree (path : FilePath) : IO Unit := do
  if ← path.pathExists then IO.FS.removeDirAll path

/-- The lines `<sha256>  <file>` of the files under `dir`. -/
private def sums (dir : FilePath) (files : Array String) : IO (Array String) := do
  if files.isEmpty then return #[]
  let output ← IO.Process.run {cmd := sha256Tool, args := sha256Args ++ files, cwd := some dir}
  return (output.trimAsciiEnd.toString.splitOn "\n").toArray

private def fileOf (line : String) : String := (line.drop 66).toString

private def readSums (entry : FilePath) : IO (Array String) := do
  return ((← IO.FS.readFile (entry / sumsName)).trimAsciiEnd.toString.splitOn "\n").toArray

private def valid (entry : FilePath) : IO Bool := do
  let check : IO Bool := do
    let lines ← readSums entry
    return lines == (← sums entry (lines.map fileOf))
  return (← check.toBaseIO).toOption.getD false

/-- Copies the artifacts of `entry` to the build directory `build`. The traces follow the checked copies of the
    other artifacts, since Lake builds a module without a trace. -/
private def place (entry build : FilePath) : IO Bool := do
  let .ok lines ← (readSums entry).toBaseIO | return false
  let (traces, others) := lines.partition (·.endsWith ".trace")
  let copy := fun (lines : Array String) => do
    for line in lines do
      let dest := build / fileOf line
      removeFile dest
      if let some parent := dest.parent then IO.FS.createDirAll parent
      IO.FS.writeBinFile dest (← IO.FS.readBinFile (entry / fileOf line))
    return lines == (← sums build (lines.map fileOf))
  for line in traces do removeFile (build / fileOf line)
  let placed ← (do return (← copy others) && (← copy traces) : IO Bool).toBaseIO
  if placed matches .ok true then return true
  for line in traces do removeFile (build / fileOf line)
  return false

private partial def filesUnder (dir : FilePath) : IO (Array String) := do
  let mut files := #[]
  for path in ← dir.walkDir do
    if (← path.symlinkMetadata).type == .file then
      if let some relative := relativeTo dir path then files := files.push relative
  return files.qsort (· < ·)

private def withLock (path : FilePath) (action : IO α) : IO α := do
  let handle ← IO.FS.Handle.mk path .append
  handle.lock
  try action finally handle.unlock

/-- Builds `files` in a workspace of their own beside `entry` and renames the result to `entry`. Other processes
    that need the entry wait for the lock, and never see a part of it. -/
private def build (ctx : Context) (files : Array WorkspaceFile) (entry : FilePath) : IO Bool := do
  if let some parent := entry.parent then IO.FS.createDirAll parent
  withLock (entry.addExtension "lock") do
    if ← valid entry then return true
    let stage := entry.addExtension "tmp"
    removeTree stage
    try
      IO.FS.createDirAll stage
      IO.FS.writeFile (stage / "lean-toolchain") s!"leanprover/lean4:v{Lean.versionString}\n"
      IO.FS.writeFile (stage / "lakefile.toml") ctx.lakefile
      for file in files do discard <| writeChanged (stage / file.path) file.text
      let output ← IO.Process.output {
        cmd := ctx.lake, cwd := some stage, env := #[("LAKE_ARTIFACT_CACHE", some "false")]
        args := #["--no-ansi", "build"] ++ files.map fun file => s!"+{moduleName file.path}"}
      unless output.exitCode == 0 do return false
      let result := stage / ".lake" / "build"
      let lines ← sums result (← filesUnder result)
      IO.FS.writeFile (result / sumsName) ("\n".intercalate lines.toList ++ "\n")
      removeTree entry
      IO.FS.rename result entry
      return true
    finally removeTree stage

/-- The version and the commit of the Lean that Lake runs, and its platform. -/
private def toolchain (ctx : Context) : IO String :=
  IO.Process.run {cmd := ctx.lake, args := #["env", "lean", "--version"], cwd := some ctx.workspace}

private def seedFrom (ctx : Context) (directory : FilePath) : IO Unit := do
  let marker := ctx.workspace / ".lake" / "build" / "leanfran-support"
  let source ← sha256 (Json.compress (toJson (Lean.versionString, ctx.lakefile, ctx.support.map fun f => (f.path, f.text))))
  if (← (IO.FS.readFile marker).toBaseIO).toOption == some source then return
  let files ← closed ctx.support
  unless ← used ctx.workspace files do return
  let entry := directory / s!"{ctx.lang}-{← sha256 (source ++ (← toolchain ctx))}"
  let build := do
    unless ← build ctx files entry do throw (IO.userError "lake could not build the support library")
    place entry (ctx.workspace / ".lake" / "build")
  if (← place entry (ctx.workspace / ".lake" / "build")) || (← build) then IO.FS.writeFile marker source

/-- Puts the built support library in the workspace if a module of the workspace imports it. A workspace gets the
    library once, so that Lake keeps its own build of a module whose trace differs. -/
def seed (ctx : Context) : IO Unit := do
  if ctx.support.isEmpty then return
  let some directory ← directory? | return
  if let .error error ← (seedFrom ctx directory).toBaseIO then
    if ctx.verbose then Cli.Exit.message s!"the cache of the support library is not available: {error}"

end Leanfran.Embed.Support
