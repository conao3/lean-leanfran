import LeanElixir

/-! Compares the arity of every function of the runtime with the declarations of Lean that use it. -/

open Lean LeanElixir

run_meta do
  let env ← getEnv
  let known : Std.HashMap String RuntimeExtern := runtimeExterns.foldl (fun m e => m.insert e.symbol e) {}
  let mut seen : Std.HashSet String := {}
  for (name, _) in env.constants.map₁ do
    let some sym := Leanfran.IRAnalysis.externSymbol env name | continue
    let some e := known[sym]? | continue
    let some (.extern _ ps ..) := IR.findEnvDecl env name | continue
    let arity := (ps.filter liveParam).size
    unless arity == e.arity do throwError "{name} passes {arity} arguments to {sym}, which takes {e.arity}"
    seen := seen.insert sym
  unless seen.size > 400 do throwError "only {seen.size} externs of the runtime have a declaration"
