import LeanJavaTest.Vectors
import LeanJavaTest.Depth

open LeanJavaTest

def main (args : List String) : IO UInt32 := do
  match args with
  | ["probe"] =>
    for thread in [:8] do
      for round in [:256] do
        IO.println (Vectors.render s!"thread-{thread}-round-{round}")
    IO.println (Vectors.probe 0)
    Vectors.byteProbe ⟨(Array.range 256).map Nat.toUInt8⟩
  | [mode, depth] =>
    let some n := depth.toNat? | return 2
    let result := match mode with
      | "self" => some (Depth.self n)
      | "mutual" => some (Depth.mutualCount n)
      | "cps" => some (Depth.cps n)
      | "chain" => some (Depth.chain n)
      | _ => none
    let some result := result | return 2
    IO.println result
  | _ => return 2
  return 0
