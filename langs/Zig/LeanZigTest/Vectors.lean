namespace LeanZigTest.Vectors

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

def big (n : Nat) := (n * n + 18446744073709551617) / 13
def doubles (x y : Float) := ((x + y) - x).toBits

-- Quiet and signaling NaNs with payloads and signs, next to infinities and ordinary values.
def floatBits (k : Nat) : String :=
  let doubles : List UInt64 := [0x7ff8000000000000, 0x7ff8000000000001, 0xfff8000000000000,
    0x7ff0000000000001, 0xffffffffffffffff, 0x7ff0000000000000, 0xfff0000000000000,
    0x8000000000000000, 0x3ff0000000000000]
  let singles : List UInt32 := [0x7fc00000, 0x7fc00001, 0xffc00000, 0x7f800001, 0xffffffff,
    0x7f800000, 0xff800000, 0x80000000, 0x3f800000]
  " ".intercalate (doubles.map (fun x => toString (Float.ofBits (x + k.toUInt64)).toBits) ++
    singles.map fun x => toString (Float32.ofBits (x + k.toUInt32)).toBits)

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
    9223372036854775807]
def isizes : List ISize :=
  [-9223372036854775808, -9223372036854775807, -65, -64, -63, -1, 0, 1, 63, 64, 65,
    9223372036854775807]
def uint8s : List UInt8 := [0, 1, 2, 7, 8, 9, 127, 128, 254, 255]
def uint16s : List UInt16 := [0, 1, 15, 16, 17, 32768, 65534, 65535]
def uint32s : List UInt32 := [0, 1, 2, 31, 32, 33, 2147483648, 4294967294, 4294967295]
def uint64s : List UInt64 :=
  [0, 1, 2, 63, 64, 65, 9223372036854775808, 18446744073709551614, 18446744073709551615]
def usizes : List USize :=
  [0, 1, 2, 63, 64, 65, 9223372036854775808, 18446744073709551614, 18446744073709551615]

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
    out := out ++ [s!"{p.isValid s} {p.atEnd s} {(p.prev s).byteIdx} {(p.next s).byteIdx} {byte}"]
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

-- Arithmetic, conversions, text and the parts of floating-point numbers.
def floats (k : Nat) : String := Id.run do
  let xs : List Float := [0.0, -0.0, 1.0, -1.5, 0.1, 3.7, 1e300, 5e-324, 2.5e-310, 123456789.125, 1.0 / 0.0, -1.0 / 0.0, 0.0 / 0.0]
  let xs := xs.map (· + Float.ofNat k)
  let mut out : List String := []
  for x in xs do
    let (m, e) := x.frExp
    out := out ++ [s!"{x} {m} {e} {(x.scaleB 3).toBits} {(x.scaleB (-1074)).toBits} {(x.scaleB (2^70)).toBits} \
      {x.toUInt8} {x.toUInt16} {x.toUInt32} {x.toUInt64} {x.toInt8} {x.toInt64} {x.toFloat32} {x.toFloat32.toBits} \
      {x.floor} {x.ceil} {x.round} {x.abs} {x.sqrt.toBits} {(-x).toBits} {x.isNaN} {x.isFinite} {x.isInf}"]
    for y in xs do
      out := out ++ [s!"{(x + y).toBits} {(x - y).toBits} {(x * y).toBits} {(x / y).toBits} {decide (x < y)} {decide (x ≤ y)} {x == y}"]
  let ys := xs.map Float.toFloat32
  for x in ys do
    let (m, e) := x.frExp
    out := out ++ [s!"{x} {m} {e} {(x.scaleB 3).toBits} {x.toUInt32} {x.toInt32} {x.toFloat.toBits} {x.sqrt.toBits}"]
    for y in ys do
      out := out ++ [s!"{(x + y).toBits} {(x - y).toBits} {(x * y).toBits} {(x / y).toBits} {decide (x < y)} {decide (x ≤ y)} {x == y}"]
  out := out ++ [s!"{Float.sin 0 + Float.ofNat k} {Float.ofScientific (12345 + k) true 3} {Float.ofInt (-7 - k)} {Float.ofNat (2^80 + k)}"]
  return "\n".intercalate out

structure Point where
  x : Nat
  y : Int
  deriving Repr, BEq, DecidableEq, Hashable

/-- Object fields, words and scalars of all sizes in one constructor. -/
structure Mixed where
  a : UInt8
  p : Point
  b : UInt64
  c : Float
  d : UInt16
  s : String
  e : USize
  f : Float32
  g : UInt32
  h : Bool

inductive Tree where
  | leaf
  | node (left : Tree) (value : Nat) (right : Tree)

inductive Shape where
  | empty
  | circle (radius : Float)
  | rect (w h : UInt32)
  | group (name : String) (items : List Shape)

inductive Color where
  | red | green | blue
  deriving Repr, DecidableEq

@[noinline] def Tree.insert (t : Tree) (v : Nat) : Tree :=
  match t with
  | .leaf => .node .leaf v .leaf
  | .node l x r => if v < x then .node (l.insert v) x r else if x < v then .node l x (r.insert v) else t

@[noinline] def Tree.toList : Tree → List Nat
  | .leaf => []
  | .node l x r => l.toList ++ x :: r.toList

partial def Shape.show : Shape → String
  | .empty => "empty"
  | .circle r => s!"circle {r}"
  | .rect w h => s!"rect {w}x{h}"
  | .group name items => s!"{name}[{", ".intercalate (items.map Shape.show)}]"

@[noinline] def Color.next : Color → Color
  | .red => .green
  | .green => .blue
  | .blue => .red

@[noinline] def Mixed.bump (m : Mixed) : Mixed :=
  { m with a := m.a + 1, b := m.b * 3, c := m.c / 2, d := m.d - 1, e := m.e + 5, f := m.f + 0.5, g := m.g ^^^ 7, h := !m.h,
           p.y := m.p.y - 9, s := m.s ++ "!" }

def Mixed.show (m : Mixed) : String :=
  s!"{m.a} {repr m.p} {m.b} {m.c} {m.d} {m.s} {m.e} {m.f} {m.g} {m.h}"

def data (k : Nat) : String := Id.run do
  let m : Mixed := {a := 255, p := {x := k, y := -3}, b := 2^63, c := 1.25, d := 0, s := "m" ++ toString k, e := 9, f := 2.5, g := 8, h := true}
  let shared := m.bump
  let mut out := [m.show, shared.show, shared.bump.bump.show, shared.show]
  let mut t := Tree.leaf
  for v in [5, 2, 8, 1, 9, 3, 5, 7] do t := t.insert ((v + k) * 2^62)
  let old := t
  t := t.insert (k + 4)
  out := out ++ [toString t.toList, toString old.toList]
  out := out ++ [(Shape.group "g" [.empty, .circle (1.5 + k.toFloat), .group "h" [.rect 3 k.toUInt32], .rect 1 2]).show]
  let mut c := Color.red
  for _ in [0:k + 4] do c := c.next
  out := out ++ [reprStr c, toString (decide (c = .green)), toString (hash ({x := k, y := 2^70} : Point))]
  return "\n".intercalate out

@[noinline] def compose (fs : List (Nat → Nat)) : Nat → Nat := fs.foldr (· ∘ ·) id

@[noinline] def many (a b c d e f g h i j k l m n o p q r : Nat) : Nat :=
  a + 2*b + 3*c + 4*d + 5*e + 6*f + 7*g + 8*h + 9*i + 10*j + 11*k + 12*l + 13*m + 14*n + 15*o + 16*p + 17*q + 18*r

@[noinline] def applyMany (f : Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat → Nat) (x : Nat) : Nat :=
  f x 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18

@[noinline] def scalars (a : UInt8) (b : Float) (c : UInt64) (d : Bool) (s : String) : String := s!"{a} {b} {c} {d} {s}"

@[noinline] def adder (x : Nat) : Nat → Nat → Nat := if x = 0 then fun a b => a * b else fun a b => a + b + x

def closures (k : Nat) : String := Id.run do
  let add := fun (x y z : Nat) => x * 100 + y * 10 + z
  let partials := [add k, add (k + 1), add 7]
  let mut out := partials.map fun f => toString ((f 1 2, [3, 4].map (f 5)))
  out := out ++ [toString (compose [(· + k), (· * 3), (· - 1)] 10)]
  out := out ++ [toString (applyMany many k), toString (applyMany (fun a => many (a + 1)) k)]
  let f := scalars k.toUInt8
  let g := f 2.5
  out := out ++ (List.map (g (2^64 - 1) (k == 0)) ["p", "q"]) ++ [g 1 false "r"]
  out := out ++ [toString (adder k 3 4, adder (k + 1) 3 4, ([1, 2, 3].map (adder k)).map (· 5))]
  return "\n".intercalate out

@[noinline] def slow (label : String) (n : Nat) : Thunk String := Thunk.mk fun _ => label ++ toString (n * n)

def shared : Thunk Nat := Thunk.mk fun _ => (List.range 100).foldl (· + ·) 0

def thunks (k : Nat) : String :=
  let t := slow "square " (k + 12)
  let u := t.map (· ++ "?")
  let v := (Thunk.pure (k + 1)).bind fun n => slow "bound " n
  s!"{t.get} {t.get} {u.get} {v.get} {shared.get} {shared.get + k}"

-- Joins with several jumps, one inside the body of another, and in a loop.
@[noinline] def branches (a b : Nat) (s : String) : String := Id.run do
  let mut x := 0
  let mut t := s
  if a % 2 == 0 then x := a * 3 else if b % 2 == 0 then t := t ++ "b" else x := b
  if x > 5 then t := t ++ "x" else x := x + a
  let u := if t.length > 3 then t ++ toString x else if x == 0 then "zero" else t
  return s!"{x} {t} {u}"

@[noinline] def search (n i best : Nat) (swap : Bool) : Nat :=
  if i ≥ n then best else
    let v := if swap then i * 7 % 13 else if i % 3 == 0 then best + 1 else i
    search n (i + 1) (if v > best then v - 1 else best) (!swap)

@[noinline] def rotate (n a b c : Nat) : Nat × Nat × Nat := if n = 0 then (a, b, c) else rotate (n - 1) b c a

def joins (k : Nat) : String := Id.run do
  let mut out := []
  for a in [0, 1, 2, 3, 8] do
    for b in [0, 1, 6] do out := out ++ [branches (a + k) b "s", toString (search (a * 5 + k) 0 b (b == 1))]
  return "\n".intercalate (out ++ [toString (rotate (k + 7) 1 2 3)])

def bigTable : Array Nat := #[2^63 - 1, 2^63, 2^64, 2^128 + 5, 0]
def threshold : UInt64 := (bigTable.foldl (· + ·) 0).toUInt64 + 3
def ratio : Float := Float.ofNat bigTable.size / 3
def flag : UInt8 := threshold.toUInt8
def name32 : UInt32 := "ab".hash.toUInt32

mutual
  /-- Steps with scalars of all kinds in their arguments and results. -/
  @[noinline] partial def ping (n : UInt64) (x : Float) (y : Float32) (b : UInt8) (w : UInt16) (u : USize) (s : String) : Float :=
    if n == 0 then x + y.toFloat + b.toFloat + w.toFloat + u.toFloat + s.length.toFloat
    else pong (n - 1) y s (x + 0.5) (w + 3) b (u * 3)

  @[noinline] partial def pong (n : UInt64) (y : Float32) (s : String) (x : Float) (w : UInt16) (b : UInt8) (u : USize) : Float :=
    if n == 0 then x - y.toFloat - b.toFloat - w.toFloat - u.toFloat
    else ping (n - 1) (-x) (y / 2) (b + 100) (w * 7) (u + 1) (if n % 16 == 0 then s ++ "s" else s)
end

mutual
  @[noinline] partial def isEven (n : UInt32) : Bool := if n == 0 then true else isOdd (n - 1)
  @[noinline] partial def isOdd (n : UInt32) : Bool := if n == 0 then false else isEven (n - 1)
end

def steps (k : Nat) : String :=
  " ".intercalate <| [0, 1, 2, 7, 64, 101].map fun n =>
    s!"{(ping (n + k.toUInt64) 1.5 (-8) 200 65535 (2^63) "s").toBits} {isEven n.toUInt32}"

def constants (k : Nat) : String :=
  s!"{bigTable[k]!} {bigTable} {threshold} {ratio} {flag} {name32} {2^200 + k} {-(2^70 : Int) - k}"

def containers (k : Nat) : String := Id.run do
  let a := (Array.range 10).map (· + k)
  let b := a.push 99
  let mut c := b
  for i in [0:5] do c := c.modify i (· * 2)
  let mut bytes := "bytes".toUTF8
  for i in [0:4] do bytes := bytes.push (250 + i + k).toUInt8
  let copied := (bytes.extract 2 7).append (bytes.set! 0 1)
  let mut fs := FloatArray.empty
  for i in [0:4] do fs := fs.push (i.toFloat / 4)
  let old := fs
  fs := fs.set! 1 9.5
  let sums := a.mapM (m := Except String) fun x => if x > 100 then .error "big" else .ok (x * 2)
  return s!"{(sums.toOption.getD #[]).map (· + 1)} {a.mapIdx (· * ·)} {a.pop.map toString} {a} {b.pop.size} {c} {c.swapIfInBounds 0 9} {bytes} {copied} {copied.hash} {fs} {old} {c.qsort (· > ·)} \
    {(c.toSubarray 2 5).foldl (· + ·) 0} {String.fromUTF8? copied |>.isSome} {a.contains 4} {b.reverse} {#[c, a].flatten.size}"

def text2 (k : Nat) : String :=
  let s := text ++ "-" ++ toString k
  s!"{s.length} {s.utf8ByteSize} {s.toUpper} {s.toList} {s.splitOn "-"} {String.ofList s.toList.reverse} {s.toUTF8} \
    {(s.toNat?, "123".toNat?, "-45".toInt?)} {s.any (· == '猫')} {s.replace "a" "bb"} {s.hash} {decide ("b" < s)} {repr s} {s.isPrefixOf (s ++ "x")}"

@[noinline] def checked (n : Nat) : Except String Nat := if n > 2 then .error s!"{n} is too big" else .ok (n * 2)

def monads (k : Nat) : String := Id.run do
  let sum : Nat → Except String Nat := fun n => do
    let a ← checked n
    let b ← checked (a + k)
    return a + b
  let counter : StateT Nat (Except String) String := do
    for i in [0:3] do modify (· + i)
    let n ← get
    if n > 100 then throw "never"
    return s!"state {n}"
  let shown := fun (r : Except String Nat) => match r with
    | .ok v => s!"ok {v}"
    | .error e => s!"error {e}"
  let mut out := [0, 1, 2, 3].map (shown ∘ sum)
  match counter.run k with
  | .ok (s, n) => out := out ++ [s!"{s} {n}"]
  | .error e => out := out ++ [e]
  return "\n".intercalate out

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

end LeanZigTest.Vectors
