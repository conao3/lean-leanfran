import LeanDart

/-! Compares the types of every function of the runtime with the declarations of Lean that use it. -/

open Lean LeanDart

run_meta do
  let env ← getEnv
  let known : Std.HashMap String RuntimeExtern := runtimeExterns.foldl (fun m e => m.insert e.symbol e) {}
  unless known.size == runtimeExterns.size do throwError "a symbol has two entries"
  let mut seen : Std.HashSet String := {}
  let mut failures := #[]
  for (name, _) in env.constants.map₁ do
    let some symbol := Leanfran.IRAnalysis.externSymbol env name | continue
    let some e := known[symbol]? | continue
    let some (.extern _ ps result _) := IR.findEnvDecl env name | continue
    seen := seen.insert symbol
    let params := (ps.filter liveParam).map (dartType ·.ty)
    unless params == e.params && dartType result == e.result do
      failures := failures.push s!"{name} : {repr params} → {repr (dartType result)}, but {symbol} : {repr e.params} → {repr e.result}"
  for e in runtimeExterns do
    unless seen.contains e.symbol do failures := failures.push s!"no declaration of Lean uses {e.symbol}"
  unless failures.isEmpty do
    let message := "\n".intercalate failures.toList
    throwError message
