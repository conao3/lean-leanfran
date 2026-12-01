import Lean.Elab.Frontend
import Lean.Util.Path

open Lean System

namespace Leanfran.Check

/-- A module with a file that Lean rejects. -/
structure RejectedModule where
  name : Name
  file : FilePath

private unsafe def allowInitializersUnsafe : IO Unit := enableInitializersExecution

@[implemented_by allowInitializersUnsafe]
private opaque allowInitializers : IO Unit

/-- Writes the `.olean` file of the declarations of the module that Lean accepts. Returns `false` when Lean
    cannot read the imports of the module. -/
def RejectedModule.elaborate (m : RejectedModule) : IO Bool := do
  let some path ← (← searchPathRef.get).findWithExt "olean" m.name | return false
  let input := Parser.mkInputContext (← IO.FS.readFile m.file) m.file.toString
  let (header, state, messages) ← Parser.parseHeader input
  if Elab.HeaderSyntax.isModule header then return false
  allowInitializers
  let (env, messages) ← Elab.processHeader header {} messages input (mainModule := m.name)
  if messages.hasErrors then return false
  let result ← Elab.IO.processCommands input state (Elab.Command.mkState env messages {})
  if let some parent := path.parent then IO.FS.createDirAll parent
  writeModule result.commandState.env path
  allowInitializers
  return true

def isErrorSorry (e : Expr) : Bool :=
  (e.find? fun e => e.isAppOf ``sorryAx && e.isSyntheticSorry).isSome

/-- Whether the declaration, or one that it uses in the modules, has an error. -/
def hasError (env : Environment) (modules : NameSet) (name : Name) : Bool := Id.run do
  let mut todo := [name]
  let mut seen : NameSet := {}
  while let n :: rest := todo do
    todo := rest
    if seen.contains n then continue
    seen := seen.insert n
    let some index := env.getModuleIdxFor? n | continue
    unless modules.contains env.header.moduleNames[index.toNat]! do continue
    let some info := env.find? n | continue
    if isErrorSorry info.type || (info.value? (allowOpaque := true)).any isErrorSorry then return true
    todo := info.getUsedConstantsAsSet.toList ++ todo
  return false

end Leanfran.Check
