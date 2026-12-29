import Leanassay
import LeanVerilog.Netlist

open LeanVerilog LeanVerilog.Build

theorem bits_fit (n width : Nat) : bitsFor n ≤ width ↔ n < 2 ^ width := by
  by_cases h : n = 0
  case pos => simp [h, bitsFor, Nat.two_pow_pos]
  case neg =>
    simp only [bitsFor, beq_iff_eq, h, ↓reduceIte]
    exact Nat.log2_lt h

#assay bitsFor using bits_fit

theorem operand_count (op : Op) :
    op.operands.length = match op with
      | .input _ | .const _ => 0
      | .not _ | .slice .. | .replicate _ | .asSigned _ | .asUnsigned _ => 1
      | .mux .. => 3
      | _ => 2 := by
  cases op <;> rfl

theorem mux_order (c a b : Node) : (Op.mux c a b).operands = [c, a, b] := rfl

#assay Op.operands using operand_count mux_order
