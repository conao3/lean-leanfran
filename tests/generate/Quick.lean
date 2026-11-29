import Slow

@[noinline] def Quick.count (n : Nat) : Nat := 1 + n

@[csimp] theorem Quick.count_eq : @Slow.count = @Quick.count := by
  funext n; simp [Slow.count, Quick.count, Nat.add_comm]
