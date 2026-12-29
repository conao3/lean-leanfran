import Leanassay
import LeanCSharpLib.CSharp

open CSharp

theorem byte_ok (n : Int) (h : 0 ≤ n ∧ n < 256) :
    checked (α := UInt8) n = .ok (UInt8.ofNat n.toNat) :=
  checked_ok h

theorem byte_limits :
    checked (α := UInt8) (-1) = .error .overflow ∧
    checked (α := UInt8) 0 = .ok 0 ∧
    checked (α := UInt8) 255 = .ok 255 ∧
    checked (α := UInt8) 256 = .error .overflow :=
  ⟨rfl, rfl, rfl, rfl⟩

#assay checked using byte_ok byte_limits

theorem div_zero (x : UInt32) : CSharp.div x 0 = .error .divideByZero := rfl

#assay CSharp.div using u32_div_ok u64_div_ok div_zero
