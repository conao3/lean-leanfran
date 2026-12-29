import Leanassay
import LeanCppLib.Cpp

open Cpp

theorem signed_byte_limits :
    Cpp.checked Int8 (-129) = .error .signedOverflow ∧
    Cpp.checked Int8 (-128) = .ok (-128) ∧
    Cpp.checked Int8 127 = .ok 127 ∧
    Cpp.checked Int8 128 = .error .signedOverflow :=
  ⟨rfl, rfl, rfl, rfl⟩

#assay Cpp.checked using signed_byte_limits

theorem shift_count_spec (width : Nat) (count : Int) :
    Cpp.shiftCount width count =
      if count < 0 ∨ Int.ofNat width ≤ count then .error .invalidShift else .ok count.toNat := by
  unfold Cpp.shiftCount
  split <;> split <;> first | rfl | omega

#assay Cpp.shiftCount using shift_count_spec
