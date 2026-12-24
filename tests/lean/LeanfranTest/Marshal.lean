import Leanfran.Marshal.Invariant
import Leanfran.Marshal.Signature

open Lean Meta Leanfran.Marshal

namespace LeanfranTest.Marshal

def aliases (a_b aB : Nat) : Nat := a_b + aB

#eval show MetaM Unit from do
  let (args, _, io) ← valueSignature ``aliases 2 { ident := Leanfran.camelJoin } (fun t => pure t)
  let #[.value "aB" _, .value "aB1" _] := args | throwError "unexpected parameter names"
  if io then throwError "unexpected IO signature"
  unless (← fixedLiteral (mkConst ``UInt8) 256) == some 0 &&
      (← fixedLiteral (mkConst ``Int8) 128) == some (-128) do
    throwError "unexpected fixed-width literal"
  withLocalDeclD `x (mkConst ``Nat) fun x => do
    let prop ← mkAppM ``LT.lt #[mkNatLit 2, x]
    let (inv, bounds) ← readProof { root := `Test, bounds := fixedBounds }
      .anonymous "Ticket" "mk" "valid" #[x] prop true
    unless inv.args == #[0] && bounds == #[(0, ("exclusiveMinimum", 2))] do
      throwError "unexpected reversed comparison {bounds}"
    let other ← mkAppM ``LE.le #[x, x]
    unless (← boundOf {} x other).isNone do throwError "nonliteral bound"
  withLocalDeclD `s (mkConst ``String) fun s => do
    let len ← mkAppM ``String.length #[s]
    let prop ← mkAppM ``LT.lt #[len, mkNatLit 4]
    unless (← schemaBound {} s prop) == some ("maxLength", 3) do
      throwError "unexpected strict length bound"
    let zero ← mkAppM ``LT.lt #[len, mkNatLit 1]
    unless (← schemaBound {} s zero) == some ("maxLength", 0) do
      throwError "unexpected zero maxLength bound"
    let neg ← mkAppM ``LT.lt #[len, mkNatLit 0]
    unless (← schemaBound {} s neg).isNone do
      throwError "unexpected negative maxLength bound"
    let intLen ← mkAppM ``Int.ofNat #[len]
    let negMin ← mkAppM ``GE.ge #[intLen, mkIntLit (-3)]
    unless (← schemaBound fixedBounds s negMin).isNone do
      throwError "unexpected negative minLength bound"

end LeanfranTest.Marshal
