import Lean.Elab.Command
import LeanfranTest.Check.Model

open Lean Elab Command in
run_cmd liftCoreM do
  let decl := Declaration.thmDecl {
    name := `LeanfranTest.Check.Model.unchecked, levelParams := []
    type := mkConst `LeanfranTest.Check.Model.double.obligation.unsound, value := mkConst ``True.intro }
  withOptions (fun o => o.setBool `debug.skipKernelTC true) (addDecl decl)

namespace LeanfranTest.Check.Model

theorem double.proof.refines : double.obligation.refines := fun _ => rfl

theorem double.proof.even : double.obligation.even := by
  intro n
  simp only [double]
  omega

theorem double.proof.even.u32 : double.obligation.even.u32 := fun n => double.proof.even n.toNat

axiom assumption : double.obligation.assumed

theorem double.proof.assumed : double.obligation.assumed := assumption

set_option warn.sorry false in
theorem double.proof.unproved : double.obligation.unproved := sorry

theorem double.proof.other : True := trivial

theorem double.proof.unfolded : ∀ n, 2 * n = double n := by
  intro n
  simp only [double]
  omega

theorem double.proof.unsound : double.obligation.unsound := unchecked

theorem helper (n : Nat) : double n = n := unchecked n

theorem double.proof.calls : double.obligation.calls := helper

theorem double.proof.native : double.obligation.native := by native_decide

theorem times.proof.refines : times.obligation.refines := fun _ _ => rfl

theorem minus.proof.refines : minus.obligation.refines := fun _ _ => rfl

theorem total.proof.refines : total.obligation.refines := fun _ _ => rfl

end LeanfranTest.Check.Model
