namespace LeanKotlinTest.Unsupported

@[extern "lean_kotlin_missing"] opaque missing (n : UInt32) : UInt32

def unknownExtern (n : UInt32) : UInt32 := missing n + 1

partial def recursion (n : UInt32) : UInt32 := if n == 0 then 0 else recursion (n - 1)

def throughNat (n : UInt32) : UInt32 := n.toNat.toUInt32

end LeanKotlinTest.Unsupported
