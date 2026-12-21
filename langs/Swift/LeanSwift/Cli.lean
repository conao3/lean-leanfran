import LeanSwift
import LeanSwift.Embed
import Leanfran.Check
import Leanfran.Version

open Lean Leanfran

namespace LeanSwift.Cli

def moduleGenerate : Module.Language LeanSwift.Options := {
  lang := "swift"
  summary := "Generate a Swift 6 namespace with typed public functions and JSON codecs."
  shape := {outputDir := true}
  pathOption? := some {name := "--swift-module", metavar := "<Module>"
                       description := "Swift target module name."}
  jobOptions := #[
    {name := "--as", metavar := "<Output>"
     description := "Override the file stem and Swift namespace."},
    {name := "--hidden-roots", arity := .many, metavar := "<Name>"
     description := "Additional IR roots without public wrappers."}]
  keys := #["as", "hidden_roots", "block", "block_hash", "source_file"]
  read := fun _ fields => do
    let hidden ← (← fields.strings "hidden_roots").mapM (Module.optionName "hidden_roots")
    let embed? ← match ← fields.string? "block" with
      | none => pure none
      | some b => pure (some (b, ← fields.string "block_hash", ← fields.string "source_file"))
    return {alias? := ← fields.string? "as", hidden, embed?}
  parse := fun args => do
    let hidden ← (args.many "--hidden-roots").mapM (Module.optionName "--hidden-roots")
    return {alias? := args.get? "--as", hidden}
  check := fun job => do
    if let some name := job.path? then
      unless validIdentifier name do throw s!"invalid Swift module: {name}"
    if let some ns := job.namespace? then
      if ns.isAnonymous || ns.components.any (fun n =>
          let s := componentString n
          s.isEmpty || !(s.front.isAlpha || s.front == '_') ||
            !s.toList.all (fun c => c.isAlphanum || c == '_' || c == '\'')) then
        throw s!"invalid Lean namespace: {ns}"
    let stem := job.data.alias?.getD (outputName job.module)
    unless validIdentifier stem do throw s!"invalid Swift namespace: {stem}"
    for t in job.typeModules do
      unless validBinding t.target do throw s!"invalid Swift binding: {t.target}"
  emit := fun _ => return LeanSwift.generate (← IO.mkRef {}) }

def policy : Check.Policy := {
  library := #[`LeanSwiftLib], models := #[`LeanSwiftModel], ok := #[``Except.ok]
  replaces := fun spec => do
    let env ← getEnv
    let some idx := env.getModuleIdxFor? spec | return false
    let mod := env.header.moduleNames[idx.toNat]!
    let api ← (collectPublic mod mod #[] #[spec] "App.Block").run'
    return api.functions.size == 1 && api.functions.all (!·.sig.effectful) && api.state.proofBodies.isEmpty }

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := #[Module.command moduleGenerate,
    Check.command "swift" policy, Check.theoremsCommand "swift" policy] ++
    Leanfran.Embed.commands (LeanSwift.Embed.backend generatorVersion) }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanSwift.Cli
