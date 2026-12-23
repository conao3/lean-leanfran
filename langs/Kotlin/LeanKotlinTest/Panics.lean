/-! The native program computes its constants before `main`, where a panic prints a message and continues. The Kotlin
    object raises an exception, so only the Kotlin test uses this module. -/

namespace LeanKotlinTest.Panics

@[noinline] def table : Array Nat := #[1, 2]

@[noinline] def failing : Nat := table[table.size + 5]!

def panics (n : UInt32) : UInt32 := if n = 0 then table.size.toUInt32 else (failing + 1).toUInt32

end LeanKotlinTest.Panics
