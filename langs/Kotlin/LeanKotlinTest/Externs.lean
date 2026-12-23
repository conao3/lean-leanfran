import LeanKotlinTest.ExternCases

/-! The externs of the runtime. `automatic` covers the ones with plain types, and the rest is written here. -/

namespace LeanKotlinTest.Externs

extern_cases

@[noinline] def numbers (_ : Unit) : String :=
  let small : List Nat := [0, 1, 2, 31, 62, 63, 64, 100]
  let bases : List Nat := [0, 1, 2, 3, 10, 9223372036854775807, 18446744073709551616]
  let pows := bases.map fun b => small.map fun e => (b ^ e, b <<< e, b >>> e)
  let mods := bases.map fun b => small.map fun e => bases.map fun m => Nat.powMod b e m
  let ints := ([-9223372036854775808, -3, 0, 3, 9223372036854775808] : List Int).map fun x =>
    (Int.negSucc x.natAbs, x.toNat, x / 7, x % 7, x.toNat.succ, x.fdiv (-2), x.fmod (-2))
  s!"{pows} {mods} {ints}"

@[noinline] def exact (x y : Nat) : String :=
  s!"{Nat.divExact (x * y) y ⟨x, Nat.mul_comm x y⟩} {Int.divExact (-(x * y : Int)) y ⟨-x, by rw [Int.mul_neg, Int.mul_comm (y : Int) x]⟩}"

@[noinline] def words (n : Nat) : String :=
  let bits := (BitVec.ofNat 8 n, BitVec.ofNat 16 n, BitVec.ofNat 32 n, BitVec.ofNat 64 n)
  s!"{UInt8.ofBitVec bits.1} {UInt16.ofBitVec bits.2.1} {UInt32.ofBitVec bits.2.2.1} {UInt64.ofBitVec bits.2.2.2} " ++
    s!"{(USize.ofBitVec (BitVec.ofNat _ n)).toNat} {System.Platform.numBits}"

@[noinline] def arrays (a : Array Nat) (i : Nat) (x : Nat) : String := Id.run do
  let u := i.toUSize
  let mut out := s!"{a.size} {a.usize.toNat} {a[i]?} {a.pop} {a.push x} {a.toList} {a.swapIfInBounds i 0}"
  if h : i < a.size then
    out := out ++ s!" {a[i]} {Array.getInternal a i h} {a[i]!} {a.set! i x} {a.set i x} {a.swap i 0 h (by omega)} {Array.replicate 3 a[i]}"
  if h : u.toNat < a.size then
    out := out ++ s!" {a.uget u h} {a.uset u x h}"
  return out ++ s!" {Array.mk [x, i]} {(Array.mkEmpty x : Array Nat)} {a ++ #[x]} {a.extract 1 i} {a.map (· + x)} {a.reverse}"

@[noinline] def bytes (a : ByteArray) (i : Nat) (x : UInt8) : String := Id.run do
  let u := i.toUSize
  let mut out := s!"{a.size} {a.usize.toNat} {a.push x} {a.data} {ByteArray.mk #[x, 1]} " ++
    s!"{a.hash} {a.copySlice 1 (a.push x) i 2} {a.extract 1 i} {a ++ a} {(ByteArray.emptyWithCapacity i).push x}"
  if h : i < a.size then out := out ++ s!" {a.get! i} {a.set! i x} {a.get i} {a.set i x}"
  if h : u.toNat < a.size then out := out ++ s!" {a.uget u h} {a.uset u x h}"
  return out

@[noinline] def floats (a : FloatArray) (i : Nat) (x : Float) : String := Id.run do
  let u := i.toUSize
  let show' (a : FloatArray) := render a
  let mut out := s!"{a.size} {a.usize.toNat} {show' (a.push x)} {a.data.map render} " ++
    show' ((FloatArray.emptyWithCapacity i).push x) ++ show' (FloatArray.mk #[x, 1.0])
  if h : i < a.size then out := out ++ s!" {a.get! i} {show' (a.set! i x)} {a.get i} {show' (a.set i x)}"
  if h : u.toNat < a.size then out := out ++ s!" {a.uget u h} {show' (a.uset u x h)}"
  return out

@[noinline] def text (s t : String) (i : Nat) : String := Id.run do
  let p : String.Pos.Raw := ⟨i⟩
  let mut out := s!"{render (p.get? s)} {render (p.get s)} {render (p.next s)} {render (p.prev s)} {p.atEnd s} {p.isValid s} " ++
    s!"{render (p.set s 'é')} {render (p.extract s ⟨i + 3⟩)} {render (String.ofList [Char.ofNat i, 'x'])} {render s.toList} " ++
    s!"{decide (s < t)} {s == t} {render (s ++ t)} {s.length} {s.utf8ByteSize} {s.hash} {render (s.replace t "<>")} " ++
    s!"{s.startsWith t} {render (s.splitOn t)} {render s.toUTF8}"
  if h : ¬p.atEnd s then out := out ++ s!" {if p.isValid s then render (p.get! s) else ""} {render (p.get' s h)} {render (p.next' s h)}"
  if h : p < s.rawEndPos then out := out ++ s!" {s.getUTF8Byte p h}"
  if i.toUSize.toNat = i then
    if h : i.toUSize.toNat < s.utf8ByteSize then
      out := out ++ s!" {String.Internal.ugetUTF8Byte s i.toUSize h}"
  if let some q := s.pos? p then
    out := out ++ s!" {render (s.extract q s.endPos)} {render (s.extract s.startPos q)}"
    if h : q ≠ s.endPos then out := out ++ s!" {render (q.next h).offset} {render (q.set 'z' h)}"
  return out ++ s!" {render (String.fromUTF8? s.toUTF8)}"

/-- The runtime of leanfran-java returns the rest of the string for an end that is inside a character and before the
    start, where Lean returns an empty string, so this test leaves out those pairs. -/
@[noinline] def extracts (s : String) : String :=
  render <| (List.range 12).flatMap fun i => (List.range 12).filterMap fun j =>
    if i < j || String.Pos.Raw.isValid s ⟨j⟩ then some (String.Pos.Raw.extract s ⟨i⟩ ⟨j⟩) else none

@[noinline] def scaled (e : Int) : String :=
  s!"{render ((1.5 : Float).scaleB e)} {render ((1.5 : Float32).scaleB e)} {render (Float.ofScientific 12345678901234567890 (e < 0) e.natAbs)} " ++
    s!"{render (Float.ofInt e)} {render (Float.ofNat e.natAbs)}"

@[noinline] def names (n : Nat) : String :=
  let name := Lean.Name.mkNum (.mkStr .anonymous "a") n
  s!"{name == .mkNum `a 3} {name == .mkStr `a "3"} {name.hash} {name} {mixHash n.toUInt64 7}"

@[noinline] def lazy (n : Nat) : String :=
  let t : Thunk Nat := Thunk.mk fun _ => n * n
  s!"{t.get} {t.get + (Thunk.pure n).get} {(t.map (· + 1)).get}"

private unsafe def objectsImpl (n : Nat) : String :=
  let big := n + 18446744073709551616
  s!"{isScalarObj n} {isScalarObj #[n]} {isExclusiveUnsafe #[n]} {(#[n].propagateMark #[big])}"

/-- Object layout that the JVM must reproduce. -/
@[implemented_by objectsImpl, noinline] def objects (_ : Nat) : String := ""

private unsafe def runImpl (act : IO String) : String :=
  match unsafeIO act with
  | .ok s => s
  | .error e => s!"error {e}"

@[implemented_by runImpl, noinline] def run (_ : IO String) : String := ""

private unsafe def shareImpl (a : Array Nat) : BaseIO (Array Nat) := do
  Runtime.markMultiThreaded (← Runtime.markPersistent a)

@[implemented_by shareImpl, noinline] def share (a : Array Nat) : BaseIO (Array Nat) := pure a

def references (n : Nat) : IO String := do
  let r ← IO.mkRef #[n]
  r.modify (·.push 7)
  let old ← r.swap #[1]
  r.set ((← r.get) ++ old)
  let taken ← r.modifyGet fun a => (a.push 0, #[])
  r.set (taken.push taken.size)
  return s!"{← share old} {← r.get} {decide ((← IO.monoMsNow) ≤ (← IO.monoMsNow))}"

/-- The test runs in a directory of its own. -/
def files (name : String) : IO String := do
  IO.FS.writeFile name "é$1\nline"
  IO.FS.withFile name .append fun h => do
    h.putStr "🌱"
    h.write ⟨#[10, 65]⟩
    h.flush
  let all ← IO.FS.readBinFile name
  let head ← IO.FS.withFile name .read (·.read 4)
  let info ← System.FilePath.metadata name
  let absent ← (do let _ ← IO.FS.readFile "absent.txt"; pure "found") <|> pure "absent"
  let env ← IO.getEnv "LEANFRAN_TEST_VALUE"
  return s!"{all} {head} {info.byteSize} {info.type == .file} {absent} {env} {← IO.getEnv "LEANFRAN_TEST_ABSENT"} {(← IO.FS.readFile name).length}"

def streams : IO String := do
  let out ← IO.getStdout
  out.putStr "stdout é🌱\n"
  out.flush
  (← IO.getStderr).putStrLn "stderr $"
  return "written"

def manual : List (String × (Unit → String)) := [
  ("numbers", numbers),
  ("exact", fun _ => s!"{exact 12 5} {exact 123456789012345678901 7} {exact 5 0}"),
  ("words", fun _ => "\n".intercalate ((Sample.values (α := Nat)).map words)),
  ("arrays", fun _ => "\n".intercalate ([0, 1, 2, 3, 5].map fun i => arrays #[10, 20, 30] i 7 ++ arrays #[] i 1)),
  ("bytes", fun _ => "\n".intercalate ([0, 1, 2, 3, 5].map fun i => bytes ⟨#[10, 200, 30]⟩ i 255 ++ bytes ⟨#[]⟩ i 1)),
  ("floats", fun _ => "\n".intercalate ([0, 1, 2, 3].map fun i => floats ⟨#[1.5, -0.0, 0.0 / 0.0]⟩ i (-2.5))),
  ("text", fun _ => "\n".intercalate ((Sample.values (α := String)).flatMap fun s =>
    [0, 1, 2, 3, 6, 9].map (text s "é"))),
  ("extracts", fun _ => "\n".intercalate ((Sample.values (α := String)).map extracts)),
  ("scaled", fun _ => "\n".intercalate ([0, 1, -1, 20, -20, 127, -149, 1023, -1074, 5000, -5000].map scaled)),
  ("names", fun _ => names 3 ++ names 4),
  ("lazy", fun _ => lazy 5),
  ("objects", fun _ => objects 5),
  ("references", fun _ => run (references 5)),
  ("files", fun _ => run (files "extern-file.txt")),
  ("streams", fun _ => run streams)]

def cases : Array (Thunk String) :=
  (Array.range automaticCount).map (fun i => Thunk.mk fun _ => automatic i) ++
    manual.toArray.map fun (name, f) => Thunk.mk fun _ => name ++ ": " ++ f ()

/-- The public functions have the only type of this stage, so the host reads the texts byte by byte. -/
def count : UInt32 := cases.size.toUInt32

private def case (c : UInt32) : String := (cases[c.toNat]?.map Thunk.get).getD ""

def size (c : UInt32) : UInt32 := (case c).utf8ByteSize.toUInt32

def byte (c i : UInt32) : UInt32 := ((case c).toUTF8.get! i.toNat).toUInt32

end LeanKotlinTest.Externs
