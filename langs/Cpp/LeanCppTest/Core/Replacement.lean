import LeanCppTest.Core.Replaced

/-! The C++ function `host::twice`, once in place of its spec and once called directly. -/

namespace LeanCppTest.Core.Replaced

@[extern "cpp:host::twice"]
def twiceHost (n : UInt64) : UInt64 := twice n

@[csimp] theorem twice_eq : @twice = @twiceHost := rfl

@[extern "cpp:host::describe"]
opaque describe (n : UInt64) (name : String) : String

def direct (n : UInt64) : UInt64 := (describe n "猫").length.toUInt64

end LeanCppTest.Core.Replaced
