import Fixture.Words

namespace Fixture.Entry

def listRoundtrip (text : String) : String :=
  if text.isEmpty then "" else Fixture.Words.prefixText ++ String.ofList text.toList

def wrong (n : Option Nat) : String := toString n

def add (a b : Nat) : Nat := a + b

def difference (a b : Int) : Int := a - b

def mix (s : String) (n : Nat) (b : Bool) (ch : Char) : String :=
  if b then s.push ch ++ toString n else s

def constant : UInt64 := 18446744073709551615

def bytes (xs : ByteArray) (x : UInt8) : ByteArray := xs.push x

def floats (xs : FloatArray) (x : Float) : FloatArray := xs.push x

def flag (b : Bool) : Bool := !b

def character (c : Char) : Char := c

def signed (x : Int64) : Int64 := x

def fixed (a : UInt8) (b : UInt16) (c : UInt32) (d : UInt64)
    (e : Int8) (f : Int16) (g : Int32) (h : Int64) (i : USize) : String :=
  s!"{a},{b},{c},{d},{e},{f},{g},{h},{i}"

def rounded (x : Float32) : Float32 := x

def implicitArg {n : Nat} (s : String) : String := s ++ toString n

def inIO (s : String) : IO String := pure s

@[extern "lean_string_append"]
opaque custom (a b : String) : String

def withExtern (s : String) : String := custom s s

initialize initializedText : String ← pure "initialized by IO"

def withInitializer (s : String) : String := initializedText ++ s

end Fixture.Entry

-- Sorts before Entry and shares the same short name.
def Fixture.Alternate.listRoundtrip (s : String) : String := s

def Fixture.Extra.label (s : String) : String := "extra:" ++ s
