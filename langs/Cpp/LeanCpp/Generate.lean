import LeanCpp.Marshal
import Leanfran.Header
import Leanfran.Module

/-! The C++ module of a Lean module. -/

open Lean Leanfran
open Leanfran.Module (Function Job Summary)

namespace LeanCpp

def generatorVersion : String := "1"

/-- The embedded block that a module belongs to. -/
structure BlockInfo where
  name : String
  hash : String
  /-- The text of the block, or `none` for a job that does not have it. -/
  source? : Option String := none
  deriving Inhabited

structure Options where
  /-- The name of the two files without the extension. -/
  stem : String := ""
  block? : Option BlockInfo := none
  deriving Inhabited

/-- The types of the jobs with a `type_group`. The jobs of a batch run in one process. -/
initialize sharedTypes : IO.Ref (Std.HashMap String Marshal.SharedTypes) ← IO.mkRef {}

/-- The types and functions of a job without `roots`, or its roots. -/
private def declarations (env : Environment) (module : Name) (roots : Array Name) : Array Name × Array Name := Id.run do
  let some idx := env.getModuleIdx? module | return (#[], roots.qsort Name.lt)
  unless roots.isEmpty do return (#[], roots.qsort Name.lt)
  let instances := Module.instanceNames env #[idx.toNat]
  let functions := (Module.sourceDefinitions env module).filter fun n =>
    !instances.contains n && !instances.contains n.getPrefix && !isAuxRecursor env n &&
      (IR.findEnvDecl env (Marshal.leanTarget env n)).isSome
  return ((Module.declaredTypes env idx).qsort Name.lt, functions.qsort Name.lt)

/-- A string literal of adjacent parts, which keeps the lines within the limits of compilers and editors. -/
private def longLiteral (text : String) : String :=
  let bytes := text.toUTF8
  let size := 8192
  let parts := (List.range ((bytes.size + size - 1) / size)).map fun i =>
    "\n    " ++ Emit.quote (bytes.extract (i * size) ((i + 1) * size))
  if parts.isEmpty then " \"\"" else String.join parts

/-- The text that lets a host file check its copy of a block at compile time. `LEANFRAN_BLOCK` names the namespace by
    the name of the block as it is written. -/
private def blockSource (block : BlockInfo) : String :=
  let name := if block.source?.isSome then block.name else snakeIdent block.name
  (if block.source?.isSome then "#include <leanfran/embed.hpp>\n\n" else "") ++
    s!"namespace leanfran_blocks::{name} \{\n\n" ++
    s!"inline constexpr char hash[] = {Marshal.quoted block.hash};\n" ++
    s!"inline constexpr char source[] ={longLiteral (block.source?.getD "")};\n\n" ++
    "// For `LEANFRAN_BLOCK` in the file of the block.\n" ++
    "consteval bool matches(::std::string_view text) {\n" ++
    "    return text == ::std::string_view(source, sizeof(source) - 1);\n}\n\n" ++
    s!"} // namespace leanfran_blocks::{name}\n\n"

def generate (job : Job Options) : CoreM Summary := do
  let failure (message : String) := return Summary.failure job.module 254 message
  let some ns := job.path? | failure "--cpp-namespace is required"
  let some (.dir dir) := job.output? | failure "--output-dir is required"
  let stem := if job.data.stem.isEmpty then outputName job.module else job.data.stem
  let origin : Marshal.Origin := { ns, header := stem ++ ".hpp" }
  let (types, roots) := declarations (← getEnv) job.module job.roots
  let shared := (job.typeGroup?.bind ((← sharedTypes.get)[·]?)).getD {}
  let bindings := job.typeModules.map fun t => (t.ns, Marshal.Origin.ofBinding t.target)
  let m ← (Marshal.collectPublic job.module (job.namespace?.getD job.module) types roots origin bindings shared).run'
  let codes ← if m.functions.any (·.sig.io) then (Marshal.ioErrorCodes).run' else pure #[]
  let files := Marshal.publicSource generatorVersion origin m codes
  let targets := m.functions.map (·.target.name) ++ files.deciders.map (·.2)
  let ir ← match Emit.generate (← getEnv) targets runtimeExterns with
    | .ok ir => pure ir
    | .error message => return ← failure message
  if let some (spec, _, host) := ir.bridges[0]? then
    return ← failure s!"{spec} is replaced by the C++ function {host}, which this version cannot call"
  let first := "// " ++ (Header.mk "cpp" generatorVersion job.module.toString).text ++ "\n"
  let block := (job.data.block?.map blockSource).getD ""
  let header := dir / (stem ++ ".hpp")
  let source := dir / (stem ++ ".cpp")
  IO.FS.createDirAll dir
  IO.FS.writeFile header (first ++ files.header block)
  IO.FS.writeFile source (first ++ files.source ir)
  if let some group := job.typeGroup? then
    sharedTypes.modify (·.insert group (Marshal.shareTypes origin m.state shared))
  let api := m.functions.map fun f => ({ lean := f.source.toString, name := f.ident } : Function)
  return {
    module := job.module.toString, files := #[header.toString, source.toString], externs := ir.externs
    functions := ir.names.map fun n => { lean := n.toString, name := ir.method n }
    skipped := m.skipped.map fun (n, reason) => { name := n.toString, reason }
    data := Json.mkObj [("public", toJson api), ("path", toJson ns)] }

end LeanCpp
