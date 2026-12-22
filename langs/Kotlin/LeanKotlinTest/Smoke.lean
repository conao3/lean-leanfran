namespace LeanKotlinTest.Smoke

def add (a b : UInt32) : UInt32 := a + b

/-- The mask is above 2^31, so it is not a Kotlin `Int` literal. -/
def mix (value : UInt32) : UInt32 := (value ^^^ 0x9e3779b9) * 0xfffffffb

@[noinline] def larger (a b : UInt32) : UInt32 := if a < b then b else a

/-- Parameters named by a hard keyword and by a member of the generated file. -/
def clamp («val» f0 : UInt32) : UInt32 := larger (larger «val» 10) f0 / 3

def limit : UInt32 := 0x80000000

/-- Outside the types of this stage. -/
def natural (n : Nat) : Nat := n + 1

end LeanKotlinTest.Smoke
