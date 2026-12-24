import LeanZig.Generate
import LeanZig.Embed
import Leanfran.Check
import Leanfran.Module
import Leanfran.Version

open Lean Leanfran

namespace LeanZig.Cli

export LeanZig (generatorVersion outputName validModule)

def moduleGenerate : Module.Language LeanZig.Options := {
  lang := "zig"
  summary := "Generate a Zig module with typed public functions and the functions of the Lean IR."
  shape := {path := false, outputDir := true}
  jobOptions := #[
    {name := "--as", metavar := "<name>"
     description := "Name of the file in --output-dir, without its extension."},
    {name := "--hidden-roots", arity := .many, metavar := "<Name>"
     description := "More definitions to generate."}]
  keys := #["as", "hidden_roots", "key", "block", "block_hash", "block_source", "uses", "source_file", "host_rel", "output_rel", "ident"]
  read := fun _ fields => do
    let hidden ← (← fields.strings "hidden_roots").mapM (Module.optionName "hidden_roots")
    let block? ← (← fields.string? "block").mapM fun name => do
      let host? ← match ← fields.string? "host_rel", ← fields.string? "ident" with
        | some file, some name => pure (some (file, name))
        | none, none => pure none
        | _, _ => throw "'host_rel' and 'ident' must be supplied together"
      return {name, host?, hash := ← fields.string "block_hash", sourceFile := ← fields.string "source_file"
              source := (← fields.string? "block_source").getD "", uses := ← fields.strings "uses"
              outputRel? := ← fields.string? "output_rel"}
    return {alias? := ← fields.string? "as", hidden, key? := ← fields.string? "key", block?}
  parse := fun args => do
    let hidden ← (args.many "--hidden-roots").mapM (Module.optionName "--hidden-roots")
    return {alias? := args.get? "--as", hidden}
  check := fun job => do
    let name := job.data.alias?.getD (outputName job.module)
    if job.data.alias?.isSome || job.output? matches some (.dir _) then
      unless validModule name do throw s!"invalid Zig module name: {name}"
    for t in job.typeModules do
      unless validImport t.target do throw s!"invalid Zig import: {t.target}"
    for key in job.data.key?.toArray ++ (job.data.block?.map (·.hash)).toArray do
      unless key.toList.all (·.isAlphanum) do throw s!"invalid key: {key}"
  emit := fun _ => return LeanZig.generate (← IO.mkRef {}) }

def policy : Check.Policy := {
  library := #[`LeanZigLib], models := #[`LeanZigModel], ok := #[``Except.ok]
  replaces := fun spec => return (← scalarSignature? spec).any (·.params.any (·.isSome)) }

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := #[Module.command moduleGenerate,
    Check.command "zig" policy, Check.theoremsCommand "zig" policy] ++
    Leanfran.Embed.commands (LeanZig.Embed.backend generatorVersion) }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanZig.Cli
