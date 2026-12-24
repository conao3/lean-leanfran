/-! Compiled by `maint/Dart/test-{boundaries,consumer,bypass}.sh`. -/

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
  ref.modify fun n => n + 1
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

/-- Names that Dart uses for members and as keywords, and that differ only in case. -/
inductive Collision where
  | collision (toString : Nat) (equals : Nat) (collision : Nat)
  | toJson
  | «class» («val» : Nat) (Val : Nat) (component1 : Nat)
  | other («when'» : Nat)
def collision (x : Collision) : Collision := x
def codec («switch» : Nat) (_a0 : Nat) : Nat := «switch» - _a0

inductive Members where
  | values | index | name | hashCode | «switch» | late | «dynamic»
def members (x : Members) := x

structure Words where
  copyWith : Nat
  runtimeType : Nat
  noSuchMethod : Nat
  «class» : Nat
  required : Nat
  late : Option Nat
  _hidden : Nat
  other : Nat
  value : Nat
def words2 (x : Words) := x

def «class» (this : Nat) (v : Nat) : Nat := this + v
def get (set : Nat) : Nat := set
def operator (required : Nat) : Nat := required
def «dynamic» (int : Nat) (List : Nat) : Nat := int + List
def hashCode (static : Nat) : Nat := static
def noSuchMethod (toString : Nat) : Nat := toString
def boundaries (x : Nat) : Nat := x

/-- Names of the private classes of the generated library. -/
structure Ir0 where
  c0 : Nat
structure Proofs where
  codec : Nat
structure Codecs0 where
  ir : Ir0
  companion : Proofs
def private0 (x : Codecs0) : Nat := x.ir.c0 + x.companion.codec

def deep (n : Nat) : Nat := if n = 0 then 0 else deep (n - 1) + 1

/-- A deep recursion ends the function without the release of the handle. -/
def overflowWith (path : String) (n : Nat) : IO Nat := do
  let handle ← IO.FS.Handle.mk path .write
  let total := deep n
  handle.putStrLn (toString total)
  return total

/-- The function that the panic ends does not release the handle either. -/
def panicWith (path : String) (values : Array Nat) : IO Nat := do
  let handle ← IO.FS.Handle.mk path .write
  let value := values[7]!
  handle.putStrLn (toString value)
  return value

/-- The error leaves a handle in a reference cell. -/
def failOpen (path : String) : IO Nat := do
  let cell ← IO.mkRef (none : Option IO.FS.Handle)
  cell.set (some (← IO.FS.Handle.mk path .write))
  throw (IO.userError "after opening")

def floats (x : List Float32) := x
def ints (x : Array (Nat × Int)) := x
def words (x : List UInt8) (y : Array Int32) := (x, y)
def constant : Nat := 5
def smalls (x : List Small) := x

end Boundaries
