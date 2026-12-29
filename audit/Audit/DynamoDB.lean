import Leanassay
import LeanDynamo.Condition

namespace LeanDynamo.CmpOp

def holds (op : CmpOp) (a b : Int) : Bool :=
  match op with
  | .eq => a == b
  | .ne => a != b
  | .lt => decide (a < b)
  | .le => decide (a ≤ b)
  | .gt => decide (a > b)
  | .ge => decide (a ≥ b)

theorem negate_spec (op : CmpOp) (a b : Int) :
    holds op.negate a b = !holds op a b := by
  cases op <;> apply Bool.eq_iff_iff.mpr <;> simp [negate, holds] <;> omega

theorem flip_spec (op : CmpOp) (a b : Int) :
    holds op.flip a b = holds op b a := by
  cases op <;> apply Bool.eq_iff_iff.mpr <;> simp [flip, holds] <;> omega

end LeanDynamo.CmpOp

open LeanDynamo.CmpOp

#assay negate LeanDynamo.CmpOp.flip using negate_spec flip_spec

open LeanDynamo

theorem below_spec (a b : Range) :
    a.below b = (match a.hi?, b.lo? with
      | some x, some y => decide (x < y)
      | _, _ => false) := by
  cases a with
  | mk _ hi =>
    cases b with
    | mk lo _ => cases hi <;> cases lo <;> rfl

theorem atMost_spec (a b : Range) :
    a.atMost b = (match a.hi?, b.lo? with
      | some x, some y => decide (x ≤ y)
      | _, _ => false) := by
  cases a with
  | mk _ hi =>
    cases b with
    | mk lo _ => cases hi <;> cases lo <;> rfl

#assay Range.below Range.atMost using below_spec atMost_spec
