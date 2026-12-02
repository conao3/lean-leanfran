module

public import Aeneas

/-! # Definitions of Rust's library in place of Aeneas's

`cargo leanfran translate` writes these names in the output of Aeneas where the definitions of
Aeneas do not return what Rust returns. -/

@[expose] public section

open Aeneas Aeneas.Std Result ScalarElab WP

namespace LeanRust

/-! ## The remainder of signed integers, which panics for the minimum and `-1` -/

def IScalar.rem {ty : IScalarTy} (x y : Std.IScalar ty) : Result (Std.IScalar ty) :=
  if x.val = Std.IScalar.min ty ∧ y.val = -1 then fail .integerOverflow else Std.IScalar.rem x y

instance {ty : IScalarTy} : HMod (Std.IScalar ty) (Std.IScalar ty) (Result (Std.IScalar ty)) where
  hMod x y := IScalar.rem x y

theorem IScalar.rem_eq {ty : IScalarTy} {x y : Std.IScalar ty}
    (hno : ¬(x.val = Std.IScalar.min ty ∧ y.val = -1)) : x % y = Std.IScalar.rem x y :=
  ite_eq_right hno

theorem IScalar.rem_spec {ty : IScalarTy} (x : Std.IScalar ty) {y : Std.IScalar ty} (hnz : y.val ≠ 0)
    (hno : ¬(x.val = Std.IScalar.min ty ∧ y.val = -1)) :
    x % y ⦃ z => (↑z : Int) = Int.tmod ↑x ↑y ⦄ := by
  rw [IScalar.rem_eq hno]
  exact Std.IScalar.rem_spec x hnz

iscalar @[step] theorem «%S».rem_spec (x : «%S») {y : «%S»} (hnz : y.val ≠ 0)
    (hno : ¬(x.val = «%S».min ∧ y.val = -1)) :
    x % y ⦃ z => (↑z : Int) = Int.tmod ↑x ↑y ⦄ :=
  IScalar.rem_spec x hnz (by scalar_tac)

/-- `checked_rem`. -/
def IScalar.checked_rem {ty : IScalarTy} (x y : Std.IScalar ty) : Option (Std.IScalar ty) :=
  Option.ofResult (IScalar.rem x y)

/-! ## Ranges of signed integers from the end, which go below one -/

def IScalarStep.backward_checked {ty : IScalarTy} (start : Std.IScalar ty) (n : Std.Usize) :
    Result (Option (Std.IScalar ty)) :=
  ok (Std.IScalar.tryMkOpt ty (start.val - n.val))

def IScalarStep {ty : IScalarTy} (inst : core.iter.range.Step (Std.IScalar ty)) :
    core.iter.range.Step (Std.IScalar ty) :=
  { inst with backward_checked := IScalarStep.backward_checked }

/-! ## `Vec::insert`, which takes the length as an index -/

def Vec.insert {α : Type u} (v : alloc.vec.Vec α) (i : Std.Usize) (x : α) : Result (alloc.vec.Vec α) :=
  if i.val ≤ v.length then
    if h : v.length < Usize.max then
      ok (.from (v.val.insertIdx i.val x) (List.length_insertIdx_le_succ.trans (Nat.succ_le_of_lt h)))
    else fail .maximumSizeExceeded
  else fail .panic

@[step] theorem Vec.insert_spec {α : Type u} (v : alloc.vec.Vec α) (i : Std.Usize) (x : α)
    (hi : i.val ≤ v.length) (hmax : v.length < Usize.max) :
    Vec.insert v i x ⦃ r => r.val = v.val.insertIdx i.val x ⦄ := by
  simp [Vec.insert, hi, hmax]

/-! ## `get_mut` of a range without an end, which replaces the elements from its start -/

def SliceIndexRangeFromUsizeSlice.get_mut {T : Type u} (r : core.ops.range.RangeFrom Std.Usize) (s : Slice T) :
    Result (Option (Slice T) × (Option (Slice T) → Slice T)) :=
  if r.start.val ≤ s.length then
    ok (some (s.drop r.start), fun s' =>
      match s' with
      | none => s
      | some s' => .from (s.val.setSlice! r.start.val s'.val) (by simp))
  else ok (none, fun _ => s)

def SliceIndexRangeFromUsizeSlice (T : Type u) :
    core.slice.index.SliceIndex (core.ops.range.RangeFrom Std.Usize) (Slice T) (Slice T) :=
  { core.slice.index.SliceIndexRangeFromUsizeSlice T with
    get_mut := SliceIndexRangeFromUsizeSlice.get_mut }

end LeanRust
