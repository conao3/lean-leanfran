def Same (n : Nat) : Nat := n + 1

def Same.twice (n : Nat) : Nat := Same (Same n)
