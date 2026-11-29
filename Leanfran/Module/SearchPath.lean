import Lean.Environment
import Lean.Util.Path

open Lean System

namespace Leanfran.Module

def missingOlean (module : Name) : String :=
  s!"no .olean for {module} in the search path"

def distinct (modules : Array Name) : Array Name :=
  modules.foldl (fun out m => if out.contains m then out else out.push m) #[]

def importAll (searchPath : Array FilePath) (modules : Array Name) (loadExts := true)
    (sysroot? : Option FilePath := none) : IO (Except Name Environment) := do
  initSearchPath (← sysroot?.getDM findSysroot) searchPath.toList
  let path ← searchPathRef.get
  let modules := distinct modules
  for m in modules do
    let found ← match ← path.findWithExt "olean" m with
      | some file => file.pathExists
      | none => pure false
    unless found do return .error m
  .ok <$> importModules (modules.map fun m => {module := m}) {} (trustLevel := 1024) (loadExts := loadExts)

end Leanfran.Module
