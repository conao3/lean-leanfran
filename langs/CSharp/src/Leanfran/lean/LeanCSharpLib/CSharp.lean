/-! The pure fragment of C# on the CLR. A C# integer is the Lean integer of the same width, a `BigInteger` is an `Int`,
and a computation that throws is an `Except.error`. -/

namespace CSharp

inductive Exc where
  | divideByZero
  | overflow
  | indexOutOfRange
  | invalidOperation
  | outOfMemory
  | thrown
  | exhausted
  | unreachable
  deriving DecidableEq, Repr

abbrev M := Except Exc

def Ensures (computation : M α) (p : α → Bool) : Prop :=
  match computation with
  | .ok x => p x = true
  | .error _ => False

/-- A step returns the next state, or the state after the loop, or the result of the function.
    An exhausted loop cannot witness a refinement. -/
def loop {σ ρ : Type} (step : σ → M (Sum σ (Sum σ ρ))) : Nat → σ → M (Sum σ ρ)
  | 0, _ => .error .exhausted
  | n + 1, state => do
    match ← step state with
    | .inl next => loop step n next
    | .inr result => return result

/-- More steps than a counter of 32 bits can take. -/
def fuel : Nat := 4294967297

/-- The integer types of C#. Results are computed in ℤ, then checked or reduced. -/
class Fixed (α : Type) where
  bits : Nat
  lo : Int
  size : Int
  read : α → Int
  write : Int → α

instance : Fixed Int8 := ⟨8, -128, 256, Int8.toInt, Int8.ofInt⟩
instance : Fixed Int16 := ⟨16, -32768, 65536, Int16.toInt, Int16.ofInt⟩
instance : Fixed Int32 := ⟨32, -2147483648, 4294967296, Int32.toInt, Int32.ofInt⟩
instance : Fixed Int64 := ⟨64, -9223372036854775808, 18446744073709551616, Int64.toInt, Int64.ofInt⟩
instance : Fixed UInt8 := ⟨8, 0, 256, fun x => x.toNat, fun n => UInt8.ofNat n.toNat⟩
instance : Fixed UInt16 := ⟨16, 0, 65536, fun x => x.toNat, fun n => UInt16.ofNat n.toNat⟩
instance : Fixed UInt32 := ⟨32, 0, 4294967296, fun x => x.toNat, fun n => UInt32.ofNat n.toNat⟩
instance : Fixed UInt64 := ⟨64, 0, 18446744073709551616, fun x => x.toNat, fun n => UInt64.ofNat n.toNat⟩

section
variable {α β : Type} [f : Fixed α] [g : Fixed β]

def checked (n : Int) : M α :=
  if f.lo ≤ n ∧ n < f.lo + f.size then .ok (f.write n) else .error .overflow

def wrap (n : Int) : α := f.write ((n - f.lo) % f.size + f.lo)

/-! `checked` arithmetic. The unchecked `+`, `-`, `*` and unary `-` are those of the Lean type. -/

def add (x y : α) : M α := checked (f.read x + f.read y)
def sub (x y : α) : M α := checked (f.read x - f.read y)
def mul (x y : α) : M α := checked (f.read x * f.read y)
def neg (x : α) : M α := checked (-f.read x)

/-- Truncates toward zero. The CLR throws for the least value divided by -1, in an `unchecked` context too. -/
def div (x y : α) : M α :=
  if f.read y = 0 then .error .divideByZero else checked ((f.read x).tdiv (f.read y))

/-- The sign is that of `x`. The CLR throws where `div` does. -/
def rem (x y : α) : M α :=
  if f.read y = 0 then .error .divideByZero
  else if f.read y = -1 ∧ f.read x = f.lo then .error .overflow
  else .ok (f.write ((f.read x).tmod (f.read y)))

/-- An `unchecked` conversion, and any conversion to a type with all values of the source. -/
def convert (x : α) : β := wrap (f.read x)

/-- A `checked` conversion. -/
def convertChecked (x : α) : M β := checked (f.read x)

/-- The low 5 or 6 bits of a shift distance. -/
def distance (n : Int32) : α := f.write (n.toInt % f.bits)

def shl [ShiftLeft α] (x : α) (n : Int32) : α := x <<< distance n
/-- `>>`, which keeps the sign of a signed type. -/
def shr [ShiftRight α] (x : α) (n : Int32) : α := x >>> distance n

def min (x y : α) : α := if f.read x ≤ f.read y then x else y
def max (x y : α) : α := if f.read x ≤ f.read y then y else x
/-- `Math.Abs` throws for the least value in any context. -/
def abs (x : α) : M α := checked (f.read x).natAbs
end

/-- `>>>`, which shifts in zeros. -/
class UnsignedShift (α : Type) where
  ushr : α → Int32 → α

export UnsignedShift (ushr)

instance : UnsignedShift Int32 := ⟨fun x n => (x.toUInt32 >>> (distance n : UInt32)).toInt32⟩
instance : UnsignedShift Int64 := ⟨fun x n => (x.toUInt64 >>> (distance n : UInt64)).toInt64⟩
instance : UnsignedShift UInt32 := ⟨shr⟩
instance : UnsignedShift UInt64 := ⟨shr⟩

/-! `BigInteger` -/

def bigDiv (x y : Int) : M Int := if y = 0 then .error .divideByZero else .ok (x.tdiv y)
def bigRem (x y : Int) : M Int := if y = 0 then .error .divideByZero else .ok (x.tmod y)
/-- The constructor of `LeanNat` throws for a negative number. -/
def toNat (x : Int) : M Nat := if x < 0 then .error .invalidOperation else .ok x.toNat

/-! Sequences and options -/

def get (xs : Array α) (i : Int) : M α :=
  if i < 0 then .error .indexOutOfRange
  else match xs[i.toNat]? with
    | some x => .ok x
    | none => .error .indexOutOfRange

/-- The CLR has no array with more than `int.MaxValue` items. -/
def count (xs : Array α) : Int32 := Int32.ofNat xs.size

def value (x : Option α) : M α :=
  match x with
  | some a => .ok a
  | none => .error .invalidOperation

/-! Strings. A C# string that enters Lean has no unpaired surrogate. -/

/-- The number of UTF-16 code units of a character. -/
def width (c : Char) : Nat := if c.toNat < 65536 then 1 else 2

def units (s : String) : Nat := s.toList.foldl (fun n c => n + width c) 0

/-- `string.Length` counts UTF-16 code units, unlike `String.length`. -/
def length (s : String) : Int32 := Int32.ofNat (units s)

/-- `EnumerateRunes` has the Unicode scalar values, which are the characters of the Lean string. -/
def runes (s : String) : Array Char := s.toList.toArray

def runeValue (c : Char) : Int32 := Int32.ofNat c.toNat

/-- The CLR limits the length of a string. -/
def concat (a b : String) : M String :=
  if units a + units b > 1073741791 then .error .outOfMemory else .ok (a ++ b)

/-! Lemmas -/

theorem bind_ok {α β : Type} (a : α) (f : α → M β) : (Except.ok a >>= f) = f a := rfl

section
variable {α β : Type} [f : Fixed α] [g : Fixed β]

theorem checked_ok {n : Int} (h : f.lo ≤ n ∧ n < f.lo + f.size) :
    checked (α := α) n = .ok (f.write n) := by
  unfold checked
  simp only [h, and_self, ↓reduceIte]

theorem wrap_eq {n : Int} (h : f.lo ≤ n ∧ n < f.lo + f.size) : wrap (α := α) n = f.write n := by
  unfold wrap
  rw [Int.emod_eq_of_lt (by omega) (by omega)]
  congr 1
  omega

theorem add_ok {x y : α} (h : f.lo ≤ f.read x + f.read y ∧ f.read x + f.read y < f.lo + f.size) :
    add x y = .ok (f.write (f.read x + f.read y)) := checked_ok h

theorem sub_ok {x y : α} (h : f.lo ≤ f.read x - f.read y ∧ f.read x - f.read y < f.lo + f.size) :
    sub x y = .ok (f.write (f.read x - f.read y)) := checked_ok h

theorem mul_ok {x y : α} (h : f.lo ≤ f.read x * f.read y ∧ f.read x * f.read y < f.lo + f.size) :
    mul x y = .ok (f.write (f.read x * f.read y)) := checked_ok h

theorem neg_ok {x : α} (h : f.lo ≤ -f.read x ∧ -f.read x < f.lo + f.size) :
    neg x = .ok (f.write (-f.read x)) := checked_ok h

theorem div_ok {x y : α} (hy : f.read y ≠ 0)
    (h : f.lo ≤ (f.read x).tdiv (f.read y) ∧ (f.read x).tdiv (f.read y) < f.lo + f.size) :
    div x y = .ok (f.write ((f.read x).tdiv (f.read y))) := by
  simp only [div, hy, ↓reduceIte]
  exact checked_ok h

theorem rem_ok {x y : α} (hy : f.read y ≠ 0) (h : ¬(f.read y = -1 ∧ f.read x = f.lo)) :
    rem x y = .ok (f.write ((f.read x).tmod (f.read y))) := by
  simp only [rem, hy, h, ↓reduceIte]

theorem convert_eq {x : α} (h : g.lo ≤ f.read x ∧ f.read x < g.lo + g.size) :
    (convert x : β) = g.write (f.read x) := wrap_eq h

theorem convertChecked_ok {x : α} (h : g.lo ≤ f.read x ∧ f.read x < g.lo + g.size) :
    (convertChecked x : M β) = .ok (g.write (f.read x)) := checked_ok h
end

/-- The laws of the integer types, for the hypotheses of the lemmas above. -/
class LawfulFixed (α : Type) [f : Fixed α] : Prop where
  range (x : α) : f.lo ≤ f.read x ∧ f.read x < f.lo + f.size
  write_read (x : α) : f.write (f.read x) = x
  read_write (n : Int) : f.lo ≤ n → n < f.lo + f.size → f.read (f.write n) = n

export LawfulFixed (range write_read read_write)

instance : LawfulFixed Int8 where
  range x := by have := x.toInt_lt; have := x.le_toInt; simp only [Fixed.lo, Fixed.size, Fixed.read]; omega
  write_read _ := Int8.ofInt_toInt _
  read_write _ h g := Int8.toInt_ofInt_of_le h (by simp only [Fixed.lo, Fixed.size] at *; omega)
instance : LawfulFixed Int16 where
  range x := by have := x.toInt_lt; have := x.le_toInt; simp only [Fixed.lo, Fixed.size, Fixed.read]; omega
  write_read _ := Int16.ofInt_toInt _
  read_write _ h g := Int16.toInt_ofInt_of_le h (by simp only [Fixed.lo, Fixed.size] at *; omega)
instance : LawfulFixed Int32 where
  range x := by have := x.toInt_lt; have := x.le_toInt; simp only [Fixed.lo, Fixed.size, Fixed.read]; omega
  write_read _ := Int32.ofInt_toInt _
  read_write _ h g := Int32.toInt_ofInt_of_le h (by simp only [Fixed.lo, Fixed.size] at *; omega)
instance : LawfulFixed Int64 where
  range x := by have := x.toInt_lt; have := x.le_toInt; simp only [Fixed.lo, Fixed.size, Fixed.read]; omega
  write_read _ := Int64.ofInt_toInt _
  read_write _ h g := Int64.toInt_ofInt_of_le h (by simp only [Fixed.lo, Fixed.size] at *; omega)
instance : LawfulFixed UInt8 where
  range x := by have := x.toNat_lt; simp only [Fixed.lo, Fixed.size, Fixed.read]; omega
  write_read _ := by simp [Fixed.write, Fixed.read]
  read_write n h g := by
    simp only [Fixed.lo, Fixed.size, Fixed.read, Fixed.write] at *
    rw [UInt8.toNat_ofNat_of_lt' (by simp only [UInt8.size]; omega)]; omega
instance : LawfulFixed UInt16 where
  range x := by have := x.toNat_lt; simp only [Fixed.lo, Fixed.size, Fixed.read]; omega
  write_read _ := by simp [Fixed.write, Fixed.read]
  read_write n h g := by
    simp only [Fixed.lo, Fixed.size, Fixed.read, Fixed.write] at *
    rw [UInt16.toNat_ofNat_of_lt' (by simp only [UInt16.size]; omega)]; omega
instance : LawfulFixed UInt32 where
  range x := by have := x.toNat_lt; simp only [Fixed.lo, Fixed.size, Fixed.read]; omega
  write_read _ := by simp [Fixed.write, Fixed.read]
  read_write n h g := by
    simp only [Fixed.lo, Fixed.size, Fixed.read, Fixed.write] at *
    rw [UInt32.toNat_ofNat_of_lt' (by simp only [UInt32.size]; omega)]; omega
instance : LawfulFixed UInt64 where
  range x := by have := x.toNat_lt; simp only [Fixed.lo, Fixed.size, Fixed.read]; omega
  write_read _ := by simp [Fixed.write, Fixed.read]
  read_write n h g := by
    simp only [Fixed.lo, Fixed.size, Fixed.read, Fixed.write] at *
    rw [UInt64.toNat_ofNat_of_lt' (by simp only [UInt64.size]; omega)]; omega

/-- A conversion to a type with all values of the source keeps the number. -/
theorem read_convert {α β : Type} [f : Fixed α] [g : Fixed β] [LawfulFixed β] {x : α}
    (h : g.lo ≤ f.read x ∧ f.read x < g.lo + g.size) : g.read (convert x : β) = f.read x := by
  rw [convert_eq h]
  exact read_write _ h.1 h.2

theorem i32_add_ok (x y : Int32) (h : -2147483648 ≤ x.toInt + y.toInt ∧ x.toInt + y.toInt < 2147483648) :
    add x y = .ok (Int32.ofInt (x.toInt + y.toInt)) := add_ok h
theorem i32_sub_ok (x y : Int32) (h : -2147483648 ≤ x.toInt - y.toInt ∧ x.toInt - y.toInt < 2147483648) :
    sub x y = .ok (Int32.ofInt (x.toInt - y.toInt)) := sub_ok h
theorem i32_mul_ok (x y : Int32) (h : -2147483648 ≤ x.toInt * y.toInt ∧ x.toInt * y.toInt < 2147483648) :
    mul x y = .ok (Int32.ofInt (x.toInt * y.toInt)) := mul_ok h
theorem i64_add_ok (x y : Int64) (h : -9223372036854775808 ≤ x.toInt + y.toInt ∧ x.toInt + y.toInt < 9223372036854775808) :
    add x y = .ok (Int64.ofInt (x.toInt + y.toInt)) := add_ok h
theorem i64_sub_ok (x y : Int64) (h : -9223372036854775808 ≤ x.toInt - y.toInt ∧ x.toInt - y.toInt < 9223372036854775808) :
    sub x y = .ok (Int64.ofInt (x.toInt - y.toInt)) := sub_ok h
theorem i64_mul_ok (x y : Int64) (h : -9223372036854775808 ≤ x.toInt * y.toInt ∧ x.toInt * y.toInt < 9223372036854775808) :
    mul x y = .ok (Int64.ofInt (x.toInt * y.toInt)) := mul_ok h

/-- Unsigned division never throws `OverflowException`. -/
theorem u32_div_ok (x y : UInt32) (h : y.toNat ≠ 0) : div x y = .ok (UInt32.ofNat (x.toNat / y.toNat)) := by
  have hx := x.toNat_lt
  have hd := Nat.div_le_self x.toNat y.toNat
  have e : (x.toNat : Int).tdiv y.toNat = ((x.toNat / y.toNat : Nat) : Int) := (Int.ofNat_tdiv _ _).symm
  have := div_ok (x := x) (y := y) (by simp only [Fixed.read]; omega)
    (by simp only [Fixed.read, Fixed.lo, Fixed.size]; rw [e]; clear e; generalize x.toNat / y.toNat = q at *; omega)
  simpa only [Fixed.read, Fixed.write, e, Int.toNat_natCast] using this

theorem u64_div_ok (x y : UInt64) (h : y.toNat ≠ 0) : div x y = .ok (UInt64.ofNat (x.toNat / y.toNat)) := by
  have hx := x.toNat_lt
  have hd := Nat.div_le_self x.toNat y.toNat
  have e : (x.toNat : Int).tdiv y.toNat = ((x.toNat / y.toNat : Nat) : Int) := (Int.ofNat_tdiv _ _).symm
  have := div_ok (x := x) (y := y) (by simp only [Fixed.read]; omega)
    (by simp only [Fixed.read, Fixed.lo, Fixed.size]; rw [e]; clear e; generalize x.toNat / y.toNat = q at *; omega)
  simpa only [Fixed.read, Fixed.write, e, Int.toNat_natCast] using this

end CSharp
