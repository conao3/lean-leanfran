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

end LeanfranTest.Host
