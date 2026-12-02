import Leanfran.Embed.Lock

open Lean System

/-! The modules `Lean<X>Csimp`, whose `@[csimp]` lemmas make the generated code call the functions of
the language that prove to compute a spec of a block. -/

namespace Leanfran.Embed.Csimp

/-- The replacements of the lock that the generated code applies: those of the obligations that
    `status` prints as `proved`, and of the first function by id when several replace one spec. -/
def applied (backend : Backend) (root : FilePath) (scan : Scan) (saved : LockSection) : IO (Array Csimp) := do
  let functions := (saved.functions.filter (inScope scan.scope ·.source)).qsort (·.id < ·.id)
  if scan.functionsError.isSome || functions.all (·.csimp.isEmpty) then return #[]
  let .ok proofs ← Verify.proofSources root | return #[]
  unless saved.inputs == (← Verify.inputs backend scan proofs) do return #[]
  let proved : Std.HashSet (String × Option String) := .ofList <|
    (Verify.functionRows backend scan functions true).toList.filterMap fun r =>
      if r.status == .proved then some (r.id, r.label?) else none
  let mut found : Array Csimp := #[]
  for f in functions do
    for c in f.csimp do
      if proved.contains (f.id, some c.label) && !found.any (·.spec == c.spec) then found := found.push c
  return found

/-- A module of the lemmas of one module of specs, which `block?` is if a block is the module. -/
structure Module where
  block? : Option String
  name : String
  file : WorkspaceFile

private def lemma (lib : String) (c : Csimp) : String :=
  s!"@[extern {(Json.str c.extern).compress}]\ndef {lib}.{c.spec} := @_root_.{c.spec}\n\n" ++
    s!"@[csimp] theorem {lib}.{c.spec}.csimp :\n    @_root_.{c.spec} = @{lib}.{c.spec} := rfl\n"

/-- The modules of `applied` for the blocks of `scan`. A spec of a block that `scan` does not have has no module. -/
def modules (backend : Backend) (scan : Scan) (applied : Array Csimp) : Array Module := Id.run do
  let mut names : Array String := #[]
  for c in applied do unless names.contains c.module do names := names.push c.module
  let mut found := #[]
  for name in names.qsort (· < ·) do
    let block? := scan.blocks.find? (·.module.toName == name.toName)
    let parts := name.toName.components.map fun part => part.toString (escape := false)
    if block?.isNone && parts.head?.any backend.modules.contains then continue
    let path := (block?.map (·.path)).getD ("/".intercalate parts ++ ".lean")
    let lemmas := (applied.filter (·.module == name)).qsort (·.spec < ·.spec) |>.map (lemma backend.csimp)
    found := found.push {
      block? := block?.map (·.name), name := s!"{backend.csimp}.{name}"
      file := {path := s!"{backend.csimp}/{path}", text := s!"import {name}\n\n" ++ "\n".intercalate lemmas.toList}}
  return found

/-- The files of the library `Lean<X>Csimp`: the modules, and the root that imports all of them. -/
def files (backend : Backend) (modules : Array Module) : Array WorkspaceFile :=
  let root := String.join (modules.toList.map fun m => s!"import {m.name}\n")
  modules.map (·.file) |>.push {path := s!"{backend.csimp}.lean", text := if root.isEmpty then "\n" else root}

/-- The hash of the modules that the code of `block` depends on, empty without one: the modules of the
    blocks that its `uses` reach and of the specs of other packages. The models of the functions reach any block. -/
def support (scan : Scan) (modules : Array Module) (block : Block) : IO String := do
  let reached := scan.closure block
  let models := reached.any (·.needsModels)
  let used := modules.filter fun m => models || m.block?.all fun name => reached.any (·.name == name)
  if used.isEmpty then return "" else filesHash (used.map (·.file))

def supports (scan : Scan) (modules : Array Module) (blocks : Array Block) : IO (Array (String × String)) :=
  blocks.mapM fun block => return (block.name, ← support scan modules block)

end Leanfran.Embed.Csimp
