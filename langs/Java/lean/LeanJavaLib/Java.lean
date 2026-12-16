/-! The pure fragment of Java 21. Values are normalized as at the public Java boundary. -/

namespace Java

inductive Exc where
  | divisionByZero
  | indexOutOfBounds
  | invalidString
  | empty
  | thrown
  | exhausted
  deriving DecidableEq, Repr

abbrev M := Except Exc

def Ensures (computation : M α) (p : α → Bool) : Prop :=
  match computation with
  | .ok x => p x = true
  | .error _ => False

/-- An exhausted loop cannot witness a refinement. -/
def loop (step : σ → M (Sum σ α)) : Nat → σ → M α
  | 0, _ => .error .exhausted
  | n + 1, state => do
    match ← step state with
    | .inl next => loop step n next
    | .inr result => return result

def div (x y : Int) : M Int :=
  if y = 0 then .error .divisionByZero else .ok (x.tdiv y)

def rem (x y : Int) : M Int :=
  if y = 0 then .error .divisionByZero else .ok (x.tmod y)

def compare (x y : Int) : Int32 := if x < y then -1 else if x = y then 0 else 1

/- Lean's Int32 operations already wrap. Shift distances use the low 5 bits. -/
namespace I32

def div (x y : Int32) : M Int32 := Int32.ofInt <$> Java.div x.toInt y.toInt
def rem (x y : Int32) : M Int32 := Int32.ofInt <$> Java.rem x.toInt y.toInt
def shl (x y : Int32) : Int32 := x <<< (y &&& 31)
def shr (x y : Int32) : Int32 := x >>> (y &&& 31)
def ushr (x y : Int32) : Int32 := (x.toUInt32 >>> (y.toUInt32 &&& 31)).toInt32

end I32

/- Lean's Int64 operations already wrap. Shift distances use the low 6 bits. -/
namespace I64

def div (x y : Int64) : M Int64 := Int64.ofInt <$> Java.div x.toInt y.toInt
def rem (x y : Int64) : M Int64 := Int64.ofInt <$> Java.rem x.toInt y.toInt
def shl (x y : Int64) : Int64 := x <<< (y &&& 63)
def shr (x y : Int64) : Int64 := x >>> (y &&& 63)
def ushr (x y : Int64) : Int64 := (x.toUInt64 >>> (y.toUInt64 &&& 63)).toInt64

end I64

def get (xs : List α) (i : Int32) : M α :=
  if i < 0 then .error .indexOutOfBounds
  else match xs[i.toInt.toNat]? with
       | some x => .ok x
       | none => .error .indexOutOfBounds

def present (x : Option α) : M α :=
  match x with
  | some a => .ok a
  | none => .error .empty

def width (c : Char) : Nat := if c.toNat < 65536 then 1 else 2

def units (s : String) : Nat := s.toList.foldl (fun n c => n + width c) 0

def length (s : String) : Int32 := Int32.ofNat (units s)

/-- A UTF-16 offset within a surrogate pair is not representable in a Lean String. -/
def offset : List Char → Nat → M Nat
  | _, 0 => .ok 0
  | [], _ + 1 => .error .indexOutOfBounds
  | c :: cs, n + 1 =>
    if n + 1 < width c then .error .invalidString
    else Nat.succ <$> offset cs (n + 1 - width c)

def substring (s : String) (first last : Int32) : M String := do
  if first < 0 || first > last || last.toInt.toNat > units s then throw .indexOutOfBounds
  let beginPos ← offset s.toList first.toInt.toNat
  let endPos ← offset s.toList last.toInt.toNat
  return String.ofList ((s.toList.take endPos).drop beginPos)

def concat (a b : String) : M String :=
  if units a + units b > 2147483647 then .error .invalidString else .ok (a ++ b)

end Java
