import Leanfran.Embed
import Leanfran.Version

open Lean System Leanfran.Embed

namespace LeanElixir.Embed

def lakefile : String :=
  "name = \"leanfran-elixir-workspace\"\n" ++
  "defaultTargets = [\"LeanElixirEmbed\", \"LeanElixirCsimp\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanElixirEmbed\"\nglobs = [\"LeanElixirEmbed.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanElixirModels\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanElixirCsimp\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanElixirLib\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanElixirModel\"\n" ++
  "\n[[lean_lib]]\nname = \"Proofs\"\n"

private def setting (name : String) : IO (Option String) :=
  return (← IO.getEnv name).filter (!·.isEmpty)

private def parents (dir : FilePath) : List FilePath := Id.run do
  let mut found := #[dir]
  let mut last := dir
  for _ in [0:dir.components.length] do
    let some parent := last.parent | break
    if parent == last then break
    found := found.push parent
    last := parent
  return found.toList

/-- The directories that can have the compiled package. `mix` reads the same variables, relative to the project. -/
def candidates (ctx : Context) : IO (Array FilePath) := do
  let env? ← setting "MIX_ENV"
  let envs : Array String := env?.toArray ++ #["dev", "test", "prod"].filter (some · != env?)
  let package (build : FilePath) : FilePath := build / "lib" / "leanfran" / "ebin"
  let mut found := #[]
  if let some path ← setting "LEANFRAN_ELIXIR_EBIN" then found := found.push ((← IO.currentDir) / path)
  if let .ok path := ctx.settings.config.getObjValAs? String "ebin" then
    unless path.isEmpty do found := found.push (ctx.root / path)
  if let some path ← setting "MIX_BUILD_PATH" then found := found.push (package (ctx.root / path))
  if let some path ← setting "MIX_BUILD_ROOT" then
    found := found ++ envs.map fun (env : String) => package (ctx.root / path / env)
  for dir in parents ctx.root do
    found := found ++ envs.map fun (env : String) => package (dir / "_build" / env)
  return found

/-- The `{vsn, "X.Y.Z"}` of an application resource file. -/
def appVersion? (text : String) : Option String :=
  match text.splitOn "{vsn," with
  | _ :: rest :: _ =>
    match rest.trimAsciiStart.toString.splitOn "\"" with
    | "" :: version :: _ :: _ => some version
    | _ => none
  | _ => none

/-- Starts the compiled package of this release. `mix` would run the code of the project. -/
def launch : Host.Launch := fun ctx => do
  let mut others := #[]
  for ebin in ← candidates ctx do
    let .ok text ← (IO.FS.readFile (ebin / "leanfran.app")).toBaseIO | continue
    let some version := appVersion? text | continue
    if version == Leanfran.version then
      -- `+fnu` stops the warning of Elixir about a locale without UTF-8.
      return .ok ("elixir", #["--erl", "+fnu", "-pa", ebin.toString, "-e",
        ":code.del_path(~c\".\"); Leanfran.CLI.main(System.argv())", "--"])
    unless others.contains version do others := others.push version
  unless others.isEmpty do
    return .error (Host.mismatch "leanfran" Leanfran.version s!"\{:leanfran, \"{Leanfran.version}\"}"
      (some (", ".intercalate others.toList)))
  return .error (.environment (s!"no compiled package leanfran for {ctx.root}; run 'mix deps.get' and " ++
    "'mix deps.compile leanfran', or set LEANFRAN_ELIXIR_EBIN or [embed.elixir] ebin to its ebin directory"))

def backend (generatorVersion : String) : Backend := {
  lang := "elixir", generatorVersion, State := Unit
  projectFile? := some "mix.exs"
  scan := Host.scan launch Leanfran.version generatorVersion
  translate := Host.translate launch Leanfran.version generatorVersion
  lakefile
  supportFiles := #[{path := "LeanElixirLib/Elixir.lean", text := include_str "../lib/leanfran/lean/LeanElixirLib/Elixir.lean"}]
  csimp := "LeanElixirCsimp"
  ownedDirs := #["LeanElixirEmbed"], verificationDir := "."
  columnUnit := .codePoint
  generate := fun ctx _ _ blocks => Batch.run #[] ctx blocks
  extraOutputs := fun _ _ _ _ => pure (.ok #[])}

end LeanElixir.Embed
