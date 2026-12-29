import Leanfran.Doctor
import Leanfran.Embed

open Lean System Leanfran.Embed

namespace LeanfranTest.Host

/-- The number of launches after each step. -/
def counts : IO (Array Nat) := IO.FS.withTempDir fun dir => do
  let count ← IO.mkRef 0
  let fails ← IO.mkRef true
  let launches ← IO.mkRef {}
  let package := dir / "package.jar"
  let launch : Host.Launch := fun ctx => do
    count.modify (· + 1)
    if ← fails.get then return .error (.environment "no package")
    return .ok ("run", #["-C", ctx.root.toString, "-cp", s!"{dir / "missing.jar"}:../package.jar"])
  let context (root : FilePath) (config : Json := Json.mkObj []) (lang : String := "java") : Context :=
    {(default : Context) with lang, root, settings := {config}}
  let root := dir / "project"
  for name in ["project/app", "other"] do IO.FS.createDirAll (dir / name)
  IO.FS.writeFile package "1"
  let step := fun (ctx : Context) (version : String) => do
    let result ← Host.memoize launches version launch ctx
    unless result.toOption.isSome == !(← fails.get) do throw (IO.userError "the launch has another result")
    count.get
  let app := Json.mkObj [("paths", toJson #["app"])]
  let mut seen := #[← step (context root) "1", ← step (context root) "1"]
  fails.set false
  for _ in [0, 1] do seen := seen.push (← step (context root) "1")
  seen := seen.push (← step (context (dir / "other" / ".." / "project")) "1")
  seen := seen.push (← step (context (dir / "other")) "1")
  seen := seen.push (← step (context root) "2")
  seen := seen.push (← step (context root (lang := "kotlin")) "1")
  for _ in [0, 1] do seen := seen.push (← step (context root app) "1")
  for file in ["project/go.mod", "project/app/go.mod", "deps.edn"] do
    for text in ["1", "2"] do
      IO.FS.writeFile (dir / file) text
      for _ in [0, 1] do seen := seen.push (← step (context root app) "1")
  IO.FS.removeFile (dir / "deps.edn")
  seen := seen.push (← step (context root app) "1")
  IO.FS.writeFile package "other"
  for _ in [0, 1] do seen := seen.push (← step (context root app) "1")
  IO.FS.writeFile (root / "notes.txt") ""
  seen := seen.push (← step (context root app) "1")
  fails.set true
  IO.FS.writeFile package "a package that fails"
  for _ in [0, 1] do seen := seen.push (← step (context root app) "1")
  return seen

/-- info: #[1, 2, 3, 3, 3, 4, 5, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13, 14, 15, 15, 15, 16, 17] -/
#guard_msgs in
#eval counts

open Leanfran

private def toolOk (name text : String) : Bool :=
  Doctor.Tool.ok {name, version? := some text, expected? := some "4.37.1"}

#guard toolOk "lean" "Lean (version 4.37.1, x86_64)"
#guard !toolOk "lean" "Lean (version 4.37.10, x86_64)"
#guard toolOk "lake" "Lake version 5.0.0 (Lean version 4.37.1)"
#guard !toolOk "lake" "Lake version 4.37.1 (Lean version 4.37.10)"

private def backend : Generate.Backend := {
  lang := "test", pathPolicy := .rejected "unused", bindPolicy := .allowed
  allowTagKey := false, caseInsensitiveOutput := false, constant? := none
  validateEntry := fun _ => pure (), defaultOutput := toString
  validateOutput := fun _ => .ok (), outputOf := fun e m => .file (e.outDir / m.output)
  jobPath? := fun _ _ => none, jobFields := fun _ _ _ => [] }

#eval IO.FS.withTempDir fun dir => do
  let file := dir / "leanfran.toml"
  let config := "[[generate]]\nlang = 'test'\nlake-dir = 'pkg'\noutput-dir = 'out'\n"
  IO.FS.writeFile file (config ++ "modules = ['Foo']\n")
  let report ← Doctor.inspect dir #[backend]
  let some project := report.project? | throw (IO.userError "missing project")
  unless report.ok && project.embed.isEmpty && project.generate == #["test"] do
    throw (IO.userError (toJson project).compress)
  IO.FS.writeFile file config
  if (← Doctor.inspect dir #[backend]).ok then throw (IO.userError "accepted missing modules")
  IO.FS.writeFile (dir / "lean-toolchain") "leanprover/lean4:v0.0.0"
  if (← Doctor.inspect dir).toolchainError?.isNone then throw (IO.userError "accepted wrong toolchain")

#eval IO.FS.withTempDir fun dir => do
  let cargo := "[[package]]\nname = 'leanfran'\nversion = '9.9.9'\n"
  let go := "require (\n github.com/conao3/leanfran-go v9.9.9\n)\n"
  for (file, text) in [
      ("Cargo.lock", cargo ++ "source = 'registry+https://example.org'"),
      ("deps.edn", "{:deps {io.github.conao3/leanfran {:mvn/version \"9.9.9\"}}}"),
      ("uv.lock", cargo ++ "source = { registry = 'https://example.org' }"),
      ("package-lock.json", r#"{"packages":{"node_modules/leanfran":{"version":"9.9.9"}}}"#),
      ("go.mod", go)] do
    IO.FS.writeFile (dir / file) text
    let report ← Doctor.inspect dir
    if report.ok || report.runtimes.size != 1 then throw (IO.userError s!"missed mismatch in {file}")
    IO.FS.writeFile (dir / file) (text.replace "9.9.9" Leanfran.version)
    unless (← Doctor.inspect dir).ok do throw (IO.userError s!"rejected matching {file}")
    IO.FS.removeFile (dir / file)
  IO.FS.writeFile (dir / "Cargo.lock") cargo
  IO.FS.writeFile (dir / "go.mod") (go ++ "replace github.com/conao3/leanfran-go => ../..")
  IO.FS.writeFile (dir / "deps.edn") "{:deps {io.github.conao3/leanfran {:local/root \"..\"}}}"
  unless (← Doctor.inspect dir).runtimes.isEmpty do throw (IO.userError "checked a local dependency")

  let pin := cargo ++ "source = 'registry+https://example.org'\n"
  IO.FS.writeFile (dir / "Cargo.lock") (pin ++ pin.replace "9.9.9" "9.9.8")
  unless (← Doctor.inspect dir).runtimes.isEmpty do throw (IO.userError "chose an ambiguous pin")
  IO.FS.writeFile (dir / "Cargo.lock") (pin.replace "9.9.9" "9.9.9-rc1")
  if (← Doctor.inspect dir).ok then throw (IO.userError "missed a prerelease mismatch")

end LeanfranTest.Host
