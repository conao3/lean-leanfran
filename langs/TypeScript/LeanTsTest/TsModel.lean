import LeanTsLib.Ts

namespace LeanTsTest.TsModel

def indexInt (xs : List Int) (i : Int) : Option Int := Ts.index xs i

def getInt (xs : List Int) (i : Int) : Except Ts.Exc Int := Ts.get xs i

def unwrapInt (o : Option Int) : Except Ts.Exc Int := Ts.unwrap o

def floorDiv (a b : Int) : Except Ts.Exc Int := Ts.floorDiv a b

def truncDiv (a b : Int) : Except Ts.Exc Int := Ts.truncDiv a b

def rem (a b : Int) : Except Ts.Exc Int := Ts.rem a b

def bigDiv (a b : Int) : Except Ts.Exc Int := Ts.bigDiv a b

def bigRem (a b : Int) : Except Ts.Exc Int := Ts.bigRem a b

def safe (n : Int) : Except Ts.Exc Int := Ts.safe n

def toNat (n : Int) : Except Ts.Exc Nat := Ts.toNat n

def range (a b : Int) : List Int := Ts.range a b

def abs (a : Int) : Int := Ts.abs a

def lengthInt (xs : List Int) : Int := Ts.length xs

def strLength (s : String) : Int := Ts.strLength s

def strLt (s t : String) : Bool := Ts.strLt s t

def strLe (s t : String) : Bool := Ts.strLe s t

def strGt (s t : String) : Bool := Ts.strGt s t

def strGe (s t : String) : Bool := Ts.strGe s t

def strEq (s t : String) : Bool := s == t

def append (s t : String) : String := s ++ t

def listIncludes (xs : List String) (s : String) : Bool := xs.contains s

def startsWith (s t : String) : Bool := Ts.startsWith s t

def endsWith (s t : String) : Bool := Ts.endsWith s t

def includes (s t : String) : Bool := Ts.includes s t

def strInt (n : Int) : String := Ts.strInt n

def strBool (b : Bool) : String := Ts.strBool b

def error (name message : String) : Except Ts.Exc Int := throw (Ts.Exc.error name message)

end LeanTsTest.TsModel
