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

/-- Check arrays.
Return the results as text. -/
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
  let mut rows : Array String := #[]
  rows := rows.push (← probe (IO.FS.Handle.mk (dir ++ "/missing") .read))
  rows := rows.push (← probe ((System.FilePath.mk (dir ++ "/missing")).metadata))
  match ← (do
    let h ← IO.FS.Handle.mk (dir ++ "/lines.txt") .writeNew
    let longLine := String.ofList (List.replicate 5000 'x')
    h.putStr s!"first\n{longLine}\nthird"
    h.flush).toBaseIO with
  | .ok () => rows := rows.push "wrote"
  | .error e => rows := rows.push (ioErrorSummary e)
  rows := rows.push (← probe (IO.FS.Handle.mk (dir ++ "/lines.txt") .writeNew))
  rows := rows.push (← probe (IO.FS.Handle.mk dir .write))
  rows := rows.push (← probe (IO.FS.Handle.mk (dir ++ "/lines.txt/child") .read))
  rows := rows.push (← probe (IO.FS.Handle.mk (dir ++ "/bad\x00path") .read))
  if checkReadOnly then
    rows := rows.push (← probe (IO.FS.Handle.mk (dir ++ "/ro.txt") .write))
  match ← (do
    let h ← IO.FS.Handle.mk (dir ++ "/lines.txt") .read
    let a ← h.getLine
    let b ← h.getLine
    let chunk ← h.read 2
    let c ← h.getLine
    let eof ← h.getLine
    pure s!"{a.length}:{b.length}:{bytesSummary chunk}:{c}:{eof.length}").toBaseIO with
  | .ok summary => rows := rows.push summary
  | .error e => rows := rows.push (ioErrorSummary e)
  match ← (do
    let h ← IO.FS.Handle.mk (dir ++ "/badutf8.bin") .writeNew
    let raw := ([0x61, 0xff, 0x62, 0x0a, 0x63] : List UInt8).foldl ByteArray.push ByteArray.empty
    h.write raw
    let r ← IO.FS.Handle.mk (dir ++ "/badutf8.bin") .read
    let l1 ← r.getLine
    let l2 ← r.getLine
    pure s!"{bytesSummary l1.toUTF8}:{l2}").toBaseIO with
  | .ok summary => rows := rows.push summary
  | .error e => rows := rows.push (ioErrorSummary e)
  let spawn (cmd : String) (args : Array String := #[]) (cwd : Option System.FilePath := none) :=
    IO.Process.output { cmd, args, cwd }
  rows := rows.push (← probe (spawn "leanfran-no-such-command"))
  rows := rows.push (← probe (spawn (dir ++ "/missing")))
  rows := rows.push (← probe (spawn dir))
  rows := rows.push (← probe (spawn "sh" (cwd := some (dir ++ "/missing"))))
  rows := rows.push (← probe (spawn "sh" (cwd := some (dir ++ "/lines.txt"))))
  rows := rows.push (← probe (spawn "sh" #["a\x00b"]))
  match ← (do
    let env := #[("PATH", some "."), ("A=B", some "ignored"), ("VALUE", some "child")]
    IO.FS.writeFile (dir ++ "/script") "printf '%s:%s' \"$VALUE\" \"$1\"; exit 3"
    discard <| IO.Process.output { cmd := "chmod", args := #["+x", dir ++ "/script"] }
    let out ← IO.Process.output { cmd := "script", args := #["x y"], cwd := some dir, env }
    let killed ← IO.Process.spawn { cmd := "sleep", args := #["30"] }
    killed.kill
    let code ← killed.wait
    killed.kill
    let terminated ← IO.Process.spawn { cmd := "sleep", args := #["30"] }
    terminated.kill (force := false)
    pure s!"{out.exitCode}:{out.stdout}:{code}:{← killed.wait}:{← terminated.wait}").toBaseIO with
  | .ok summary => rows := rows.push summary
  | .error e => rows := rows.push (ioErrorSummary e)
  return "\n".intercalate rows.toList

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
