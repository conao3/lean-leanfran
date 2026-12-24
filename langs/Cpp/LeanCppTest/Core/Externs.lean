import Std.Time

/-! Calls of the functions of the runtime that `Values`, `Words` and `Files` do not reach. The inputs
come from arguments that the compiler does not evaluate. -/

namespace LeanCppTest.Core.Externs

@[noinline] def opaqueId (x : α) : α := x

def nan : Float := 0.0 / 0.0
def inf : Float := 1.0 / 0.0

def doubles : List Float :=
  [0.0, -0.0, 0.5, -0.5, 1.0, -1.0, 1.5, 2.5, -2.5, 3.7, 127.9, 128.0, -128.9, -129.0, 255.5, 256.0,
    32767.5, 65535.9, 2147483647.5, 2147483648.0, -2147483649.0, 4294967295.5, 9223372036854775807.0,
    -9223372036854775808.0, 18446744073709551615.0, Float.pow 2 900, -Float.pow 2 900,
    Float.ofBits 1, Float.ofBits 0x000fffffffffffff, nan, inf, -inf]

def bits (x : Float) : String := toString x.toBits
def bits32 (x : Float32) : String := toString x.toBits

/-- Math functions may differ between C libraries in the last digits. -/
def rounded (x : Float) : String := toString (Float.round (x * 1000000) / 1000000)

def conversions (x : Float) : List String :=
  let y := x.toFloat32
  [toString x, bits x.ceil, bits x.floor, bits x.round, bits x.abs, bits (-x), toString x.isNaN,
    toString x.isInf, toString x.isFinite, toString x.toInt8, toString x.toInt16, toString x.toInt32,
    toString x.toInt64, toString x.toISize, toString x.toUInt8, toString x.toUInt16, toString x.toUInt32,
    toString x.toUInt64, toString x.toUSize, toString x.frExp.1, toString x.frExp.2,
    toString (decide (x ≤ 1.0)), toString (decide (x < 1.0)), toString (x == x),
    toString y, bits32 y, bits32 y.ceil, bits32 y.floor, bits32 y.round, bits32 y.abs, bits32 (-y),
    toString y.isNaN, toString y.isInf, toString y.isFinite, toString y.toInt8, toString y.toInt16,
    toString y.toInt32, toString y.toInt64, toString y.toISize, toString y.toUInt8, toString y.toUInt16,
    toString y.toUInt32, toString y.toUInt64, toString y.toUSize, toString y.frExp.1, toString y.frExp.2,
    toString (decide (y ≤ 1.0)), toString (decide (y < 1.0)), bits y.toFloat]

def scaled (x : Float) : List String :=
  [0, 1, -1, 52, -1074, 1074, -2200, 2200, 2147483647, -2147483648, 9223372036854775807,
    2 ^ 70, -2 ^ 70].flatMap fun (i : Int) => [bits (x.scaleB i), bits32 (x.toFloat32.scaleB i)]

def math : List String :=
  [0.0, 0.25, 0.5, 1.0].flatMap fun (x : Float) =>
    let y := x.toFloat32
    [x.sin, x.cos, x.tan, x.asin, x.acos, x.atan, x.atan2 0.5, x.sinh, x.cosh, x.tanh, x.asinh,
      (x + 1).acosh, (x / 2).atanh, x.exp, x.exp2, (x + 1).log, (x + 1).log2, (x + 1).log10, x.pow 3,
      x.sqrt, x.cbrt, x.fma 3 0.5, y.sin.toFloat, y.cos.toFloat, y.tan.toFloat, y.asin.toFloat,
      y.acos.toFloat, y.atan.toFloat, (y.atan2 0.5).toFloat, y.sinh.toFloat, y.cosh.toFloat,
      y.tanh.toFloat, y.asinh.toFloat, (y + 1).acosh.toFloat, (y / 2).atanh.toFloat, y.exp.toFloat,
      y.exp2.toFloat, (y + 1).log.toFloat, (y + 1).log2.toFloat, (y + 1).log10.toFloat,
      (y.pow 3).toFloat, y.sqrt.toFloat, y.cbrt.toFloat, (y.fma 3 0.5).toFloat].map rounded

/-- `x * y + z` is 0 when the product is rounded, and not 0 with a fused multiply-add. -/
@[noinline] def multiplyAdd (x y z : Float) : Float := x * y + z
@[noinline] def multiplyAdd32 (x y z : Float32) : Float32 := x * y + z

def contraction : List String :=
  let x := opaqueId (1.0 + Float.ofBits 0x3e40000000000000)
  let y := opaqueId ((1.0 : Float32) + Float32.ofBits 0x39800000)
  [bits (multiplyAdd x x (-(x * x))), bits (x.fma x (-(x * x))), bits32 (multiplyAdd32 y y (-(y * y))),
    bits32 (y.fma y (-(y * y)))]

def signedCasts (n : Nat) : List String :=
  let a := Int8.ofNat n
  let b := Int16.ofNat n
  let c := Int32.ofNat n
  let d := Int64.ofNat n
  let e := ISize.ofNat n
  [s!"{a.toInt16} {a.toInt32} {a.toInt64} {a.toISize} {a.toUInt8}",
    s!"{b.toInt8} {b.toInt32} {b.toInt64} {b.toISize} {b.toUInt16}",
    s!"{c.toInt8} {c.toInt16} {c.toInt64} {c.toISize} {c.toUInt32}",
    s!"{d.toInt8} {d.toInt16} {d.toInt32} {d.toISize} {d.toUInt64}",
    s!"{e.toInt8} {e.toInt16} {e.toInt32} {e.toInt64} {e.toUSize}"]

def unsignedCasts (n : Nat) : List String :=
  let a := n.toUInt8
  let b := n.toUInt16
  let c := n.toUInt32
  let d := n.toUInt64
  let e := n.toUSize
  [s!"{a.toUInt16} {a.toUInt32} {a.toUInt64} {a.toUSize} {a.log2}",
    s!"{b.toUInt8} {b.toUInt32} {b.toUInt64} {b.toUSize} {b.log2}",
    s!"{c.toUInt8} {c.toUInt16} {c.toUInt64} {c.toUSize} {c.log2}",
    s!"{d.toUInt8} {d.toUInt16} {d.toUInt32} {d.toUSize} {d.log2}",
    s!"{e.toUInt8} {e.toUInt16} {e.toUInt32} {e.toUInt64} {e.log2}",
    s!"{UInt8.ofBitVec (.ofNat 8 n)} {UInt16.ofBitVec (.ofNat 16 n)} {UInt32.ofBitVec (.ofNat 32 n)}",
    s!"{UInt64.ofBitVec (.ofNat 64 n)} {USize.ofBitVec (.ofNat _ n)}"]

def boolCasts (b : Bool) : String :=
  s!"{b.toUInt8} {b.toUInt16} {b.toUInt32} {b.toUInt64} {b.toUSize} {b.toInt8} {b.toInt16} {b.toInt32} \
    {b.toInt64} {b.toISize} {strictAnd b true} {strictOr b false} {strictAnd b false} {strictOr b true}"

def numbers (n : Nat) : List String :=
  let i : Int := opaqueId (-2345678901234)
  [toString n.pred, toString (Nat.divExact (n * 6) 6 (Nat.dvd_mul_left ..)),
    toString (Int.divExact (i * 7) 7 (Int.dvd_mul_left ..)), toString (i * i), toString (i * n),
    toString (Int.divExact (-2147483648 * i) (-1) (Int.neg_dvd.mpr (Int.one_dvd _))),
    toString (decide (0 ≤ i)), toString (decide (0 ≤ -i)), toString (decide (0 ≤ i * i * i)),
    toString ((-2147483648 : Int) / opaqueId (-1)), toString ((-2147483648 : Int).tdiv (opaqueId (-1))),
    toString (-(opaqueId (-2147483648 : Int))), toString (Nat.powMod n 77 1000003)]

def names : List String :=
  let a := opaqueId `Lean.Compiler.name
  let b := (opaqueId `Lean.Compiler).str "name"
  let c := (opaqueId `Lean.Compiler).num 3
  [toString (a == b), toString (a == c), toString (c == (opaqueId `Lean.Compiler).num 3),
    toString (a == .anonymous), toString (hash a), toString (hash c)]

def texts : List String :=
  let s := opaqueId "aé猫🍎"
  let at_ (i : Nat) : String.Pos.Raw := ⟨i⟩
  let slice := (s.drop 1).copy.toSlice
  [toString ((at_ 1).get? s), toString ((at_ 2).get? s), toString ((at_ 99).get? s),
    toString ((at_ 3).get! s), toString (decide (slice < "é猫🍏".toSlice)),
    toString (decide ("é".toSlice < slice)), toString (hash slice), toString (hash "é猫🍎"),
    toString (slice == "é猫🍎".toSlice), reprStr (compare "ab" "b"), reprStr (compare s s)]

def bytes : List String :=
  let b := opaqueId (ByteArray.mk #[1, 2, 3, 250])
  let c := opaqueId (ByteArray.mk #[1, 2, 3, 250])
  [toString (hash b), toString (b == c), toString (decide (b = c.push 0)), toString b.usize,
    toString (b.toByteSlice 1 3 == c.toByteSlice 1 3), toString (b.toByteSlice 1 3 == c.toByteSlice 0 2),
    toString (if h : 2 < b.size then (b.set 2 9 h).data else #[]),
    toString (if h : 3 < c.size then c.get 3 h else 0),
    toString (if h : (1 : USize).toNat < c.size then (c.uset 1 7 h).data else #[]),
    toString (FloatArray.mk #[1.5, 2.5]).usize, toString ((opaqueId #[4, 5, 6]).pop),
    toString ((opaqueId (#[] : Array Nat)).pop), toString (#[1, 2, 3].pop.push 9)]

def objects : List String :=
  let shared := opaqueId [1, 2, 3]
  [toString (dbgTraceIfShared "shared value" 7), toString (Task.pure 5).get,
    toString System.Platform.isWindows, toString System.Platform.isOSX,
    toString System.Platform.isEmscripten, toString System.Platform.numBits,
    toString (dbgSleep 1 fun _ => shared.length)]

unsafe def markedReferences : IO (List String) := do
  let a ← IO.mkRef 1
  let b ← IO.mkRef 1
  let t ← Runtime.markMultiThreaded (opaqueId [1, 2, 3])
  let c ← IO.mkRef t
  let shared ← Runtime.markMultiThreaded c
  shared.modify (4 :: ·)
  let u ← Runtime.markPersistent (opaqueId [5, 6].reverse)
  Runtime.hold a
  return [toString (← a.ptrEq a), toString (← a.ptrEq b), toString (← c.ptrEq (← IO.mkRef [1])), toString (← b.modifyGet fun n => (n, n + 1)),
    toString (← b.get), toString (← shared.get), toString (← shared.swap []), toString (← c.get), toString u]

@[implemented_by markedReferences]
opaque references : IO (List String)

initialize counter : IO.Ref Nat ← IO.mkRef 40
initialize text : String ← return "initialized"

def streams : IO Unit := do
  let buffer ← IO.mkRef { : IO.FS.Stream.Buffer }
  let old ← IO.setStdout (.ofBuffer buffer)
  IO.print "captured"
  IO.eprintln "not captured"
  discard <| IO.setStdout old
  IO.println s!"buffer: {String.fromUTF8! (← buffer.get).data}"
  let (out, value) ← IO.FS.withIsolatedStreams (do IO.eprint "e"; IO.print "o"; return 3)
  IO.println s!"isolated: {out} {value}"
  let input ← IO.mkRef { data := "first\nsecond".toUTF8 : IO.FS.Stream.Buffer }
  let old ← IO.setStdin (.ofBuffer input)
  let stdin ← IO.getStdin
  IO.println s!"stdin: {repr (← stdin.getLine)} {repr (← stdin.getLine)} {repr (← stdin.getLine)}"
  discard <| IO.setStdin old

def run : IO Unit := do
  for x in doubles do
    IO.println (" ".intercalate (conversions x))
  for x in [1.0, -0.0, 0.1, nan, inf, Float.ofBits 1] do
    IO.println (" ".intercalate (scaled x))
  IO.println (" ".intercalate math)
  IO.println (" ".intercalate contraction)
  for n in [0, 1, 127, 128, 255, 256, 32768, 65535, 65536, 2147483648, 4294967295, 4294967296,
      9223372036854775807, 9223372036854775808, 18446744073709551615, 18446744073709551616] do
    IO.println ("\n".intercalate (signedCasts n ++ unsignedCasts n))
  IO.println (boolCasts true ++ " " ++ boolCasts false)
  for n in [0, 1, 1000, 9223372036854775807, 9223372036854775808] do
    IO.println ("\n".intercalate (numbers n))
  IO.println ("\n".intercalate (names ++ texts ++ bytes ++ objects ++ (← references)))
  counter.modify (· + 2)
  IO.println s!"{← counter.get} {text}"
  streams
  IO.println s!"{← IO.initializing} {decide ((← Std.Time.Timestamp.now).toSecondsSinceUnixEpoch.val > 1700000000)}"

/-- `run` as a program, which is small enough to compile once more with other options. -/
def program (_ : List String) : IO UInt32 := do
  run
  return 0

end LeanCppTest.Core.Externs
