import LeanDart
import Leanfran.Check
import Leanfran.Version

open Lean Leanfran
open Leanfran.Module (Job Language)

namespace LeanDart.Cli

def checkJob (job : Job LeanDart.Options) : Except String Unit := do
  if let some facade := job.data.facade? then
    unless validFacade facade do throw s!"invalid Dart facade name: {facade}"
  for t in job.typeModules do
    unless validBinding t.target do
      throw s!"invalid Dart library: {t.target}; expected package:<package>/<path>.dart or a relative URI"

def moduleGenerate : Language LeanDart.Options := {
  lang := "dart"
  summary := "Generate a Dart library for functions of a Lean module."
  shape := {path := false}
  target := "<URI>"
  jobOptions := #[
    {name := "--facade", metavar := "<Class>"
     description := "Name of the public class (default: last component of the module in PascalCase)."}]
  details := "<URI> is package:<package>/<path>.dart or a relative URI.\n\n" ++
    "A --batch job has module and output_file, and optionally roots, namespace, facade,\n" ++
    "type_modules ({\"namespace\", \"target\"}) and type_group (jobs that share types)."
  keys := #["facade"]
  read := fun _ fields => return {facade? := ← fields.string? "facade"}
  parse := fun parsed => pure {facade? := parsed.get? "--facade"}
  check := checkJob
  emit := fun _ => pure generate }

def policy : Check.Policy := {library := #[`LeanDartLib], models := #[`LeanDartModel], ok := #[``Except.ok]}

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := #[Module.command moduleGenerate, Check.command "dart" policy, Check.theoremsCommand "dart" policy] ++
    Leanfran.Embed.commands (LeanDart.Embed.backend generatorVersion) }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanDart.Cli
