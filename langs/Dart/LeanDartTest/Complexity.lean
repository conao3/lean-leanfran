namespace LeanDartTest.Complexity

/-! Loops that change an exclusive object. Each step takes constant time only if it changes the object in place. -/

def pushArray (n : Nat) (a : Array Nat) : Array Nat :=
  if n = 0 then a else pushArray (n - 1) (a.push n)

def setArray (n : Nat) (a : Array Nat) : Array Nat :=
  if n = 0 then a else setArray (n - 1) (a.set! (n - 1) n)

def pushByte (n : Nat) (a : ByteArray) : ByteArray :=
  if n = 0 then a else pushByte (n - 1) (a.push n.toUInt8)

def setByte (n : Nat) (a : ByteArray) : ByteArray :=
  if n = 0 then a else setByte (n - 1) (a.set! (n - 1) 255)

def pushFloat (n : Nat) (a : FloatArray) : FloatArray :=
  if n = 0 then a else pushFloat (n - 1) (a.push 0.5)

/-- `FloatArray` has no public Dart type, so `pushFloat` needs a function that has one. -/
def pushFloats (n : Nat) (xs : List Float) : List Float :=
  (pushFloat n (xs.foldl (fun a x => a.push x) .empty)).toList

def pushString (n : Nat) (s : String) : String :=
  if n = 0 then s else pushString (n - 1) (s.push '猫')

def appendString (n : Nat) (s : String) : String :=
  if n = 0 then s else appendString (n - 1) (s ++ "é🌱")

structure Buffer where
  entries : Array Nat
  size : Nat

/-- The array stays exclusive while a structure holds it. -/
def pushBuffer (n : Nat) (b : Buffer) : Buffer :=
  if n = 0 then b else pushBuffer (n - 1) {b with entries := b.entries.push n, size := b.size + 1}

/-- The array stays exclusive in a reference cell. -/
def pushRef (n : Nat) (a : Array Nat) : Array Nat := runST fun σ => do
  let r : ST.Ref σ (Array Nat) ← ST.mkRef a
  for i in [0:n] do r.modify (·.push i)
  r.get

def increment : List Nat → List Nat → List Nat
  | [], acc => acc
  | x :: xs, acc => increment xs ((x + 1) :: acc)

end LeanDartTest.Complexity
