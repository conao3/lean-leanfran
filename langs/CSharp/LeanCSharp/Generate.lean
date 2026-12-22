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
  /-- The definitions that the random tests run, with the names of their methods. -/
  specs : Array (Name × String) := #[]

/-- The settings of the project that the proofs are about. A build with others does not call C# methods. -/
structure Context where
  checked? : Option Bool := none
  defined : Array String := #[]
  undefined : Array String := #[]

structure Options where
  /-- The name of the class and of its file. -/
  alias? : Option String := none
  /-- Functions without a public signature whose IR is generated too. -/
  hidden : Array Name := #[]
  embed? : Option Block := none
  /-- The signatures of the methods that can replace definitions. Others have the types of the generated code. -/
  hosts : Array (String × HostSignature) := #[]
  context : Context := {}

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

/-- The lambda is compiled with the settings of the project, unlike the code in `unchecked`. -/
private def contextSource (c : Context) : String :=
  let overflow := match c.checked? with
    | none => "true"
    | some checked => s!"global::Leanfran.RT.SameContext(static x => x + 1, {checked})"
  let others := c.defined.map ("!" ++ ·) ++ c.undefined
  let conditions := if others.isEmpty then "" else
    s!"#if {" || ".intercalate others.toList}\n        && false\n#endif\n"
  s!"    private static readonly bool hosts = {overflow}\n{conditions}        ;\n"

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
  let one (name : Name) := do
    return (← (collectPublic job.module job.module #[] #[name] owner imported shared).run').functions[0]?
  let mut bridges := #[]
  for (spec, index, target) in ir.bridges do
    unless target.contains '.' && (target.splitOn ".").all validIdentifier do
      return .failure job.module 254 s!"invalid C# method: {target}"
    let some fn ← one spec | return .failure job.module 254 s!"no C# types for {spec}, which {target} replaces"
    match bridgeSource owner m.state ir spec index target fn ((job.data.hosts.find? (·.1 == target)).map (·.2)) with
    | .ok source => bridges := bridges.push source
    | .error message => return .failure job.module 254 message
  let mut specs := #[]
  for (spec, method) in (job.data.embed?.map (·.specs)).getD #[] do
    specs := specs.push (specSource owner m.state ir spec method (← one spec))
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
    s!"public static class {stem} \{\n" ++ freshness ++ (if bridges.isEmpty then "" else contextSource job.data.context) ++
    ir.source ++ String.join (bridges ++ specs).toList ++ publicSource owner m ir job.data.embed?.isSome ++ "}\n"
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
