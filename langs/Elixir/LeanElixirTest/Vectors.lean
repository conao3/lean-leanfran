import LeanElixirTest.ManyArgs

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

@[noinline] def nested (n : Nat) : Nat := if n = 0 then 0 else nested (n - 1) + n

@[noinline] def applyNat (f : Nat → Nat) (n : Nat) : Nat := f n + 1
@[noinline] partial def nestedClosure (n : Nat) : Nat := if n = 0 then 0 else applyNat nestedClosure (n - 1)

@[noinline] def nestedConstant : Nat := nested 10000

def trunc (x y : Int) := x.tdiv y
def rem (x y : Int) := x.tmod y
def euclid (x y : Int) := x / y
def modulus (x y : Int) := x % y
def signed (x : Int) := (x.toISize + 1).toInt
def triple (n : UInt32) := n * 3
def unsigned (x : Nat) := (x.toUSize + 1).toNat
def rounded (x y : Float32) := ((x + y) - x).toBits
def mix (x y : UInt64) := mixHash x y
def stringHash (s : String) : UInt64 := hash s
def literal := "\\(x) \x00\"\\日本🍎\n"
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

def growBytes (n : Nat) (b : ByteArray) : ByteArray :=
  if n = 0 then b else growBytes (n - 1) (b.push n.toUInt8)

def fileRoundTrip (path text : String) : IO String := do
  IO.FS.writeFile path text
  let h ← IO.FS.Handle.mk path .append
  h.putStrLn "\r\nsecond"
  h.write (ByteArray.mk #[195, 169])
  h.flush
  let lines ← IO.FS.lines path
  let h ← IO.FS.Handle.mk path .read
  let first ← h.getLine
  let bytes ← h.read 3
  let size := (← (path : System.FilePath).metadata).byteSize
  return s!"{lines} {first.length} {bytes} {size} {(← IO.FS.readFile path).length} {← (path : System.FilePath).isDir}"

def refRoundTrip (n : Nat) : IO Nat := do
  let ref ← IO.mkRef n
  ref.modify (· + 1)
  ref.get

def missing (path : String) : IO String := do
  try IO.FS.readFile path
  catch
    | .noFileOrDirectory file code details => return s!"{file} {code} {details}"
    | e => return s!"other {e}"

def hello (text : String) : IO Unit := do
  IO.println text
  (← IO.getStdout).write "bytes 猫\n".toUTF8
  (← IO.getStdout).flush

def big (n : Nat) := (n * n + 18446744073709551617) / 13
def doubles (x y : Float) := ((x + y) - x).toBits
-- Quiet and signaling NaNs with payloads and signs, next to infinities and ordinary values.
def floatBits (k : Nat) : String :=
  let doubles : List UInt64 := [0x7ff8000000000000, 0x7ff8000000000001, 0xfff8000000000000,
    0x7ff0000000000001, 0xffffffffffffffff, 0x7ff0000000000000, 0xfff0000000000000,
    0x8000000000000000, 0x3ff0000000000000, 0x47efffffefffffff, 0x47effffff0000000, 0xc7effffff0000000,
    0x3690000000000000, 0x3690000000000001, 0xb690000000000000]
  let singles : List UInt32 := [0x7fc00000, 0x7fc00001, 0xffc00000, 0x7f800001, 0xffffffff,
    0x7f800000, 0xff800000, 0x80000000, 0x3f800000]
  " ".intercalate (doubles.map (fun x =>
    let x := Float.ofBits (x + k.toUInt64)
    s!"{x.toBits} {(-x).toBits} {x.toFloat32.toBits} {x == x}") ++
    singles.map fun x => toString (Float32.ofBits (x + k.toUInt32)).toBits)

/-- Integers whose conversion to Float32 rounds twice through a double. -/
def singleRounding (k : Nat) : String :=
  let xs : List UInt64 := [0x8000008000000001, 0x8000008000000000, 0x8000017fffffffff, 0x4000004000000001,
    0xffffff7fffffffff, 0xffffff8000000000]
  " ".intercalate <| (xs.map (· + k.toUInt64)).map fun x =>
    s!"{x.toFloat32.toBits} {x.toUSize.toFloat32.toBits} {x.toInt64.toFloat32.toBits} {x.toInt64.toISize.toFloat32.toBits} \
      {(-x).toInt64.toFloat32.toBits} {x.toNat.toFloat32.toBits} {(x.toNat * x.toNat).toFloat.toBits}"

def atByte (s : String) (p : String.Pos.Raw) := (p.get s).toNat

def binary [ToString α] [Add α] [Sub α] [Mul α] [Div α] [Mod α] [AndOp α] [OrOp α] [XorOp α]
    [ShiftLeft α] [ShiftRight α] [DecidableEq α] [LE α] [LT α]
    [DecidableRel (· ≤ · : α → α → Prop)] [DecidableRel (· < · : α → α → Prop)]
    (ofNat : Nat → α) (k : Nat) (xs : List α) : String :=
  let xs := xs.map (· + ofNat k)
  "\n".intercalate <| xs.flatMap fun x => xs.map fun y =>
    s!"{x + y} {x - y} {x * y} {x / y} {x % y} {x &&& y} {x ||| y} {x ^^^ y} \
      {x <<< y} {x >>> y} {decide (x = y)} {decide (x ≤ y)} {decide (x < y)}"

def unary [ToString α] [Add α] [Neg α] [Complement α] (ofNat : Nat → α) (toFloat : α → Float)
    (toFloat32 : α → Float32) (k : Nat) (xs : List α) : String :=
  "\n".intercalate <| (xs.map (· + ofNat k)).map fun x =>
    s!"{-x} {~~~x} {(toFloat x).toBits} {(toFloat32 x).toBits}"

def wide : List Int :=
  [-2^70 - 5, -2^64 - 1, -2^63 - 1, -2^63, -2^31 - 1, -32769, -129, -128, -1, 0, 1, 127, 128, 255,
    256, 32768, 2^31, 2^63, 2^64 + 3, 2^70 + 9]

def signedWord [ToString α] [Add α] (ofNat : Nat → α) (ofInt : Int → α) (abs : α → α)
    (toInt : α → Int) (k : Nat) (xs : List α) : String :=
  let casts := wide.map fun i => s!"{ofInt (i + k)} {ofNat (i.natAbs + k)} {toInt (ofInt i)}"
  "\n".intercalate (casts ++ (xs.map (· + ofNat k)).map fun x => s!"{abs x} {toInt x}")

def unsignedWord [ToString α] (ofNat : Nat → α) (k : Nat) : String :=
  " ".intercalate (wide.map fun i => toString (ofNat (i.natAbs + k)))

def int8s : List Int8 := [-128, -127, -9, -8, -7, -2, -1, 0, 1, 2, 7, 8, 9, 126, 127]
def int16s : List Int16 := [-32768, -32767, -17, -16, -15, -1, 0, 1, 15, 16, 17, 32767]
def int32s : List Int32 := [-2147483648, -2147483647, -33, -32, -31, -1, 0, 1, 31, 32, 33, 2147483647]
def int64s : List Int64 :=
  [-9223372036854775808, -9223372036854775807, -65, -64, -63, -1, 0, 1, 63, 64, 65,
    4611686293305294849, 9223372036854775807]
def isizes : List ISize :=
  [-9223372036854775808, -9223372036854775807, -65, -64, -63, -1, 0, 1, 63, 64, 65,
    4611686293305294849, 9223372036854775807]
def uint8s : List UInt8 := [0, 1, 2, 7, 8, 9, 127, 128, 254, 255]
def uint16s : List UInt16 := [0, 1, 15, 16, 17, 32768, 65534, 65535]
def uint32s : List UInt32 := [0, 1, 2, 31, 32, 33, 2147483648, 4294967294, 4294967295]
def uint64s : List UInt64 :=
  [0, 1, 2, 63, 64, 65, 9223372036854775808, 9223372586610589697,
    18446744073709551614, 18446744073709551615]
def usizes : List USize :=
  [0, 1, 2, 63, 64, 65, 9223372036854775808, 9223372586610589697, 18446744073709551614,
    18446744073709551615]

def int8Words (k : Nat) := binary Int8.ofNat k int8s ++ "\n" ++
  unary Int8.ofNat Int8.toFloat Int8.toFloat32 k int8s ++ "\n" ++
  signedWord Int8.ofNat Int8.ofInt Int8.abs Int8.toInt k int8s
def int16Words (k : Nat) := binary Int16.ofNat k int16s ++ "\n" ++
  unary Int16.ofNat Int16.toFloat Int16.toFloat32 k int16s ++ "\n" ++
  signedWord Int16.ofNat Int16.ofInt Int16.abs Int16.toInt k int16s
def int32Words (k : Nat) := binary Int32.ofNat k int32s ++ "\n" ++
  unary Int32.ofNat Int32.toFloat Int32.toFloat32 k int32s ++ "\n" ++
  signedWord Int32.ofNat Int32.ofInt Int32.abs Int32.toInt k int32s
def int64Words (k : Nat) := binary Int64.ofNat k int64s ++ "\n" ++
  unary Int64.ofNat Int64.toFloat Int64.toFloat32 k int64s ++ "\n" ++
  signedWord Int64.ofNat Int64.ofInt Int64.abs Int64.toInt k int64s
def isizeWords (k : Nat) := binary ISize.ofNat k isizes ++ "\n" ++
  unary ISize.ofNat ISize.toFloat ISize.toFloat32 k isizes ++ "\n" ++
  signedWord ISize.ofNat ISize.ofInt ISize.abs ISize.toInt k isizes
def uint8Words (k : Nat) := binary UInt8.ofNat k uint8s ++ "\n" ++
  unary UInt8.ofNat UInt8.toFloat UInt8.toFloat32 k uint8s ++ "\n" ++ unsignedWord UInt8.ofNat k
def uint16Words (k : Nat) := binary UInt16.ofNat k uint16s ++ "\n" ++
  unary UInt16.ofNat UInt16.toFloat UInt16.toFloat32 k uint16s ++ "\n" ++ unsignedWord UInt16.ofNat k
def uint32Words (k : Nat) := binary UInt32.ofNat k uint32s ++ "\n" ++
  unary UInt32.ofNat UInt32.toFloat UInt32.toFloat32 k uint32s ++ "\n" ++ unsignedWord UInt32.ofNat k
def uint64Words (k : Nat) := binary UInt64.ofNat k uint64s ++ "\n" ++
  unary UInt64.ofNat UInt64.toFloat UInt64.toFloat32 k uint64s ++ "\n" ++ unsignedWord UInt64.ofNat k
def usizeWords (k : Nat) := binary USize.ofNat k usizes ++ "\n" ++
  unary USize.ofNat USize.toFloat USize.toFloat32 k usizes ++ "\n" ++ unsignedWord USize.ofNat k

def double (n : UInt32) := n * 2

def naturals : List Nat :=
  [0, 1, 2, 3, 12, 255, 256, 2^32 - 1, 2^32, 2^63, 2^64 - 1, 2^64, 2^64 + 1, 2^100 + 12345, 3^50]

def natBits (k : Nat) : String :=
  let xs := naturals.map (· + k)
  let pairs := xs.flatMap fun x => xs.map fun y =>
    s!"{x.gcd y} {x &&& y} {x ||| y} {x ^^^ y}"
  let shifts := xs.flatMap fun x => [0, 1, 31, 32, 33, 63, 64, 65, 100, 200, 2^64 + 1].map fun s =>
    s!"{x.log2} {if s < 2^64 then x <<< s else 0} {x >>> s}"
  "\n".intercalate (pairs ++ shifts)

def integers : List Int :=
  [-2^100 - 7, -2^64, -2^64 + 1, -2^63, -2^32, -256, -255, -12, -3, -2, -1, 0, 1, 2, 3, 12, 255, 256,
    2^32, 2^63 - 1, 2^64 - 1, 2^64, 2^100 + 5]

-- Two's complement through Nat operations: a negative x is the complement of -x - 1.
def intLand : Int → Int → Int
  | .ofNat m, .ofNat n => m &&& n
  | .ofNat m, .negSucc n => m ^^^ (m &&& n)
  | .negSucc m, .ofNat n => n ^^^ (n &&& m)
  | .negSucc m, .negSucc n => .negSucc (m ||| n)

def intLor : Int → Int → Int
  | .ofNat m, .ofNat n => m ||| n
  | .ofNat m, .negSucc n => .negSucc (n ^^^ (n &&& m))
  | .negSucc m, .ofNat n => .negSucc (m ^^^ (m &&& n))
  | .negSucc m, .negSucc n => .negSucc (m &&& n)

def intXor : Int → Int → Int
  | .ofNat m, .ofNat n => m ^^^ n
  | .ofNat m, .negSucc n => .negSucc (m ^^^ n)
  | .negSucc m, .ofNat n => .negSucc (m ^^^ n)
  | .negSucc m, .negSucc n => m ^^^ n

/-- Check arrays.
Treat """ and #{value} as text. -/
def arrays (k : Nat) : String := Id.run do
  let a := #[10 + k, 20 + k, 30 + k]
  let mut out : List String := []
  for i in [0, 1, 2] do
    let i := (i + k).toUSize
    if h : i.toNat < a.size then
      out := out ++ [s!"{a.uget i h}{(a.uset i (99 + k) h).foldl (· ++ s!" {·}") ""}"]
  let b := (ByteArray.empty.push 7).push (255 + k).toUInt8 |>.push 0
  for i in [0, 1, 2] do
    let i := (i + k).toUSize
    if h : i.toNat < b.size then out := out ++ [s!"{b.uget i h}"]
  return "\n".intercalate out

def text := "a猫🍎é"

def strings (k : Nat) : String := Id.run do
  let s := text ++ toString k
  let mut out : List String := []
  for p in (List.range 14).map (· + 0) ++ [2^64 + 1] do
    let p : String.Pos.Raw := ⟨p + k⟩
    let byte := if h : p < s.rawEndPos then (s.getUTF8Byte p h).toNat else 256
    out := out ++ [s!"{p.isValid s} {p.atEnd s} {(p.prev s).byteIdx} {byte}"]
  for b in List.range 13 do
    for e in List.range 13 ++ [2^64 + 3] do
      out := out ++ [String.Pos.Raw.extract s ⟨b + k⟩ ⟨e + k⟩]
      match s.pos? ⟨b + k⟩, s.pos? ⟨e + k⟩ with
      | some b, some e => out := out ++ [s!"[{s.extract b e}]"]
      | _, _ => pure ()
  for i in List.range s.utf8ByteSize do
    let i := (i + k).toUSize
    if h : i.toNat < s.utf8ByteSize then
      out := out ++ [s!"{(String.Internal.ugetUTF8Byte s i h).toNat}"]
  let words := ["", "a", "ab", "b", "é", "猫", "🍎", "aé", "a\x00"]
  for x in words do
    out := out ++ [" ".intercalate (words.map fun y => toString (decide (x ++ toString k < y)))]
  -- Overlong forms, surrogates, values above U+10FFFF and bad continuations.
  let encoded : List (List UInt8) := [
    [], [0x41], [0x7f], [0xc2, 0x80], [0xc3, 0xa9], [0xdf, 0xbf], [0xc0, 0x80], [0xc1, 0xbf],
    [0xe0, 0x80, 0x80], [0xe0, 0x9f, 0xbf], [0xe0, 0xa0, 0x80], [0xed, 0x9f, 0xbf],
    [0xed, 0xa0, 0x80], [0xed, 0xbf, 0xbf], [0xee, 0x80, 0x80], [0xef, 0xbf, 0xbf],
    [0xf0, 0x8f, 0xbf, 0xbf], [0xf0, 0x90, 0x80, 0x80], [0xf4, 0x8f, 0xbf, 0xbf],
    [0xf4, 0x90, 0x80, 0x80], [0xf5, 0x80, 0x80, 0x80], [0xf8, 0x88, 0x80, 0x80, 0x80],
    [0xfe], [0xff], [0x80], [0xbf], [0xc3], [0xe2, 0x82], [0xf0, 0x9f, 0x8d], [0xc3, 0x41],
    [0xe2, 0x41, 0xac], [0xf0, 0x9f, 0x41, 0x8e], [0x41, 0xc3, 0xa9, 0x80],
    [0xf0, 0x9f, 0x8d, 0x8e, 0xe7, 0x8c, 0xab]]
  out := out ++ [" ".intercalate (encoded.map fun b =>
    toString (b.foldl (fun a x => a.push (x + k.toUInt8)) ByteArray.empty).validateUTF8)]
  return "\n".intercalate out

def lines (xs : List String) : String := "\n".intercalate xs

/-- Every byte offset of a string, with offsets inside characters, at the end and past it. -/
def positions (k : Nat) : String := lines <| [text, "", "\x00z"].flatMap fun s =>
  (List.range 14 ++ [2^64 - 1, 2^64 + 1]).map fun i =>
    let p : String.Pos.Raw := ⟨i + k⟩
    s!"{(p.get s).toNat} {(p.next s).byteIdx} {(p.get? s).map Char.toNat} {p.set s 'é'} {p.set s '🍎'}"

def slices (k : Nat) : String := lines <| ["", " a", "猫 b ", text].map fun s =>
  let t := (s ++ toString k).trimAscii
  s!"{t} {hash t} {decide (t < "b".toSlice)} {t == "a0".toSlice} {(compare s text).isLT} {s.startsWith "猫"} \
    {(s.splitOn " ").length} {s.toList.map Char.toNat} {String.ofList s.toList.reverse}"

def arrayOps (k : Nat) : String := Id.run do
  let a := Array.replicate 4 (k + 1) ++ #[7, 8, 9]
  let shared := a
  let a := (a.set! 1 5).swapIfInBounds 0 6 |>.swapIfInBounds 0 100
  let empty : Array Nat := #[]
  let b : ByteArray := ⟨#[1, 2, 3, 4, 5]⟩
  let mut out := [toString a, toString shared, toString a.pop, toString empty.pop, toString (a[k + 2]!),
    toString (a.toList), toString (Array.replicate k 3), toString (hash b), toString (b == b.push 1),
    toString (b.set! 2 (300 + k).toUInt8).data, toString (b.get! (k + 1))]
  for (src, dst, len) in [(0, 0, 2), (3, 1, 9), (1, 5, 3), (1, 9, 3), (9, 0, 1), (0, 4, 1000)] do
    out := out ++ [toString (b.copySlice (src + k) b dst len).data]
  let f : FloatArray := (FloatArray.empty.push 1.5).push (k.toFloat + 2)
  let f := (f.set! 0 3.25).push (f.get! 1)
  return lines (out ++ [toString f.data, toString f.size])

def specials : List Float := [0.0, -0.0, 1.0, -1.0, 0.5, 1.5, 2.5, -2.5, 0.0078125, 0.0234375, 0.1, 1e-7,
  127.5, 128.0, -128.5, -129.0, 255.9, 256.0, 65535.5, 2147483647.5, -2147483648.5, 4294967295.5, 1e15,
  9223372036854775807.0, -9223372036854775808.0, 18446744073709549568.0, 18446744073709551616.0, 1e22, 1e300,
  5e-324, 2.2250738585072014e-308, 1.7976931348623157e308, 3.4028235677973366e38, 1.401298464324817e-45,
  7.006492321624085e-46, 1.0/0.0, -1.0/0.0, 0.0/0.0]

def frexp64 (x : Float) : String := let (m, e) := x.frExp; s!"{m.toBits} {e}"
def frexp32 (x : Float32) : String := let (m, e) := x.frExp; s!"{m.toBits} {e}"

def floats (k : Nat) : String := lines <| specials.map fun x =>
  let x := x + k.toFloat
  let y := x.toFloat32
  let scales : List Int := [-2000, -1074, -149, -30, 1, 24, 1000, 2^31, 2^70, -2^31, -2^31 - 1, -2^70]
  s!"{x} {x.toBits} {(-x).toBits} {y} {y.toBits} {y.toFloat.toBits} {x.isNaN} {x.isInf} {x.isFinite} \
    {y.isNaN} {y.isInf} {y.isFinite} {x == 1.0} {decide (x < 1.0)} {decide (x ≤ 1.0)} {y == 1.0} {decide (y < 1.0)} {decide (y ≤ 1.0)} \
    {x.toUInt8} {x.toUInt16} {x.toUInt32} {x.toUInt64} {x.toUSize} \
    {x.toInt8} {x.toInt16} {x.toInt32} {x.toInt64} {x.toISize} \
    {y.toUInt8} {y.toUInt16} {y.toUInt32} {y.toUInt64} {y.toUSize} \
    {y.toInt8} {y.toInt16} {y.toInt32} {y.toInt64} {y.toISize} \
    {x.sqrt.toBits} {x.floor.toBits} {x.ceil.toBits} {x.round.toBits} {x.abs.toBits} \
    {y.sqrt.toBits} {y.floor.toBits} {y.ceil.toBits} {y.round.toBits} {y.abs.toBits} \
    {frexp64 x} {frexp32 y} {scales.map fun i => ((x.scaleB i).toBits, (y.scaleB i).toBits)} \
    {specials.map fun z => ((x + z).toBits, (x - z).toBits, (x * z).toBits, (x / z).toBits)} \
    {specials.map fun z => let z := z.toFloat32; ((y + z).toBits, (y - z).toBits, (y * z).toBits, (y / z).toBits)}"

def casts (k : Nat) : String := lines <| wide.map fun (i : Int) =>
  let i : Int := i + k
  let (a, b, c, d, e) := (i.toInt8, i.toInt16, i.toInt32, i.toInt64, i.toISize)
  let n := i.natAbs
  let (p, q, r, s, t) := (n.toUInt8, n.toUInt16, n.toUInt32, n.toUInt64, n.toUSize)
  let odd := n % 2 == 1
  s!"{a.toInt16} {a.toInt32} {a.toInt64} {a.toISize} {b.toInt8} {b.toInt32} {b.toInt64} {b.toISize} \
    {c.toInt8} {c.toInt16} {c.toInt64} {c.toISize} {d.toInt8} {d.toInt16} {d.toInt32} {d.toISize} \
    {e.toInt8} {e.toInt16} {e.toInt32} {e.toInt64} {p.toUInt16} {p.toUInt32} {p.toUInt64} {p.toUSize} \
    {q.toUInt8} {q.toUInt32} {q.toUInt64} {q.toUSize} {r.toUInt8} {r.toUInt16} {r.toUInt64} {r.toUSize} \
    {s.toUInt8} {s.toUInt16} {s.toUInt32} {s.toUSize} {t.toUInt8} {t.toUInt16} {t.toUInt32} {t.toUInt64} \
    {p.log2} {q.log2} {r.log2} {s.log2} {t.log2} \
    {odd.toUInt8} {odd.toUInt16} {odd.toUInt32} {odd.toUInt64} {odd.toUSize} \
    {odd.toInt8} {odd.toInt16} {odd.toInt32} {odd.toInt64} {odd.toISize}"

structure Mixed where
  name : String
  small : UInt8
  size : USize
  ratio : Float
  half : UInt16
  single : Float32
  flag : Bool
  big : Nat
  word : UInt64

@[noinline] def bump (m : Mixed) (n : UInt8) : Mixed :=
  {m with small := m.small + n, size := m.size * 3, ratio := m.ratio / 2, half := m.half - 1, flag := !m.flag}

@[noinline] def rename (m : Mixed) : Mixed := {m with name := m.name ++ "!", single := -m.single, word := m.word + 1}

def showMixed (m : Mixed) : String :=
  s!"{m.name} {m.small} {m.size} {m.ratio} {m.half} {m.single} {m.flag} {m.big} {m.word}"

def fields (k : Nat) : String :=
  let m : Mixed := ⟨"m", 250, (2^64 - 3).toUSize, 0.75, k.toUInt16, 1.5, false, 2^80 + k, (2^64 - 1).toUInt64⟩
  let n := rename (bump m 9)
  lines [showMixed m, showMixed n, showMixed (bump (rename n) 1)]

inductive Shape where
  | empty | full
  | leaf (n : Nat)
  | node (l r : Shape) (weight : UInt32)

def Shape.grow : Nat → Shape
  | 0 => .empty
  | 1 => .full
  | 2 => .leaf (2^70)
  | n + 3 => .node (grow n) (grow (n + 1)) n.toUInt32

def Shape.mirror : Shape → Shape
  | .node l r w => .node r.mirror l.mirror (w + 1)
  | s => s

def Shape.show : Shape → String
  | .empty => "e"
  | .full => "f"
  | .leaf n => toString n
  | .node l r w => s!"({l.show} {r.show} {w})"

def shapes (k : Nat) : String :=
  let s := Shape.grow (k + 9)
  lines [s.show, s.mirror.show, s.mirror.mirror.show]

def accumulate (n : Nat) : ST σ (Nat × Nat) := do
  let total : ST.Ref σ Nat ← ST.mkRef 0
  for i in [0:n] do total.modify (· + i)
  let before ← total.swap 5
  return (before, ← total.get)

@[noinline] def sameCell (x y : ST.Ref σ Nat) : ST σ Bool := x.ptrEq y

def cells : ST σ (Bool × Bool) := do
  let x ← ST.mkRef 1
  let y ← ST.mkRef 1
  return (← sameCell x x, ← sameCell x y)

def effects (k : Nat) : String :=
  let caught : Except String Nat := do
    if k = 0 then throw "zero"
    return k
  let nested : EStateM String Nat Nat := tryCatch (do set 3; throw "x") fun e => return e.length + (← get)
  let result := match nested.run k with | .ok a s => s!"{a} {s}" | .error e s => s!"{e} {s}"
  s!"{runST fun _ => accumulate (k + 10)} {runST fun _ => cells} \
    {match caught with | .ok n => toString n | .error e => e} {result}"

def names (k : Nat) : String :=
  let n := (`a.b).num k
  toString [n == (`a.b).num 0, n == (`a.c).num 0, n == `a.b, n == .anonymous, (`a.b).str "é" == `a.b.é]

def numbers (k : Nat) : String := lines <| naturals.flatMap fun x => (naturals.map (· + k)).map fun y =>
  s!"{x + y} {x - y} {x * y} {x / y} {x % y} {x.succ} {x.pred} {decide (x = y)} {decide (x ≤ y)} {decide (x < y)} \
    {Nat.powMod x (y % 1000) (y + 1)} {(x * (y + 1)).divExact (y + 1) (Nat.dvd_mul_left ..)}"

def signedNumbers (k : Nat) : String := lines <| integers.flatMap fun (x : Int) => (integers.map fun y => y + (k : Int)).map fun (y : Int) =>
  s!"{x + y} {x - y} {x * y} {x / y} {x % y} {x.tdiv y} {x.tmod y} {-x} {x.natAbs} {x.toNat} \
    {decide (x = y)} {decide (x ≤ y)} {decide (x < y)}"

/-- Accesses with a proof of the bound, and the operations on whole buffers. -/
def bounded (k : Nat) : String := Id.run do
  let a := #[1 + k, 2, 3]
  let b : ByteArray := ⟨#[9, 8, (7 + k).toUInt8]⟩
  let f : FloatArray := ⟨#[0.5, k.toFloat]⟩
  let s := text ++ toString k
  let mut out := []
  for i in [0, 1, 2, 3] do
    let i := i + k
    if h : i < a.size then
      out := out ++ [s!"{a[i]} {a.set i 7 h} {a.swap i 0 h (Nat.zero_lt_of_lt h)}"]
    if h : i < b.size then
      out := out ++ [s!"{b.get i h} {(b.set i 5 h).data} {if h : i.toUSize.toNat < b.size then (b.uset i.toUSize 6 h).data else #[]}"]
    if h : i < f.size then
      let g := f.set i 2.5 h
      out := out ++ [s!"{f.get i h} {g.data} {if h : i.toUSize.toNat < f.size then ((f.uset i.toUSize 6 h).data, f.uget i.toUSize h) else (#[], 0)}"]
  let big : Int := (2^70 + k : Nat)
  return lines (out ++ [toString s.toUTF8.data, toString (String.fromUTF8! s.toUTF8), toString s.length,
    toString (s == text ++ "0", s == text), toString (String.Pos.Raw.get! s ⟨k + 1⟩).toNat, toString b.usize,
    toString ((big * -3).divExact (-3) (Int.dvd_mul_left ..)), toString (strictAnd (k == 0) (k == 1), strictOr (k == 0) (k == 1)),
    toString (decide (0 ≤ big), decide (0 ≤ -big))])

/-- A constant that reads one whose name sorts after it. -/
def aConstant : Array Nat := zConstant.map (· * 2)
where zConstant : Array Nat := (List.range 5).toArray

define_many

def manyCalls (k : Nat) : String :=
  toString ([0, 1, 2].map fun n => (many_values (n + k), applyNat (many_partial (n + k)) 5))

/-- Functions that return closures, applied to fewer and to more arguments than they take. -/
@[noinline] def adder (a b : Nat) : Nat → Nat → Nat := if a == 0 then fun x y => x * y + b else fun x => (x + a + b + ·)

@[noinline] def applyTwice (f : Nat → Nat → Nat → Nat → Nat) (n : Nat) : Nat :=
  let g := f n 3
  f 0 n 4 5 + g 1 2 + ([1, 2].map g).foldl (fun acc h => acc + h 7) 0

def applications (k : Nat) : String := toString (applyTwice adder k, applyTwice adder (k + 1))

/-- Unsigned, integer, float, string and byte-array runtime functions. -/
def recent (k : Nat) : String := Id.run do
  let order : Ordering → String := fun | .lt => "<" | .eq => "=" | .gt => ">"
  let mut out : List String := []
  let floats := [0.0, -0.0, 1.5, -2.0, 1.0 / 0.0, -1.0 / 0.0, 0.0 / 0.0].map fun x => x * (k + 1).toFloat
  for x in floats do
    for y in floats do
      out := out ++ [s!"{x.minimum y} {x.maximum y} {x.minimumNumber y} {x.maximumNumber y}"]
  let singles := floats.map Float.toFloat32
  for x in singles do
    for y in singles do
      out := out ++ [s!"{x.minimum y} {x.maximum y} {x.minimumNumber y} {x.maximumNumber y}"]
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

end Vectors
