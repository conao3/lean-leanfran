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

private def doctorBackend : Generate.Backend :=
  Generate.fileBackend (α := Unit) {
    lang := "example", summary := "Example"
    read := fun _ _ => pure (), parse := fun _ => pure ()
    emit := fun _ => throw (IO.userError "unexpected generation") } ".txt"

private def doctorChecks : IO Unit := IO.FS.withTempDir fun dir => do
  let checkTool := fun (name line : String) (expected : Bool) => do
    let path := dir / name
    IO.FS.writeFile path s!"#!/bin/sh\n[ \"$*\" = --version ] || exit 1\necho '{line}'\n"
    discard <| IO.Process.run {cmd := "chmod", args := #["+x", path.toString]}
    unless (← Doctor.probeTool name path.toString).ok == expected do
      throw (IO.userError s!"unexpected {name} result for {line}")
  for (v, expected) in [(Lean.versionString, true), (Lean.versionString ++ "0", false)] do
    checkTool "lean" s!"Lean (version {v}, release)" expected
    checkTool "lake" s!"Lake version 5.0.0 (Lean version {v})" expected
  let file := dir / "leanfran.toml"
  let config := "[[generate]]\nlang = 'example'\nlake-dir = '.'\noutput-dir = 'out'\n"
  IO.FS.writeFile file (config ++ "modules = ['Model']\n")
  let some p ← Doctor.project #[doctorBackend] dir | throw (IO.userError "missing project")
  unless p.embed.isEmpty && p.generate == #["example"] && p.text.contains "generate: [example]" &&
      (toJson p |>.getObjVal? "generate").toOption == some (toJson p.generate) do
    throw (IO.userError p.text)
  IO.FS.writeFile file (config ++ "modules = []\n")
  let some invalid ← Doctor.project #[doctorBackend] dir | throw (IO.userError "missing project")
  unless (invalid.error?.getD "").contains "'modules' is empty" do throw (IO.userError invalid.text)
  IO.FS.writeFile (dir / "lean-toolchain") "leanprover/lean4:v0.0.0"
  if (← Workspace.checkToolchain dir).isOk then throw (IO.userError "accepted another toolchain")
  let cargo := "[[package]]\nname = 'leanfran'\nversion = '0.0.1'\n"
  IO.FS.writeFile (dir / "Cargo.lock") (cargo ++ "source = 'registry+https://example.org'\n")
  IO.FS.writeFile (dir / "deps.edn") "{:deps {io.github.conao3/leanfran {:mvn/version \"0.0.2\"}}}"
  let pins ← Runtime.inspect dir
  unless pins.map (fun pin => pin.version) == #["0.0.1", "0.0.2"] && pins.all (fun pin => pin.error?.isSome) do
    throw (IO.userError (toJson pins).compress)
  IO.FS.writeFile (dir / "Cargo.lock") cargo
  IO.FS.writeFile (dir / "deps.edn") "{:deps {io.github.conao3/leanfran {:local/root \"..\"}}}"
  IO.FS.writeFile (dir / "go.mod") "require github.com/conao3/leanfran-go v0.0.1\nreplace github.com/conao3/leanfran-go => .."
  unless (← Runtime.inspect dir).isEmpty do throw (IO.userError "local dependencies are unpinned")
  IO.FS.writeFile (dir / "go.mod") s!"require (\n  github.com/conao3/leanfran-go v{Leanfran.version}\n)\n"
  IO.FS.writeFile (dir / "uv.lock") (cargo ++ "source = { registry = 'https://example.org' }\n")
  IO.FS.writeFile (dir / "package-lock.json")
    r#"{"packages":{"node_modules/leanfran":{"version":"0.0.3"}}}"#
  let more ← Runtime.inspect dir
  unless more.map (fun pin => pin.version) == #["0.0.1", "0.0.3", Leanfran.version] &&
      more.back?.any (fun pin => pin.error?.isNone) do throw (IO.userError (toJson more).compress)

#guard_msgs in
#eval doctorChecks

end LeanfranTest.Host
