import LeanCSharp.EmitCSharp
import LeanCSharp.Marshal
import LeanCSharp.RuntimeExterns
import Leanfran.Module

open Lean
open Leanfran.Module

namespace LeanCSharp

def generatorVersion := "1"

/-- The Lean block that the code comes from. -/
structure Block where
  block : String
  hash : String
  /-- The generated file, relative to the project root. -/
  output : String

structure Options where
  /-- The name of the class and of its file. -/
  alias? : Option String := none
  /-- Functions without a public signature whose IR is generated too. -/
  hidden : Array Name := #[]
  embed? : Option Block := none

/-- The name of the class of a module, unless `as` sets it. -/
def outputName (mod : Name) := Leanfran.capitalizeIdent (Leanfran.componentString mod)

/-- The full name of a class. Without a namespace, it would hide the namespaces that generated code refers to. -/
def className (path? : Option String) (stem : String) : Except String String := do
  if let some path := path? then
    unless validNamespace path do throw s!"invalid C# namespace: {path}"
  unless validIdentifier stem && (path?.isSome || !reservedNames.contains stem) do
    throw s!"invalid C# class name: {stem}"
  return (path?.map (· ++ ".")).getD "" ++ stem

private def declarations (env : Environment) (mod : Name) (roots : Array Name) : Array Name × Array Name := Id.run do
  unless roots.isEmpty do return (#[], roots.qsort Name.lt)
  let some idx := env.getModuleIdx? mod | return (#[], #[])
  let instances := instanceNames env #[idx.toNat]
  let defs := (sourceDefinitions env mod).filter fun n =>
    !instances.contains n && !instances.contains n.getPrefix && !isAuxRecursor env n &&
      (IR.findEnvDecl env (leanTarget env n)).isSome
  return ((declaredTypes env idx).qsort Name.lt, defs.qsort Name.lt)

def generate (groups : IO.Ref (Std.HashMap String SharedTypes)) (job : Job Options) : CoreM Summary := do
  let stem := job.data.alias?.getD (outputName job.module)
  let owner ← match className job.path? stem with
    | .ok owner => pure owner
    | .error message => return .failure job.module 254 message
  let env ← getEnv
  let (types, roots) := declarations env job.module job.roots
  let cache ← groups.get
  let shared := (job.typeGroup?.bind (cache[·]?)).getD {}
  let imported := job.typeModules.map fun t => (t.ns, t.target)
  let m ← (collectPublic job.module (job.namespace?.getD job.module) types roots owner imported shared).run'
  let env ← getEnv
  let mut targets := m.functions.map (·.target.name) ++ job.data.hidden.map (leanTarget env) ++ m.state.deciders
  if m.functions.any (·.sig.io) then targets := targets.push ``IO.Error.toString
  let ir ← match Emit.generate env targets runtimeExterns with
    | .ok ir => pure ir
    | .error message => return .failure job.module 254 message
  unless ir.bridges.isEmpty do
    return .failure job.module 254 "C# host replacements require bridge definitions"
  let ns := (job.path?.map fun path => s!"namespace {path};\n\n").getD ""
  let freshness := match job.data.embed? with
    | none => ""
    | some b =>
      s!"    private static readonly global::System.Lazy<bool> fresh = new(() => global::Leanfran.Lean.EnsureFresh(typeof(global::{owner}).Assembly, " ++
      s!"{quoteCSharp b.block}, {quoteCSharp b.hash}, {quoteCSharp b.output}));\n"
  -- CS0108: a property can have the name of a sibling variant. CS0219: Lean IR can bind a value that no branch reads.
  -- CS1591: the declarations have no documentation comments.
  let source := generatedLine generatorVersion job.module ++
    "#nullable enable\n#pragma warning disable CS0108, CS0219, CS1591\n\n" ++ ns ++
    s!"public static class {stem} \{\n" ++ freshness ++ ir.source ++ publicSource owner m ir job.data.embed?.isSome ++ "}\n"
  let files ← match job.output? with
    | some output => do
      let file := match output with
        | .file path => path
        | .dir path => path / (stem ++ ".g.cs")
      if let some dir := file.parent then IO.FS.createDirAll dir
      IO.FS.writeFile file source
      pure #[file.toString]
    | none => do IO.print source; pure #[]
  if let some group := job.typeGroup? then
    groups.modify (·.insert group (shareTypes owner m.state shared))
  let api := m.functions.map fun f => ({lean := f.source.toString, name := f.ident} : Function)
  return {module := job.module.toString, files, externs := ir.externs
          functions := ir.names.map fun n => {lean := n.toString, name := ir.method n}
          skipped := m.skipped.map fun (n, reason) => {name := n.toString, reason}
          data := Json.mkObj [("public", toJson api), ("path", toJson owner)]}

end LeanCSharp
