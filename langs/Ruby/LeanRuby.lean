import LeanRuby.EmitRuby
import LeanRuby.RuntimeExterns
import Leanfran.Module

open Lean Leanfran

namespace LeanRuby

def generatorVersion := "1"

def generate (job : Module.Job Unit) : CoreM Module.Summary := do
  let env ← getEnv
  let roots := if job.roots.isEmpty then Module.defaultRoots env job.module else job.roots
  let targets := roots.map (leanTarget env)
  let out ← ofExcept (Emit.generate env job.module generatorVersion targets runtimeExterns)
  let files ← match job.output? with
    | some output => do
      let file := match output with
        | .file path => path
        | .dir path => path / (snakeCase (componentString job.module) ++ ".rb")
      if let some dir := file.parent then IO.FS.createDirAll dir
      IO.FS.writeFile file out.source
      pure #[file.toString]
    | none => do IO.print out.source; pure #[]
  let functions := (roots.zip targets).map fun (root, target) =>
    ({lean := root.toString, name := out.method target} : Module.Function)
  return {module := job.module.toString, files, functions, externs := out.externs}

end LeanRuby
