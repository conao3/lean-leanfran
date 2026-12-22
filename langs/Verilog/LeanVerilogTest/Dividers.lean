import LeanVerilogTest.Operations

/-! Combinational dividers that need `--allow-comb-div`. -/

namespace Dividers

open Vectors (Division)

def divideU32 (a b : UInt32) : Division UInt32 := ⟨a / b, a % b⟩
def divideI32 (a b : Int32) : Division Int32 := ⟨a / b, a % b⟩
def quotientU64 (a b : UInt64) : UInt64 := a / b
def remainderU64 (a b : UInt64) : UInt64 := a % b
def quotientI64 (a b : Int64) : Int64 := a / b
def remainderI64 (a b : Int64) : Int64 := a % b

def checkedDiv (a b : UInt32) : Option UInt32 := if b == 0 then none else some (a / b)

end Dividers
