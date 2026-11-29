@[noinline] def Slow.count (n : Nat) : Nat := n + 1

def Slow.run (n : Nat) : Nat := Slow.count (Slow.count n)
