namespace Swift

inductive Exc where
  | divisionByZero
  | indexOutOfBounds
  | overflow
  | empty
  | exhausted
  deriving DecidableEq, Repr

abbrev M := Except Exc

def Ensures (computation : M α) (p : α → Bool) : Prop :=
  match computation with
  | .ok x => p x = true
  | .error _ => False

def loop (step : σ → M (Sum σ α)) : Nat → σ → M α
  | 0, _ => .error .exhausted
  | n + 1, state => do
    match ← step state with
    | .inl next => loop step n next
    | .inr result => return result

/-- Swift on 64-bit hosts. Calculate in ℤ before checking or reducing the result. -/
class Fixed (α : Type) where
  lo : Int
  size : Int
  read : α → Int
  write : Int → α

instance : Fixed Int := ⟨-(2^63), 2^64, id, id⟩
instance : Fixed Nat := ⟨0, 2^64, Int.ofNat, Int.toNat⟩
instance : Fixed Int8 := ⟨-(2^7), 2^8, Int8.toInt, Int8.ofInt⟩
instance : Fixed UInt8 := ⟨0, 2^8, fun x => x.toNat, fun n => UInt8.ofNat n.toNat⟩
instance : Fixed Int16 := ⟨-(2^15), 2^16, Int16.toInt, Int16.ofInt⟩
instance : Fixed UInt16 := ⟨0, 2^16, fun x => x.toNat, fun n => UInt16.ofNat n.toNat⟩
instance : Fixed Int32 := ⟨-(2^31), 2^32, Int32.toInt, Int32.ofInt⟩
instance : Fixed UInt32 := ⟨0, 2^32, fun x => x.toNat, fun n => UInt32.ofNat n.toNat⟩
instance : Fixed Int64 := ⟨-(2^63), 2^64, Int64.toInt, Int64.ofInt⟩
instance : Fixed UInt64 := ⟨0, 2^64, fun x => x.toNat, fun n => UInt64.ofNat n.toNat⟩

section
variable {α : Type} [f : Fixed α]

def checked (n : Int) : M α :=
  if f.lo ≤ n ∧ n < f.lo + f.size then .ok (f.write n) else .error .overflow

def wrap (n : Int) : α := f.write ((n - f.lo) % f.size + f.lo)

def add (x y : α) : M α := checked (f.read x + f.read y)
def sub (x y : α) : M α := checked (f.read x - f.read y)
def mul (x y : α) : M α := checked (f.read x * f.read y)
def negFixed (x : α) : M α := checked (-f.read x)
def wadd (x y : α) : α := wrap (f.read x + f.read y)
def wsub (x y : α) : α := wrap (f.read x - f.read y)
def wmul (x y : α) : α := wrap (f.read x * f.read y)

def quotient (op : Int → Int → Int) (x y : α) : M α :=
  if f.read y == 0 then .error .divisionByZero
  else if f.read y == -1 && f.read x == f.lo then .error .overflow
  else checked (op (f.read x) (f.read y))

def div (x y : α) : M α := quotient Int.tdiv x y
def rem (x y : α) : M α := quotient Int.tmod x y
end

/-- Overload by the operand type. A floating parameter elsewhere in the function
    never disables overflow checking for integer expressions. -/
class Arithmetic (α : Type) where
  plus : α → α → M α
  minus : α → α → M α
  times : α → α → M α
  divide : α → α → M α
  neg : α → M α

instance [Fixed α] : Arithmetic α := ⟨add, sub, mul, div, negFixed⟩
instance : Arithmetic Float :=
  ⟨fun x y => .ok (x + y), fun x y => .ok (x - y), fun x y => .ok (x * y), fun x y => .ok (x / y),
   fun x => .ok (-x)⟩
instance : Arithmetic Float32 :=
  ⟨fun x y => .ok (x + y), fun x y => .ok (x - y), fun x y => .ok (x * y), fun x y => .ok (x / y),
   fun x => .ok (-x)⟩

abbrev neg [Arithmetic α] (x : α) : M α := Arithmetic.neg x

def get (xs : Array α) (i : Int) : M α :=
  if i < 0 then .error .indexOutOfBounds
  else match xs[i.toNat]? with
       | some x => .ok x
       | none => .error .indexOutOfBounds

def count (xs : Array α) : Int := xs.size
def scalars (s : String) := s.toList.toArray
def utf8 (s : String) := s.toUTF8.data
def present (x : Option α) : M α := match x with
  | some a => .ok a
  | none => .error .empty

def range (a b : Int) : M (Array Int) :=
  if b < a then .error .indexOutOfBounds
  else .ok (((List.range (b - a).toNat).map (fun i : Nat => a + i)).toArray)

theorem bind_ok {α β : Type} (a : α) (f : α → M β) : (Except.ok a >>= f) = f a := rfl

section
variable {α : Type} [f : Fixed α]

theorem checked_ok {n : Int} (h : f.lo ≤ n ∧ n < f.lo + f.size) :
    checked (α := α) n = .ok (f.write n) := by
  unfold checked
  simp only [h, and_self, ↓reduceIte]

theorem plus_ok {x y : α} (h : f.lo ≤ f.read x + f.read y ∧ f.read x + f.read y < f.lo + f.size) :
    Arithmetic.plus x y = .ok (f.write (f.read x + f.read y)) := by
  dsimp only [Arithmetic.plus, instArithmeticOfFixed, add]
  exact checked_ok h

theorem minus_ok {x y : α} (h : f.lo ≤ f.read x - f.read y ∧ f.read x - f.read y < f.lo + f.size) :
    Arithmetic.minus x y = .ok (f.write (f.read x - f.read y)) := by
  dsimp only [Arithmetic.minus, instArithmeticOfFixed, sub]
  exact checked_ok h

theorem times_ok {x y : α} (h : f.lo ≤ f.read x * f.read y ∧ f.read x * f.read y < f.lo + f.size) :
    Arithmetic.times x y = .ok (f.write (f.read x * f.read y)) := by
  dsimp only [Arithmetic.times, instArithmeticOfFixed, mul]
  exact checked_ok h

theorem neg_ok {x : α} (h : f.lo ≤ -f.read x ∧ -f.read x < f.lo + f.size) :
    Arithmetic.neg x = .ok (f.write (-f.read x)) := by
  dsimp only [Arithmetic.neg, instArithmeticOfFixed, negFixed]
  exact checked_ok h

theorem divide_ok {x y : α} (hy : f.read y ≠ 0) (hmin : ¬(f.read y = -1 ∧ f.read x = f.lo))
    (h : f.lo ≤ Int.tdiv (f.read x) (f.read y) ∧ Int.tdiv (f.read x) (f.read y) < f.lo + f.size) :
    Arithmetic.divide x y = .ok (f.write (Int.tdiv (f.read x) (f.read y))) := by
  dsimp only [Arithmetic.divide, instArithmeticOfFixed, div, quotient]
  have h1 : (f.read y == 0) = false := beq_false_of_ne hy
  have h2 : (f.read y == -1 && f.read x == f.lo) = false := by
    cases hEq : (f.read y == -1) with
    | false => rfl
    | true =>
      have hy1 : f.read y = -1 := eq_of_beq hEq
      have hx : f.read x ≠ f.lo := fun hxo => hmin ⟨hy1, hxo⟩
      simp [beq_false_of_ne hx]
  simp only [h1, h2, Bool.false_eq_true, ↓reduceIte]
  exact checked_ok h
end

theorem u64_toNat_ofNat {n : Nat} (h : n < 2 ^ 64) : (UInt64.ofNat n).toNat = n := by
  change (BitVec.ofNat 64 n).toNat = n
  rw [BitVec.toNat_ofNat]
  exact Nat.mod_eq_of_lt h

theorem u64_add_ok (x y : UInt64) (h : x.toNat + y.toNat < 2 ^ 64) :
    Arithmetic.plus x y = .ok (UInt64.ofNat (x.toNat + y.toNat)) := by
  have hc : Fixed.lo UInt64 ≤ Fixed.read x + Fixed.read y ∧
      Fixed.read x + Fixed.read y < Fixed.lo UInt64 + Fixed.size UInt64 := by
    change (0 : Int) ≤ (x.toNat : Int) + y.toNat ∧ (x.toNat : Int) + y.toNat < 0 + (2 : Int) ^ 64
    omega
  rw [plus_ok hc]
  rfl

theorem u64_sub_ok (x y : UInt64) (h : y.toNat ≤ x.toNat) :
    Arithmetic.minus x y = .ok (UInt64.ofNat (x.toNat - y.toNat)) := by
  have hx : x.toNat < 2 ^ 64 := x.toBitVec.isLt
  have hy : y.toNat < 2 ^ 64 := y.toBitVec.isLt
  have hc : Fixed.lo UInt64 ≤ Fixed.read x - Fixed.read y ∧
      Fixed.read x - Fixed.read y < Fixed.lo UInt64 + Fixed.size UInt64 := by
    change (0 : Int) ≤ (x.toNat : Int) - y.toNat ∧ (x.toNat : Int) - y.toNat < 0 + (2 : Int) ^ 64
    omega
  rw [minus_ok hc]
  change Except.ok (UInt64.ofNat ((x.toNat : Int) - (y.toNat : Int)).toNat) = _
  congr 2; omega

theorem u64_mul_ok (x y : UInt64) (h : x.toNat * y.toNat < 2 ^ 64) :
    Arithmetic.times x y = .ok (UInt64.ofNat (x.toNat * y.toNat)) := by
  have hc : Fixed.lo UInt64 ≤ Fixed.read x * Fixed.read y ∧
      Fixed.read x * Fixed.read y < Fixed.lo UInt64 + Fixed.size UInt64 := by
    change (0 : Int) ≤ (x.toNat : Int) * y.toNat ∧ (x.toNat : Int) * y.toNat < 0 + (2 : Int) ^ 64
    omega
  rw [times_ok hc]
  rfl

theorem u64_div_ok (x y : UInt64) (hy : y.toNat ≠ 0) :
    Arithmetic.divide x y = .ok (UInt64.ofNat (x.toNat / y.toNat)) := by
  have hx : x.toNat < 2 ^ 64 := x.toBitVec.isLt
  have htdiv : Int.tdiv (x.toNat : Int) (y.toNat : Int) = ((x.toNat / y.toNat : Nat) : Int) :=
    (Int.ofNat_tdiv x.toNat y.toNat).symm
  have hdiv_lt : x.toNat / y.toNat < 2 ^ 64 := Nat.lt_of_le_of_lt (Nat.div_le_self _ _) hx
  have hy0 : Fixed.read y ≠ 0 := by
    change (y.toNat : Int) ≠ 0; omega
  have hmin : ¬(Fixed.read y = -1 ∧ Fixed.read x = Fixed.lo UInt64) := by
    change ¬((y.toNat : Int) = -1 ∧ (x.toNat : Int) = 0); omega
  have hc : Fixed.lo UInt64 ≤ Int.tdiv (Fixed.read x) (Fixed.read y) ∧
      Int.tdiv (Fixed.read x) (Fixed.read y) < Fixed.lo UInt64 + Fixed.size UInt64 := by
    change (0 : Int) ≤ Int.tdiv (x.toNat : Int) (y.toNat : Int) ∧
      Int.tdiv (x.toNat : Int) (y.toNat : Int) < 0 + (2 : Int) ^ 64
    rw [htdiv]
    exact ⟨Int.natCast_nonneg _, by omega⟩
  rw [divide_ok hy0 hmin hc]
  change Except.ok (UInt64.ofNat (Int.tdiv (x.toNat : Int) (y.toNat : Int)).toNat) = _
  rw [htdiv]
  rfl

end Swift
