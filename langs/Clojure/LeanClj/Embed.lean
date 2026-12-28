import Leanfran.Embed
import Leanfran.Version

open Lean System Leanfran.Embed

namespace LeanClj.Embed

def cljSource : String := include_str "../resources/leanfran/lean/Clj.lean"

def modelSource : String := include_str "../resources/leanfran/lean/Clj/Model.lean"

def attrSource : String := include_str "../resources/leanfran/lean/Clj/Attr.lean"

def lakefile : String :=
  "name = \"leanfran-clojure-workspace\"\n" ++
  "defaultTargets = [\"LeanCljEmbed\", \"LeanCljCsimp\"]\n" ++
  "\n[[lean_lib]]\nname = \"Clj\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanCljEmbed\"\nglobs = [\"LeanCljEmbed.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanCljCsimp\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanCljModel\"\nglobs = [\"LeanCljModel.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"Proofs\"\nglobs = [\"Proofs.+\"]\n"

def library : String := "io.github.conao3/leanfran"

def ready (ctx : Context) : IO (Except Failure Unit) := do
  unless ← (ctx.root / "deps.edn").pathExists do
    return .error (.content s!"no deps.edn in {ctx.root}")
  for path in (ctx.settings.config.getObjValAs? (Array String) "paths").toOption.getD #["src"] do
    unless ← (ctx.root / path).isDir do
      return .error (.content s!"{Leanfran.Config.fileName} [embed.clojure] paths: expected a directory: {path}")
  return .ok ()

/-- The release of the library in the entry `entry` of a class path: `some none` for a release without `leanfran.cli`. -/
def release? (root entry : FilePath) : IO (Option (Option String)) := do
  let parts := entry.components
  let dir := ["io", "github", "conao3", "leanfran"]
  let jar := parts.reverse.drop 1
  if entry.extension == some "jar" && ((jar.drop 1).take dir.length).reverse == dir then return jar.head?.map some
  let src := (if entry.isAbsolute then entry else root / entry) / "leanfran"
  unless (← (src / "core.clj").pathExists) || (← (src / "core.cljc").pathExists) do return none
  let .ok text ← (IO.FS.readFile (src / "cli.clj")).toBaseIO | return some none
  let lines := (text.splitOn "\n").map (·.trimAscii.toString)
  let after := (lines.dropWhile (· != "(def version")).drop 2
  return some (after.head?.bind fun line => (line.dropPrefix? "\"").bind (·.toString.dropSuffix? "\")") |>.map (·.toString))

def launch : Host.Launch := fun ctx => do
  let version := Leanfran.version
  let dependency := s!"{library} \{:mvn/version \"{version}\"}"
  match ← (IO.Process.output {cmd := "clojure", args := #["-Spath"], cwd := some ctx.root}).toBaseIO with
  | .error error => return .error (.environment s!"could not run clojure: {error}")
  | .ok out =>
    unless out.exitCode == 0 do
      return .error (.environment s!"clojure -Spath exited with {out.exitCode}" out.stderr)
    let found ← (out.stdout.trimAscii.toString.splitOn ":").findSomeM? fun (entry : String) => release? ctx.root entry
    match found with
    | none => return .error (.environment
        s!"cannot find the Clojure library {library}; add `{dependency}` to the :deps of {ctx.root / "deps.edn"}")
    | some found =>
      unless found == some version do return .error (Host.mismatch library version dependency found)
      -- Without its performance file, a JVM that starts with others prints no warning on the standard output.
      return .ok ("clojure", #["-J-XX:TieredStopAtLevel=1", "-J-XX:-UsePerfData", "-M", "-m", "leanfran.cli"])

/-- The generated text with the hash of its block on the second line. -/
def withHash (hash text : String) : String :=
  match text.splitOn "\n" with
  | header :: rest => "\n".intercalate (header :: s!";; leanfran: block {hash}" :: rest)
  | [] => text

def generate (ctx : Context) (_ : Unit) (scan : Scan) (blocks : Array Block) :
    IO (Except Failure (Array Generated)) := do
  match ← Batch.run #["--forms-only"] ctx blocks with
  | .error failure => return .error failure
  | .ok generated =>
    for g in generated do
      let some block := scan.blocks.find? (·.name == g.block) | continue
      for file in g.files do
        let path := g.stage / file
        IO.FS.writeFile path (withHash block.hash (← IO.FS.readFile path))
    return .ok generated

def backend (generatorVersion : String) : Backend := {
  lang := "clojure", generatorVersion, State := Unit
  projectFile? := some "deps.edn", ready
  scan := Host.scan launch Leanfran.version generatorVersion
  translate := Host.translate launch Leanfran.version generatorVersion
  lakefile, supportFiles := #[{path := "Clj.lean", text := cljSource}, {path := "Clj/Model.lean", text := modelSource},
    {path := "Clj/Attr.lean", text := attrSource}]
  csimp := "LeanCljCsimp"
  ownedDirs := #["LeanCljEmbed"], verificationDir := "."
  columnUnit := .utf16
  generate
  extraOutputs := fun _ _ _ _ => pure (.ok #[])}

end LeanClj.Embed
