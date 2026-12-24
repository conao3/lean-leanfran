import LeanCSharp
import LeanCSharp.Embed
import Leanfran.Check
import Leanfran.Generate.Backend
import Leanfran.Version

open Lean Leanfran

namespace LeanCSharp.Cli

private partial def readType (json : Json) : Except String HostType := do
  let item? ← match json.getObjVal? "item" with
    | .ok item => some <$> readType item
    | .error _ => pure none
  return {type := ← json.getObjValAs? String "type", item?}

private def readHost (json : Json) : Except String HostSignature := do
  return {parameters := ← (← json.getObjValAs? (Array Json) "parameters").mapM readType
          result := ← readType (← json.getObjVal? "result")}

def moduleGenerate : Module.Language LeanCSharp.Options := {
  lang := "csharp"
  summary := "Generate a C# class with typed public functions and JSON codecs."
  shape := {outputDir := true}
  pathOption? := some {name := "--csharp-namespace", metavar := "<Namespace>"
                       description := "C# namespace of the class (default: the global namespace)."}
  jobOptions := #[
    {name := "--as", metavar := "<Class>"
     description := "Name of the class and its file (default: last component of the module in PascalCase)."},
    {name := "--hidden-roots", arity := .many, metavar := "<Name>"
     description := "Additional IR roots without public functions."}]
  keys := #["as", "hidden_roots", "block", "block_hash", "block_output", "specs", "hosts", "context"]
  read := fun _ fields => do
    let hidden ← (← fields.strings "hidden_roots").mapM (Module.optionName "hidden_roots")
    let embed? ← match ← fields.string? "block" with
      | none => pure none
      | some block =>
        let specs ← ((← fields.object? "specs").map (·.entries)).getD #[] |>.mapM fun (name, method) =>
          return (← Module.optionName "specs" name, ← method.getStr?)
        pure (some {block, hash := ← fields.string "block_hash", output := ← fields.string "block_output", specs})
    let hosts ← ((← fields.object? "hosts").map (·.entries)).getD #[] |>.mapM fun (name, host) =>
      return (name, ← readHost host)
    let context : Context ← match ← fields.object? "context" with
      | none => pure {}
      | some c => pure {checked? := ← c.bool? "checked", defined := ← c.strings "defined", undefined := ← c.strings "undefined"}
    return {alias? := ← fields.string? "as", hidden, embed?, hosts, context}
  parse := fun args => do
    let hidden ← (args.many "--hidden-roots").mapM (Module.optionName "--hidden-roots")
    return {alias? := args.get? "--as", hidden}
  check := fun job => do
    discard <| className job.path? (job.data.alias?.getD (outputName job.module))
    for t in job.typeModules do
      unless validBinding t.target do throw s!"invalid C# binding: {t.target}"
  emit := fun _ => return LeanCSharp.generate (← IO.mkRef {}) }

/-- `translate` decides whether generated code can call the method. A bridge has no code for the checks of a proof. -/
def policy : Check.Policy := {
  library := #[`LeanCSharpLib], models := #[`LeanCSharpModel], ok := #[``Except.ok]
  replaces := fun spec => do
    let env ← getEnv
    let some idx := env.getModuleIdxFor? spec | return false
    let mod := env.header.moduleNames[idx.toNat]!
    let api ← (collectPublic mod mod #[] #[spec] "App.Block").run'
    let some f := api.functions[0]? | return false
    return !f.sig.effectful && !f.sig.params.isEmpty && f.target.params.all liveParam && api.state.proofBodies.isEmpty }

/-- The class of a module of a table. -/
private def target (e : Leanfran.Generate.Entry) (m : Leanfran.Generate.Module) : String :=
  s!"{e.path}.{m.output}"

def generateBackend : Leanfran.Generate.Backend := {
  lang := "csharp"
  pathPolicy := .required
  bindPolicy := .allowed
  allowTagKey := false
  caseInsensitiveOutput := true
  constant? := some { kind := "C# class", name := target }
  validateEntry := fun e => do
    unless validNamespace e.path do Leanfran.Config.failAt e.ref s!"invalid C# namespace: {e.path}"
    e.checkNames validIdentifier (s!"invalid C# class name: {·}")
    e.checkBindings validBinding (s!"invalid C# binding: {·}")
  defaultOutput := outputName
  validateOutput := fun m => unless validIdentifier m.output do throw s!"invalid C# class name: {m.output}"
  outputOf := fun e m => .file (e.outDir / s!"{m.output}.g.cs")
  jobPath? := fun e _ => some e.path
  jobFields := fun _ _ m => [("as", toJson m.output)] }

def program : Leanfran.Cli.Program := {
  name := moduleGenerate.place
  synopsis := #[s!"{moduleGenerate.place} <command> [options]", s!"{moduleGenerate.place} --version",
    s!"{moduleGenerate.place} --generator-version"]
  commands := #[Module.command moduleGenerate,
    Check.command "csharp" policy, Check.theoremsCommand "csharp" policy] ++
    Leanfran.Embed.commands (LeanCSharp.Embed.backend generatorVersion) }

unsafe def main (args : List String) : IO UInt32 := do
  enableInitializersExecution
  match args with
  | ["--version"] => IO.println Leanfran.versionLine; return 0
  | ["--generator-version"] => IO.println generatorVersion; return 0
  | _ => Leanfran.Cli.dispatch program args

end LeanCSharp.Cli
