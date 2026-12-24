import LeanZig.Marshal.Inspect
import Leanfran.Embed
import Leanfran.Header
import Leanfran.Version

open Lean System Leanfran.Embed

namespace LeanZig.Embed

def lakefile : String :=
  "name = \"leanfran-zig-workspace\"\n" ++
  "defaultTargets = [\"LeanZigEmbed\", \"LeanZigCsimp\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanZigEmbed\"\nglobs = [\"LeanZigEmbed.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanZigModels\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanZigCsimp\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanZigLib\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanZigModel\"\n" ++
  "\n[[lean_lib]]\nname = \"Proofs\"\n"

/-! ## The program `leanfran-zig` -/

private def install : String := "zig build leanfran-cli --prefix .leanfran/zig"

private def choices : String := "set LEANFRAN_ZIG_CLI or [embed.zig] cli to leanfran-zig"

/-- The version that `cmd` prints. -/
private def versionOf (ctx : Context) (cmd : String) : IO (Except String String) := do
  match ← (IO.Process.output {cmd, args := #["--version"], cwd := some ctx.root}).toBaseIO with
  | .error e => return .error (toString e)
  | .ok out =>
    if out.exitCode == 0 then return .ok out.stdout.trimAscii.toString
    return .error s!"exit code {out.exitCode}"

/-- `cmd`, which `setting` names, if it has the version of the compiler. -/
private def configured (ctx : Context) (setting cmd : String) : IO (Except Failure (String × Array String)) := do
  if cmd.contains '/' && !(← FilePath.pathExists cmd) then
    return .error (.environment s!"no file {cmd}; set {setting} to leanfran-zig")
  match ← versionOf ctx cmd with
  | .error message => return .error (.environment s!"could not run {cmd} ({message}); set {setting} to leanfran-zig")
  | .ok found =>
    if found == Leanfran.version then return .ok (cmd, #[])
    return .error (Host.mismatch "leanfran-zig" Leanfran.version install (some found))

/-- Builds `leanfran-zig` from the package that the `build.zig.zon` of the project selects. -/
private def build (ctx : Context) (cmd : FilePath) : IO (Except Failure Unit) := do
  let paths := (ctx.settings.config.getObjValAs? (Array String) "paths").toOption.getD #[]
  let start := ctx.root / paths[0]?.getD "."
  let some pkg ← Project.findUp "build.zig.zon" start
    | return .error (.environment s!"no build.zig.zon in {start} or a directory above it for '{install}'; {choices}")
  IO.eprintln "leanfran: building leanfran-zig..."
  let args := #["build", "leanfran-cli", "--prefix", (ctx.root / ".leanfran" / "zig").toString]
  match ← (IO.Process.output {cmd := "zig", args, cwd := some pkg}).toBaseIO with
  | .error e => return .error (.environment s!"could not run zig ({e}) for '{install}'; put Zig on PATH, or {choices}")
  | .ok out =>
    unless out.exitCode == 0 do
      return .error (.environment
        s!"'{install}' failed in {pkg}; call the setup function of leanfran in build.zig, or {choices}"
        (out.stdout ++ out.stderr))
  match ← versionOf ctx cmd.toString with
  | .error message => return .error (.environment s!"could not run {cmd} ({message}) after '{install}'; {choices}")
  | .ok found =>
    if found == Leanfran.version then return .ok ()
    return .error (.environment (s!"'{install}' in {pkg} built leanfran-zig {found}, but this compiler is " ++
      s!"{Leanfran.version}; install the Zig package leanfran {Leanfran.version}, or {choices}"))

/-- The program that the environment or `leanfran.toml` names, or else the one that the project builds. -/
def launch : Host.Launch := fun ctx => do
  let env := (← IO.getEnv "LEANFRAN_ZIG_CLI").getD ""
  unless env.isEmpty do
    let dir ← IO.currentDir
    let cmd := if env.contains '/' && !(FilePath.mk env).isAbsolute then (dir / env).toString else env
    return ← configured ctx "LEANFRAN_ZIG_CLI" cmd
  let cli := (ctx.settings.config.getObjValAs? String "cli").toOption.getD ""
  unless cli.isEmpty do return ← configured ctx "[embed.zig] cli" (ctx.root / cli).toString
  let cmd := ctx.root / ".leanfran" / "zig" / "bin" / "leanfran-zig"
  if ← cmd.pathExists then
    if let .ok found ← versionOf ctx cmd.toString then
      if found == Leanfran.version then return .ok (cmd.toString, #[])
  if let .error failure ← build ctx cmd then return .error failure
  return .ok (cmd.toString, #[])

/-! ## Random tests -/

private structure Reference where
  block : String
  spec : String
  deriving FromJson

private structure Ensures extends Reference where
  label : String
  deriving FromJson

private structure Parameter where
  name : String
  deriving FromJson

/-- What `scan` says about a function with a contract. -/
private structure Testable where
  dir : String
  host_rel : String
  ident : String
  params : Array Parameter
  refines : Option Reference := none
  requires : Option Reference := none
  ensures : Array Ensures
  deriving FromJson

/-- The Zig function of a spec that runs no function of the host. A spec that its block does not define becomes a
mark, with which the test fails. There is no result for a definition without a generated function. -/
private def specName? (scan : Scan) (summaries : Summaries) (file : String) (r : Reference) : Option String :=
  let summary := ((summaries.find? (·.1 == r.block)).map (·.2)).getD .null
  let function? := do
    let block ← scan.blocks.find? (·.name == r.block)
    let .file output := block.output | none
    let find (key : String) := do
      (← (summary.getObjValAs? (Array Leanfran.Module.Function) key).toOption).find? (·.lean == r.spec)
    let f ← find "specs" <|> find "public"
    return s!"@import({quoteZig (relativeImport file output)}).{ident f.name}"
  let defs := (summary.getObjValAs? (Array String) "defs").toOption.getD #[]
  function? <|> if defs.contains r.spec then none else
    some s!"lt.MissingSpec\{ .block = {quoteZig r.block}, .name = {quoteZig r.spec} }"

/-- The entry of a function in `run`, without a result when a spec has no generated function. -/
private def testCase (scan : Scan) (summaries : Summaries) (file id : String) (t : Testable) : Option String := do
  let spec := specName? scan summaries file
  let requires ← t.requires.mapM spec
  let refines ← t.refines.mapM spec
  let ensures ← t.ensures.mapM fun e => return (e, ← spec e.toReference)
  let line (key value : String) := s!"            .{key} = {value},\n"
  let nested (key value : String) := "    " ++ line key value
  let posts := ensures.map fun (e, f) =>
    s!"                    lt.Ensure({quoteZig e.label}, {quoteZig e.spec}, {f}),\n"
  -- `ident` is the name as the source writes it.
  return "        .{\n" ++ line "id" (quoteZig id) ++
    line "params" s!"&.\{{", ".intercalate (t.params.map (quoteZig ·.name)).toList}}" ++
    line "host" s!"@import({quoteZig (relativeImport file t.host_rel)}).{t.ident}" ++
    line "contract" (".{\n" ++ ((requires.map (nested "requires")).getD "") ++
      ((refines.map (nested "refines")).getD "") ++
      (if posts.isEmpty then "" else nested "ensures" (".{\n" ++ String.join posts.toList ++ "                }")) ++
      "            }") ++ "        },\n"

/-- One file of random tests for each directory. The tests also run the functions that have no translation. -/
def extraOutputs (version : String) (_ : Context) (_ : Unit) (scan : Scan) (summaries : Summaries) :
    IO (Except Failure (Array ProjectFile)) := do
  let mut groups : Array (String × String) := #[]
  for f in scan.functions do
    unless (f.data.getObjValAs? Bool "testable").toOption == some true do continue
    let t ← match (fromJson? f.data : Except String Testable) with
      | .ok t => pure t
      | .error message => return .error (.environment s!"{f.id}: invalid function data: {message}")
    let path := t.dir ++ "_lean/leanfran_model_tests.zig"
    let some test := testCase scan summaries path f.id t | continue
    match groups.findIdx? (·.1 == path) with
    | some i => groups := groups.modify i fun (path, tests) => (path, tests ++ test)
    | none => groups := groups.push (path, test)
  let header : Leanfran.Header := {lang := "zig", generator := version, module? := some "LeanZigModel.Project"}
  return .ok <| groups.map fun (path, tests) => {
    path
    text := s!"// {header.text}\n// zig fmt: off\n\nconst std = @import(\"std\");\n" ++
      "const lt = @import(\"leanfran_testing\");\n\n" ++
      "/// Runs the random tests of the functions with a contract, and prints the counterexamples to standard error.\n" ++
      "pub fn run(io: std.Io, gpa: std.mem.Allocator) bool {\n" ++
      "    const config = lt.Config.fromEnv(gpa, io) catch return false;\n" ++
      "    return lt.run(gpa, config, .{\n" ++ tests ++ "    });\n}\n"}

def backend (generatorVersion : String) : Backend := {
  lang := "zig", generatorVersion, State := Unit
  projectFile? := some "build.zig.zon"
  scan := Host.scan launch Leanfran.version generatorVersion
  translate := Host.translate launch Leanfran.version generatorVersion
  lakefile
  supportFiles := #[{path := "LeanZigLib/Zig.lean", text := include_str "../src/lean/LeanZigLib/Zig.lean"}]
  csimp := "LeanZigCsimp"
  ownedDirs := #["LeanZigEmbed"], verificationDir := "."
  columnUnit := .byte
  generate := fun ctx _ _ blocks => Batch.run #[] ctx blocks
  extraOutputs := extraOutputs generatorVersion}

end LeanZig.Embed
