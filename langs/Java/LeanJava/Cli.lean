import LeanJava
import Leanfran.Check
import Leanfran.Version

open Lean Leanfran
open Leanfran.Module (Job Language)

namespace LeanJava.Cli

def generatorVersion : String := "1"

def checkJob (job : Job String) : Except String Unit := do
  let some pkg := job.path? | throw "--java-package is required"
  unless validPackage pkg do throw s!"invalid Java package name: {pkg}"
  if !job.data.isEmpty && !validIdentifier job.data then throw s!"invalid Java facade name: {job.data}"
  for t in job.typeModules do
    unless validPackage t.target do throw s!"invalid Java package name: {t.target}"

def moduleGenerate : Language String := {
  lang := "java"
  summary := "Generate a Java 21 package for functions of a Lean module."
  shape := {outputDir := true, outputFile := false}
  target := "<package>"
  pathOption? := some {
    name := "--java-package", metavar := "<package>"
    description := "Fully qualified Java package (required)." }
  jobOptions := #[
    {name := "--facade", metavar := "<Class>"
     description := "Name of the public facade (default: last component of the module in PascalCase)."}]
  details := "--output-dir receives one .java file per public type, the facade and package-private IR classes.\n\n" ++
    "A --batch job has module, output_dir and path (the Java package), and optionally roots, namespace,\n" ++
    "facade, type_modules ({\"namespace\", \"target\"}) and type_group (jobs that share types)."
  keys := #["facade"]
  read := fun _ fields => return (← fields.string? "facade").getD ""
  parse := fun parsed => pure (parsed.getD "--facade" "")
  check := checkJob
  emit := fun _ => return generate (← IO.mkRef {}) generatorVersion }

def policy : Check.Policy := {library := #[], models := #[], replaces := fun _ => pure false}

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := #[Module.command moduleGenerate, Check.command "java" policy, Check.theoremsCommand "java" policy] }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanJava.Cli
