import LeanJava.EmitJava
import LeanJava.Marshal
import LeanJava.RuntimeExterns
import Leanfran.Module

open Lean
open Leanfran.Module

namespace LeanJava

def validIdentifier (name : String) : Bool :=
  let start (c : Char) := c.isAlpha || c == '_' || c == '$'
  name.toList.head?.any start && name.toList.all (fun c => start c || c.isDigit) &&
    !javaKeywords.contains name

def validPackage (pkg : String) : Bool :=
  (pkg.splitOn ".").all validIdentifier

def declarations (env : Environment) (mod : Name) (roots : Array Name) : Array Name × Array Name := Id.run do
  let some idx := env.getModuleIdx? mod | return (#[], roots.qsort Name.lt)
  let types := declaredTypes env idx
  unless roots.isEmpty do return (#[], roots.qsort Name.lt)
  let instances := instanceNames env #[idx.toNat]
  let defs := (sourceDefinitions env mod).filter fun n =>
    !instances.contains n && !instances.contains n.getPrefix && !isAuxRecursor env n &&
      (IR.findEnvDecl env (leanTarget env n)).isSome
  return (types.qsort Name.lt, defs.qsort Name.lt)

def writeSources (dir : System.FilePath) (sources : Array (String × String)) :
    IO (Except String (Array String)) := do
  let mut names : Std.HashSet String := {}
  for (name, _) in sources do
    if names.contains name.toLower then
      return .error s!"Java class name collision: {name}"
    names := names.insert name.toLower
    let path := dir / name
    if ← path.pathExists then
      let header? := Leanfran.Header.find? (← IO.FS.readFile path)
      unless header?.any (·.lang == "java") do
        return .error s!"refusing to overwrite non-generated file: {path}"
  IO.FS.createDirAll dir
  for (name, text) in sources do
    IO.FS.writeFile (dir / name) text
  return .ok (sources.map fun (name, _) => (dir / name).toString)

structure Options where
  facade : String := ""
  block? : Option (String × String) := none
  deriving Inhabited

def Options.gate (options : Options) : String :=
  match options.block? with
  | none => ""
  | some (owner, hash) => s!"Lean.ensureFresh({owner}.class, {quoteJava owner}, {quoteJava hash});\n"

def sources (env : Environment) (mod : Name) (pkg version gate : String) (m : PublicModule) :
    Except String (Array (String × String) × Emit.Output) := do
  let roots := m.functions.map (·.target.name) ++ m.state.deciders
  let ir ← Emit.generate env mod pkg version roots runtimeExterns
  let api ← publicSources mod pkg version gate m ir.method
  return (api ++ ir.sources, ir)

def generate (groups : IO.Ref (Std.HashMap String SharedTypes)) (version : String) (job : Job Options) :
    CoreM Summary := do
  let some (.dir dir) := job.output? | return .failure job.module 252 "--output-dir is required"
  let pkg := job.path?.getD ""
  let (types, roots) := declarations (← getEnv) job.module job.roots
  let shared ← match job.typeGroup? with
    | some group => pure ((← groups.get).getD group {})
    | none => pure {}
  let imported := job.typeModules.map fun t => (t.ns, t.target)
  let result ← try
    let m ← (collectPublic job.module (job.namespace?.getD job.module) types roots pkg job.data.facade imported shared).run'
    pure <| (sources (← getEnv) job.module pkg version job.data.gate m).map (m, ·)
  catch e => pure (.error (← e.toMessageData.toString))
  match result with
  | .error message => return .failure job.module 254 message
  | .ok (m, files, ir) =>
    match ← writeSources dir files with
    | .error message => return .failure job.module 254 message
    | .ok paths =>
      if let some group := job.typeGroup? then
        groups.modify (·.insert group (shareTypes pkg m.state shared))
      let api := m.functions.map fun f => ({lean := f.source.toString, name := f.ident} : Function)
      return {
        module := job.module.toString, files := paths
        functions := ir.functions.map fun (n, name) => {lean := n.toString, name}
        externs := ir.externs
        skipped := m.skipped.map fun (name, reason) => {name := name.toString, reason}
        data := Json.mkObj [("package", toJson pkg), ("facade", toJson m.facade), ("public", toJson api)] }

end LeanJava
