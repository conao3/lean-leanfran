import Lean

open Lean

namespace Leanfran.Module

/-- Imported entries are available even when the module loader skips extension initialization. -/
def instanceNames (env : Environment) (modules : Array Nat) : Std.HashSet Name := Id.run do
  let mut names := {}
  for idx in modules do
    for entry in Meta.instanceExtension.ext.getModuleEntries env idx do
      let inst := match entry with
        | .global i | .scoped _ i => i
      if let some n := inst.globalName? then names := names.insert n
  return names

def isSourceDecl (env : Environment) (c : Name) (includePrivate := false) : Bool :=
  (includePrivate || !isPrivateName c) && !(privateToUserName c).isInternalDetail &&
    ((declRangeExt.find? (level := .exported) env c).isSome ||
      (includePrivate && (declRangeExt.find? (level := .server) env c).isSome))

/-- Source definitions before any IR lookup or compiler simplification. -/
def sourceDefinitions (env : Environment) (mod : Name) : Array Name := Id.run do
  let some idx := env.getModuleIdx? mod | return #[]
  return env.header.moduleData[idx.toNat]!.constNames.filter fun c =>
    isSourceDecl env c && match env.find? c with
      | some (.defnInfo _) | some (.opaqueInfo _) => true
      | _ => false

def defaultRoots (env : Environment) (mod : Name) (includePrivate := false)
    (isInstance : Name → Bool := Meta.isInstanceCore env) : Array Name := Id.run do
  let some idx := env.getModuleIdx? mod | return #[]
  return env.header.moduleData[idx.toNat]!.constNames.filter fun c =>
    isSourceDecl env c includePrivate && !isAuxRecursor env c &&
      !isInstance c && !isInstance c.getPrefix && (IR.findEnvDecl env c).isSome

def declaredTypes (env : Environment) (idx : ModuleIdx) : Array Name :=
  env.header.moduleData[idx.toNat]!.constNames.filter fun c =>
    !isPrivateName c && !c.isInternalDetail && match env.find? c with
      | some (.inductInfo i) => i.numParams == 0
      | _ => false

end Leanfran.Module
