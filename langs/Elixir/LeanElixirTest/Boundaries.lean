namespace LeanElixirTest.Boundaries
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

/-- The handle is still open when the panic ends the call. -/
def panicWithFile (path : String) : IO Nat := do
  let handle ← IO.FS.Handle.mk path .read
  let line ← handle.getLine
  let size := if line.length > 1000000 then 0 else panic! "with an open file"
  handle.flush
  return size
def createNew (path : String) : IO Bool := do
  try
    discard <| IO.FS.Handle.mk path .writeNew
    return true
  catch
    | .alreadyExists .. => return false
    | e => throw e
def appendLines (path : String) (lines : List String) : IO String := do
  let handle ← IO.FS.Handle.mk path .append
  for line in lines do handle.putStrLn line
  IO.FS.readFile path

def trees (xs : List Tree) (f1 : Nat) : List Tree := if f1 = 0 then xs else xs.reverse
def unused (_x : { n : Nat // n < 4 }) (y : Nat) : Nat := y
def text (s : String) : Nat × Nat := (s.length, s.utf8ByteSize)
def negate (x : Float) (y : Float32) : Float × Float32 := (-x, -y)
def tree (t : Tree) : Tree := t

/-- The atoms and the struct modules of the constructors, whose names Elixir reserves or which differ only in case. -/
inductive Collision where
  | «nil» | «true» | «end» | fooBar | foo_bar
  | row (value : Nat) («end» : Nat) (__struct__ : Nat) (camelCase : Nat) (camel_case : Nat)
  | «Row» (value : Nat)
def collision (x : Collision) : Collision := x
def «def» (nil : Nat) (_y : Nat) (x' : Nat) (_ : Nat) : Nat := nil + x'
def max (x0 x1 : Nat) : Nat := x0 - x1
def elem (x y : Nat) : Nat := x + y
def answer : Nat := 42

/-- A constructor without values can have a proof. -/
inductive Guarded where
  | never (h : 1 = 2)
  | value (n : Nat) (h : n ≠ 1)
def guarded (x : Guarded) : Guarded := x

structure Nothing where
def nothing (x : Nothing) : Nothing := x
def nothings (x : List Nothing) : List Nothing := x

/-- A pair of a scaled number and of a nearest `Float32`, which a conversion through `Float` would round twice. -/
def scaleB (x : Float) (n : Int) : Float := x.scaleB n
def scaleB32 (x : Float32) (n : Int) : Float32 := x.scaleB n
def single (n : UInt64) (i : Int64) : Float32 × Float32 := (n.toFloat32, i.toFloat32)
def bits (x : Float) (y : Float32) : UInt64 × UInt32 := (x.toBits, y.toBits)
def ofBits (x : UInt64) (y : UInt32) : Float × Float32 := (Float.ofBits x, Float32.ofBits y)
def singles (x : Array Float32) : Array Float32 := x

/-- A result that is a small part of an argument. -/
def firstChars (s : String) (n : Nat) : String := (s.take n).toString
def firstBytes (b : ByteArray) (n : Nat) : ByteArray := b.extract 0 n

/-- The cells of a call and whether two of them are the same. -/
def cells (n : Nat) : IO (Bool × Bool × Nat) := do
  let x ← IO.mkRef n
  let y ← IO.mkRef n
  let old ← x.swap (n + 1)
  return (← x.ptrEq x, ← x.ptrEq y, old + (← x.get) + (← y.get))

/-- A constant that needs a cell. -/
def withCell {σ : Type} : ST σ Nat := do
  let ref : ST.Ref σ Nat ← ST.mkRef 20
  ref.modify (· + 1)
  ref.get
def constantCell : Nat := runST fun σ => withCell (σ := σ)

/-- A constant that is a cell. -/
unsafe def held : IO.Ref Nat := unsafeBaseIO (IO.mkRef 1)
@[implemented_by held] opaque cell : IO.Ref Nat
def readHeld : IO Nat := cell.get

end LeanElixirTest.Boundaries
