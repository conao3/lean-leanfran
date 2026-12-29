/-! Texts that the native program and the generated Kotlin print. `Externs.lean` compares single functions, and this
    module compares the language: numbers, closures, structures, join points, constants and wide calls. -/

namespace LeanKotlinTest.Vectors

@[noinline] def natLine (limit divisor : Nat) : String :=
  s!"nat {limit - 1}/{limit}/{limit + 1} sat={0 - limit} div={limit / divisor} mod={limit % divisor}"

@[noinline] def intLine (x y zero : Int) : String :=
  s!"int {x}/{x + y}/{x * y} div={x / y} mod={x % y} zero={x / zero}/{x % zero}"

@[noinline] def wordLine (u : UInt64) (u32 : UInt32) (i : Int64) : String :=
  s!"words {u.toNat}/{(u + 1).toNat}/{(u / 3).toNat} {u32.toNat}/{(u32 + 1).toNat} {i.toInt}/{(i - 1).toInt}"

@[noinline] def floatLine (x y : Float) (z : Float32) : String :=
  s!"float {x * y + x}/{x / y}/{y.log2}/{x.sin}/{z.sin}/{z + 0.25}/{-x}/{(x / x).isNaN}/{(1.0 / -x).toBits}"

@[noinline] def formatLine (name : String) (n : Nat) : String :=
  let doc := Std.Format.group (.text "name=" ++ .text name ++ Std.Format.line ++ .text s!"id={n}")
  "\n".intercalate [doc.pretty 80, doc.pretty 8, (repr (some [name, "a\"b", "\\u0041$name\x00\x7f"])).pretty,
    toString (("é🌱||猫|" ++ name).splitOn "|")]

/-! Every scalar width as a parameter, a field, a boxed value and a constant. -/

structure Mixed where
  name : String
  u8 : UInt8
  u16 : UInt16
  u32 : UInt32
  u64 : UInt64
  size : USize
  float : Float
  float32 : Float32
  signed : Int16
  flag : Bool
  char : Char
  items : Array Nat

def limits : Mixed :=
  ⟨"limits", 0xff, 0xffff, 0x80000000, 0x8000000000000000, 0xffffffffffffffff, -0.0, 1.5, -32768, true, '🌱', #[1, 2]⟩

@[noinline] def Mixed.line (m : Mixed) : String :=
  s!"{m.name} {m.u8} {m.u16} {m.u32} {m.u64} {m.size} {m.float} {m.float32} {m.signed} {m.flag} {m.char} {m.items}"

@[noinline] def Mixed.next (m : Mixed) : Mixed :=
  { m with u8 := m.u8 + 1, u16 := m.u16 + 1, u32 := m.u32 + 1, u64 := m.u64 - 1, size := m.size + 2,
           float := m.float + 0.5, float32 := m.float32 * 2, signed := m.signed - 1, flag := !m.flag,
           items := m.items.push m.items.size }

/-- The unboxed values pass through a generic function. -/
@[noinline] def twice (f : α → α) (x : α) : α := f (f x)

@[noinline] def boxes (m : Mixed) : String :=
  s!"{twice (· * 3) m.u8} {twice (· * 3) m.u16} {twice (· * 3) m.u32} {twice (· * 3) m.u64} {twice (· * 3) m.size} " ++
    s!"{twice (· + 1.25) m.float} {twice (· + 1.25) m.float32} {twice (!·) m.flag} {(twice (· - 5) m.signed).toInt}"

/-- The largest numbers that a literal of each type holds, and the first that it does not. -/
@[noinline] def literals (u32 : UInt32) (u64 : UInt64) (n : Nat) (x : Float) : String :=
  s!"{u32 + 0x7fffffff} {u32 + 0x80000000} {u32 + 0xffffffff} {u64 + 0x7fffffffffffffff} {u64 + 0x8000000000000000} " ++
    s!"{u64 + 0xffffffffffffffff} {n + 9223372036854775807} {n + 9223372036854775808} {n + 10 ^ 40} " ++
    s!"{x + 3} {x + 1e300} {x * 1e-320} {(x + 1) * 9007199254740993} {'\x00'.toNat + n}"

/-! Closures: partial, exact and excess applications, and borrowed arguments. -/

@[noinline] def sum4 (a b c d : Nat) : Nat := a * 1000 + b * 100 + c * 10 + d

@[noinline] def pick (n : Nat) : Nat → Nat → Nat :=
  if n % 2 == 0 then fun a b => a + n * b else fun a => if a == 0 then Nat.mul n else sum4 n a 1

@[noinline] def call (f : Nat → Nat → Nat → Nat) (x : Nat) : Nat := f x (x + 1) (x + 2)

@[noinline] def measure (xs : @& Array String) (s : @& String) (scale : UInt8) (k : Float) : Nat :=
  xs.size * scale.toNat + s.length + k.toUInt64.toNat

@[noinline] def closures (n : Nat) : String :=
  let f := sum4 n
  let g := f 2
  let h := measure #["a", "é"]
  let gs := [g 3, sum4 1 2 3, pick n 0, pick (n + 1) 0, pick (n + 1) 5]
  s!"{gs.map (· 4)} {call f n} {call (fun a => pick a) 2} {call (fun a => pick a) 3} " ++
    s!"{["x", "é🌱"].map (h · 3 2.5)} {(List.range 5).foldl (fun k i => fun x => k (x + i)) id n}"

/-! Control flow that shares its continuation, and loops whose arguments change places. -/

inductive Shape where
  | none
  | circle (radius : Nat)
  | rect (width height : Nat)
  | labeled (label : String) (shape : Shape) (scale : UInt16)

@[noinline] def Shape.area : Shape → Nat
  | none => 0
  | circle r => 3 * r * r
  | rect w h => w * h
  | labeled _ s k => k.toNat * s.area

@[noinline] def joined (s : Shape) (flag : Bool) (n : Nat) : String := Id.run do
  let mut label := "start"
  let mut total := n
  match s with
  | .none => label := "none"
  | .circle r => if flag then total := total + r else label := label ++ "!"
  | .rect w h => (total, label) := (w - h, if w > h then "wide" else "tall")
  | .labeled l s _ => label := l; total := s.area
  for i in [0:total % 7] do
    if i == 5 then break
    if i % 2 == 0 then continue
    label := label ++ toString i
    total := total + i
  return s!"{label}:{total}"

@[noinline] def rotate (n : Nat) (a b c : Nat) (x y : UInt64) : String :=
  match n with
  | 0 => s!"{a} {b} {c} {x} {y}"
  | n + 1 => rotate n b c a y (x + 1)

@[noinline] def fib (n : Nat) (a b : Nat) : Nat := if n = 0 then a else fib (n - 1) b (a + b)

/-- Constructor reuse with and without another reference to the list. -/
@[noinline] def bump : List Nat → List Nat
  | [] => []
  | x :: xs => (x + 1) :: bump xs

@[noinline] def reuse (n : Nat) : String :=
  let xs := List.range n
  let ys := bump xs
  s!"{xs} {ys} {bump (bump ys)} {xs.map (· * 2) |>.reverse}"

def controls (n : Nat) : String :=
  let shapes := [.none, .circle n, .rect n 3, .rect 2 9, .labeled "l" (.rect 4 n) 300]
  " ".intercalate ((shapes.map (joined · true n)) ++ shapes.map (joined · false (n + 5)) ++
    [rotate 7 1 2 n 5 6, toString (fib 100 0 1), reuse n])

/-! Constants that use each other. -/

@[noinline] def shared : Array String := #["先", "猫"]

def nested : Array (Array String) := #[shared, shared.push "third", #[]]

def scalar : Float := 1.0 / 3.0

def word : UInt64 := 0xffffffffffffffff - 5

def character : Char := '猫'

def constants : String := s!"{nested} {scalar} {word} {character} {limits.next.line}"

@[noinline] def appendName (label name : String) : String := label ++ name

@[noinline] def capture (label : String) : String → String := appendName label

@[noinline] def formatter : String → String := capture (shared[0]!.push ':')

/-- Each thread changes a copy of the same constant. -/
def render (thread round : UInt32) : String :=
  let name := s!"thread-{thread}-round-{round}"
  let changed := shared.set! 0 name
  formatter ((shared.push name)[2]! ++ "|" ++ changed[0]! ++ "|" ++ shared[0]! ++ nested[1]![2]!)

def renderSize (thread round : UInt32) : UInt32 := (render thread round).utf8ByteSize.toUInt32

def renderByte (thread round i : UInt32) : UInt32 := ((render thread round).toUTF8.get! i.toNat).toUInt32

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

def probe (seed : Nat) : List String := [
  natLine 9223372036854775807 seed, natLine 9223372036854775808 seed, natLine 18446744073709551616 3,
  intLine (-7) 3 (Int.ofNat seed), intLine (-7) (-3) (Int.ofNat seed), intLine (-4611686018427387904) (-1) (Int.ofNat seed),
  intLine (-9223372036854775808) (-1) (Int.ofNat seed), intLine 9223372036854775808 17 (Int.ofNat seed),
  wordLine 0xffffffffffffffff 0xffffffff (-9223372036854775808), floatLine 0.0 8.0 0.0, floatLine 1.5 2.0 0.25,
  formatLine "é🌱" (seed + 101), limits.line, limits.next.line, boxes limits, literals 0 0 seed 0.0,
  closures (seed + 3), closures (seed + 4), controls (seed + 4), controls 0, constants, recent seed]

def outputs : Array String := (probe 0).toArray

/-- Count the results.
Treat /* and */ as text. -/
def count : UInt32 := outputs.size.toUInt32

def size (c : UInt32) : UInt32 := outputs[c.toNat]!.utf8ByteSize.toUInt32

def byte (c i : UInt32) : UInt32 := (outputs[c.toNat]!.toUTF8.get! i.toNat).toUInt32

end LeanKotlinTest.Vectors
