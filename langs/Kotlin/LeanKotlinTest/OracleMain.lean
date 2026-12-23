import LeanKotlinTest.Complexity
import LeanKotlinTest.Depth
import LeanKotlinTest.Externs
import LeanKotlinTest.Vectors
import LeanKotlinTest.Wide

open LeanKotlinTest

/-- `tests/diff/Main.kt` and `tests/depth/Main.kt` print the same lines from the generated objects. -/
def main (args : List String) : IO UInt32 := do
  match args with
  | ["vectors"] =>
    for thread in [:8] do
      for round in [:256] do
        IO.println (Vectors.render thread.toUInt32 round.toUInt32)
    for text in Vectors.outputs do IO.println text
    for n in ([0, 1, 2, 131] : List UInt32) do
      IO.println s!"wide {Wide.wideCall n 9} {Wide.wideClosure n 0xffffffff} {Wide.chain n} {Wide.deep n} {Wide.deep (n * 3)}"
    IO.println s!"literal {Wide.literalSize} {Wide.literalHash} {Wide.literalByte 0} {Wide.literalByte 80006}"
  | ["externs"] => for text in Externs.cases do IO.println text.get
  | [mode, n] =>
    let some n := n.toNat? | return 2
    let some f := [("self", Depth.self), ("mutualCount", Depth.mutualCount), ("cps", Depth.cps), ("chain", Depth.chain),
      ("excessive", Depth.excessive), ("loop", Depth.loop), ("release", Depth.release)].lookup mode | return 2
    IO.println (f n.toUInt32)
  | _ => return 2
  return 0
