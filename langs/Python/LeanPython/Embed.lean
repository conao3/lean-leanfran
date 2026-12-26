import Leanfran.Embed

open Lean System Leanfran.Embed

namespace LeanPython.Embed

def pyLibSource : String := include_str "../src/leanfran/lean/LeanPythonLib/Py.lean"

def lakefile : String :=
  "name = \"leanfran-python-workspace\"\n" ++
  "defaultTargets = [\"LeanPythonEmbed\", \"LeanPythonModels\", \"LeanPythonCsimp\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanPythonEmbed\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanPythonModels\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanPythonCsimp\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanPythonLib\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanPythonModel\"\n" ++
  "\n[[lean_lib]]\nname = \"Proofs\"\nglobs = [\"Proofs.+\"]\n"

def python : String := "python3"

def probeScript : String :=
  "import importlib.metadata\ntry:\n    print(importlib.metadata.version('leanfran'), flush=True)\n" ++
  "except importlib.metadata.PackageNotFoundError:\n    pass\nimport leanfran.cli\n"

def launch (version : String) : Host.Launch := fun ctx => do
  let install := s!"run leanfran in the environment of the project, for example `uv run leanfran --lang python sync`"
  let probe : IO.Process.SpawnArgs := {
    cmd := python, args := #["-c", probeScript], cwd := some ctx.root
    env := #[("PYTHONDONTWRITEBYTECODE", some "1")]}
  match ← (IO.Process.output probe).toBaseIO with
  | .error _ => return .error (.environment s!"`{python}` is not on PATH; {install}")
  | .ok out =>
    let found := out.stdout.trimAscii.toString
    unless found.isEmpty || found == version do
      return .error (Host.mismatch "the Python package leanfran" version s!"uv add leanfran=={version}" found)
    unless out.exitCode == 0 do
      return .error (.environment s!"{python} cannot import the Python package `leanfran`; {install}")
    return .ok (python, #["-m", "leanfran.cli"])

private def isHash (j : Json) : Bool :=
  match j.getStr? with
  | .ok text => text.length == 64 && text.all fun c => c.isDigit || ('a' ≤ c && c ≤ 'f')
  | .error _ => false

def recognizes (path text : String) : Bool :=
  (path.endsWith "/_lean/blocks.json" || path == "_lean/blocks.json") && match Json.parse text with
    | .ok (.obj fields) => fields.toList.all fun (key, value) => key.contains ':' && isHash value
    | _ => false

def backend (version generatorVersion : String) : Backend := {
  lang := "python", generatorVersion, State := Unit
  projectFile? := some "pyproject.toml"
  scan := Host.scan (launch version) version generatorVersion
  translate := Host.translate (launch version) version generatorVersion
  lakefile
  supportFiles := #[{path := "LeanPythonLib.lean", text := "import LeanPythonLib.Py\n"},
    {path := "LeanPythonLib/Py.lean", text := pyLibSource}]
  csimp := "LeanPythonCsimp"
  ownedDirs := #["LeanPythonEmbed", "LeanPythonModels"], verificationDir := "."
  columnUnit := .codePoint, recognizes
  -- The scanner owns the package marker, shared by all blocks in the directory.
  generate := fun ctx _ _ blocks => do
    return (← Batch.run #[] ctx blocks).map fun outputs =>
      outputs.map fun g => {g with files := g.files.filter (· != "py.typed")}
  extraOutputs := fun _ _ _ _ => pure (.ok #[])}

end LeanPython.Embed
