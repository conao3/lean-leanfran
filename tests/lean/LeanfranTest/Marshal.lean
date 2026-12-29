import Leanfran.Doc
import Leanfran.Marshal.Decider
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
    let combined := mkAnd prop (mkAnd zero prop)
    unless (← schemaBounds {} s combined) == #[("maxLength", 0)] do
      throwError "unexpected combined length bound"
    let neg ← mkAppM ``LT.lt #[len, mkNatLit 0]
    unless (← schemaBound {} s neg).isNone do
      throwError "unexpected negative maxLength bound"
    let intLen ← mkAppM ``Int.ofNat #[len]
    let negMin ← mkAppM ``GE.ge #[intLen, mkIntLit (-3)]
    unless (← schemaBound fixedBounds s negMin).isNone do
      throwError "unexpected negative minLength bound"

open Leanfran.Doc

#guard normalize "\n \nFirst  \r\n\n  Next\t\n " == #["First", "", "  Next"]
#guard normalize " \n\t" == #[]
#guard lineComments "// " #["A", "B"] == "// A\n// B"
#guard blockComment #["/* x */"] == "/*\n/ * x * /\n*/"
#guard !(escapeDelimiters "\"\"\"\"").contains "\"\"\""

/-- A documented value. -/
def documented := 1

#eval show MetaM Unit from do
  unless (← docLines? (← getEnv) ``documented) == some #["A documented value."] do
    throwError "missing documentation"
  withLocalDeclD `x (mkConst ``Nat) fun x => do
    let lower ← mkAppM ``LE.le #[mkNatLit 2, x]
    let upper ← mkAppM ``LT.lt #[x, mkNatLit 8]
    let stronger ← mkAppM ``LE.le #[mkNatLit 4, x]
    let prop := mkAnd lower (mkAnd upper (mkAnd stronger lower))
    let (_, bounds) ← readProof { root := `Test, bounds := fixedBounds }
      .anonymous "Range" "mk" "valid" #[x] prop true
    unless bounds == #[(0, ("minimum", 4)), (0, ("exclusiveMaximum", 8))] do
      throwError "unexpected conjunction {bounds}"
    for opaqueProp in #[mkOr lower upper, mkNot prop, ← mkArrow lower upper] do
      unless (← schemaBounds fixedBounds x opaqueProp).isEmpty do
        throwError "unexpected bound inside {opaqueProp}"
  for (ty, view, lit) in #[(mkConst ``USize, ``USize.toNat, mkNatLit 3),
      (mkConst ``ISize, ``ISize.toInt, mkIntLit 3),
      (mkApp (mkConst ``Fin) (mkNatLit 5), ``Fin.val, mkNatLit 3)] do
    withLocalDeclD `x ty fun x => do
      let prop ← mkAppM ``LE.le #[← mkAppM view #[x], lit]
      unless (← schemaBounds fixedBounds x prop) == #[("maximum", 3)] do
        throwError "missing numeric view {view}"
  let name ← freshDeciderName `Test.decideOrder
  withLocalDeclD `x (mkConst ``Nat) fun x =>
    withLocalDeclD `y (mkConst ``Nat) fun y => do
      compileDecider name #[x, y] (← mkAppM ``LT.lt #[x, y])
  let inv : Invariant := { field := "ok", prop := "", decider := name, args := #[1, 0] }
  let (args, params) ← inspectDecider inv #["a", "b"] id
  unless args == #["b", "a"] && params.size == 2 do throwError "unexpected decider arguments"
  let ir := IR.findEnvDecl (← getEnv) inv.decider
  for (indices, decl) in #[(#[0], ir), (#[0, 2], ir), (#[0, 1], none)] do
    if let .ok _ := deciderArgs { inv with args := indices } #[1, 2] id decl then
      throwError "invalid decider accepted"

end LeanfranTest.Marshal
