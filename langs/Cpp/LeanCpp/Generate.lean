import LeanCpp.Marshal
import Leanfran.Header
import Leanfran.Module

/-! The C++ module of a Lean module. -/

open Lean Leanfran
open Leanfran.Module (Function Job Summary)

namespace LeanCpp

def generatorVersion : String := "2"

/-- The embedded block that a module belongs to. -/
structure BlockInfo where
  name : String
  hash : String
  /-- The text of the block, or `none` for a job that does not have it. -/
  source? : Option String := none
  deriving Inhabited

/-- A C++ function that replaces its spec in the generated code. -/
structure HostFunction where
  /-- The header that declares the function, from the output directory. -/
  header : String
  params : Array String
  result : String
  deriving Inhabited, FromJson, ToJson

structure Options where
  /-- The name of the two files without the extension. -/
  stem : String := ""
  block? : Option BlockInfo := none
  /-- The specs that the random tests of the block call. -/
  specs : Array String := #[]
  /-- The functions that may replace specs, by their qualified names. -/
  hosts : Array (String × HostFunction) := #[]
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

/-- The definitions of the bridges of `ir`, and the headers that they need. The cast fixes the type of the function,
    so that a change of its declaration stops the compiler until `sync` runs. -/
private def bridges (env : Environment) (hosts : Array (String × HostFunction)) (ir : Emit.Output) :
    Except String (String × Array String) := do
  let mut text := ""
  let mut headers := #[]
  for (spec, i, name) in ir.bridges do
    let some (_, host) := hosts.find? (·.1 == name)
      | throw s!"{spec} is replaced by the C++ function {name}, which the job does not describe"
    let some decl := IR.findEnvDecl env spec | throw s!"no IR for {spec}"
    let params := decl.params.filter Emit.liveParam
    unless params.size == host.params.size do throw s!"{spec} and the C++ function {name} have different parameters"
    let types ← params.mapM (Emit.typeName ·.ty)
    let result ← Emit.typeName decl.resultType
    let args := host.params.mapIdx fun i type => if type == "bool" then s!"a{i} != 0" else s!"static_cast<{type}>(a{i})"
    let names := types.mapIdx fun i type => s!"{type} a{i}"
    text := text ++ s!"\n{result} bridge{i}({Emit.joinArgs names}) noexcept \{\n" ++
      s!"    constexpr auto host = static_cast<{host.result} (*)({Emit.joinArgs host.params}) noexcept>(\n        &::{name});\n" ++
      s!"    return static_cast<{result}>(host({Emit.joinArgs args}));\n}\n"
    unless headers.contains host.header do headers := headers.push host.header
  return (if text.isEmpty then "" else "\nnamespace {\n" ++ text ++ "\n} // namespace\n", headers.qsort (· < ·))

private def publicDocs (m : Marshal.PublicModule) : CoreM (Std.HashMap Name String) := do
  let mut docs : Std.HashMap Name String := {}
  for n in (m.state.types.map fun t => t.lean) ++ (m.functions.map fun f => f.source) do
    if let some doc ← Lean.findDocString? (← getEnv) n then
      let lines := doc.trimAscii.toString.splitOn "\n"
      let comment := String.join <| lines.map fun line =>
        let line := (line.replace "\r" "").trimAsciiEnd.toString
        "/// " ++ line ++ (if line.endsWith "\\" then " ." else "") ++ "\n"
      docs := docs.insert n comment
  return docs

/-- The name of the header of the specs of a block, without its extension. -/
def specStem (stem : String) : String := s!"leanfran_spec_{stem}"

/-- Writes the specs of the random tests, `spec_<i>` for each of `names`. They run the Lean bodies of the replaced
    functions. A name without a function that C++ can call is a `NoSpec`. -/
private def generateSpecs (job : Job Options) (ns stem : String) (dir : System.FilePath) (first : String) :
    CoreM (Array String) := do
  let env ← getEnv
  let origin : Marshal.Origin := { ns := s!"{ns}::leanfran_spec", header := specStem stem ++ ".hpp" }
  let known := job.data.specs.map String.toName
  let roots := known.foldl (init := #[]) fun all n =>
    if all.contains n || !env.contains n || (IR.findEnvDecl env (Marshal.leanTarget env n)).isNone then all else all.push n
  let m ← (Marshal.collectPublic job.module (job.namespace?.getD job.module) #[] (roots.qsort Name.lt) origin).run'
  let codes ← if m.functions.any (·.sig.io) then (Marshal.ioErrorCodes).run' else pure #[]
  let docs ← publicDocs m
  let files := Marshal.publicSource generatorVersion origin m codes docs
  let targets := m.functions.map (·.target.name) ++ files.deciders.map (·.2)
  let ir ← match Emit.generate env targets runtimeExterns (specs := true) (methods := false) with
    | .ok ir => pure ir
    | .error message => throwError message
  let aliases := known.mapIdx fun i n =>
    match m.functions.find? (·.source == n) with
    | some f => s!"// Lean: {n}\ninline constexpr auto &spec_{i} = {f.ident};\n"
    | none =>
      let reason := ((m.skipped.find? (·.1 == n)).map (s!"{n}: {·.2}")).getD
        (if env.contains n then s!"{n} has no compiled code" else s!"unknown Lean function {n}")
      s!"inline constexpr ::leanfran::testing::NoSpec spec_{i}\{{Marshal.quoted reason}};\n"
  let last := "\n#endif\n"
  let header := files.header "#include <leanfran/testing.hpp>\n\n"
  let header := (header.dropEnd last.length).toString ++ s!"\nnamespace {origin.ns} \{\n\n" ++ String.join aliases.toList ++
    s!"\n} // namespace {origin.ns}\n" ++ last
  let paths := #[dir / origin.header, dir / (specStem stem ++ ".cpp")]
  IO.FS.writeFile paths[0]! (first ++ header)
  IO.FS.writeFile paths[1]! (first ++ files.source {ir with method := ir.original})
  return paths.map (·.toString)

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
  let docs ← publicDocs m
  let files := Marshal.publicSource generatorVersion origin m codes docs
  let targets := m.functions.map (·.target.name) ++ files.deciders.map (·.2)
  let ir ← match Emit.generate (← getEnv) targets runtimeExterns with
    | .ok ir => pure ir
    | .error message => return ← failure message
  let (bridgeText, hostHeaders) ← match bridges (← getEnv) job.data.hosts ir with
    | .ok found => pure found
    | .error message => return ← failure message
  let first := "// " ++ (Header.mk "cpp" generatorVersion job.module.toString).text ++ "\n"
  let block := (job.data.block?.map blockSource).getD ""
  let header := dir / (stem ++ ".hpp")
  let source := dir / (stem ++ ".cpp")
  IO.FS.createDirAll dir
  IO.FS.writeFile header (first ++ files.header block)
  let own := s!"#include \"{origin.header}\"\n"
  let text := files.source {ir with source := ir.source ++ bridgeText}
  IO.FS.writeFile source (first ++ text.replace own
    (own ++ String.join (hostHeaders.toList.map (s!"#include \"{·}\"\n"))))
  let specFiles ← if job.data.specs.isEmpty then pure #[] else generateSpecs job ns stem dir first
  if let some group := job.typeGroup? then
    sharedTypes.modify (·.insert group (Marshal.shareTypes origin m.state shared))
  let api := m.functions.map fun f => ({ lean := f.source.toString, name := f.ident } : Function)
  return {
    module := job.module.toString, files := #[header.toString, source.toString] ++ specFiles, externs := ir.externs
    functions := ir.names.map fun n => { lean := n.toString, name := ir.method n }
    skipped := m.skipped.map fun (n, reason) => { name := n.toString, reason }
    data := Json.mkObj [("public", toJson api), ("path", toJson ns)] }

end LeanCpp
