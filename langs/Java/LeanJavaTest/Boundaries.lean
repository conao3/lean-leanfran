namespace LeanJavaTest.Boundaries
structure Mixed where
  obj : Nat
  size : USize
  idx : ISize
  f : Float
  f32 : Float32
  flag : Bool
  cp : Char
  signed : Int16
def echo (x : Mixed) := x
def errors (x : Except Nat UInt64) := x
abbrev Small := { x : Nat // x < 3 }
def alias (x : Small) : Small := x
def fitLong (x : Fin 9223372036854775808) := x
def huge (x : Fin 9223372036854775809) := x
def zeroBound (x : Fin 0) := x

structure Cased where
  hashCode : Nat
structure CASED where
  toString : Nat
def cased1 (x : Cased) := x
def cased2 (x : CASED) := x
def unsupportedIO (x : Nat) : IO Nat := pure x
def bytes (x : ByteArray) : ByteArray := x

end LeanJavaTest.Boundaries
