import LeanKotlin.EmitKotlin
import LeanKotlin.Marshal
import LeanKotlin.RuntimeExterns
import Leanfran.Header
import Leanfran.Module

/-! The public functions of a module and the file that holds them. -/

open Lean
open Leanfran Leanfran.Module

namespace LeanKotlin

def generatorVersion : String := "1"

structure Options where
  facade : String := ""
  /-- The Lean block of the module, when a Kotlin source holds it. -/
  block? : Option BlockSource := none
  deriving Inhabited

/-- The declared types and the definitions of a module, or only the functions that the job names. -/
private def declarations (env : Environment) (mod : Name) (roots : Array Name) : Array Name × Array Name := Id.run do
  unless roots.isEmpty do return (#[], roots.qsort Name.lt)
  let some idx := env.getModuleIdx? mod | return (#[], #[])
  let instances := instanceNames env #[idx.toNat]
  let functions := (sourceDefinitions env mod).filter fun n =>
    !instances.contains n && !instances.contains n.getPrefix && !isAuxRecursor env n &&
      (IR.findEnvDecl env (leanTarget env n)).isSome
  return ((declaredTypes env idx).qsort Name.lt, functions.qsort Name.lt)

/-- Diagnostics that a consumer cannot act on, for generated code of every stage. -/
private def suppressed : List String :=
  ["UNCHECKED_CAST", "UNUSED_PARAMETER", "UNUSED_VARIABLE", "REDUNDANT_VISIBILITY_MODIFIER", "CAN_BE_VAL",
    "USELESS_IS_CHECK", "USELESS_CAST", "REDUNDANT_RETURN_UNIT_TYPE", "RETURN_VALUE_NOT_USED", "REDUNDANT_ELSE_IN_WHEN",
    "INTEGER_LITERAL_CAST_INSTEAD_OF_TO_CALL", "PLATFORM_CLASS_MAPPED_TO_KOTLIN", "PackageDirectoryMismatch"]

/-- Kotlin has no `global::`, and a declaration of the package would shadow an unaliased name. -/
private def importLines (api : PublicSource) : List String :=
  ((Emit.imports ++ api.imports.toList).map fun (name, as) => s!"import {name} as Lf_{as}\n").eraseDups.mergeSort

private def asciiName (n : Name) : String :=
  String.join <| n.toString.toList.map fun c =>
    if c.toNat < 32 || c.toNat ≥ 127 then s!"u\{{String.ofList (Nat.toDigits 16 c.toNat)}}" else c.toString

private def facadeSource (mod : Name) (pkg facade : String) (api : PublicSource) (ir : Emit.Output) : String :=
  let header : Header := {lang := "kotlin", generator := generatorVersion, module? := asciiName mod}
  s!"// {header.text}\n\n@file:Lf_Suppress(\n" ++
    String.join (suppressed.map fun s => line 1 s!"\"{s}\",") ++ s!")\n\npackage {pkg}\n\n" ++
    String.join (importLines api) ++ s!"\npublic object {facade} \{\n" ++ api.code ++ ir.code ++ "}\n"

private def write (dir : System.FilePath) (name text : String) : IO (Except String String) := do
  let path := dir / name
  if ← path.pathExists then
    unless (Header.find? (← IO.FS.readFile path)).any (·.lang == "kotlin") do
      return .error s!"refusing to overwrite non-generated file: {path}"
  IO.FS.createDirAll dir
  IO.FS.writeFile path text
  return .ok path.toString

private def typeInfo (t : TypeDef) : Json :=
  Json.mkObj [("name", toJson s!"{t.pkg}.{t.ident}"), ("lean", toJson t.lean.toString), ("external", toJson t.external)]

def generate (groups : IO.Ref (Std.HashMap String SharedTypes)) (job : Job Options) : CoreM Summary := do
  let some (.dir dir) := job.output? | return .failure job.module 252 "--output-dir is required"
  let pkg := job.path?.getD ""
  let facade := if job.data.facade.isEmpty then outputName job.module else job.data.facade
  let owner := s!"{pkg}.{facade}"
  let (types, roots) := declarations (← getEnv) job.module job.roots
  let shared := (job.typeGroup?.bind ((← groups.get)[·]?)).getD {}
  let imported := job.typeModules.map fun t => (t.ns, t.target)
  let m ← (collectPublic job.module (job.namespace?.getD job.module) types roots owner imported shared).run'
  let env ← getEnv
  let some errorText := IR.findEnvDecl env (leanTarget env ``IO.Error.toString)
    | return .failure job.module 255 "no IR for IO.Error.toString"
  let targets := m.functions.map (·.target.name) ++ m.state.deciders
  let targets := if m.functions.any (·.sig.io) then targets.push errorText.name else targets
  match Emit.generate env targets runtimeExterns with
  | .error message => return .failure job.module 254 message
  | .ok ir =>
    match ← write dir (facade ++ ".kt") (facadeSource job.module pkg facade (publicSource owner m ir errorText job.data.block?) ir) with
    | .error message => return .failure job.module 254 message
    | .ok path =>
      if let some group := job.typeGroup? then
        groups.modify (·.insert group (shareTypes owner m.state shared))
      return {
        module := job.module.toString, files := #[path]
        functions := ir.functions.map fun (n, name) => {lean := n.toString, name}
        externs := ir.externs
        skipped := m.skipped.map fun (name, reason) => {name := name.toString, reason}
        data := Json.mkObj [("package", toJson pkg), ("facade", toJson facade),
          ("types", toJson (m.state.types.map typeInfo)),
          ("public", toJson (m.functions.map fun f => ({lean := f.source.toString, name := f.ident} : Function)))] }

end LeanKotlin
