import LeanSwift.EmitSwift
import LeanSwift.RuntimeExterns
import Leanfran.Module

open Lean Leanfran.Module

namespace LeanSwift

def generatorVersion := "1"

def generate (job : Job Unit) : CoreM Summary := do
  let env ← getEnv
  let roots := if job.roots.isEmpty then defaultRoots env job.module else job.roots
  let targets := (roots.map (leanTarget env)).qsort Name.lt
  let ir ← match Emit.generate env targets runtimeExterns with
    | .ok ir => pure ir
    | .error msg => return .failure job.module 254 msg
  unless ir.bridges.isEmpty do
    return .failure job.module 254 "Swift host replacements require bridge definitions"
  let stem := Leanfran.capitalizeIdent (Leanfran.componentString job.module)
  unless stem.front.isUpper && stem.toList.all (fun c => c.isAlphanum || c == '_') do
    return .failure job.module 254 "expected a Swift identifier for the module name"
  let source := generatedLine generatorVersion job.module ++ "\nimport Leanfran\n\npublic enum " ++
    stem ++ " {\n" ++ ir.source ++ "}\n"
  let files ← match job.output? with
    | some output => do
      let file := match output with
        | .file path => path
        | .dir path => path / (stem ++ ".swift")
      if let some dir := file.parent then IO.FS.createDirAll dir
      IO.FS.writeFile file source
      pure #[file.toString]
    | none => do IO.print source; pure #[]
  return {module := job.module.toString, files, externs := ir.externs
          functions := ir.names.map fun n => {lean := n.toString, name := ir.method n}}

end LeanSwift
