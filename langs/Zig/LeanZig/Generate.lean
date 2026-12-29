import LeanZig.Marshal
import Leanfran.Module

open Lean Leanfran
open Leanfran.Module
open Lean.IR (declMapExt)

namespace LeanZig

def generatorVersion : String := "2"

/-- The embedded block that a module is made from. -/
structure Block where
  name : String
  hash : String
  /-- The Zig file with the block. -/
  sourceFile : String
  /-- The operand of `@import` for that file, and the constant of the block in it. -/
  host? : Option (String × String) := none
  /-- The text of the block, which the compiler of Zig compares with the text in the program. -/
  source : String := ""
  uses : Array String := #[]
  /-- The path of the generated file in the project, from which it imports the functions of the host. -/
  outputRel? : Option String := none

structure Options where
  alias? : Option String := none
  hidden : Array Name := #[]
  /-- The key of the embedded block that the module was made from. -/
  key? : Option String := none
  block? : Option Block := none

/-- The default name of the generated file, without its extension. -/
def outputName (mod : Name) : String := snakeCase (sanitize (componentString mod))

def validModule (s : String) : Bool := isPlainIdent s && !isReserved s

/-- Whether `s` can be the operand of an `@import`: a path with `/`, or the name of a module. -/
def validImport (s : String) : Bool :=
  !s.isEmpty && !s.startsWith "/" && s.toList.all fun c => c.toNat ≥ 32 && c != '\\' && c.toNat != 127

/-- The types and the functions that a module makes public. Roots that the caller names replace both. -/
def declarations (env : Environment) (mod : Name) (roots : Array Name) : Array Name × Array Name := Id.run do
  unless roots.isEmpty do return (#[], roots.qsort Name.lt)
  let some idx := env.getModuleIdx? mod | return (#[], #[])
  let instances := instanceNames env #[idx.toNat]
  let functions := (sourceDefinitions env mod).filter fun n =>
    !instances.contains n && !instances.contains n.getPrefix && !isAuxRecursor env n &&
      (IR.findEnvDecl env (leanTarget env n)).isSome
  return ((declaredTypes env idx).qsort Name.lt, functions.qsort Name.lt)

private def Block.code (b : Block) : String :=
  let host := match b.host? with
    | some (file, name) => s!"\ncomptime \{\n    _ = @import({quoteZig file}).{ident name};\n}\n"
    | none => ""
  s!"/// The Lean block of `{commentText b.sourceFile}` that this module was made from.\n" ++
    s!"pub const leanfran_block: lf.Block = .\{\n    .name = {quoteZig b.name},\n" ++
    s!"    .uses = {Emit.fields (b.uses.map quoteZig)},\n    .source = {quoteZig b.source},\n};\n{host}"

/-- The functions that a function of the host replaces, and the externs that are one. -/
private def hostFunctions (env : Environment) : Array Name := Id.run do
  let mut found := (Leanfran.Csimp.replacements env "zig").toArray.map (·.1)
  for idx in [0:env.header.moduleNames.size] do
    for d in declMapExt.getModuleEntries env idx do
      if d matches .extern .. && (Leanfran.Csimp.target? env "zig" d.name).isSome then found := found.push d.name
  return found

/-- Generates the public types and functions of a module and the functions of the IR. -/
def generate (groups : IO.Ref (Std.HashMap String SharedTypes)) (job : Job Options) : CoreM Summary := do
  let stem := job.data.alias?.getD (outputName job.module)
  let output? := job.output?.map fun
    | .file path => path
    | .dir path => path / (stem ++ ".zig")
  let file := (output?.map (·.toString)).getD (stem ++ ".zig")
  let ns := job.namespace?.getD job.module
  let env ← getEnv
  let (types, functions) := declarations env job.module job.roots
  let shared := (job.typeGroup?.bind ((← groups.get)[·]?)).getD {}
  let imported := job.typeModules.map fun t => (t.ns, t.target)
  let module ← match ← (collectPublic job.module ns types functions file imported shared).run' with
    | .ok module => pure module
    | .error message => return .failure job.module Cli.Exit.content message
  -- The instances of the propositions are new declarations.
  let env ← getEnv
  let roots := if job.roots.isEmpty then
      defaultRoots env job.module ++ module.functions.map (·.source)
    else job.roots
  let roots := (distinct (roots ++ job.data.hidden)).qsort Name.lt
  let mut signatures := {}
  for n in hostFunctions env do
    if let some s ← (scalarSignature? n).run' then signatures := signatures.insert n s
  let options : Emit.Options := {
    bridge := typedBridge signatures (job.data.block?.bind (·.outputRel?))
    ns, generator := generatorVersion, internal := module.state.deciders.map (·.invariant.decider) }
  let mut docs : Std.HashMap Name String := {}
  for n in (module.state.types.map fun t => t.lean) ++ (module.functions.map fun f => f.source) do
    if let some doc ← Lean.findDocString? (← getEnv) n then
      let lines := doc.trimAscii.toString.splitOn "\n"
      let comment := String.join <| lines.map fun line =>
        let line := (line.replace "\r" "").trimAsciiEnd.toString
        "/// " ++ line ++ "\n"
      docs := docs.insert n comment
  let code := do
    let ir ← Emit.generate env roots options
    return (ir, ← publicCode module ir docs)
  let (ir, api, specs) ← match code with
    | .ok code => pure code
    | .error message => return .failure job.module Cli.Exit.content message
  let block := (job.data.block?.map (·.code ++ "\n")).getD ""
  let api := if api.isEmpty then "" else (api.drop 1).toString ++ "\n"
  let source := headerLines generatorVersion job.module (job.data.key? <|> job.data.block?.map (·.hash)) ++
    ir.head ++ block ++ api ++ ir.body
  let files ← {job.toCommon with output? := output?.map .file}.write source
  if let some group := job.typeGroup? then
    groups.modify (·.insert group (shareTypes file module.state shared))
  let entries := ir.entries.map fun (n, name) => ({lean := n.toString, name} : Function)
  let api := module.functions.map fun f => ({lean := f.source.toString, name := f.ident} : Function)
  let specs := specs.map fun (n, name) => ({lean := n.toString, name} : Function)
  return {
    module := job.module.toString, files, externs := ir.externs
    functions := ir.names.map fun n => {lean := n.toString, name := ir.method n}
    skipped := module.skipped.map fun (n, reason) => {name := n.toString, reason}
    data := Json.mkObj [("public", toJson api), ("specs", toJson specs), ("raw", toJson entries),
      ("defs", toJson ((sourceDefinitions env job.module).map (·.toString)))]}

end LeanZig
