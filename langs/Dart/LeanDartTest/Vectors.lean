import LeanDartTest.ExternCases

/-! The texts that the generated Dart code and Lean's C backend must compute alike. A test calls `vector i 0`, so that
    the compiler cannot compute a text in advance. -/

namespace LeanDartTest.Vectors

def trunc (x y : Int) := x.tdiv y
def rem (x y : Int) := x.tmod y
def euclid (x y : Int) := x / y
def modulus (x y : Int) := x % y
def signed (x : Int) := (x.toISize + 1).toInt
def unsigned (x : Nat) := (x.toUSize + 1).toNat
def rounded (x y : Float32) := ((x + y) - x).toBits
def mix (x y : UInt64) := mixHash x y
def stringHash (s : String) : UInt64 := hash s
def literal := "\\(x) \x00\"\\日本🍎\n"

def grow (n : Nat) (a : Array Nat) : Array Nat :=
  if n = 0 then a else grow (n - 1) (a.push n)

def repeatChar (n : Nat) (s : String) : String :=
  if n = 0 then s else repeatChar (n - 1) (s.push '雪')

def buildList (n : Nat) (xs : List Nat) : List Nat :=
  if n = 0 then xs else buildList (n - 1) (n :: xs)

@[noinline] def joined (n : Nat) : Nat :=
  let k := if n == 0 then 42 else n + 3
  (k * k + k) * (k + 1)

def reverse (xs acc : List Nat) : List Nat :=
  match xs with
  | [] => acc
  | x :: rest => reverse rest (x :: acc)

def growBytes (n : Nat) (b : ByteArray) : ByteArray :=
  if n = 0 then b else growBytes (n - 1) (b.push n.toUInt8)

def big (n : Nat) := (n * n + 18446744073709551617) / 13
def doubles (x y : Float) := ((x + y) - x).toBits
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
  [0, 1, 2, 63, 64, 65, 9223372036854775808, 9223372586610589697, 0x8000017FFFFFFC00,
    18446744073709551614, 18446744073709551615]
def usizes : List USize :=
  [0, 1, 2, 63, 64, 65, 9223372036854775808, 9223372586610589697, 0x8000017FFFFFFC00, 18446744073709551614,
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

@[noinline] def slow (n : Nat) : Thunk Nat := Thunk.mk fun _ => n * n

def effects (k : Nat) : String :=
  let t := slow (k + 12)
  let caught : Except String Nat := do
    if k = 0 then throw "zero"
    return k
  let nested : EStateM String Nat Nat := tryCatch (do set 3; throw "x") fun e => return e.length + (← get)
  let result := match nested.run k with | .ok a s => s!"{a} {s}" | .error e s => s!"{e} {s}"
  s!"{runST fun _ => accumulate (k + 10)} {t.get + t.get} {(Thunk.pure k).get} \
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

def small (k : Nat) : String := lines <| [0, 1, 17, 100].map fun n =>
  toString [joined (n + k), big (n + k), (reverse (buildList (n + k) []) []).length, (grow n #[k]).size,
    (growBytes n ByteArray.empty).size, (repeatChar n "a").length]

def divisions (k : Nat) : String := lines <| [-18446744073709551619, -9223372036854775808, -7, 0, 7, 18446744073709551619].map
  fun (x : Int) => toString <| [-18446744073709551619, -3, -1, 0, 1, 3].map fun (y : Int) =>
    let x := x + k
    (trunc x y, rem x y, euclid x y, modulus x y)

def mixed (k : Nat) : String := lines [
  toString (signed (9223372036854775807 - k), unsigned (18446744073709551615 - k)),
  toString (rounded (16777216 + k.toFloat32) 1, doubles (16777216 + k.toFloat) 1),
  toString ((mix (123 + k.toUInt64) 18446744073709551615), atByte "猫🍎" ⟨3 + k⟩),
  toString (["", "猫🍎", "abcdefgh", literal, "abcdefghi"].map fun s => stringHash (s ++ (if k = 0 then "" else "x"))),
  toString literal.toUTF8.data, toString aConstant]

def bitwise (k : Nat) : String := lines <| integers.map fun (x : Int) =>
  let x := x + k
  " ".intercalate (integers.map fun y => s!"{intLand x y} {intLor x y} {intXor x y}") ++
    toString ([0, 1, 2, 3, 63, 64, 65].map fun n => x ^ n)

/-- Numbers next to the middle of two `Float32` values. A conversion through `Float` rounds some of them twice. -/
def halfway : List Nat :=
  [2^24, 2^53, 2^62, 2^63, 2^64, 2^90, 2^127].flatMap fun (n : Nat) =>
    let step := n / 2^23
    [n + step / 2 - 1, n + step / 2, n + step / 2 + 1, n + step + step / 2 - 1, n + step + step / 2, n + 2 * step - 1]

def singles (k : Nat) : String :=
  let wide := [9223372586610589697, 0x8000017FFFFFFC00, 0x7FFFFFBFFFFFFFFF, 0x7FFFFFC000000000, 2^128 - 2^103 - 1, 2^128 - 2^103,
    2^128, 2^200] ++ halfway
  lines <| wide.map fun n =>
    let n := n + k
    let i := Int.negSucc n
    s!"{n.toUInt64.toFloat32.toBits} {n.toUSize.toFloat32.toBits} {n.toUInt64.toInt64.toFloat32.toBits} \
      {i.toInt64.toFloat32.toBits} {i.toISize.toFloat32.toBits} {(Float32.ofNat n).toBits} {(Float32.ofInt i).toBits} \
      {n.toUInt64.toFloat.toBits} {i.toInt64.toFloat.toBits} {(Float.ofNat n).toBits} {(Float.ofInt i).toBits} \
      {(Float32.ofScientific n true 7).toBits} {(Float32.ofScientific n false 3).toBits} \
      {(Float.ofScientific n true 30).toBits} {(Float.ofScientific n true 340).toBits} {n.toFloat} {n.toFloat32}"

/-- The sign of zero, the subnormal numbers and the exponents outside the range of a C `int`. -/
def scales (k : Nat) : String := lines <| (specials ++ [2.2250738585072009e-308, 1.5e-323, 8.0e-45, 1.1754942e-38]).map fun (x : Float) =>
  let x := if k = 0 then x else x + 1
  let exponents : List Int := [-2^70, -2147483649, -2147483648, -2147483647, -5000, -2098, -1100, -1075, -1074, -1073, -1022,
    -1021, -200, -151, -150, -149, -126, -1, 0, 1, 23, 52, 127, 128, 277, 1023, 1024, 2097, 5000, 2147483647, 2147483648, 2^70]
  s!"{x} {x.toBits} {frexp64 x} {x.toFloat32} {frexp32 x.toFloat32} \
    {exponents.map fun e => ((x.scaleB e).toBits, (x.toFloat32.scaleB e).toBits)} \
    {(x.round.toBits, x.floor.toBits, x.ceil.toBits, x.abs.toBits, x.sqrt.toBits)}"

/-- Text that starts with a byte order mark, and a mark inside. -/
def marks (k : Nat) : String := lines <| ["\uFEFFa", "a\uFEFF", "\uFEFF", "\x00\x00", "\uFFFF𐀀"].map fun s =>
  let s := s ++ if k = 0 then "" else "x"
  s!"{(String.fromUTF8? s.toUTF8).map (·.toList.map Char.toNat)} {s.length} {s.utf8ByteSize} {hash s} \
    {decide (s < "𐀀")} {decide ("\uFFFF" < s)} {(List.range 8).map fun i => ((String.Pos.Raw.next s ⟨i⟩).byteIdx, (String.Pos.Raw.prev s ⟨i⟩).byteIdx)}"

@[noinline] def addAll (a b c d e : Nat) : Nat := a + 2 * b + 3 * c + 4 * d + 5 * e

@[noinline] def typed (a : UInt8) (b : Float) (c : UInt64) (d : Float32) (s : @& String) : String := s!"{a} {b} {c} {d} {s}"

@[noinline] def twice (f : α → α) (x : α) : α := f (f x)

@[noinline] def chooser (n : Nat) : Nat → Nat → Nat := if n = 0 then fun a => addAll a 1 2 3 else fun a b => a - b

/-- Partial applications, calls with too many arguments, and closures that several owners share. -/
def closures (k : Nat) : String := Id.run do
  let one := addAll (k + 1)
  let two := one 2 3
  let texts := [typed 200, typed (k.toUInt8 + 1)].map fun f => f 0.5 (2^64 - 1) 1.5
  let mut out := [toString (two 4 5, two 6 7, one 1 1 1 1), toString (texts.flatMap fun f => ["a", "b"].map f)]
  let adders := (List.range 4).map fun i => fun (x : Nat) => x * i + k
  out := out ++ [toString (adders.map (twice · 5)), toString (chooser k 9 4, chooser (k + 1) 9 4)]
  out := out ++ [toString ((List.range 6).foldl (fun (f : Nat → Nat) i => fun x => f (x + i) * 2) id k)]
  return lines out

/-- Loops in loops, with join points and swapped variables. -/
def loops (k : Nat) : String := Id.run do
  let mut (a, b) := (k, 1)
  let mut out := #[]
  for i in [0:12] do
    (a, b) := (b, a + b)
    let mut step := 1
    if i % 3 == 0 then step := 2
    if i % 5 == 4 then continue
    for j in [0:i] do
      if j * step > 6 then break
      out := out.push (a * j + step)
  return s!"{a} {b} {out}"

private unsafe def runImpl (act : IO String) : String :=
  match unsafeIO act with
  | .ok s => s
  | .error e => s!"error {e}"

@[implemented_by runImpl, noinline] def run (_ : IO String) : String := ""

def effect (x : Nat) : EIO Nat Nat := if x == 0 then throw 42 else pure (x + 1)

def references (k : Nat) : String := run do
  let r ← IO.mkRef #[k]
  r.modify (·.push 7)
  let old ← r.swap #[1]
  let same ← r.ptrEq r
  let other ← r.ptrEq (← IO.mkRef #[])
  r.set ((← r.get) ++ old)
  let taken ← r.modifyGet fun a => (a.push 0, #[])
  r.set (taken.push taken.size)
  let results ← [k, k + 1].mapM fun x => do
    match ← (effect x).toBaseIO with
    | .ok v => return s!"ok {v}"
    | .error e => return s!"error {e}"
  let caught ← try throw (IO.userError "message") catch e => pure (toString e)
  return s!"{old} {← r.get} {same} {other} {results} {caught} {decide ((← IO.monoMsNow) ≤ (← IO.monoMsNow))}"

/-- The test runs in a directory of its own. -/
def files (k : Nat) : String := run do
  let name := s!"file-{k}.txt"
  let attempt (act : IO String) : IO String := act <|> pure "failed"
  let message (act : IO String) : IO String := try act catch e => pure (toString e)
  IO.FS.writeFile name "é$1\nline"
  IO.FS.withFile name .append fun h => do
    h.putStr "🌱"
    h.write ⟨#[10, 65]⟩
    h.flush
  let all ← IO.FS.readBinFile name
  let lines ← IO.FS.lines name
  let parts ← IO.FS.withFile name .readWrite fun h => do
    let head ← h.read 3
    h.rewind
    h.putStr "é$X"
    h.rewind
    let line ← h.getLine
    -- The buffer of C can still have the bytes after the new end, so the test reads them from another handle.
    h.truncate
    return s!"{head} {line.toUTF8}"
  let info ← System.FilePath.metadata name
  let fresh ← attempt (do discard <| IO.FS.Handle.mk name .writeNew; pure "created")
  let absent ← message (IO.FS.readFile "absent.txt")
  let missing ← message (do discard <| IO.FS.Handle.mk "absent.txt" .readWrite; pure "opened")
  let env := (← IO.getEnv "LEANFRAN_TEST_VALUE", ← IO.getEnv "LEANFRAN_TEST_ABSENT")
  return s!"{all} {lines} {parts} {info.byteSize} {info.type == .file} {fresh} {absent} {missing} {env} \
    {(← IO.FS.readFile name).length} {(← System.FilePath.metadata ".").type == .dir}"

/-- The writes of a handle for appending go to the end of the file, wherever its position is. -/
def appends (k : Nat) : String := run do
  let name := s!"append-{k}.txt"
  IO.FS.writeFile name "first\n"
  let rewound ← IO.FS.withFile name .append fun h => do
    h.putStr "second\n"
    h.rewind
    h.putStr "third\n"
    h.rewind
    h.write ⟨#[33, 10]⟩
    h.flush
    IO.FS.readFile name
  let shared ← IO.FS.withFile name .append fun h => IO.FS.withFile name .append fun other => do
    h.putStr "a\n"
    h.flush
    other.putStr "b\n"
    other.flush
    h.putStr "c\n"
    h.flush
    IO.FS.readFile name
  -- The mode readWrite writes at the position.
  IO.FS.withFile name .readWrite fun h => do
    h.putStr "F"
    h.rewind
    h.putStr "GH"
  let type (path : System.FilePath) : IO String := do
    return match (← path.metadata).type with
      | .dir => "dir"
      | .file => "file"
      | .symlink => "symlink"
      | .other => "other"
  return s!"{rewound}|{shared}|{← IO.FS.readFile name}|{← type "."} {← type ".."} {← type name}"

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

extern_cases

def vectors : Array (String × (Nat → String)) := #[
  ("int8Words", int8Words), ("int16Words", int16Words), ("int32Words", int32Words), ("int64Words", int64Words),
  ("isizeWords", isizeWords), ("uint8Words", uint8Words), ("uint16Words", uint16Words), ("uint32Words", uint32Words),
  ("uint64Words", uint64Words), ("usizeWords", usizeWords), ("natBits", natBits), ("arrays", arrays), ("strings", strings),
  ("positions", positions), ("slices", slices), ("arrayOps", arrayOps), ("floats", floats), ("casts", casts),
  ("fields", fields), ("shapes", shapes), ("effects", effects), ("names", names), ("numbers", numbers),
  ("signedNumbers", signedNumbers), ("bounded", bounded), ("small", small), ("divisions", divisions), ("mixed", mixed),
  ("bitwise", bitwise), ("singles", singles), ("scales", scales), ("marks", marks), ("closures", closures),
  ("loops", loops), ("references", references), ("files", files),
  ("appends", appends), ("recent", recent)]

/-- Count the vectors.
Include automatic cases. -/
def count : Nat := vectors.size + automaticCount

/-- The text number `i`, with its name. -/
def vector (i k : Nat) : String :=
  match vectors[i]? with
  | some (name, f) => s!"{name}\n{f k}\n"
  | none => automatic (i - vectors.size) ++ "\n"

end LeanDartTest.Vectors
