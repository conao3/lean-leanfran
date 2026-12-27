import Std.Data.HashMap
import LeanCljTest.Basic

/-! Test vectors shared by the native oracle and the generated Clojure.

`report` renders every case with Lean's own `Repr`/`toString`, so both
backends must print the same text. -/

namespace LeanCljTest.Vectors

open LeanCljTest.Basic

structure Mixed where
  label : String
  flag : Bool
  small : UInt8
  wide : UInt16
  word : UInt64
  ratio : Float
  deriving Repr

def mkMixed (n : Nat) : Mixed :=
  { label := s!"m{n}", flag := n % 2 == 0, small := n.toUInt8 + 250, wide := n.toUInt16 * 1000,
    word := n.toUInt64 * 0xFFFFFFFFFFFF, ratio := n.toFloat / 3.0 }

inductive Shape where
  | circle (r : Nat)
  | rect (w h : Nat)
  | dot
  deriving Repr, BEq

def area : Shape → Nat
  | .circle r => 3 * r * r
  | .rect w h => w * h
  | .dot => 0

inductive Color where
  | red | green | blue
  deriving Repr, BEq, DecidableEq

def Color.next : Color → Color
  | .red => .green
  | .green => .blue
  | .blue => .red

def fact : Nat → Nat
  | 0 => 1
  | n + 1 => (n + 1) * fact n

def fib (n : Nat) : Nat := Id.run do
  let mut a := 0
  let mut b := 1
  for _ in [0:n] do
    (a, b) := (b, a + b)
  return a

def adder (k : Nat) : Nat → Nat := fun x => x + k

def applyTwice (f : α → α) (x : α) : α := f (f x)

def curry3 (a b c : Nat) : Nat := a * 100 + b * 10 + c

def partials : List Nat :=
  let f := curry3 1
  let g := f 2
  [g 3, (curry3 4 5) 6, applyTwice (adder 7) 1, (List.map (curry3 0 0) [1, 2]).sum].foldl (· + ·) 0 :: [List.length [f, curry3 2]]

def wordFreq (s : String) : List (String × Nat) :=
  let m : Std.HashMap String Nat := (s.splitOn " ").foldl (fun m w => m.insert w (m.getD w 0 + 1)) {}
  (m.toList.toArray.qsort (fun a b => a.1 < b.1)).toList

def unicode : List String :=
  let s := "aé日本🎉z"
  let mid := "aéb"
  [toString s.length, toString s.utf8ByteSize, s.toUpper, String.ofList s.toList.reverse,
   (s.drop 2).toString, (s.take 3).toString, toString (String.Pos.Raw.get s ⟨1⟩), toString (s.contains '🎉'),
   toString ("a,b,,c".splitOn ","), "  trim me ".trimAscii.toString, toString (decide ("x" < "y")), toString ("abc".startsWith "ab"),
   String.Pos.Raw.extract mid ⟨0⟩ ⟨2⟩,
   String.Pos.Raw.extract mid ⟨1⟩ ⟨2⟩,
   String.Pos.Raw.extract mid ⟨2⟩ ⟨3⟩,
   String.Pos.Raw.extract mid ⟨2⟩ ⟨4⟩,
   String.Pos.Raw.extract mid ⟨3⟩ ⟨2⟩,
   String.Pos.Raw.extract mid ⟨1⟩ ⟨2 ^ 100⟩,
   String.Pos.Raw.extract mid ⟨2 ^ 100⟩ ⟨2 ^ 100 + 1⟩,
   toString (String.Pos.Raw.get mid ⟨2⟩),
   toString (String.Pos.Raw.next mid ⟨2⟩).byteIdx,
   toString ((String.Pos.Raw.prev mid ⟨2 ^ 100⟩).byteIdx == 2 ^ 100 - 1),
   String.Pos.Raw.set mid ⟨2⟩ 'X',
   toString ((String.join (List.replicate 4000 "aé日本")).foldl (fun acc c => acc + c.toNat) 0)]

def ints : List Int :=
  [(-7) / 2, (-7) % 2, 7 / (-2), 7 % (-2), Int.tdiv (-7) 2, Int.tmod (-7) 2, Int.fdiv (-7) 2,
   Int.fmod (-7) 2, (-7 : Int) / 0, (-7 : Int) % 0, Int.natAbs (-12), (-3 : Int) ^ 3] ++
  [-9223372036854775808, 9223372036854775807, 9223372036854775808].flatMap fun a =>
    [-1, 1, -9223372036854775808].flatMap fun b =>
      [a / b, a % b, Int.tdiv a b, Int.tmod a b, Int.fdiv a b, Int.fmod a b, a * b, a - b, -a]

def nats : List Nat :=
  [10 - 20, 10 / 0, 10 % 0, 2 ^ 100, Nat.gcd 84 36, Nat.lcm 4 6, 1000000007 * 1000000009,
   (2 ^ 70) / (2 ^ 3), (2 ^ 70) % 1000, Nat.log2 1025, 0xFF &&& 0x0F, 0xF0 ||| 0x0F, 5 ^^^ 3,
   1 <<< 65, (2 ^ 66) >>> 60]

def uints : List String :=
  [toString ((250 : UInt8) + 10), toString ((3 : UInt8) - 5), toString ((200 : UInt8) * 2),
   toString ((0 : UInt16) - 1), toString ((0 : UInt32) - 1), toString ((0 : UInt64) - 1),
   toString ((0xFFFFFFFFFFFFFFFF : UInt64) / 3), toString ((7 : UInt64) % 0),
   toString ((1 : UInt64) <<< 63), toString (((1 : UInt64) <<< 63) >>> 62),
   toString (decide ((0xFFFFFFFFFFFFFFFF : UInt64) < 1)), toString (UInt64.toNat 0xFFFFFFFFFFFFFFFF),
   toString ((300 : Nat).toUInt8), toString ((5 : UInt8).toUInt64 + 1), toString (~~~(0 : UInt32))]

def sints : List String :=
  [toString ((100 : Int8) + 50), toString ((-100 : Int8) - 50), toString ((-7 : Int8) * 3),
   toString (Int8.minValue / (-1 : Int8)), toString (Int8.minValue % (-1 : Int8)),
   toString ((5 : Int8) / 0), toString ((-5 : Int8) % 0), toString Int8.minValue.abs,
   toString ((-16 : Int8) >>> (2 : Int8)), toString ((-16 : Int8) >>> (-6 : Int8)),
   toString ((1 : Int8) <<< (-7 : Int8)), toString (~~~(0 : Int8)),
   toString (decide ((-5 : Int8) < (3 : Int8))), toString ((-1 : Int8).toInt32),
   toString ((-1 : Int8).toInt64), toString ((-1 : Int8).toISize),
   toString ((30000 : Int16) + 10000), toString (Int16.minValue / (-1 : Int16)),
   toString ((-30000 : Int16).toInt), toString ((2147483647 : Int32) + 1),
   toString (Int32.minValue / (-1 : Int32)), toString ((-7 : Int32) / 2), toString ((-7 : Int32) % 2),
   toString ((-16 : Int32) >>> (-1 : Int32)), toString ((-42 : Int32).toFloat),
   toString ((Int64.maxValue) + 1), toString (Int64.minValue / (-1 : Int64)),
   toString (Int64.minValue % (-1 : Int64)), toString Int64.minValue.abs,
   toString ((-16 : Int64) >>> (2 : Int64)), toString (Int64.ofInt (-9223372036854775808)).toInt,
   toString ((ISize.ofInt (-42)) - 8).toInt, toString (ISize.minValue / (-1 : ISize)).toInt,
   toString (true.toInt32), toString (false.toInt64),
   toString ((0.0 / 0.0 : Float).toInt8), toString ((200.0 : Float).toInt8),
   toString ((-200.0 : Float).toInt8), toString ((-2.9 : Float).toInt32),
   toString ((1e20 : Float).toInt32), toString ((-1e20 : Float).toInt32),
   toString ((0.0 / 0.0 : Float).toInt64), toString ((1.0 / 0.0 : Float).toInt64),
   toString ((-1.0 / 0.0 : Float).toInt64), toString ((9223372036854775808.0 : Float).toInt64),
   toString ((-1e30 : Float).toISize)]

def floats : List String :=
  [toString (1.5 + 2.25), toString (10.0 / 4.0), toString (Float.sqrt 2.0), toString (2.5 : Float).floor,
   toString (Float.ofNat 3), toString ((0.1 : Float) + 0.2 == 0.3), toString (1.0 / 0.0 : Float),
   toString (3.7 : Float).toUInt64, toString (Float.exp 1.0), toString (0.0 / 0.0 : Float),
   toString (-1.0 / 0.0 : Float), toString (1e300 * 1e10 : Float), toString (-0.0 : Float), toString (123456789.125 : Float),
   toString (-2.5 : Float).toUInt64, toString (1e30 : Float).toUInt64] ++
  [2.5, -2.5, 0.49999999999999994, -0.2, 4503599627370497.0, 1e300, 0.0 / 0.0, -1.0 / 0.0].map (fun x => toString (Float.round x)) ++
  [0.0000005, 0.0000015, -1e-10, 1e22, 123456789012345678.0, 0.1, 5e-324].map toString

def chars : List String :=
  [toString 'a'.toNat, toString (Char.ofNat 955), toString 'Z'.toLower, toString '9'.isDigit,
   toString ('a'.toNat + 1 |> Char.ofNat)]

def lists : List String :=
  let xs := [5, 3, 8, 1, 9, 2]
  [toString xs.reverse, toString (xs.filter (· > 3)), toString (xs.zip xs.reverse),
   toString (xs.mergeSort (· ≤ ·)), toString (xs.foldr (· + ·) 0), toString xs.max?,
   toString (xs.take 2 ++ xs.drop 4), toString (xs.contains 8), toString (List.range 5),
   toString (xs.map (fun x => x * x) |>.sum), toString (xs.find? (· > 100)),
   toString ((xs.zip xs).lookup 8 |>.isNone), toString (List.replicate 3 'x')]

def arrays : List String :=
  let a := #[5, 3, 8, 1, 9, 2]
  [toString (a.qsort (· < ·)), toString (a.push 7).size, toString a[2]!, toString a[10]?,
   toString (a.set! 0 42), toString (a.map (· + 1)), toString (a.foldl (· + ·) 0),
   toString a.reverse, toString (a.filter (· % 2 == 0)), toString (a.extract 1 3),
   toString (a.swapIfInBounds 0 5), toString (Array.range 4), toString (a.contains 9),
   toString (Array.replicate 3 true)]

def options : List String :=
  let d : Option Nat := some 3
  [toString (d.map (· + 1)), toString (d.bind fun x => if x > 5 then some x else none),
   toString (d.getD 0), toString ((none : Option Nat).getD 9),
   toString (match (Except.error "bad" : Except String Nat) with | .ok v => s!"ok {v}" | .error e => s!"err {e}")]

def mixed : List String :=
  let m := mkMixed 7
  [reprStr m, reprStr (mkMixed 10), toString m.flag, toString m.small, toString m.word]

def shapes : List String :=
  [reprStr (Shape.rect 2 3), toString (area (.circle 4)), toString (area .dot),
   toString (Shape.rect 1 2 == Shape.rect 1 2), reprStr Color.blue.next, toString (Color.red == Color.green)]

def strings : List String :=
  [greet "λ", classify 0, classify 5, String.join ["a", "b", "c"], "x".pushn '!' 3,
   toString (String.intercalate ", " ["p", "q"]), toString "42".toNat?, toString "-17".toInt?,
   toString ("hello".replace "l" "L"), toString (hash "lean"), s!"{(12345 : Nat)}", toString "abc".length]

def recursion : List String :=
  [toString (sumAcc 0 200000), toString (parityEven 200001), toString (isEven 1000),
   toString (fact 30), toString (fib 90), toString (sumTo 2000)]

def float32s : List String :=
  let a : Float32 := 1.5
  let b : Float32 := 0.1
  [toString (a + b), toString (a * b), toString (a / b), toString (a - b), toString (decide (a < b)),
   toString (b.sqrt), toString a.toFloat, toString (Float32.ofNat 7), toString (a.toUInt64),
   toString (b == b), toString (Float.toFloat32 0.3)]

def byteArrays : List String :=
  let b := ByteArray.mk #[1, 2, 255]
  let c := (b.push 7).set! 0 9
  [toString b.size, toString c.toList, toString (c.get! 3), toString (b ++ c).toList,
   toString (b.extract 1 3).toList, toString "héllo".toUTF8.size, toString (String.fromUTF8! "abc".toUTF8),
   toString (ByteArray.empty.push 4).toList, toString (b.toList.foldl (· + ·.toNat) 0)]

def floatArrays : List String :=
  let f := FloatArray.mk #[1.5, 2.5]
  let g := (f.push 4.0).set! 0 0.5
  [toString f.size, toString g.toList, toString (g.get! 2), toString (g.toList.foldl (· + ·) 0)]

def thunks : List String :=
  let t : Thunk Nat := Thunk.mk fun _ => 6 * 7
  let p : Thunk String := Thunk.pure "ready"
  [toString t.get, toString p.get, toString (t.map (· + 1)).get, toString (t.bind fun n => Thunk.pure (n * 2)).get]

def tasks : List String :=
  let t := Task.spawn fun _ => (List.range 1000).foldl (· + ·) 0
  let p := Task.pure 5
  [toString t.get, toString p.get, toString (t.map (· + 1)).get, toString (p.bind fun n => Task.pure (n * 3)).get]

def traced : List String :=
  [toString (dbgTrace "leanfran dbgTrace" fun _ => 11)]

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

def report (_ : Unit) : String :=
  let sections : List (String × List String) := [
    ("basic", [toString (double 21), reprStr (Point.add ⟨1, -5⟩ ⟨2, 3⟩), toString (listMapSum [1, 2, 3]),
      toString (arrSquares 6), toString (firstEven? [1, 3, 4]), toString (u64wrap 0xFFFFFFFFFFFFFFFF 2)]),
    ("partials", partials.map toString),
    ("words", (wordFreq "the cat and the hat and the bat").map toString),
    ("unicode", unicode), ("ints", ints.map toString), ("nats", nats.map toString),
    ("uints", uints), ("sints", sints), ("floats", floats), ("chars", chars), ("lists", lists), ("arrays", arrays),
    ("options", options), ("mixed", mixed), ("shapes", shapes), ("strings", strings),
    ("recursion", recursion), ("float32s", float32s), ("byteArrays", byteArrays), ("floatArrays", floatArrays),
    ("thunks", thunks), ("tasks", tasks), ("traced", traced),
    ("recent", [recent 0])]
  "\n".intercalate (sections.map fun (k, vs) => "\n".intercalate (vs.map (s!"{k}: " ++ ·)))

end LeanCljTest.Vectors
