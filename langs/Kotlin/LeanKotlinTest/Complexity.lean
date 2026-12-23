namespace LeanKotlinTest.Complexity

@[noinline] def pushArray (n : Nat) (a : Array Nat) : Array Nat :=
  if n = 0 then a else pushArray (n - 1) (a.push n)

@[noinline] def setArray (n : Nat) (a : Array Nat) : Array Nat :=
  if n = 0 then a else setArray (n - 1) (a.set! (n - 1) n)

@[noinline] def pushString (n : Nat) (s : String) : String :=
  if n = 0 then s else pushString (n - 1) (s.push '猫')

@[noinline] def appendString (n : Nat) (s suffix : String) : String :=
  if n = 0 then s else appendString (n - 1) (s ++ suffix) suffix

@[noinline] def pushByte (n : Nat) (a : ByteArray) : ByteArray :=
  if n = 0 then a else pushByte (n - 1) (a.push 255)

@[noinline] def setByte (n : Nat) (a : ByteArray) : ByteArray :=
  if n = 0 then a else setByte (n - 1) (a.set! (n - 1) 255)

structure Buffer where
  entries : Array Nat
  size : Nat

@[noinline] def pushBuffer (n : Nat) (b : Buffer) : Buffer :=
  if n = 0 then b else pushBuffer (n - 1) { entries := b.entries.push n, size := b.size + 1 }

@[noinline] def arrayPushNat (n : Nat) : Nat :=
  let a := pushArray n #[]
  a.size + a[0]?.getD 0 + a.back?.getD 0

@[noinline] def arraySetNat (n : Nat) : Nat :=
  let a := setArray n (Array.replicate n 0)
  a.size + a[0]?.getD 0 + a.back?.getD 0

@[noinline] def stringPushNat (n : Nat) : Nat := (pushString n "").utf8ByteSize

@[noinline] def stringAppendNat (n : Nat) : Nat := (appendString n "" "é🌱").utf8ByteSize

@[noinline] def bytePushNat (n : Nat) : Nat :=
  let a := pushByte n ByteArray.empty
  a.size + (a[0]?.getD 0).toNat + (a[n - 1]?.getD 0).toNat

@[noinline] def byteSetNat (n : Nat) : Nat :=
  let a := setByte n ⟨Array.replicate n 0⟩
  a.size + (a[0]?.getD 0).toNat + (a[n - 1]?.getD 0).toNat

@[noinline] def structArrayPushNat (n : Nat) : Nat :=
  let buffer := pushBuffer n ⟨#[], 0⟩
  let a := buffer.entries
  if a.size != buffer.size then 0 else
    a.size + a[0]?.getD 0 + a.back?.getD 0

def arrayPush (n : UInt32) : UInt32 := (arrayPushNat n.toNat).toUInt32
def arraySet (n : UInt32) : UInt32 := (arraySetNat n.toNat).toUInt32
def stringPush (n : UInt32) : UInt32 := (stringPushNat n.toNat).toUInt32
def stringAppend (n : UInt32) : UInt32 := (stringAppendNat n.toNat).toUInt32
def bytePush (n : UInt32) : UInt32 := (bytePushNat n.toNat).toUInt32
def byteSet (n : UInt32) : UInt32 := (byteSetNat n.toNat).toUInt32
def structArrayPush (n : UInt32) : UInt32 := (structArrayPushNat n.toNat).toUInt32

end LeanKotlinTest.Complexity
