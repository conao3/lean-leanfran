import LeanKotlin.ModelTests
import Leanfran.Embed
import Leanfran.Version

/-! The Lean blocks of a Kotlin project. The scan and the translation run in the leanfran-kotlin JAR. -/

open Lean System Leanfran.Embed

namespace LeanKotlin.Embed

def lakefile : String :=
  "name = \"leanfran-kotlin-workspace\"\n" ++
  "defaultTargets = [\"LeanKotlinEmbed\", \"LeanKotlinCsimp\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanKotlinEmbed\"\nglobs = [\"LeanKotlinEmbed.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanKotlinModels\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanKotlinCsimp\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanKotlinLib\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanKotlinModel\"\n" ++
  "\n[[lean_lib]]\nname = \"Proofs\"\n"

/-- The JAR of leanfran-kotlin and the JAR of leanfran-java, which it needs. -/
private def classpath (ctx : Context) : IO (Option String) := do
  if let some cp ← IO.getEnv "LEANFRAN_KOTLIN_CLASSPATH" then
    unless cp.isEmpty do return some cp
  if let .ok cp := ctx.settings.config.getObjValAs? String "classpath" then
    unless cp.isEmpty do
      return some <| ":".intercalate <| (cp.splitOn ":").map fun path =>
        if (FilePath.mk path).isAbsolute then path else (ctx.root / path).toString
  let some home ← IO.getEnv "HOME" | return none
  let version := Leanfran.version
  let jars := ["leanfran-kotlin", "leanfran-java"].map fun (name : String) =>
    FilePath.mk home / ".m2/repository/io/github/conao3" / name / version / s!"{name}-{version}.jar"
  for jar in jars do
    unless ← jar.pathExists do return none
  return some (":".intercalate (jars.map fun jar => jar.toString))

private def install : String := s!"mvn dependency:get -Dartifact=io.github.conao3:leanfran-kotlin:{Leanfran.version}"

/-- Neither Maven nor Gradle runs: java needs the two JARs only. -/
def launch : Host.Launch := fun ctx => do
  let setup := "set LEANFRAN_KOTLIN_CLASSPATH or [embed.kotlin] classpath to the leanfran-kotlin and leanfran-java JARs, " ++
    s!"or run '{install}'"
  let some cp ← classpath ctx
    | return .error (.environment s!"no leanfran-kotlin and leanfran-java {Leanfran.version} in ~/.m2/repository; {setup}")
  -- Without its performance file, a JVM that starts with others prints no warning on the standard output.
  -- The first compiler tier is enough for a process this short.
  let args := #["-XX:-UsePerfData", "-XX:TieredStopAtLevel=1", "-cp", cp, "io.github.conao3.leanfran.kotlin.cli.Main"]
  match ← (IO.Process.output {cmd := "java", args := args.push "--version", cwd := some ctx.root}).toBaseIO with
  | .error e => return .error (.environment s!"could not run java ({e}); put JDK 21 or later on PATH")
  | .ok result =>
    unless result.exitCode == 0 do
      return .error (.environment s!"could not load leanfran-kotlin; {setup}" result.stderr)
    let found := result.stdout.trimAscii.toString
    unless found == Leanfran.version do
      return .error (Host.mismatch "leanfran-kotlin" Leanfran.version install (some found))
    return .ok ("java", args)

def backend (generatorVersion : String) : Backend := {
  lang := "kotlin", generatorVersion, State := Unit
  projectFile? := some "build.gradle.kts"
  scan := Host.scan launch Leanfran.version generatorVersion
  translate := Host.translate launch Leanfran.version generatorVersion
  lakefile
  supportFiles := #[{path := "LeanKotlinLib/Kotlin.lean", text := include_str "../lean/LeanKotlinLib/Kotlin.lean"}]
  csimp := "LeanKotlinCsimp"
  ownedDirs := #["LeanKotlinEmbed"], verificationDir := "."
  columnUnit := .codePoint
  generate := fun ctx _ _ blocks => Batch.run #[] ctx blocks
  extraOutputs := fun _ _ scan summaries =>
    return (ModelTests.files generatorVersion scan summaries).mapError fun e => .environment s!"unexpected scan or summary: {e}"}

end LeanKotlin.Embed
