import LeanClj.EmitClj

open Lean Meta LeanClj

namespace LeanCljTest.Marshal

structure Invalid where
  n : Nat
  h : ∀ m : Nat, m ≤ n

abbrev Nested := { x : Invalid // x.n < 10 }
abbrev InvalidSubtype := { n : Nat // ∀ m : Nat, m ≤ n }

#eval show MetaM Unit from do
  for name in [``Invalid, ``Nested, ``InvalidSubtype] do
    let reason ← try
      discard <| (descOf (mkConst name)).run {}
      pure ""
    catch e => pure (← e.toMessageData.toString)
    unless reason.contains "Decidable" do throwError "expected missing decision procedure for {name}: {reason}"

end LeanCljTest.Marshal
