namespace LeanJavaTest.Unsupported

@[extern "lean_java_missing_alpha"] opaque alpha (n : Nat) : Nat
@[extern "lean_java_missing_beta"] opaque beta (n : Nat) : Nat

def run (n : Nat) : Nat := alpha n + beta n

end LeanJavaTest.Unsupported
