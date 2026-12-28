namespace Portable

@[extern "clj:leanfran-test.host/twice"]
opaque twice : Nat → Nat

def callHost (n : Nat) := twice n + 1
def wideNat (_ : Unit) : Nat := 9007199254740993
def wideInt (_ : Unit) : Int := -9007199254740993
def wideWord (_ : Unit) : UInt64 := 18446744073709551615
def signedWord (_ : Unit) : Int64 := -9223372036854775808
def wideSize (_ : Unit) : USize := 9007199254740993
def signedSize (_ : Unit) : ISize := -9007199254740993

end Portable
