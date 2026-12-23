import LeanElixir.EmitElixir
import LeanElixir.Marshal
import LeanElixir.RuntimeExterns
import Leanfran.Module

open Lean
open Leanfran.Module

namespace LeanElixir

def generatorVersion := "1"

def validPath (path : String) : Bool :=
  !path.startsWith "Elixir." && path != "Elixir" &&
    (path.splitOn ".").all fun s => !s.isEmpty && s.front.isUpper && s.toList.all (fun c => c.isAlphanum || c == '_')

def validOutput (s : String) : Bool :=
  s.front.isLower && (s.splitOn "_").all fun part =>
    !part.isEmpty && part.toList.all (fun c => c.isLower || c.isDigit)

structure Options where
  blockHash? : Option String := none
  alias? : Option String := none
  hidden : Array Name := #[]

/-- The types and the definitions of the module that have IR, in the order of their names. -/
def declarations (env : Environment) (mod : Name) (roots : Array Name) : Array Name × Array Name := Id.run do
  unless roots.isEmpty do return (#[], roots.qsort Name.lt)
  let some idx := env.getModuleIdx? mod | return (#[], #[])
  let instances := instanceNames env #[idx.toNat]
  let defs := (sourceDefinitions env mod).filter fun n =>
    !instances.contains n && !instances.contains n.getPrefix && !isAuxRecursor env n &&
      (IR.findEnvDecl env (leanTarget env n)).isSome
  return ((declaredTypes env idx).qsort Name.lt, defs.qsort Name.lt)

/-- `groups` has the types of the modules of each `[[generate]]` table. -/
def generate (groups : IO.Ref (Std.HashMap String SharedTypes)) (job : Job Options) : CoreM Summary := do
  let path := job.path?.getD ""
  let pkg := match job.data.alias? with
    | none => path
    | some stem => ".".intercalate ((path.splitOn ".").dropLast ++ [Leanfran.capitalizeIdent stem])
  let env ← getEnv
  let (types, roots) := declarations env job.module job.roots
  let shared := (job.typeGroup?.bind ((← groups.get)[·]?)).getD {}
  let imported := job.typeModules.map fun t => (t.ns, t.target)
  let m ← (collectPublic job.module (job.namespace?.getD job.module) types roots pkg imported shared).run'
  let env ← getEnv
  let mut targets := m.functions.map (·.target.name) ++ job.data.hidden.map (leanTarget env) ++ m.state.deciders
  if m.functions.any (·.sig.io) then targets := targets.push ``IO.Error.toString
  let ir ← match Emit.generate env targets runtimeExterns with
    | .ok ir => pure ir
    | .error message => return .failure job.module 254 message
  let mut m := m
  let mut bridges := #[]
  for b in ir.bridges do
    let (next, f) ← (m.bridge b.spec).run'
    m := next
    bridges := bridges.push (b, f)
  let mut source := generatedLine generatorVersion job.module
  let mut block := ""
  if let some hash := job.data.blockHash? then
    let id := job.module.replacePrefix `LeanElixirEmbed .anonymous |>.toString (escape := false)
    source := source ++ s!"# leanfran block {hash} {pkg}\n"
    block := s!"\n  @doc false\n  def __leanfran_block__, do: \{\"{id}\", \"{hash}\"}\n" ++ specsSource pkg m ir
  source := source ++ "\n" ++ publicSource pkg job.module m ir block ++ s!"\ndefmodule {pkg}.Internal do\n  @moduledoc false\n" ++
    "  require Leanfran.Gen\n  alias Leanfran.RT, warn: false\n\n  Leanfran.Gen.body do\n" ++
    ir.source ++ bridgesSource pkg m ir bridges ++ "  end\nend\n"
  let output := job.output?.map fun
    | .file path => path
    | .dir path =>
      let stem := job.data.alias?.getD (Leanfran.snakeCase (Leanfran.componentString job.module))
      path / (stem ++ ".ex")
  let files ← {job.toCommon with output? := output.map .file}.write source
  if let some group := job.typeGroup? then
    groups.modify (·.insert group (shareTypes pkg m.state shared))
  let api := m.functions.map fun f => ({lean := f.source.toString, name := f.ident} : Function)
  return {module := job.module.toString, files, externs := ir.externs
          functions := ir.names.map fun n => {lean := n.toString, name := ir.method n}
          skipped := m.skipped.map fun (n, reason) => {name := n.toString, reason}
          data := Json.mkObj [("public", toJson api), ("path", toJson pkg)]}

end LeanElixir
