@[extern "leanfran_no_such_function"] opaque Broken.call (n : Nat) : Nat

def Broken.run (n : Nat) : Nat := Broken.call n
