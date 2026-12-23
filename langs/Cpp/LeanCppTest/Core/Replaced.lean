/-! Functions for `test-emit`. `LeanCppTest.Core.Replacement` replaces `twice`. -/

namespace LeanCppTest.Core.Replaced

/-- The spec of `host::twice`. -/
@[noinline] def twice (n : UInt64) : UInt64 := n + n

@[noinline] def caller (n : UInt64) : UInt64 := twice (n + 1) + 1

end LeanCppTest.Core.Replaced
