import LeanKotlin.EmitKotlin
import LeanKotlin.RuntimeExterns

/-! Prints a Kotlin object whose functions call a replacement and the kept Lean definition. The command line does not
    write replacements yet. -/

open Lean LeanKotlin

def main : IO UInt32 := do
  initSearchPath (← findSysroot) [".lake/build/lib/lean"]
  let env ← importModules #[{module := `LeanKotlinTest.Replacement}] {}
  let run := `LeanKotlinTest.Replaced.run
  let other := `LeanKotlinTest.Replaced.other
  match Emit.generateWith env #[run, other] runtimeExterns (Leanfran.Csimp.replacements env "kotlin") with
  | .error e => IO.eprintln e; return 1
  | .ok ir =>
    let #[bridge] := ir.bridges | IO.eprintln "expected one bridge"; return 1
    let some original := ir.original run | IO.eprintln "no copy of the Lean definition"; return 1
    if (ir.original other).isSome then IO.eprintln "a copy without a replacement"; return 1
    if ir.packed run then IO.eprintln "one parameter does not need an array"; return 1
    IO.println "package leantest.replaced\n"
    for (name, as) in Emit.imports do IO.println s!"import {name} as Lf_{as}"
    IO.println s!"\npublic object Replaced \{"
    for (name, method) in [("run", ir.method run), ("original", original), ("other", ir.method other)] do
      IO.print (line 1 s!"public fun {name}(x: Lf_Int): Lf_Int = {method}(x)")
    IO.print (line 1 s!"internal fun {bridge.ident}(x: Lf_Any?, y: Lf_Any?): Lf_Any? = {bridge.host}(x, y)")
    IO.println (ir.code ++ "}")
    return 0
