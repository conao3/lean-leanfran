import Fixture.Bridge
import Fixture.Other

open Lean

def main (args : List String) : IO Unit := do
  let [kind, inputs] := args | throw (IO.userError "expected MODE INPUTS")
  let .ok (texts : Array String) := Json.parse inputs >>= fromJson?
    | throw (IO.userError "expected an array of strings")
  if kind == "numbers" then
    let values ← texts.mapM fun text => do
      let some n := text.toNat? | throw (IO.userError "expected decimal Nat")
      return #[toString (Fixture.Entry.add n n),
        toString (Fixture.Entry.difference (-Int.ofNat n) (Int.ofNat n)),
        Fixture.Entry.mix "青葉\x00" n true '🦋']
    IO.println (toJson values).compress
    return
  let f := if kind == "other" then checkDocument else Fixture.Entry.listRoundtrip
  IO.println (toJson (texts.map f)).compress
