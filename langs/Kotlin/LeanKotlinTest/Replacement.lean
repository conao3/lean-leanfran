import LeanKotlinTest.Replaced

namespace LeanKotlinTest.Replaced

@[extern "kotlin:leantest.replaced.Host.total"] def hostTotal (x y : Nat) : Nat := x + y

@[csimp] theorem total_eq : @total = @hostTotal := rfl

end LeanKotlinTest.Replaced
