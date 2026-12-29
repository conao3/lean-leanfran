namespace LeanJavaTest.Vectors

@[noinline] def natLine (limit divisor : Nat) : String :=
  s!"nat {limit - 1}/{limit}/{limit + 1} sat={0 - limit} div={limit / divisor} mod={limit % divisor}"

@[noinline] def intLine (x y zero : Int) : String :=
  s!"int {x}/{x + y}/{x * y} div={x / y} mod={x % y} zero={x / zero}/{x % zero}"

@[noinline] def wordLine (u : UInt64) (u32 : UInt32) (i : Int64) : String :=
  s!"words {u.toNat}/{(u + 1).toNat}/{(u / 3).toNat} {u32.toNat}/{(u32 + 1).toNat} {i.toInt}/{(i - 1).toInt}"

@[noinline] def floatLine (x y : Float) (z : Float32) : String :=
  s!"float {x * y + x}/{x / y}/{y.log2}/{x.sin}/{z.sin}/{z + 0.25}"

@[noinline] def arrayLine (a : Array Nat) (n : Nat) : String :=
  let pushed := a.push n
  let updated := a.set! 0 (n + 1)
  s!"array {a[0]!}/{a.size} {pushed[0]!}/{pushed[1]!}/{pushed.size} {updated[0]!}/{updated.size}"

@[noinline] def strLine (s t : String) : String :=
  let appended := s ++ t
  let start : String.Pos.Raw := ⟨2⟩
  let next := start.next appended
  let inside : String.Pos.Raw := ⟨3⟩
  s!"str {s} {s.push '!'} {appended} {appended.length}/{appended.utf8ByteSize} {start.get appended}/{next.byteIdx}/{(next.prev appended).byteIdx}/{repr (inside.get? appended)}"

@[noinline] def formatLine (name : String) (n : Nat) : String :=
  let doc := Std.Format.group
    (.text "name=" ++ .text name ++ Std.Format.line ++ .text s!"id={n}")
  String.intercalate "\n" [
    doc.pretty 80,
    doc.pretty 8,
    (repr (some [name, "a\"b", "\\u0041"])).pretty,
    toString (("é🌱||猫|" ++ name).splitOn "|")]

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

def fixedWords (k : Nat) : String :=
  "\n".intercalate [
    binary Int8.ofNat k int8s,
    unary Int8.ofNat Int8.toFloat Int8.toFloat32 k int8s,
    signedWord Int8.ofNat Int8.ofInt Int8.abs Int8.toInt k int8s,
    binary Int16.ofNat k int16s,
    unary Int16.ofNat Int16.toFloat Int16.toFloat32 k int16s,
    signedWord Int16.ofNat Int16.ofInt Int16.abs Int16.toInt k int16s,
    binary Int32.ofNat k int32s,
    unary Int32.ofNat Int32.toFloat Int32.toFloat32 k int32s,
    signedWord Int32.ofNat Int32.ofInt Int32.abs Int32.toInt k int32s,
    binary Int64.ofNat k int64s,
    unary Int64.ofNat Int64.toFloat Int64.toFloat32 k int64s,
    signedWord Int64.ofNat Int64.ofInt Int64.abs Int64.toInt k int64s,
    binary ISize.ofNat k isizes,
    unary ISize.ofNat ISize.toFloat ISize.toFloat32 k isizes,
    signedWord ISize.ofNat ISize.ofInt ISize.abs ISize.toInt k isizes,
    binary UInt8.ofNat k uint8s,
    unary UInt8.ofNat UInt8.toFloat UInt8.toFloat32 k uint8s,
    unsignedWord UInt8.ofNat k,
    binary UInt16.ofNat k uint16s,
    unary UInt16.ofNat UInt16.toFloat UInt16.toFloat32 k uint16s,
    unsignedWord UInt16.ofNat k,
    binary UInt32.ofNat k uint32s,
    unary UInt32.ofNat UInt32.toFloat UInt32.toFloat32 k uint32s,
    unsignedWord UInt32.ofNat k,
    binary UInt64.ofNat k uint64s,
    unary UInt64.ofNat UInt64.toFloat UInt64.toFloat32 k uint64s,
    unsignedWord UInt64.ofNat k,
    binary USize.ofNat k usizes,
    unary USize.ofNat USize.toFloat USize.toFloat32 k usizes,
    unsignedWord USize.ofNat k]

@[noinline] def casts (k : Nat) : String :=
  "\n".intercalate <| wide.map fun (i : Int) =>
    let i : Int := i + k
    let (a, b, c, d, e) := (i.toInt8, i.toInt16, i.toInt32, i.toInt64, i.toISize)
    let n := i.natAbs
    let (p, q, r, s, t) := (n.toUInt8, n.toUInt16, n.toUInt32, n.toUInt64, n.toUSize)
    let odd := n % 2 == 1
    -- Check unboxed equality, boxed Option equality, and unsigned bit-pattern reinterpretation
    -- so unnormalized 8-bit / 16-bit JVM int representations cannot hide behind `(short)` / `(byte)`.
    let a16 := a.toInt16
    let a16u := a16.toUInt16
    let c16 := c.toInt16
    let d16 := d.toInt16
    let e16 := e.toInt16
    let b8 := b.toInt8
    let c8 := c.toInt8
    let d8 := d.toInt8
    let e8 := e.toInt8
    s!"{a16} {a16 == (-1 : Int16)} {a16 == Int16.ofInt a.toInt} {some a16 == some (Int16.ofInt a.toInt)} \
      {a16u.toNat} {some a16u == some (Int16.ofInt a.toInt).toUInt16} \
      {a.toUInt8.toNat} {b8.toUInt8.toNat} {b.toUInt16.toNat} \
      {b8 == Int8.ofInt b8.toInt} {c8 == Int8.ofInt c8.toInt} {d8 == Int8.ofInt d8.toInt} {e8 == Int8.ofInt e8.toInt} \
      {c16 == Int16.ofInt c16.toInt} {d16 == Int16.ofInt d16.toInt} {e16 == Int16.ofInt e16.toInt} \
      {c16.toUInt16.toNat} {d16.toUInt16.toNat} {e16.toUInt16.toNat} \
      {a.toInt32} {a.toInt64} {a.toISize} {a.toInt32.toUInt32.toNat} {a.toInt64.toUInt64.toNat} {a.toISize.toUSize.toNat} \
      {b8} {b.toInt32} {b.toInt64} {b.toISize} {b.toInt32.toUInt32.toNat} {b.toInt64.toUInt64.toNat} {b.toISize.toUSize.toNat} \
      {c8} {c16} {c.toInt64} {c.toISize} {c8.toUInt8.toNat} {c16.toUInt16.toNat} {c.toUInt32.toNat} {c.toInt64.toUInt64.toNat} {c.toISize.toUSize.toNat} \
      {d8} {d16} {d.toInt32} {d.toISize} {d8.toUInt8.toNat} {d16.toUInt16.toNat} {d.toInt32.toUInt32.toNat} {d.toUInt64.toNat} {d.toISize.toUSize.toNat} \
      {e8} {e16} {e.toInt32} {e.toInt64} {e8.toUInt8.toNat} {e16.toUInt16.toNat} {e.toInt32.toUInt32.toNat} {e.toInt64.toUInt64.toNat} {e.toUSize.toNat} \
      {p.toUInt16.toNat} {p.toUInt32.toNat} {p.toUInt64.toNat} {p.toUSize.toNat} \
      {q.toUInt8.toNat} {q.toUInt32.toNat} {q.toUInt64.toNat} {q.toUSize.toNat} \
      {r.toUInt8.toNat} {r.toUInt16.toNat} {r.toUInt64.toNat} {r.toUSize.toNat} \
      {s.toUInt8.toNat} {s.toUInt16.toNat} {s.toUInt32.toNat} {s.toUSize.toNat} \
      {t.toUInt8.toNat} {t.toUInt16.toNat} {t.toUInt32.toNat} {t.toUInt64.toNat} \
      {p.log2.toNat} {q.log2.toNat} {r.log2.toNat} {s.log2.toNat} {t.log2.toNat} \
      {odd.toUInt8.toNat} {odd.toUInt16.toNat} {odd.toUInt32.toNat} {odd.toUInt64.toNat} {odd.toUSize.toNat} \
      {odd.toInt8} {odd.toInt16} {odd.toInt32} {odd.toInt64} {odd.toISize}"

def specials : List Float := [0.0, -0.0, 1.0, -1.0, 0.5, -0.5, 1.5, 2.5, -2.5, 0.0078125, 0.0234375, 0.1, 1e-7,
  127.5, 128.0, -128.5, -129.0, 255.9, 256.0, 32767.5, 32768.0, -32768.5, -32769.0, 65535.5, 65536.0,
  2147483647.5, 2147483648.0, -2147483648.5, -2147483649.0, 4294967295.5, 4294967296.0, 1e15,
  9223372036854775807.0, -9223372036854775808.0, 18446744073709549568.0, 18446744073709551616.0, 1e22, 1e300, -1e300,
  5e-324, 2.2250738585072014e-308, 1.7976931348623157e308, 3.4028235677973366e38, 1.401298464324817e-45,
  7.006492321624085e-46, 1.0/0.0, -1.0/0.0, 0.0/0.0]

def frexp64 (x : Float) : String := let (m, e) := x.frExp; s!"{m.toBits} {e}"
def frexp32 (x : Float32) : String := let (m, e) := x.frExp; s!"{m.toBits} {e}"

@[noinline] def floatMatrix (k : Nat) : String :=
  let bits : String :=
    let ds : List UInt64 := [0x7ff8000000000000, 0x7ff8000000000001, 0xfff8000000000000,
      0x7ff0000000000001, 0xffffffffffffffff, 0x7ff0000000000000, 0xfff0000000000000,
      0x8000000000000000, 0x3ff0000000000000]
    let ss : List UInt32 := [0x7fc00000, 0x7fc00001, 0xffc00000, 0x7f800001, 0xffffffff,
      0x7f800000, 0xff800000, 0x80000000, 0x3f800000]
    " ".intercalate (ds.map (fun x => toString (Float.ofBits (x + k.toUInt64)).toBits) ++
      ss.map fun x => toString (Float32.ofBits (x + k.toUInt32)).toBits)
  let rows := specials.map fun x =>
    let x := x + k.toFloat
    let y := x.toFloat32
    let scales : List Int := [-2000, -1074, -149, -30, 1, 24, 1000, 2^31, 2^70, -2^31, -2^31 - 1, -2^70]
    s!"{x} {x.toBits} {(-x).toBits} {y} {y.toBits} {y.toFloat.toBits} {x.isNaN} {x.isInf} {x.isFinite} \
      {y.isNaN} {y.isInf} {y.isFinite} {x == 1.0} {decide (x < 1.0)} {decide (x ≤ 1.0)} {y == 1.0} {decide (y < 1.0)} {decide (y ≤ 1.0)} \
      {x.toUInt8.toNat} {x.toUInt16.toNat} {x.toUInt32.toNat} {x.toUInt64.toNat} {x.toUSize.toNat} \
      {x.toInt8} {x.toInt8.toUInt8.toNat} {x.toInt16} {x.toInt16.toUInt16.toNat} {x.toInt32} {x.toInt64} {x.toISize} \
      {y.toUInt8.toNat} {y.toUInt16.toNat} {y.toUInt32.toNat} {y.toUInt64.toNat} {y.toUSize.toNat} \
      {y.toInt8} {y.toInt8.toUInt8.toNat} {y.toInt16} {y.toInt16.toUInt16.toNat} {y.toInt32} {y.toInt64} {y.toISize} \
      {x.sqrt.toBits} {x.floor.toBits} {x.ceil.toBits} {x.round.toBits} {x.abs.toBits} \
      {y.sqrt.toBits} {y.floor.toBits} {y.ceil.toBits} {y.round.toBits} {y.abs.toBits} \
      {frexp64 x} {frexp32 y} {scales.map fun i => ((x.scaleB i).toBits, (y.scaleB i).toBits)}"
  "\n".intercalate (bits :: rows)

@[noinline] def scientificMatrix (k : Nat) : String :=
  let cases : List (Nat × Bool × Nat) := [
    (0, false, 0),
    (0, false, 500),
    (0, true, 500),
    (123456789012345678901234567890123456789012345678901234567890 + k, false, 0),
    (123456789012345678901234567890123456789012345678901234567890 + k, true, 59),
    (9007199254740993 + k, false, 0),
    (1000000000000000055511151231257827021181583404541015625 + k, true, 54),
    (179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368 + k, false, 0),
    (4940656458412465441765687928682213723650598026143247644255856825006755072702087518652998363616359923797965646954457177309266567103559397963987747960107818781263007131903114045278458171678489821036887186360569987307230500063874091535649843873124733972731696151400317153853980741262385655911710266585566867681870395603106249319452715914924553293054565444011274801297099995419319894090804165633245247571478690147267801593552386115501348035264934720193790268107107491703332226844753335720832431936092382893458368060106011506169809753078342277318329247904982524730776375927247874656084778203734469699533647017972677717585125660551199131504891101451037862738167250955837389733598993664809941164205702637090279242767544565229087538682506419718265533447265625 + k, true, 1074),
    (10 ^ 400 + k, true, 400),
    (10 ^ 80 + k, true, 80),
    (340282346638528859811704183484516925440 + k, false, 0),
    (140129846432481707092372958328991613128026194187651577175706828388979108268586060148663818836212158203125 + k, true, 149),
    (1 + k, false, 2^70),
    (1 + k, true, 2^70)]
  "\n".intercalate <| cases.map fun (m, neg, e) =>
    let f64 := Float.ofScientific m neg e
    let f32 := Float32.ofScientific m neg e
    s!"{f64.toBits} {f32.toBits}"

@[noinline] def transcendental32Matrix (k : Nat) : String :=
  let inputs : List Float32 := [-2.5, -1.0, -0.5, -0.0, 0.0, 0.25, 0.5, 0.75, 1.0, 1.5, 2.0, 3.5, 10.0]
  let z0 : Float32 := 0.0 + k.toFloat32
  let nz0 : Float32 := -z0
  let inf32 : Float32 := (1.0 : Float32) / z0
  let ninf32 : Float32 := (-1.0 : Float32) / z0
  let nan32 : Float32 := z0 / z0
  let exactBits :=
    s!"{z0.sin.toBits} {nz0.sin.toBits} {z0.tan.toBits} {nz0.tan.toBits} \
      {z0.asin.toBits} {nz0.asin.toBits} {z0.atan.toBits} {nz0.atan.toBits} \
      {z0.sinh.toBits} {nz0.sinh.toBits} {z0.tanh.toBits} {nz0.tanh.toBits} \
      {z0.asinh.toBits} {nz0.asinh.toBits} {z0.atanh.toBits} {nz0.atanh.toBits} \
      {(Float32.pow 1.0 nan32).toBits} {(Float32.pow (-1.0) inf32).toBits} \
      {(Float32.exp2 3.0).toBits} {(Float32.log2 8.0).toBits} {(Float32.cbrt (-8.0)).toBits} \
      {inf32.asinh.toBits} {ninf32.asinh.toBits} {inf32.acosh.toBits} \
      {((0.5 : Float32).acosh).isNaN} {((2.0 : Float32).atanh).isNaN}"
  let rows := inputs.map fun x =>
    let x := x + k.toFloat32
    s!"{x.sin} {x.cos} {x.tan} {x.asin} {x.acos} {x.atan} {Float32.atan2 x 0.75} \
      {x.sinh} {x.cosh} {x.tanh} {x.asinh} {x.acosh} {x.atanh} \
      {x.exp} {x.exp2} {x.log} {x.log2} {x.log10} {x.cbrt} {Float32.pow x 1.25}"
  "\n".intercalate (exactBits :: rows)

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

/-- Run the probes.
Treat */ as text. -/
def probe (seed : Nat) : String :=
  String.intercalate "\n" [
    natLine 9223372036854775807 seed,
    natLine 9223372036854775808 seed,
    natLine 18446744073709551616 3,
    intLine (-7) 3 (Int.ofNat seed),
    intLine (-7) (-3) (Int.ofNat seed),
    intLine (-4611686018427387904) (-1) (Int.ofNat seed),
    intLine (-9223372036854775808) (-1) (Int.ofNat seed),
    intLine 9223372036854775808 17 (Int.ofNat seed),
    wordLine 0xffffffffffffffff 0xffffffff (-9223372036854775808),
    floatLine 0.0 8.0 0.0,
    floatLine 1.5 2.0 0.25,
    fixedWords seed,
    casts seed,
    floatMatrix seed,
    scientificMatrix seed,
    transcendental32Matrix seed,
    arrayLine #[3] (seed + 9),
    strLine "é" "🌱猫",
    formatLine "é🌱" (seed + 101),
    recent seed]

@[noinline] def shared : Array String := #["先", "猫"]

@[noinline] def appendName (label name : String) : String := label ++ name

@[noinline] def capture (label : String) : String → String := appendName label

@[noinline] def formatter : String → String := capture (shared[0]!.push ':')

@[noinline] def applyName (f : String → String) (name : String) : String := f name

def render (name : String) : String :=
  let withName := shared.push name
  let changed := shared.set! 0 name
  applyName formatter (withName[1]! ++ withName[2]! ++ "|" ++ changed[0]! ++ "|" ++ shared[0]!)

def byteProbe (b : ByteArray) : IO Unit := do
  let a := b.push 42
  IO.println s!"{b.size}/{a.size}/{a[0]!}/{a[255]!}/{a[256]!}"

end LeanJavaTest.Vectors
