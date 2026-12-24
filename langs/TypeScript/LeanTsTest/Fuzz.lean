/-! Property-based fuzz functions: deterministic pure renderings of the
divergence-prone numeric / string / container paths. Each returns a canonical
String so the native oracle and node only have to agree on text. -/

namespace LeanTsTest.Fuzz

def fNat (n : Nat) : String :=
  s!"{n + n}|{n * n}|{n % 1000}|{Nat.log2 n}|{n / 7}|{n <<< 1}"

def fInt (a b : Int) : String :=
  s!"{a / b}|{a % b}|{-a}|{a * b}|{a + b}|{a.tdiv b}|{a.tmod b}"

def fU32 (a b : UInt32) : String :=
  s!"{a + b}|{a - b}|{a * b}|{a &&& b}|{a ||| b}|{a <<< 1}"

def fU8 (a b : UInt8) : String :=
  s!"{a + b}|{a - b}|{a * b}|{a / (if b == 0 then 1 else b)}"

def fU64 (a b : UInt64) : String :=
  let d := if b == 0 then 1 else b
  s!"{a + b}|{a - b}|{a * b}|{a / d}|{a % d}|{a &&& b}|{a ||| b}|{a ^^^ b}|{a <<< (b % 64)}|{a >>> (b % 64)}"

def normBits (x : Float) : UInt64 :=
  if x.isNaN then 0x7ff8000000000000 else x.toBits

def fF64 (bits : UInt64) (exp : Int) : String :=
  let x := Float.ofBits bits
  let (m, e) := x.frExp
  s!"{normBits (x + x)}|{normBits (-x)}|{normBits x.abs}|{normBits x.floor}|{normBits x.ceil}|{normBits x.sqrt}|{normBits (Float.scaleB x exp)}|{normBits m}|{e}|{toString x}|{x.toUInt8}|{x.toUInt16}|{x.toUInt32}|{x.toUInt64}|{x.toUSize.toNat}"

def fStr (s : String) : String :=
  s!"{s.length}|{s.utf8ByteSize}|{s.toList.length}|{s.toUTF8.size}|{s.toUpper.length}"

-- String hash + UTF-8 round-trip: locks the MurmurHash64A String.hash and the
-- ByteArray<->String bridge against random multibyte payloads.
def fHash (s : String) : String :=
  let ba := s.toUTF8
  let back := String.fromUTF8! ba
  s!"{(hash s).toNat}|{ba.size}|{decide (back == s)}"

def fListNat (xs : List Nat) : String :=
  s!"{xs.foldl (·+·) 0}|{xs.length}|{(xs.reverse).foldl (fun a x => a*31+x) 0}|{(xs.filter (· % 2 == 0)).length}"

def fArrNat (xs : Array Nat) : String :=
  s!"{xs.foldl (·+·) 0}|{xs.size}|{(xs.map (·*2)).foldl (·+·) 0}|{xs.toList.length}"

/-! Parse helpers shared by the oracle exe and (mirrored in) the node runner. -/

def parseInt (s : String) : Int :=
  if s.startsWith "-" then -(Int.ofNat (s.drop 1).toNat!) else Int.ofNat s.toNat!

def unescape (s : String) : String :=
  (s.replace "\\t" "\t").replace "\\n" "\n" |>.replace "\\\\" "\\"

def parseNats (parts : List String) : List Nat :=
  (parts.filter (· ≠ "")).map String.toNat!

end LeanTsTest.Fuzz
