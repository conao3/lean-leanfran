import LeanPython.Marshal

open Lean Meta LeanPython

namespace LeanPythonTest.Marshal

abbrev MaybeNat := Option Nat
abbrev Refined := { x : MaybeNat // x ≠ none }

#eval show MetaM Unit from do
  let describe := fun t => ((descOf t).run' {}).run { strip := .anonymous }
  for inner in [``MaybeNat, ``Refined, ``Unit] do
    let t ← mkAppM ``Option #[mkConst inner]
    let reason ← try
      discard <| describe t
      pure ""
    catch e => pure (← e.toMessageData.toString)
    unless reason.contains "ambiguous `Option`" do throwError "expected ambiguous payload for {t}: {reason}"
  let t ← mkAppM ``List #[mkConst ``MaybeNat]
  unless (← describe t) == .list (.option .nat) do throwError "unexpected list descriptor"

end LeanPythonTest.Marshal
