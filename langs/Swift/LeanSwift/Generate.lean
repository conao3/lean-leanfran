import LeanSwift.EmitSwift
import LeanSwift.Marshal
import LeanSwift.RuntimeExterns
import Leanfran.Module

open Lean
open Leanfran.Module

namespace LeanSwift

def generatorVersion := "2"

structure Options where
  alias? : Option String := none
  hidden : Array Name := #[]
  embed? : Option (String × String × String) := none

def outputName (mod : Name) := Leanfran.capitalizeIdent (Leanfran.componentString mod)

def declarations (env : Environment) (mod : Name) (roots : Array Name) : Array Name × Array Name := Id.run do
  let some idx := env.getModuleIdx? mod | return (#[], roots.qsort Name.lt)
  let types := declaredTypes env idx
  unless roots.isEmpty do return (#[], roots.qsort Name.lt)
  let instances := instanceNames env #[idx.toNat]
  let defs := (sourceDefinitions env mod).filter fun n =>
    !instances.contains n && !instances.contains n.getPrefix && !isAuxRecursor env n &&
      (IR.findEnvDecl env (leanTarget env n)).isSome
  return (types.qsort Name.lt, defs.qsort Name.lt)

def generate (groups : IO.Ref (Std.HashMap String SharedTypes)) (job : Job Options) :
    CoreM Summary := do
  let path := job.path?.getD "Generated"
  let stem := job.data.alias?.getD (outputName job.module)
  let pkg := path ++ "." ++ stem
  let env ← getEnv
  let (types, roots) := declarations env job.module job.roots
  let cache ← groups.get
  let shared := (job.typeGroup?.bind fun g => cache[g]?).getD {}
  let imported := job.typeModules.map fun t => (t.ns, t.target)
  let m ← (collectPublic job.module (job.namespace?.getD job.module) types roots pkg imported shared).run'
  let env ← getEnv
  let hidden := job.data.hidden.map (leanTarget env)
  let targets := m.functions.map (·.target.name) ++ hidden ++ m.state.deciders
  let targets := if m.functions.any (·.sig.io) then targets.push ``IO.Error.toString else targets
  let ir ← match Emit.generate env targets runtimeExterns with
    | .ok ir => pure ir
    | .error message => return .failure job.module 254 message
  let mut hosts := #[]
  for (spec, _, sym) in ir.bridges do
    unless (sym.splitOn ".").all validIdentifier do
      return .failure job.module 254 s!"invalid Swift host {sym}"
    let api ← (collectPublic job.module job.module #[] #[spec] pkg imported shared).run'
    let some f := api.functions[0]? | return .failure job.module 254 s!"invalid Swift bridge for {spec}"
    hosts := hosts.push f
  let mut imports := #["Leanfran"]
  for t in m.state.types do
    let dep := (t.pkg.splitOn ".").head!
    if dep != path && !imports.contains dep then imports := imports.push dep
  let freshness := match job.data.embed? with
    | none => ""
    | some (b, hash, file) =>
      "  private static let _fresh = Swift.Result<Swift.Void, Swift.Error> {\n" ++
      s!"    try Leanfran.ensureFresh(block: {quoteSwift b}, expectedHash: {quoteSwift hash},\n" ++
      s!"      sourceFile: (#filePath, {quoteSwift file}))\n  }\n"
  let source := generatedLine generatorVersion job.module ++ "\n" ++
    String.join ((imports.qsort (· < ·)).toList.map fun n => "import " ++ n ++ "\n") ++
    ir.hostAliases ++ "\npublic enum " ++ stem ++ " {\n" ++ freshness ++ ir.source ++ publicSource path stem m ir hosts job.data.embed?.isSome ++ "}\n"
  let files ← match job.output? with
    | some output => do
      let file := match output with
        | .file path => path
        | .dir path => path / (stem ++ ".swift")
      if let some dir := file.parent then IO.FS.createDirAll dir
      IO.FS.writeFile file source
      pure #[file.toString]
    | none => do IO.print source; pure #[]
  if let some group := job.typeGroup? then
    groups.modify (·.insert group (shareTypes pkg m.state shared))
  let api := m.functions.map fun f => ({lean := f.source.toString, name := f.ident} : Function)
  return {module := job.module.toString, files, externs := ir.externs
          functions := ir.names.map fun n => {lean := n.toString, name := ir.method n}
          skipped := m.skipped.map fun (n, reason) => {name := n.toString, reason}
          data := Json.mkObj [("public", toJson api), ("path", toJson pkg)]}

end LeanSwift
