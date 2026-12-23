/-! Compiled by `maint/Kotlin/test-{boundaries,consumer,bypass}.sh`. -/

namespace Boundaries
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
def project (x : Mixed) := (x.size, x.idx, x.cp, x.flag)
def errors (x : Except Nat UInt64) := x
abbrev Small := { x : Nat // x < 3 }
def alias (x : Small) : Small := x
def fitLong (x : Fin 9223372036854775808) := x
def huge (x : Fin 9223372036854775809) := x
def zeroBound (x : Fin 0) := x

structure Reserved where
  hash : Nat
  «class» : Nat
  to_h : Nat
  deconstruct_keys : Nat

structure Cased where
  hashCode : Nat
structure CASED where
  toString : Nat
def cased1 (x : Cased) := x
def cased2 (x : CASED) := x
def unsupportedIO (x : Nat) : EIO String Nat := pure x
def effect (x : Nat) : IO Nat := pure x
def base (x : Nat) : BaseIO Nat := pure x
def failWith (s : String) : IO Unit := throw (IO.userError s)
def writeBytes (path : String) (data : ByteArray) := IO.FS.writeBinFile path data
def readBytes (path : String) := IO.FS.readBinFile path
def readText (path : String) := IO.FS.readFile path
def writeText (path content : String) := IO.FS.writeFile path content
def env (key : String) := IO.getEnv key
def clock : BaseIO Nat := IO.monoMsNow
def say (s : String) := IO.println s
def bump (n : Nat) : IO Nat := do
  let ref ← IO.mkRef n
  ref.modify (· + 1)
  ref.get
def bytes (x : ByteArray) : ByteArray := x

inductive Single where
  | wrap (value : Nat)
def unwrap (x : Single) : Nat := match x with
  | .wrap n => n

inductive Color where
  | red | green

inductive Tree where
  | leaf (data : ByteArray)
  | branch (children : List Tree)

structure Packet where
  data : ByteArray
  tree : Tree
  color : Color
  nested : Array (Option (Option ByteArray))
  unit : Option Unit
  pair : ByteArray × Except ByteArray ByteArray
  small : Small
  short : data.size ≤ 256

structure Widths where
  u8 : UInt8
  u16 : UInt16
  u32 : UInt32
  u64 : UInt64
  i8 : Int8
  i16 : Int16
  i32 : Int32
  i64 : Int64
  signed : Int
  bound : Fin 5

def packet (p : Packet) : IO (List Packet) := pure [p]
def refined (x : { b : ByteArray // b.size ≤ 1 }) : IO ByteArray := pure x.val
def infallible (x : Nat) : EIO Empty Nat := pure x
def append (b : ByteArray) := b.push 255

structure Limits where
  jsonSchema : UInt8
  lower : 2 < jsonSchema.toNat
  upper : jsonSchema.toNat ≤ 300
  toJson : String
  nonempty : 0 < toJson.length
  short : toJson.length < 4
  fromJson : Array Nat
  few : fromJson.size ≤ 2
  xs : List Bool
  someItems : 1 ≤ xs.length
  big : Fin 18446744073709551617
  inlineValue : Option { n : Nat // n < 4 }

mutual
  inductive Forest where
    | empty
    | more (jsonSchema : Grove)
  inductive Grove where
    | toJson (fromJson : Forest)
end

inductive Names where
  | jsonSchema | toJson | fromJson

def createNew (path : String) : IO Bool := do
  try
    discard <| IO.FS.Handle.mk path .writeNew
    return true
  catch _ => return false
def appendLines (path : String) (lines : List String) : IO String := do
  let handle ← IO.FS.Handle.mk path .append
  for line in lines do handle.putStrLn line
  IO.FS.readFile path

def options (x : Option (Option (Option Unit))) := x
def character (c : Char) := c
def optionalText (x : Option String) := x
def optionalBytes (x : List (Option (Option ByteArray))) := x
def optionalSmall (x : Option { n : Option Nat // n ≠ some 0 }) := x
def pairs (x : Array (Char × Except String (Option Float))) := x
def nothing (_ : Unit) : Unit := ()
def fitInt (x : Fin 2147483648) := x
def fitLongs (x : List (Fin 2147483649)) := x

def trees (xs : List Tree) (f1 : Nat) : List Tree := if f1 = 0 then xs else xs.reverse
def unused (_x : { n : Nat // n < 4 }) (y : Nat) : Nat := y
def text (s : String) : Nat × Nat := (s.length, s.utf8ByteSize)
def negate (x : Float) (y : Float32) : Float × Float32 := (-x, -y)
def tree (t : Tree) : Tree := t

/-- Names that Kotlin uses for members and as keywords, and that differ only in case. -/
inductive Collision where
  | collision (toString : Nat) (equals : Nat) (collision : Nat)
  | toJson
  | «class» («val» : Nat) (Val : Nat) (component1 : Nat)
  | Class («when'» : Nat)
def collision (x : Collision) : Collision := x
def codec («fun» : Nat) (Lf_a0 : Nat) : Nat := «fun» - Lf_a0

/-- Names of the private objects of the generated file. -/
structure Ir0 where
  c0 : Nat
structure Companion where
  codec : Nat
structure Codecs0 where
  ir : Ir0
  companion : Companion
def private0 (x : Codecs0) : Nat := x.ir.c0 + x.companion.codec

set_option genInjectivity false

/-- The parameters of the constructor and of `copy` take 246 of the 255 slots of a JVM method. -/
inductive Full where
  | mk (x1 x2 x3 x4 x5 x6 x7 x8 x9 x10 x11 x12 x13 x14 x15 x16 x17 x18 x19 x20 x21 x22 x23 x24 x25 x26 x27 x28
      x29 x30 x31 x32 x33 x34 x35 x36 x37 x38 x39 x40 x41 x42 x43 x44 x45 x46 x47 x48 x49 x50 x51 x52 x53 x54
      x55 x56 x57 x58 x59 x60 x61 x62 x63 x64 x65 x66 x67 x68 x69 x70 x71 x72 x73 x74 x75 x76 x77 x78 x79 x80
      x81 x82 x83 x84 x85 x86 x87 x88 x89 x90 x91 x92 x93 x94 x95 x96 x97 x98 x99 x100 x101 x102 x103 x104 x105
      x106 x107 x108 x109 x110 x111 x112 x113 x114 x115 x116 x117 x118 x119 x120 : UInt64)
def full (x : Full) : Full := x

/-- `copy` would need 256 slots. -/
inductive TooFull where
  | mk (x1 x2 x3 x4 x5 x6 x7 x8 x9 x10 x11 x12 x13 x14 x15 x16 x17 x18 x19 x20 x21 x22 x23 x24 x25 x26 x27 x28
      x29 x30 x31 x32 x33 x34 x35 x36 x37 x38 x39 x40 x41 x42 x43 x44 x45 x46 x47 x48 x49 x50 x51 x52 x53 x54
      x55 x56 x57 x58 x59 x60 x61 x62 x63 x64 x65 x66 x67 x68 x69 x70 x71 x72 x73 x74 x75 x76 x77 x78 x79 x80
      x81 x82 x83 x84 x85 x86 x87 x88 x89 x90 x91 x92 x93 x94 x95 x96 x97 x98 x99 x100 x101 x102 x103 x104 x105
      x106 x107 x108 x109 x110 x111 x112 x113 x114 x115 x116 x117 x118 x119 x120 x121 x122 x123 x124 x125 : UInt64)

end Boundaries
