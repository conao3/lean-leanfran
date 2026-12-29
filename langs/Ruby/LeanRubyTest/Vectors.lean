namespace Vectors

@[noinline] def selfCount (n acc : Nat) : Nat :=
  if n = 0 then acc else selfCount (n - 1) (acc + 1)

mutual
  @[noinline] partial def evenStep (n acc : UInt64) : Nat :=
    if n = 0 then acc.toNat else oddStep (n - 1) (acc + 2)

  @[noinline] partial def oddStep (n acc : UInt64) : Nat :=
    if n = 0 then acc.toNat else evenStep (n - 1) (acc + 3)
end

mutual
  @[noinline] partial def chainStart (n acc : UInt64) : UInt64 :=
    if n = 0 then acc else chainMiddle (n - 1) (acc + 1)

  @[noinline] partial def chainMiddle (n acc : UInt64) : UInt64 :=
    chainEnd n (acc + 1)

  @[noinline] partial def chainEnd (n acc : UInt64) : UInt64 :=
    chainStart n (acc + 1)
end

@[noinline] def applyStep (f : UInt64 → UInt64 → Nat) (n acc : UInt64) : Nat :=
  if n = 0 then acc.toNat else f (n - 1) acc

@[noinline] partial def cpsStep (n acc : UInt64) : Nat :=
  applyStep (fun k value => cpsStep k (value + 1)) n acc

def self (n : Nat) : Nat := selfCount n 0
def mutualCount (n : Nat) : Nat := evenStep n.toUInt64 0
def cps (n : Nat) : Nat := cpsStep n.toUInt64 0
def chain (n : Nat) : Nat := (chainStart n.toUInt64 0).toNat

def trunc (x y : Int) := x.tdiv y
def rem (x y : Int) := x.tmod y
def euclid (x y : Int) := x / y
def modulus (x y : Int) := x % y
def signed (x : Int) := (x.toISize + 1).toInt
def unsigned (x : Nat) := (x.toUSize + 1).toNat
def rounded (x y : Float32) := ((x + y) - x).toBits
/-- A byte offset. -/
structure Offset where
  value : Nat

/-- Advance one UTF-8 character.
Positions past the end advance by one byte. -/
def advance (s : String) (i : Nat) := (String.Pos.Raw.next s ⟨i⟩).byteIdx

def hashText (s : String) := mixHash (hash s) 0xffffffffffffffff
def literal := "#{raise} #@foo #$x \x00\"\\日本🍎"
def base (x : Nat) : BaseIO Nat := pure (x + 1)
def effect (x : Nat) : EIO Nat Nat := if x == 0 then throw 42 else pure (x + 1)

def grow (n : Nat) (a : Array Nat) : Array Nat :=
  if n = 0 then a else grow (n - 1) (a.push n)

def repeatChar (n : Nat) (s : String) : String :=
  if n = 0 then s else repeatChar (n - 1) (s.push '雪')

def buildList (n : Nat) (xs : List Nat) : List Nat :=
  if n = 0 then xs else buildList (n - 1) (n :: xs)

def joined (n : Nat) : Nat :=
  let k := if n == 0 then 42 else n + 3
  (k * k + k) * (k + 1)

def reverse (xs acc : List Nat) : List Nat :=
  match xs with
  | [] => acc
  | x :: rest => reverse rest (x :: acc)

def fileRoundTrip (path text : String) : IO String := do
  IO.FS.writeFile path text
  IO.FS.readFile path

def refRoundTrip (n : Nat) : IO Nat := do
  let ref ← IO.mkRef n
  ref.modify (· + 1)
  ref.get

def hello (text : String) : IO Unit := IO.println text

private def optStr : Option String → String
  | some s => "some:" ++ s
  | none => "none"

private def bytesSummary (b : ByteArray) : String := Id.run do
  let mut parts : List String := []
  for i in List.range b.size do
    let u := i.toUSize
    if h : u.toNat < b.size then
      parts := parts ++ [toString (b.uget u h).toNat]
  return ",".intercalate parts

private def ioErrorSummary (e : IO.Error) : String :=
  match e with
  | .alreadyExists f c d => s!"alreadyExists:{optStr f}:{c}:{d}"
  | .otherError c d => s!"otherError:{c}:{d}"
  | .resourceBusy c d => s!"resourceBusy:{c}:{d}"
  | .resourceVanished c d => s!"resourceVanished:{c}:{d}"
  | .unsupportedOperation c d => s!"unsupportedOperation:{c}:{d}"
  | .hardwareFault c d => s!"hardwareFault:{c}:{d}"
  | .unsatisfiedConstraints c d => s!"unsatisfiedConstraints:{c}:{d}"
  | .illegalOperation c d => s!"illegalOperation:{c}:{d}"
  | .protocolError c d => s!"protocolError:{c}:{d}"
  | .timeExpired c d => s!"timeExpired:{c}:{d}"
  | .interrupted f c d => s!"interrupted:{f}:{c}:{d}"
  | .noFileOrDirectory f c d => s!"noFileOrDirectory:{f}:{c}:{d}"
  | .invalidArgument f c d => s!"invalidArgument:{optStr f}:{c}:{d}"
  | .permissionDenied f c d => s!"permissionDenied:{optStr f}:{c}:{d}"
  | .resourceExhausted f c d => s!"resourceExhausted:{optStr f}:{c}:{d}"
  | .inappropriateType f c d => s!"inappropriateType:{optStr f}:{c}:{d}"
  | .noSuchThing f c d => s!"noSuchThing:{optStr f}:{c}:{d}"
  | .unexpectedEof => "unexpectedEof"
  | .userError s => s!"userError:{s}"

def ioVectors (dir : String) (checkReadOnly : Bool) : BaseIO String := do
  let probe {α : Type} (act : IO α) : BaseIO String := do
    match ← act.toBaseIO with
    | .ok _ => pure "ok"
    | .error e => pure (ioErrorSummary e)
  let mut rows : List String := []
  rows := rows ++ [← probe (IO.FS.Handle.mk (dir ++ "/missing") .read)]
  rows := rows ++ [← probe ((System.FilePath.mk (dir ++ "/missing")).metadata)]
  match ← (do
    let h ← IO.FS.Handle.mk (dir ++ "/lines.txt") .writeNew
    let longLine := String.ofList (List.replicate 5000 'x')
    h.putStr s!"first,part\n{longLine}\nthird,end"
    h.flush).toBaseIO with
  | .ok () => rows := rows ++ ["wrote"]
  | .error e => rows := rows ++ [ioErrorSummary e]
  rows := rows ++ [← probe (IO.FS.Handle.mk (dir ++ "/lines.txt") .writeNew)]
  rows := rows ++ [← probe (IO.FS.Handle.mk dir .write)]
  rows := rows ++ [← probe (IO.FS.Handle.mk (dir ++ "/lines.txt/child") .read)]
  rows := rows ++ [← probe (IO.FS.Handle.mk (dir ++ "/bad\x00path") .read)]
  if checkReadOnly then
    rows := rows ++ [← probe (IO.FS.Handle.mk (dir ++ "/ro.txt") .write)]
  match ← (do
    let h ← IO.FS.Handle.mk (dir ++ "/lines.txt") .read
    let a ← h.getLine
    let b ← h.getLine
    let chunk ← h.read 2
    let c ← h.getLine
    let eof ← h.getLine
    pure s!"{a.length}:{b.length}:{bytesSummary chunk}:{c}:{eof.length}").toBaseIO with
  | .ok summary => rows := rows ++ [summary]
  | .error e => rows := rows ++ [ioErrorSummary e]
  match ← (do
    let h ← IO.FS.Handle.mk (dir ++ "/badutf8.bin") .writeNew
    let raw := ([0x61, 0xff, 0x62, 0x0a, 0x63] : List UInt8).foldl ByteArray.push ByteArray.empty
    h.write raw
    let r ← IO.FS.Handle.mk (dir ++ "/badutf8.bin") .read
    let l1 ← r.getLine
    let l2 ← r.getLine
    pure s!"{bytesSummary l1.toUTF8}:{l2}").toBaseIO with
  | .ok summary => rows := rows ++ [summary]
  | .error e => rows := rows ++ [ioErrorSummary e]
  return "\n".intercalate rows

/-- Unsigned, integer, float, string and byte-array runtime functions. -/
def recent (k : Nat) : String := Id.run do
  let order : Ordering → String := fun | .lt => "<" | .eq => "=" | .gt => ">"
  let mut out : List String := []
  -- The bits of 0.0, -0.0, 1.5, -2.0, the infinities and a NaN.
  let singles : List Float32 := [0, 0x80000000, 0x3fc00000, 0xc0000000, 0x7f800000, 0xff800000, 0x7fc00000].map
    fun bits => .ofBits (bits + k.toUInt32)
  let floats := singles.map Float32.toFloat
  let single : Float32 → String := fun x => if x == x then toString x.toBits.toNat else "nan"
  let double : Float → String := fun x => single x.toFloat32
  for x in floats do
    for y in floats do
      out := out ++ [s!"{double (x.minimum y)} {double (x.maximum y)} {double (x.minimumNumber y)} {double (x.maximumNumber y)}"]
  for x in singles do
    for y in singles do
      out := out ++ [s!"{single (x.minimum y)} {single (x.maximum y)} {single (x.minimumNumber y)} {single (x.maximumNumber y)}"]
  let words := ["", "a", "ab", "b", "é", "猫", "🍎", "aé", "a\x00"].map fun w => toString k ++ w
  for x in words do
    for y in words do
      let (s, t) := (x.toSlice.drop 1, y.toSlice.drop 1)
      let (a, b) := (x.toByteArray, y.toByteArray)
      out := out ++ [s!"{decide (s < t)} {order (compare s t)} {decide (a < b)} {order (compare a b)} {x}"]
  for n in [0, 1, 6, 2 ^ 31, 2 ^ 63, 2 ^ 64, 3 * 2 ^ 70, 3 ^ 50] do
    let n := n * (k + 1)
    out := out ++ [s!"{n.trailingZeros} {(n : Int).trailingZeros} {(-n : Int).trailingZeros}"]
    for m in [0, 1, 46, 2 ^ 64, 5 ^ 40] do
      let r := n.extendedGcd m
      out := out ++ [s!"{r.gcd} {r.coeffA} {r.coeffB}"]
  let word := (2 ^ 64 - 1 - k).toUInt64
  for x in [0, 1, 12345678901234567, word] do
    for m in [0, 1, 1000000007, word - 58, word] do
      out := out ++ [s!"{UInt64.mulMod x (word - 5) m}"]
    out := out ++ [s!"{mixHash32 x.toUInt32 (word - x).toUInt32}"]
  return "\n".intercalate (out ++ [s!"{(some k).ctorIdx} {(none : Option Nat).ctorIdx}"])

/-- The conversions between words, of values on both sides of each sign bit. -/
def casts (k : Nat) : String := Id.run do
  let mut out : List String := []
  for n in [0, 1, 0x7f, 0x80, 0xff, 0x7fff, 0x8000, 0x7fffffff, 0x80000000, 2 ^ 63 - 1, 2 ^ 63, 2 ^ 64 - 1] do
    let n := n + k
    let x := UInt8.ofNat n
    out := out ++ [s!"{x.toUInt16} {x.toUInt32} {x.toUInt64} {x.toUSize}"]
    let x := UInt16.ofNat n
    out := out ++ [s!"{x.toUInt8} {x.toUInt32} {x.toUInt64} {x.toUSize}"]
    let x := UInt32.ofNat n
    out := out ++ [s!"{x.toUInt8} {x.toUInt16} {x.toUInt64} {x.toUSize}"]
    let x := UInt64.ofNat n
    out := out ++ [s!"{x.toUInt8} {x.toUInt16} {x.toUInt32} {x.toUSize}"]
    let x := USize.ofNat n
    out := out ++ [s!"{x.toUInt8} {x.toUInt16} {x.toUInt32} {x.toUInt64}"]
    let x := Int8.ofNat n
    out := out ++ [s!"{x.toInt16} {x.toInt32} {x.toInt64} {x.toISize}"]
    let x := Int16.ofNat n
    out := out ++ [s!"{x.toInt8} {x.toInt32} {x.toInt64} {x.toISize}"]
    let x := Int32.ofNat n
    out := out ++ [s!"{x.toInt8} {x.toInt16} {x.toInt64} {x.toISize}"]
    let x := Int64.ofNat n
    out := out ++ [s!"{x.toInt8} {x.toInt16} {x.toInt32} {x.toISize}"]
    let x := ISize.ofNat n
    out := out ++ [s!"{x.toInt8} {x.toInt16} {x.toInt32} {x.toInt64}"]
    let b := n % 2 == 1
    out := out ++ [s!"{b.toUInt8} {b.toUInt16} {b.toUInt32} {b.toUInt64} {b.toUSize} {b.toInt8} {b.toInt16} {b.toInt32} {b.toInt64} {b.toISize}"]
  return "\n".intercalate out

end Vectors
