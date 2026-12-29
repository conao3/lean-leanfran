import Leanfran.Embed.Backend
import Leanfran.Embed.Diagnostics
import Leanfran.Embed.Project
import Leanfran.Embed.Support

open Lean System

namespace Leanfran.Embed.Workspace

private def bareKey (key : String) : Bool :=
  !key.isEmpty && key.toList.all fun c => c.isAlphanum || c == '_' || c == '-'

private def tomlKey (key : String) : String :=
  if bareKey key then key else (Json.str key).compress

private partial def tomlValue : Json → String
  | .arr items => "[" ++ ", ".intercalate (items.toList.map tomlValue) ++ "]"
  | .obj fields => "{" ++ ", ".intercalate ((objFields (.obj fields)).toList.map fun (k, v) => s!"{tomlKey k} = {tomlValue v}") ++ "}"
  | .null => "\"\""
  | value => value.compress

private def packagePath (root : FilePath) (path : String) : FilePath :=
  if (FilePath.mk path).isAbsolute then path else root / path

def packageDirs (root : FilePath) (require : Array Json) : Array FilePath :=
  require.filterMap fun table => (table.getObjValAs? String "path").toOption.map (packagePath root)

private def rootPackageFile (name : String) : Bool :=
  name == "lakefile.toml" || name == "lakefile.lean" || name == "lake-manifest.json"

private def skippedDir (entry : IO.FS.DirEntry) : IO Bool := do
  return entry.fileName.startsWith "." ||
    (← (entry.path / "lakefile.toml").pathExists) || (← (entry.path / "lakefile.lean").pathExists)

private partial def packageFiles (base dir : FilePath) : IO (Array (String × String)) := do
  unless ← dir.isDir do return #[]
  let mut files := #[]
  for entry in ← dir.readDir do
    let .ok info ← entry.path.symlinkMetadata.toBaseIO | continue
    if info.type == .dir then
      unless ← skippedDir entry do files := files ++ (← packageFiles base entry.path)
    else if info.type == .file then
      if entry.path.extension == some "lean" || (dir == base && rootPackageFile entry.fileName) then
        if let .ok text ← (IO.FS.readFile entry.path).toBaseIO then
          files := files.push ((relativeTo base entry.path).getD entry.fileName, text)
  return files.qsort (·.1 < ·.1)

def packages (root : FilePath) (require : Array Json) : IO Packages :=
  require.filterMapM fun table => do
    let some path := (table.getObjValAs? String "path").toOption | return none
    let dir := packagePath root path
    return some (path, ← packageFiles dir dir)

def requirements (root : FilePath) (require : Array Json) : String := Id.run do
  let mut out := ""
  for table in require do
    unless table matches .obj _ do continue
    out := out ++ "\n[[require]]\n"
    for (key, value) in objFields table do
      let value := match key, value with
        | "path", .str path => .str (packagePath root path).toString
        | _, value => value
      if value matches .null then continue
      out := out ++ s!"{tomlKey key} = {tomlValue value}\n"
  return out

/-- The output of `<cmd> --version` in a directory, where elan selects the toolchain. One process runs each probe once. -/
private initialize versionTexts : IO.Ref (Std.HashMap (String × Option String) String) ← IO.mkRef {}

private def versionText? (cmd : String) (cwd : Option FilePath) : IO (Option String) := do
  let key := (cmd, cwd.map (·.toString))
  if let some text := (← versionTexts.get)[key]? then return some text
  let .ok output ← (IO.Process.output {cmd, args := #["--version"], cwd}).toBaseIO | return none
  if output.exitCode != 0 then return none
  let text := output.stdout.trimAscii.toString
  versionTexts.modify (·.insert key text)
  return some text

private def versionOf (cmd : String) (marker : String) (cwd : Option FilePath := none) : IO (Except Failure Unit) := do
  let some text ← versionText? cmd cwd
    | return .error (.environment s!"could not run {cmd} --version; leanfran needs Lean {Lean.versionString}")
  unless (text.splitOn marker).length > 1 do
    return .error (.environment
      s!"{cmd} --version printed '{text}'; leanfran was built with Lean {Lean.versionString}, so put that Lean on PATH")
  return .ok ()

def checkLake (lake : String) (cwd : Option FilePath := none) : IO (Except Failure Unit) :=
  versionOf lake s!"Lean version {Lean.versionString})" cwd

def checkToolchain (root : FilePath) : IO (Except Failure Unit) := do
  let toolchain := root / "lean-toolchain"
  if ← toolchain.pathExists then
    let text := (← IO.FS.readFile toolchain).trimAscii.toString
    let expected := s!"leanprover/lean4:v{Lean.versionString}"
    unless text == expected do
      return .error (.environment s!"{toolchain} selects {text}, but leanfran was built with {expected}")
  return .ok ()

def checkVersions (ctx : Context) : IO (Except Failure Unit) := do
  if let .error failure ← checkToolchain ctx.root then return .error failure
  if let .error failure ← versionOf "lean" s!"version {Lean.versionString}," then return .error failure
  checkLake ctx.lake

def runLake (ctx : Context) (unit : ColumnUnit) (scan : Scan) (args : Array String)
    (env : Array (String × Option String) := #[]) : IO (Except Failure Unit) := do
  if args[0]? == some "build" then Support.seed ctx
  let flags := if ctx.verbose then #["--no-ansi", "--verbose"] else #["--no-ansi"]
  let spawn : IO.Process.SpawnArgs := {cmd := ctx.lake, cwd := some ctx.workspace, args := flags ++ args, env}
  let result ← match ← (IO.Process.output spawn).toBaseIO with
    | .ok result => pure result
    | .error error => return .error (.environment s!"could not run {ctx.lake}: {error}")
  for stream in #[result.stdout, result.stderr] do
    unless stream.isEmpty do
      IO.eprint (← Diagnostics.remap ctx.root ctx.workspace unit scan.blocks scan.workspace ctx.verbose stream)
  unless result.exitCode == 0 do
    return .error (.content s!"lake {args[0]!} exited with {result.exitCode}")
  return .ok ()

def removeArtifacts (ctx : Context) (relative : FilePath) : IO Unit := do
  let some parent := relative.parent | return
  let stem := relative.fileStem.getD ""
  for dir in [FilePath.mk "lib" / "lean", "ir"] do
    let dir := ctx.workspace / ".lake" / "build" / dir / parent
    unless ← dir.isDir do continue
    for artifact in ← dir.readDir do
      if artifact.fileName.startsWith s!"{stem}." then IO.FS.removeFile artifact.path

private def packagesLine (ctx : Context) : String :=
  match ctx.settings.packagesDir? with
  | some dir => s!"packagesDir = {tomlValue (.str dir.toString)}\n"
  | none => ""

def write (backend : Backend) (ctx : Context) (scan : Scan) (csimp : Array WorkspaceFile)
    (later : Array Block := #[]) : IO (Except Failure Unit) := (do
  let ws := ctx.workspace
  IO.FS.createDirAll ws
  let check := fun (path : String) => ExceptT.mk (Project.checkFile ws path)
  check "lean-toolchain"
  discard <| writeChanged (ws / "lean-toolchain") s!"leanprover/lean4:v{Lean.versionString}\n"
  check "lakefile.toml"
  discard <| writeChanged (ws / "lakefile.toml") (packagesLine ctx ++ backend.lakefile ++ requirements ctx.root scan.require)
  let mut written : Std.HashSet String := {}
  for block in scan.blocks do
    check block.path
    discard <| writeChanged (ws / block.path) (block.prelude ++ block.text ++ block.postlude)
    written := written.insert block.path
  for file in scan.workspace ++ backend.supportFiles ++ csimp do
    check file.path
    discard <| writeChanged (ws / file.path) file.text
    written := written.insert file.path
  for dir in backend.ownedDirs.push backend.csimp do
    if dir.toString.isEmpty || dir.toString == "." then continue
    ExceptT.mk (Project.checkDirectory ws (ws / dir))
    IO.FS.createDirAll (ws / dir)
    for path in ← (ws / dir).walkDir do
      unless path.extension == some "lean" do continue
      let some relative := relativeTo ws path | continue
      unless written.contains relative do
        check relative
        IO.FS.removeFile path
        unless later.any (fun b => b.path == relative || s!"{backend.csimp}/{b.path}" == relative) do removeArtifacts ctx relative : ExceptT Failure IO Unit).run

def modelPath (backend : Backend) (path : String) : String :=
  if backend.verificationDir.toString == "." then path else (relativeTo backend.verificationDir path).getD path

private def modelsRecordName : String := "leanfran-models.json"

private def modelsRecord (ctx : Context) : FilePath := ctx.workspace / modelsRecordName

def writeModels (backend : Backend) (ctx : Context) (translation : Translation) (modules : Array ModelModule) :
    IO (Except Failure Unit) := (do
  let ws := ctx.workspace
  IO.FS.createDirAll ws
  let check := fun (path : String) => ExceptT.mk (Project.checkFile ws path)
  check modelsRecordName
  let current := (translation.modules ++ translation.aggregates).map (·.path)
  for path in current do check path
  let saved := ((← (IO.FS.readFile (modelsRecord ctx)).toBaseIO).toOption.bind fun text =>
    (Json.parse text >>= fromJson? (α := Array String)).toOption).getD #[]
  for path in saved do check path
  let current := if translation.blocked.isEmpty then current else current ++ saved.filter (!current.contains ·)
  for path in saved do
    if current.contains path then continue
    if ← (ws / path).pathExists then IO.FS.removeFile (ws / path)
    removeArtifacts ctx (modelPath backend path)
  for m in modules do
    check m.path
    discard <| writeChanged (ws / m.path) m.source
  discard <| writeChanged (modelsRecord ctx) (toJson current).compress : ExceptT Failure IO Unit).run

private def noCache : String := "MATHLIB_NO_CACHE_ON_UPDATE"

private def requiresMathlib (manifest : FilePath) : IO Bool := do
  let .ok text ← (IO.FS.readFile manifest).toBaseIO | return false
  let packages := (Json.parse text >>= (·.getObjValAs? (Array Json) "packages")).toOption.getD #[]
  return packages.any fun p => (p.getObjValAs? String "name").toOption == some "mathlib"

private def update (backend : Backend) (ctx : Context) (scan : Scan) (manifest : FilePath) :
    IO (Except Failure Unit) := do
  let lake := runLake ctx backend.columnUnit scan (env := #[(noCache, some "1")])
  if let .error failure ← lake #["update", "--keep-toolchain"] then return .error failure
  if (← IO.getEnv noCache) == some "1" || !(← requiresMathlib manifest) then return .ok ()
  Cli.Exit.message "lake exe cache get (the build cache of Mathlib)"
  if let .error failure ← lake #["exe", "cache", "get"] then
    return .error (.environment (s!"lake exe cache get failed; it needs curl, a C compiler and the leantar of the toolchain " ++
      s!"leanprover/lean4:v{Lean.versionString}, and {noCache}=1 builds Mathlib instead") failure.output)
  return .ok ()

def build (backend : Backend) (ctx : Context) (scan : Scan) : IO (Except Failure Unit) := do
  let requirements := packagesLine ctx ++ requirements ctx.root scan.require
  let installed := ctx.workspace / "leanfran-requirements.toml"
  let manifest := ctx.workspace / "lake-manifest.json"
  let previous := (← (IO.FS.readFile installed).toBaseIO).toOption
  if !(← manifest.pathExists) || previous != some requirements then
    let line := (previous.map fun text => String.join ((text.splitOn "\n").filter (·.startsWith "packagesDir = ") |>.map (· ++ "\n")))
    if line != some (packagesLine ctx) && (← manifest.pathExists) then IO.FS.removeFile manifest
    if previous.isSome then IO.FS.removeFile installed
    if let .error failure ← update backend ctx scan manifest then return .error failure
    discard <| writeChanged installed requirements
  runLake ctx backend.columnUnit scan #["build"]

end Leanfran.Embed.Workspace
