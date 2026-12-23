/-! The Lean model of the operations of Elixir, which the translation of functions refers to.

An operation that can raise returns `Elixir.M α = Except Elixir.Exc α`. An integer of Elixir is an `Int`:
`div` and `rem` round towards zero, `Integer.floor_div` and `Integer.mod` towards negative infinity. -/

namespace Elixir

universe u

/-- Why a translated function returns no value. -/
inductive Exc where
  /-- `ArithmeticError`, as from a division by zero. -/
  | badarith
  /-- `MatchError` of `pattern = value`. -/
  | noMatch
  /-- A value outside the type of the contract, or a shift above `maxShift`. -/
  | range
  /-- `ArgumentError`, as from `hd([])`. -/
  | badarg
  /-- `FunctionClauseError`. -/
  | functionClause
  /-- `CaseClauseError`. -/
  | caseClause
  deriving DecidableEq, Repr

abbrev M := Except Exc

/-- `computation` returns a value that satisfies `p`. -/
def Ensures (computation : M α) (p : α → Bool) : Prop :=
  match computation with
  | .ok x => p x = true
  | .error _ => False

@[simp] theorem ensures_ok (x : α) (p : α → Bool) : Ensures (.ok x) p ↔ p x = true := Iff.rfl

@[simp] theorem ensures_pure (x : α) (p : α → Bool) : Ensures (pure x) p ↔ p x = true := Iff.rfl

@[simp] theorem ensures_error (e : Exc) (p : α → Bool) : Ensures (.error e) p ↔ False := Iff.rfl

theorem ensures_iff (m : M α) (p : α → Bool) : Ensures m p ↔ ∃ x, m = .ok x ∧ p x = true := by
  cases m <;> simp

@[simp] theorem ok_bind (x : α) (f : α → M β) : ((Except.ok x : M α) >>= f) = f x := rfl

@[simp] theorem error_bind (e : Exc) (f : α → M β) : ((Except.error e : M α) >>= f) = .error e := rfl

/-! ## Division -/

/-- `div(x, y)`. -/
def div (x y : Int) : M Int := if y = 0 then .error .badarith else .ok (x.tdiv y)

/-- `rem(x, y)`. -/
def rem (x y : Int) : M Int := if y = 0 then .error .badarith else .ok (x.tmod y)

/-- `Integer.floor_div(x, y)`. -/
def floorDiv (x y : Int) : M Int := if y = 0 then .error .badarith else .ok (x.fdiv y)

/-- `Integer.mod(x, y)`. -/
def mod (x y : Int) : M Int := if y = 0 then .error .badarith else .ok (x.fmod y)

@[simp] theorem div_zero (x : Int) : div x 0 = .error .badarith := rfl
@[simp] theorem rem_zero (x : Int) : rem x 0 = .error .badarith := rfl
@[simp] theorem floorDiv_zero (x : Int) : floorDiv x 0 = .error .badarith := rfl
@[simp] theorem mod_zero (x : Int) : mod x 0 = .error .badarith := rfl

@[simp] theorem div_of_ne_zero {y : Int} (x : Int) (h : y ≠ 0) : div x y = .ok (x.tdiv y) := by simp [div, h]
@[simp] theorem rem_of_ne_zero {y : Int} (x : Int) (h : y ≠ 0) : rem x y = .ok (x.tmod y) := by simp [rem, h]
@[simp] theorem floorDiv_of_ne_zero {y : Int} (x : Int) (h : y ≠ 0) : floorDiv x y = .ok (x.fdiv y) := by
  simp [floorDiv, h]
@[simp] theorem mod_of_ne_zero {y : Int} (x : Int) (h : y ≠ 0) : mod x y = .ok (x.fmod y) := by simp [mod, h]

/-! ## Bits of integers in two's complement -/

/-- `Bitwise.bnot(x)`. -/
def bnot (x : Int) : Int := -x - 1

/-- `Bitwise.band(x, y)`. -/
def band : Int → Int → Int
  | .ofNat x, .ofNat y => .ofNat (x &&& y)
  | .ofNat x, .negSucc y => .ofNat (x ^^^ (x &&& y))
  | .negSucc x, .ofNat y => .ofNat (y ^^^ (y &&& x))
  | .negSucc x, .negSucc y => .negSucc (x ||| y)

/-- `Bitwise.bor(x, y)`. -/
def bor (x y : Int) : Int := bnot (band (bnot x) (bnot y))

/-- `Bitwise.bxor(x, y)`. -/
def bxor : Int → Int → Int
  | .ofNat x, .ofNat y => .ofNat (x ^^^ y)
  | .ofNat x, .negSucc y => .negSucc (x ^^^ y)
  | .negSucc x, .ofNat y => .negSucc (x ^^^ y)
  | .negSucc x, .negSucc y => .ofNat (x ^^^ y)

/-- The largest shift to the left in the model. The BEAM raises `SystemLimitError` when the result is too
large for it, so a proof cannot claim a result for every shift. -/
def maxShift : Int := 65536

/-- `x * 2 ^ n` for a natural `n`. -/
def shiftLeft (x n : Int) : M Int :=
  if x = 0 then .ok 0 else if n ≤ maxShift then .ok (x * 2 ^ n.toNat) else .error .range

/-- `Bitwise.bsl(x, n)`, which shifts to the right for a negative `n`. -/
def bsl (x n : Int) : M Int := if 0 ≤ n then shiftLeft x n else .ok (x >>> (-n).toNat)

/-- `Bitwise.bsr(x, n)`, which shifts to the left for a negative `n`. -/
def bsr (x n : Int) : M Int := if 0 ≤ n then .ok (x >>> n.toNat) else shiftLeft x (-n)

@[simp] theorem bnot_bnot (x : Int) : bnot (bnot x) = x := by simp only [bnot]; omega

theorem bsl_of_le {n : Int} (x : Int) (h : 0 ≤ n) (le : n ≤ maxShift) : bsl x n = .ok (x * 2 ^ n.toNat) := by
  by_cases hx : x = 0 <;> simp [bsl, shiftLeft, h, le, hx]

theorem bsr_of_nonneg {n : Int} (x : Int) (h : 0 ≤ n) : bsr x n = .ok (x >>> n.toNat) := by simp [bsr, h]

/-! ## Lists -/

/-- `hd(xs)`. -/
def hd : List α → M α
  | [] => .error .badarg
  | x :: _ => .ok x

/-- `tl(xs)`. -/
def tl : List α → M (List α)
  | [] => .error .badarg
  | _ :: xs => .ok xs

@[simp] theorem hd_nil : hd ([] : List α) = .error .badarg := rfl
@[simp] theorem hd_cons (x : α) (xs : List α) : hd (x :: xs) = .ok x := rfl
@[simp] theorem tl_nil : tl ([] : List α) = .error .badarg := rfl
@[simp] theorem tl_cons (x : α) (xs : List α) : tl (x :: xs) = .ok xs := rfl

/-- The elements of `a..b//step`. -/
def rangeStep (a b step : Int) : M (List Int) :=
  if step = 0 then .error .badarg
  else .ok ((List.range ((b - a).fdiv step + 1).toNat).map fun (i : Nat) => a + i * step)

@[simp] theorem rangeStep_zero (a b : Int) : rangeStep a b 0 = .error .badarg := rfl

@[simp] theorem rangeStep_one (a b : Int) :
    rangeStep a b 1 = .ok ((List.range (b - a + 1).toNat).map fun (i : Nat) => a + i) := by simp [rangeStep]

@[simp] theorem rangeStep_of_ne_zero {step : Int} (a b : Int) (h : step ≠ 0) : rangeStep a b step =
    .ok ((List.range ((b - a).fdiv step + 1).toNat).map fun (i : Nat) => a + i * step) := by simp [rangeStep, h]

/-! `Enum.reduce` and `Enum.map` with a function that never fails. -/

@[simp] theorem foldlM_ok (f : β → α → β) (init : β) (xs : List α) :
    List.foldlM (m := M) (fun acc x => .ok (f acc x)) init xs = .ok (xs.foldl f init) := by
  induction xs generalizing init with
  | nil => rfl
  | cons x xs ih => simp only [List.foldlM_cons, ok_bind, List.foldl_cons, ih]

@[simp] theorem mapM_ok (f : α → β) (xs : List α) :
    List.mapM (m := M) (fun x => .ok (f x)) xs = .ok (xs.map f) := by
  induction xs with
  | nil => rfl
  | cons x xs ih => simp only [List.mapM_cons, ok_bind, List.map_cons, ih]; rfl

/-! ## The values of the types of a contract -/

/-- A string of one Unicode scalar. -/
def char (s : String) : M Char :=
  match s.toList with
  | [c] => .ok c
  | _ => .error .range

@[simp] theorem char_singleton (c : Char) : char (String.singleton c) = .ok c := by simp [char]

/-- `f` for the value of an option. -/
def optionM (f : α → M β) : Option α → M (Option β)
  | none => .ok none
  | some x => some <$> f x

/-- `f` and `g` for the parts of a pair. -/
def prodM {γ δ : Type u} (f : α → M γ) (g : β → M δ) (x : α × β) : M (γ × δ) := do
  let a ← f x.1
  let b ← g x.2
  return (a, b)

/-- `f` for an error and `g` for a result. -/
def exceptM {γ β : Type u} (f : ε → M γ) (g : α → M β) : Except ε α → M (Except γ β)
  | .error e => .error <$> f e
  | .ok x => .ok <$> g x

/-- `f` for an error and `g` for a result, if both are total. -/
def mapExcept (f : ε → γ) (g : α → β) : Except ε α → Except γ β
  | .error e => .error (f e)
  | .ok x => .ok (g x)

@[simp] theorem optionM_none (f : α → M β) : optionM f none = .ok none := rfl
@[simp] theorem optionM_some (f : α → M β) (x : α) : optionM f (some x) = some <$> f x := rfl

def nat (x : Int) : M Nat := if 0 ≤ x then .ok x.toNat else .error .range

@[simp] theorem nat_natCast (n : Nat) : nat (n : Int) = .ok n := by simp [nat]
@[simp] theorem nat_of_nonneg {x : Int} (h : 0 ≤ x) : nat x = .ok x.toNat := by simp [nat, h]
@[simp] theorem nat_of_neg {x : Int} (h : x < 0) : nat x = .error .range := by simp [nat]; omega

/-- The result of a list of natural numbers. -/
@[simp] theorem mapM_natCast (f : α → Nat) (xs : List α) :
    List.mapM nat (xs.map fun x => (f x : Int)) = .ok (xs.map f) := by
  induction xs with
  | nil => rfl
  | cons x xs ih => simp only [List.map_cons, List.mapM_cons, nat_natCast, ok_bind, ih]; rfl

def int8 (x : Int) : M Int8 :=
  if -2 ^ 7 ≤ x ∧ x < 2 ^ 7 then .ok (Int8.ofInt x) else .error .range

@[simp] theorem int8_toInt (x : Int8) : int8 x.toInt = .ok x := by
  simp only [int8, x.le_toInt, x.toInt_lt, and_self, ite_true, Int8.ofInt_toInt]

theorem int8_of_range {x : Int} (lo : -2 ^ 7 ≤ x) (hi : x < 2 ^ 7) : int8 x = .ok (Int8.ofInt x) := by
  simp only [int8, lo, hi, and_self, ite_true]

def uint8 (x : Int) : M UInt8 :=
  if 0 ≤ x ∧ x < 2 ^ 8 then .ok (UInt8.ofNat x.toNat) else .error .range

@[simp] theorem uint8_toNat (x : UInt8) : uint8 (x.toNat : Int) = .ok x := by
  have h : (x.toNat : Int) < 2 ^ 8 := by exact_mod_cast x.toNat_lt
  simp only [uint8, Int.natCast_nonneg, h, and_self, ite_true, Int.toNat_natCast, UInt8.ofNat_toNat]

theorem uint8_of_range {x : Int} (lo : 0 ≤ x) (hi : x < 2 ^ 8) : uint8 x = .ok (UInt8.ofNat x.toNat) := by
  simp only [uint8, lo, hi, and_self, ite_true]

def int16 (x : Int) : M Int16 :=
  if -2 ^ 15 ≤ x ∧ x < 2 ^ 15 then .ok (Int16.ofInt x) else .error .range

@[simp] theorem int16_toInt (x : Int16) : int16 x.toInt = .ok x := by
  simp only [int16, x.le_toInt, x.toInt_lt, and_self, ite_true, Int16.ofInt_toInt]

theorem int16_of_range {x : Int} (lo : -2 ^ 15 ≤ x) (hi : x < 2 ^ 15) : int16 x = .ok (Int16.ofInt x) := by
  simp only [int16, lo, hi, and_self, ite_true]

def uint16 (x : Int) : M UInt16 :=
  if 0 ≤ x ∧ x < 2 ^ 16 then .ok (UInt16.ofNat x.toNat) else .error .range

@[simp] theorem uint16_toNat (x : UInt16) : uint16 (x.toNat : Int) = .ok x := by
  have h : (x.toNat : Int) < 2 ^ 16 := by exact_mod_cast x.toNat_lt
  simp only [uint16, Int.natCast_nonneg, h, and_self, ite_true, Int.toNat_natCast, UInt16.ofNat_toNat]

theorem uint16_of_range {x : Int} (lo : 0 ≤ x) (hi : x < 2 ^ 16) : uint16 x = .ok (UInt16.ofNat x.toNat) := by
  simp only [uint16, lo, hi, and_self, ite_true]

def int32 (x : Int) : M Int32 :=
  if -2 ^ 31 ≤ x ∧ x < 2 ^ 31 then .ok (Int32.ofInt x) else .error .range

@[simp] theorem int32_toInt (x : Int32) : int32 x.toInt = .ok x := by
  simp only [int32, x.le_toInt, x.toInt_lt, and_self, ite_true, Int32.ofInt_toInt]

theorem int32_of_range {x : Int} (lo : -2 ^ 31 ≤ x) (hi : x < 2 ^ 31) : int32 x = .ok (Int32.ofInt x) := by
  simp only [int32, lo, hi, and_self, ite_true]

def uint32 (x : Int) : M UInt32 :=
  if 0 ≤ x ∧ x < 2 ^ 32 then .ok (UInt32.ofNat x.toNat) else .error .range

@[simp] theorem uint32_toNat (x : UInt32) : uint32 (x.toNat : Int) = .ok x := by
  have h : (x.toNat : Int) < 2 ^ 32 := by exact_mod_cast x.toNat_lt
  simp only [uint32, Int.natCast_nonneg, h, and_self, ite_true, Int.toNat_natCast, UInt32.ofNat_toNat]

theorem uint32_of_range {x : Int} (lo : 0 ≤ x) (hi : x < 2 ^ 32) : uint32 x = .ok (UInt32.ofNat x.toNat) := by
  simp only [uint32, lo, hi, and_self, ite_true]

def int64 (x : Int) : M Int64 :=
  if -2 ^ 63 ≤ x ∧ x < 2 ^ 63 then .ok (Int64.ofInt x) else .error .range

@[simp] theorem int64_toInt (x : Int64) : int64 x.toInt = .ok x := by
  simp only [int64, x.le_toInt, x.toInt_lt, and_self, ite_true, Int64.ofInt_toInt]

theorem int64_of_range {x : Int} (lo : -2 ^ 63 ≤ x) (hi : x < 2 ^ 63) : int64 x = .ok (Int64.ofInt x) := by
  simp only [int64, lo, hi, and_self, ite_true]

def uint64 (x : Int) : M UInt64 :=
  if 0 ≤ x ∧ x < 2 ^ 64 then .ok (UInt64.ofNat x.toNat) else .error .range

@[simp] theorem uint64_toNat (x : UInt64) : uint64 (x.toNat : Int) = .ok x := by
  have h : (x.toNat : Int) < 2 ^ 64 := by exact_mod_cast x.toNat_lt
  simp only [uint64, Int.natCast_nonneg, h, and_self, ite_true, Int.toNat_natCast, UInt64.ofNat_toNat]

theorem uint64_of_range {x : Int} (lo : 0 ≤ x) (hi : x < 2 ^ 64) : uint64 x = .ok (UInt64.ofNat x.toNat) := by
  simp only [uint64, lo, hi, and_self, ite_true]

def isize (x : Int) : M ISize :=
  if -2 ^ 63 ≤ x ∧ x < 2 ^ 63 then .ok (ISize.ofInt x) else .error .range

@[simp] theorem isize_toInt (x : ISize) : isize x.toInt = .ok x := by
  simp only [isize, x.le_toInt, x.toInt_lt, and_self, ite_true, ISize.ofInt_toInt]

theorem isize_of_range {x : Int} (lo : -2 ^ 63 ≤ x) (hi : x < 2 ^ 63) : isize x = .ok (ISize.ofInt x) := by
  simp only [isize, lo, hi, and_self, ite_true]

def usize (x : Int) : M USize :=
  if 0 ≤ x ∧ x < 2 ^ 64 then .ok (USize.ofNat x.toNat) else .error .range

@[simp] theorem usize_toNat (x : USize) : usize (x.toNat : Int) = .ok x := by
  have h : (x.toNat : Int) < 2 ^ 64 := by exact_mod_cast x.toNat_lt
  simp only [usize, Int.natCast_nonneg, h, and_self, ite_true, Int.toNat_natCast, USize.ofNat_toNat]

theorem usize_of_range {x : Int} (lo : 0 ≤ x) (hi : x < 2 ^ 64) : usize x = .ok (USize.ofNat x.toNat) := by
  simp only [usize, lo, hi, and_self, ite_true]

end Elixir
