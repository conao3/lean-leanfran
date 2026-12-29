import Leanassay
import LeanCLib.C

open C

theorem signed_byte_limits :
    C.checked Int8 .signedOverflow (-129) = .error .signedOverflow ∧
    C.checked Int8 .signedOverflow (-128) = .ok (-128) ∧
    C.checked Int8 .signedOverflow 127 = .ok 127 ∧
    C.checked Int8 .signedOverflow 128 = .error .signedOverflow :=
  ⟨rfl, rfl, rfl, rfl⟩

#assay C.checked using signed_byte_limits

theorem shift_count_spec (width : Nat) (count : Int) :
    C.shiftCount width count =
      if count < 0 ∨ Int.ofNat width ≤ count then .error .shiftOutOfRange else .ok count.toNat := by
  unfold C.shiftCount
  split <;> split <;> first | rfl | omega

#assay C.shiftCount using shift_count_spec
