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

structure Options where
  facade? : Option String := none
  deriving Inhabited

/-- The components of a path without `.` and the empty ones. -/
private def parts (path : System.FilePath) : List String :=
  path.components.filter fun p => !p.isEmpty && p != "."

/-- The relative URI of the library `target` in the library `source`. -/
def relativeUri (source target : System.FilePath) : String := Id.run do
  let mut directory := (parts source).dropLast
  let mut path := parts target
  while !directory.isEmpty && path.length > 1 && directory.head? == path.head? do
    directory := directory.tail
    path := path.tail
  return "/".intercalate (directory.map (fun _ => "..") ++ path.map System.Uri.escapeUri)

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

/-- The types that the libraries of each `[[generate]]` table declare. A table has a `type_group` of its own. -/
initialize typeGroups : IO.Ref (Std.HashMap String SharedTypes) ← IO.mkRef {}

/-- The library with the public functions of `roots`, or with every definition and type of the module. A declaration
    without a public Dart type is reported as skipped. -/
def generate (job : Job Options) : CoreM Summary := do
  let env ← getEnv
  if let some root := job.roots.find? (!env.contains ·) then
    return .failure job.module Leanfran.Cli.Exit.content s!"unknown definition: {root}"
  let facade := job.data.facade?.getD (Leanfran.capitalizeIdent (Leanfran.componentString job.module))
  unless validFacade facade do
    return .failure job.module Leanfran.Cli.Exit.content
      s!"invalid Dart facade name: {facade}; choose one with 'as' or --facade"
  let output := match job.output? with
    | some output => output.path
    | none => ""
  let shared := (job.typeGroup?.bind ((← typeGroups.get)[·]?)).getD {}
  let uris := shared.map fun _ (file, ident) => (if file == output then "" else relativeUri output file, ident)
  let (types, functions) := declarations env job.module job.roots
  let m ← (collectPublic job.module (job.namespace?.getD job.module) facade types functions (bindings job.toCommon)
    uris).run'
  if let some message := nameConflict? facade m.state.types then
    return .failure job.module Leanfran.Cli.Exit.content message
  -- The environment has the compiled invariants now.
  let env ← getEnv
  let some errorText := IR.findEnvDecl env (leanTarget env ``IO.Error.toString)
    | return .failure job.module Leanfran.Cli.Exit.environment "no IR for IO.Error.toString"
  let targets := m.functions.map (·.target.name) ++ m.state.deciders.map (·.invariant.decider)
  let targets := if m.functions.any (·.sig.io) then targets.push errorText.name else targets
  let ir ← match Emit.generate env targets runtimeExterns with
    | .ok ir => pure ir
    | .error message => return .failure job.module Leanfran.Cli.Exit.content message
  let source := librarySource job.module facade m ir errorText
  let files ← job.toCommon.write (Emit.library generatorVersion job.module source)
  if let some group := job.typeGroup? then
    typeGroups.modify (·.insert group (shareTypes output m.state shared))
  return {
    module := job.module.toString, files, externs := ir.externs
    functions := ir.functions.map fun (n, name) => {lean := n.toString, name}
    skipped := m.skipped.map fun (name, reason) => {name := name.toString, reason}
    data := Json.mkObj [("facade", toJson facade), ("types", toJson (m.state.types.map typeInfo)),
      ("public", toJson (m.functions.map fun f => ({lean := f.source.toString, name := f.ident} : Function)))] }

end LeanDart
