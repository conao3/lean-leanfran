import Leanfran.Embed
import Leanfran.Version

open Lean System Leanfran.Embed

namespace LeanJava.Embed

def lakefile : String :=
  "name = \"leanfran-java-workspace\"\n" ++
  "defaultTargets = [\"LeanJavaEmbed\", \"LeanJavaCsimp\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanJavaEmbed\"\nglobs = [\"LeanJavaEmbed.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanJavaModels\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanJavaCsimp\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanJavaLib\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanJavaModel\"\n" ++
  "\n[[lean_lib]]\nname = \"Proofs\"\n"

private def classpath (ctx : Context) : IO (Option String) := do
  if let some cp ← IO.getEnv "LEANFRAN_JAVA_CLASSPATH" then
    unless cp.isEmpty do return some cp
  if let .ok cp := ctx.settings.config.getObjValAs? String "classpath" then
    unless cp.isEmpty do
      return some <| ":".intercalate <| (cp.splitOn ":").map fun path =>
        if (FilePath.mk path).isAbsolute then path else (ctx.root / path).toString
  let some home ← IO.getEnv "HOME" | return none
  let version := Leanfran.version
  let jar := FilePath.mk home / ".m2/repository/io/github/conao3/leanfran-java" /
    version / s!"leanfran-java-{version}.jar"
  return if ← jar.pathExists then some jar.toString else none

def launch : Host.Launch := fun ctx => do
  let setup := "set LEANFRAN_JAVA_CLASSPATH or [embed.java] classpath to the leanfran-java JAR, or run 'mvn install' in langs/Java"
  let some cp ← classpath ctx | return .error (.environment setup)
  -- Without its performance file, a JVM that starts with others prints no warning on the standard output.
  -- The first compiler tier is enough for a process this short. Its frames are larger, and javac recurses once for each
  -- operator of an expression.
  let args := #["-XX:-UsePerfData", "-XX:TieredStopAtLevel=1", "-Xss2m", "-cp", cp,
    "io.github.conao3.leanfran.cli.Main"]
  match ← (IO.Process.output {cmd := "java", args := args.push "--version", cwd := some ctx.root}).toBaseIO with
  | .error e => return .error (.environment s!"could not run java ({e}); put JDK 21 or later on PATH")
  | .ok result =>
    unless result.exitCode == 0 do
      return .error (.environment s!"could not load leanfran-java; {setup}" result.stderr)
    let found := result.stdout.trimAscii.toString
    unless found == Leanfran.version do
      return .error (Host.mismatch "leanfran-java" Leanfran.version "mvn install" (some found))
    return .ok ("java", args)

def backend (generatorVersion : String) : Backend := {
  lang := "java", generatorVersion, State := Unit
  projectFile? := some "pom.xml"
  scan := Host.scan launch Leanfran.version generatorVersion
  translate := Host.translate launch Leanfran.version generatorVersion
  lakefile
  supportFiles := #[{path := "LeanJavaLib/Java.lean", text := include_str "../lean/LeanJavaLib/Java.lean"}]
  csimp := "LeanJavaCsimp"
  ownedDirs := #["LeanJavaEmbed"], verificationDir := "."
  columnUnit := .codePoint
  generate := fun ctx _ _ blocks => Batch.run #[] ctx blocks
  extraOutputs := fun _ _ _ _ => pure (.ok #[])}

end LeanJava.Embed
