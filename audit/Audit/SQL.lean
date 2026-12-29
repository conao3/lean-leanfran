import Leanassay
import LeanSql.Ir

open LeanSql

theorem wrap_unsigned (w : Nat) (n : Int) :
    wrapInt w false n = n % 2 ^ w := rfl

theorem wrap_signed (w : Nat) (n : Int) :
    wrapInt w true n = Int.bmod n (2 ^ w) := rfl

#assay wrapInt using wrap_unsigned wrap_signed

theorem plain_iff (c : Char) :
    isPlainChar c = true ↔ 32 ≤ c.toNat ∧ c.toNat ≤ 126 ∧ c ≠ '\\' := by
  simp [isPlainChar, and_assoc]

theorem plain_limits :
    isPlainChar (Char.ofNat 31) = false ∧ isPlainChar (Char.ofNat 127) = false ∧
    isPlainChar (Char.ofNat 32) = true ∧ isPlainChar (Char.ofNat 126) = true ∧
    isPlainChar (Char.ofNat 92) = false := by decide

#assay isPlainChar using plain_iff plain_limits

theorem scalar_sort (s : BoundaryScalar) :
    s.sort = (match s with
      | .bool => .bool
      | .string | .enumeration .. => .string
      | _ => .int) := by
  cases s <;> rfl

#assay BoundaryScalar.sort using scalar_sort
