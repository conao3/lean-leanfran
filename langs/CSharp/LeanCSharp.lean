import LeanCSharp.EmitCSharp
import LeanCSharp.RuntimeExterns
import Leanfran.Module

open Lean Leanfran.Module

namespace LeanCSharp

def generatorVersion := "1"

/-- Namespaces that generated code refers to. A class with the same name would hide them. -/
def reservedNames : Array String := #["Leanfran", "System"]

def generate (job : Job Unit) : CoreM Summary := do
  let env ← getEnv
  let roots := if job.roots.isEmpty then defaultRoots env job.module else job.roots
  let targets := (roots.map (leanTarget env)).qsort Name.lt
  let ir ← match Emit.generate env targets runtimeExterns with
    | .ok ir => pure ir
    | .error msg => return .failure job.module 254 msg
  unless ir.bridges.isEmpty do
    return .failure job.module 254 "C# host replacements require bridge definitions"
  let stem := Leanfran.capitalizeIdent (Leanfran.componentString job.module)
  unless stem.front.isUpper && stem.toList.all (fun c => c.isAlphanum || c == '_') do
    return .failure job.module 254 "expected a C# identifier for the module name"
  if reservedNames.contains stem then
    return .failure job.module 254 s!"the C# class name {stem} is reserved"
  let source := generatedLine generatorVersion job.module ++
    "#nullable enable\n#pragma warning disable CS0219 // Lean IR can bind a value that no branch reads.\n" ++
    "#pragma warning disable CS1591 // The functions have no documentation comments.\n\npublic static class " ++ stem ++ " {\n" ++ ir.source ++ "}\n"
  let files ← match job.output? with
    | some output => do
      let file := match output with
        | .file path => path
        | .dir path => path / (stem ++ ".g.cs")
      if let some dir := file.parent then IO.FS.createDirAll dir
      IO.FS.writeFile file source
      pure #[file.toString]
    | none => do IO.print source; pure #[]
  return {module := job.module.toString, files, externs := ir.externs
          functions := ir.names.map fun n => {lean := n.toString, name := ir.method n}}

end LeanCSharp
