import LeanRuby.EmitRuby
import LeanRuby.Marshal
import LeanRuby.RuntimeExterns
import Leanfran.Module

open Lean
open Leanfran.Module

namespace LeanRuby

def generatorVersion := "2"

def validPath (path : String) : Bool :=
  (path.splitOn "::").all fun s => !s.isEmpty && s.front.isUpper && s.toList.all (fun c => c.isAlphanum || c == '_')

def validOutput (s : String) : Bool :=
  s.front.isLower && (s.splitOn "_").all fun part =>
    !part.isEmpty && part.toList.all (fun c => c.isLower || c.isDigit)

structure Options where
  blockHash? : Option String := none
  blockRequires : Array String := #[]
  dependencies : Array String := #[]
  alias? : Option String := none
  hidden : Array Name := #[]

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
  let path := job.path?.getD ""
  let pkg := match job.data.alias? with
    | none => path
    | some stem => "::".intercalate ((path.splitOn "::").dropLast ++ [Leanfran.capitalizeIdent stem])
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
  for (spec, _, _) in ir.bridges do
    let api ← (collectPublic job.module job.module #[] #[spec] pkg imported shared).run'
    let some f := api.functions[0]? | return .failure job.module 254 s!"invalid Ruby bridge for {spec}"
    hosts := hosts.push f
  let mut source := generatedLine generatorVersion job.module
  if let some hash := job.data.blockHash? then
    source := source ++ s!"# leanfran block {hash} {pkg}\n"
  source := source ++ "\nrequire 'leanfran'\n"
  for file in job.data.blockRequires do
    source := source ++ s!"require_relative {quoteRuby file}\n"
  let parent := "::".intercalate (pkg.splitOn "::").dropLast
  for file in job.data.dependencies do
    let dep := parent ++ "::" ++ Leanfran.capitalizeIdent file
    if m.state.types.any (fun t => t.external && t.pkg == dep) then
      source := source ++ s!"require_relative {quoteRuby file}\n"
  let parts := pkg.splitOn "::"
  for part in parts do source := source ++ s!"module {part}\n"
  source := source ++ (← publicSource env m ir hosts) ++ String.join (parts.map fun _ => "end\n")
  let files ← match job.output? with
    | some output => do
      let file := match output with
        | .file path => path
        | .dir path =>
          let stem := job.data.alias?.getD (Leanfran.snakeCase (Leanfran.componentString job.module))
          path / (stem ++ ".rb")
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

end LeanRuby
