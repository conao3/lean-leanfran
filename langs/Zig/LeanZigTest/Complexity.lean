/-! Loops whose updates are linear in total only if an object with one reference is changed in place. -/

namespace LeanZigTest.Complexity

@[noinline] def pushAll (n : Nat) (xs : Array Nat) : Array Nat :=
  if n = 0 then xs else pushAll (n - 1) (xs.push n)

@[noinline] def setAll (n : Nat) (i : USize) (xs : Array Nat) : Array Nat :=
  if n = 0 then xs
  else if h : i.toNat < xs.size then setAll (n - 1) (i + 1) (xs.uset i n h) else setAll (n - 1) 0 xs

@[noinline] def pushChars (n : Nat) (s : String) : String :=
  if n = 0 then s else pushChars (n - 1) (s.push 'x')

@[noinline] def pushBytes (n : Nat) (bytes : ByteArray) : ByteArray :=
  if n = 0 then bytes else pushBytes (n - 1) (bytes.push n.toUInt8)

def arrayPush (n : Nat) : Nat := (pushAll n #[]).size
def arrayUset (n : Nat) : Nat := (setAll n 0 (Array.replicate n 0)).size
def stringPush (n : Nat) : Nat := (pushChars n "").utf8ByteSize
def bytesPush (n : Nat) : Nat := (pushBytes n ByteArray.empty).size

end LeanZigTest.Complexity
