import LeanDart.EmitDart
import LeanDart.Marshal
import LeanDart.RuntimeExterns
import Leanfran.Module
import Leanfran.Names

/-! The Dart library of a Lean module. -/

open Lean
open Leanfran.Module

namespace LeanDart

def generatorVersion : String := "1"

/-- A block that the block of a job reaches, and its Lean module. -/
structure UsedBlock extends BlockSource where
  module : Name
  deriving Inhabited

structure Options where
  facade? : Option String := none
  /-- The Lean block of the module, when a Dart library holds it. -/
  block? : Option BlockSource := none
  /-- The blocks that it reaches by its uses. Each comes after the blocks that it uses. -/
  uses : Array UsedBlock := #[]
  /-- The parameters of type `int` that stand for a `Nat`: `<library>#<function>:<index>`. -/
  narrow : Array String := #[]
  deriving Inhabited

/-- The type modules with the empty URI for the generated library itself, which a binding of a whole table also names. -/
private def bindings (job : Common) : Array (Name × String) :=
  let own := match job.output? with
    | some (.file path) => path.fileName
    | _ => none
  job.typeModules.map fun t =>
    let uri := if t.target.startsWith "./" then (t.target.drop 2).toString else t.target
    (t.ns, if some uri == own then "" else uri)

private def typeInfo (t : TypeDef) : Json :=
  Json.mkObj [("name", toJson t.ident), ("lean", toJson t.lean.toString), ("library", toJson t.uri)]

/-- A public function of a block, and what the random tests need to call its Lean definition. -/
private def publicInfo (ir : Emit.Output) (f : PublicFn) : Json :=
  let params := f.sig.params.filterMap fun | .value _ d => some d | .world => none
  Json.mkObj <| [("lean", toJson f.source.toString), ("name", toJson f.ident)] ++
    if f.sig.effectful then [] else
      [("spec", toJson (if ir.reached.contains f.target.name then specIdent f.ident else f.ident)), ("params", toJson params)]

/-- The types that the libraries of each `[[generate]]` table declare. A table has a `type_group` of its own. -/
initialize typeGroups : IO.Ref (Std.HashMap String SharedTypes) ← IO.mkRef {}

/-- The public class of a module without another name. -/
private def defaultFacade (module : Name) : String := Leanfran.capitalizeIdent (Leanfran.componentString module)

/-- The types that the libraries of the used blocks declare. They come from the modules, since a job of another batch
    can have generated the libraries. -/
private def usedTypes (uses : Array UsedBlock) : CoreM SharedTypes := do
  let mut shared : SharedTypes := {}
  for used in uses do
    let saved := shared
    let (types, functions) := declarations (← getEnv) used.module #[]
    let m ← withoutModifyingEnv <| (collectPublic used.module used.module (defaultFacade used.module) types functions #[]
      (saved.map fun _ (file, ident) => (file.toString, ident))).run'
    shared := shareTypes used.output m.state saved
  return shared

private def validFunction (s : String) : Bool :=
  let isStart := fun (c : Char) => 'a' ≤ c && c ≤ 'z' || 'A' ≤ c && c ≤ 'Z'
  s.toList.head?.any isStart && s.toList.all (fun c => isStart c || '0' ≤ c && c ≤ '9' || c == '_') &&
    !reservedWords.contains s

/-- The functions of the project in the externs `dart:<library>#<function>`. A library is a `package:` URI or a path from
    the root of the project, and `output` is the generated library. -/
private def hostFunctions (output : System.FilePath) (narrow : Array String) (bridges : Array Emit.Bridge) :
    Except String (Array Host) := do
  let mut uris : Array String := #[]
  let mut hosts := #[]
  for bridge in bridges do
    let [library, name] := bridge.host.splitOn "#"
      | throw s!"invalid Dart function: {bridge.host}; expected <library>#<function>"
    unless validBinding library && validFunction name && !(library.splitOn "/").any (fun p => p == "." || p == "..") do
      throw s!"invalid Dart function: {bridge.host}; expected <library>#<function>"
    let uri := if library.startsWith "package:" then library else relativeUri output library
    unless uris.contains uri do uris := uris.push uri
    let some i := uris.findIdx? (· == uri) | continue
    let narrow := narrow.filterMap fun entry =>
      if entry.startsWith (bridge.host ++ ":") then (entry.drop (bridge.host.length + 1)).toString.toNat? else none
    hosts := hosts.push {uri, alias := s!"$m{i}", name, narrow}
  return hosts

/-- The library with the public functions of `roots`, or with every definition and type of the module. A declaration
    without a public Dart type is reported as skipped. -/
def generate (job : Job Options) : CoreM Summary := do
  let env ← getEnv
  if let some root := job.roots.find? (!env.contains ·) then
    return .failure job.module Leanfran.Cli.Exit.content s!"unknown definition: {root}"
  let facade := job.data.facade?.getD (defaultFacade job.module)
  let advice := if job.data.block?.isSome then "rename the Lean block" else "choose one with 'as' or --facade"
  unless validFacade facade do
    return .failure job.module Leanfran.Cli.Exit.content s!"invalid Dart facade name: {facade}; {advice}"
  -- A sync generates the library of a block in a directory of its own, and then moves it to the project.
  let output := match job.data.block?, job.output? with
    | some block, _ => block.output
    | none, some output => output.path
    | none, none => ""
  let shared := (job.typeGroup?.bind ((← typeGroups.get)[·]?)).getD (← usedTypes job.data.uses)
  let uris := shared.map fun _ (file, ident) => (if file == output then "" else relativeUri output file, ident)
  let (types, functions) := declarations env job.module job.roots
  let m ← (collectPublic job.module (job.namespace?.getD job.module) facade types functions (bindings job.toCommon)
    uris).run'
  let advice := if job.data.block?.isSome then "rename the Lean block or the Lean type"
    else "choose the name of the facade with 'as' or --facade, or rename the Lean type"
  if let some message := nameConflict? facade advice m.state.types then
    return .failure job.module Leanfran.Cli.Exit.content message
  -- The environment has the compiled invariants now.
  let env ← getEnv
  let some errorText := IR.findEnvDecl env (leanTarget env ``IO.Error.toString)
    | return .failure job.module Leanfran.Cli.Exit.environment "no IR for IO.Error.toString"
  let targets := m.functions.map (·.target.name) ++ m.state.deciders.map (·.invariant.decider)
  let targets := if m.functions.any (·.sig.io) then targets.push errorText.name else targets
  let ir ← match Emit.generate env targets runtimeExterns (Leanfran.Csimp.replacements env "dart") with
    | .ok ir => pure ir
    | .error message => return .failure job.module Leanfran.Cli.Exit.content message
  let hosts ← match hostFunctions output job.data.narrow ir.bridges with
    | .ok hosts => pure hosts
    | .error message => return .failure job.module Leanfran.Cli.Exit.content message
  let mut replaced := #[]
  for bridge in ir.bridges do
    let spec ← (collectPublic job.module job.module facade #[] #[bridge.spec] #[] {}).run'
    let some f := spec.functions[0]?
      | return .failure job.module Leanfran.Cli.Exit.content
          s!"{bridge.host} cannot replace {bridge.spec}, which has no Dart types"
    replaced := replaced.push f
  let source ← match librarySource job.module facade m ir errorText
      (job.data.block?.toArray ++ job.data.uses.map (·.toBlockSource)) (hosts.zip replaced) with
    | .ok source => pure source
    | .error message => return .failure job.module Leanfran.Cli.Exit.content message
  let files ← job.toCommon.write (Emit.library generatorVersion job.module source)
  if let some group := job.typeGroup? then
    typeGroups.modify (·.insert group (shareTypes output m.state shared))
  return {
    module := job.module.toString, files, externs := ir.externs
    functions := ir.functions.map fun (n, name) => {lean := n.toString, name}
    skipped := m.skipped.map fun (name, reason) => {name := name.toString, reason}
    data := Json.mkObj [("facade", toJson facade), ("types", toJson (m.state.types.map typeInfo)),
      ("public", if job.data.block?.isSome then toJson (m.functions.map (publicInfo ir))
        else toJson (m.functions.map fun f => ({lean := f.source.toString, name := f.ident} : Function)))] }

end LeanDart
