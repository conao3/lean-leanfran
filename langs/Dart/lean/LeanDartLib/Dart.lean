/-! The pure fragment of Dart on the native VM on which the translation of host functions is based. -/

namespace LeanDartLib.Dart

inductive Exc where
  | divisionByZero
  | argumentError
  | indexOutOfRange
  /-- `!` of `null`. -/
  | nullCheck
  /-- The fuel of a loop or of a recursive function ran out. -/
  | exhausted
  | thrown
  deriving DecidableEq, Repr

abbrev M := Except Exc

/-- A computation that throws has no result with the postcondition. -/
def Ensures (computation : M α) (p : α → Bool) : Prop :=
  match computation with
  | .ok x => p x = true
  | .error _ => False

@[simp] theorem Ensures_ok (x : α) (p : α → Bool) : Ensures (.ok x) p ↔ p x = true := Iff.rfl

@[simp] theorem Ensures_error (e : Exc) (p : α → Bool) : Ensures (.error e) p ↔ False := Iff.rfl

theorem Ensures_iff (c : M α) (p : α → Bool) : Ensures c p ↔ ∃ x, c = .ok x ∧ p x = true := by
  cases c <;> simp

theorem Ensures_bind (c : M α) (f : α → M β) (p : β → Bool) :
    Ensures (c >>= f) p ↔ ∃ x, c = .ok x ∧ Ensures (f x) p := by
  cases c <;> simp [bind, Except.bind]

@[simp] theorem bind_ok (x : α) (f : α → M β) : ((.ok x : M α) >>= f) = f x := rfl

@[simp] theorem bind_error (e : Exc) (f : α → M β) : ((.error e : M α) >>= f) = .error e := rfl

theorem ok_inj {x y : α} : (.ok x : M α) = .ok y ↔ x = y := by simp

/-- The computation has a result when its first step has one. -/
theorem bind_eq_ok {c : M α} {f : α → M β} {y : β} : (c >>= f) = .ok y ↔ ∃ x, c = .ok x ∧ f x = .ok y := by
  cases c <;> simp [bind, Except.bind]

/-! ## Loops -/

/-- The number of steps of a loop, and of the nested calls of a recursive function. -/
abbrev fuel : Nat := 100000

/-- A step returns the next state, or the result of the loop. An exhausted loop cannot witness a refinement. -/
def loop (step : σ → M (Sum σ α)) (state : σ) (fuel : Nat := fuel) : M α :=
  match fuel with
  | 0 => .error .exhausted
  | n + 1 =>
    match step state with
    | .error e => .error e
    | .ok (.inl next) => loop step next n
    | .ok (.inr result) => .ok result

@[simp] theorem loop_zero (step : σ → M (Sum σ α)) (s : σ) : loop step s 0 = .error .exhausted := rfl

theorem loop_succ (step : σ → M (Sum σ α)) (n : Nat) (s : σ) :
    loop step s (n + 1) = match step s with
      | .error e => .error e
      | .ok (.inl next) => loop step next n
      | .ok (.inr result) => .ok result := rfl

/-- The result of a loop has the property that each of its steps keeps. -/
theorem loop_invariant (step : σ → M (Sum σ α)) (inv : σ → Prop) (post : α → Prop)
    (next : ∀ s s', inv s → step s = .ok (.inl s') → inv s')
    (stop : ∀ s r, inv s → step s = .ok (.inr r) → post r) :
    ∀ n s r, inv s → loop step s n = .ok r → post r
  | 0, _, _, _, h => by simp at h
  | n + 1, s, r, hs, h => by
    rw [loop_succ] at h
    split at h
    next => simp at h
    next s' hstep => exact loop_invariant step inv post next stop n s' r (next s s' hs hstep) h
    next r' hstep => cases h; exact stop s _ hs hstep

/-- `for` over a list, which needs no fuel. `done` makes the result of a loop that ends without `break` or
    `return`. -/
def forList (body : α → σ → M (Sum σ β)) (done : σ → β) : List α → σ → M β
  | [], state => .ok (done state)
  | x :: xs, state =>
    match body x state with
    | .error e => .error e
    | .ok (.inl next) => forList body done xs next
    | .ok (.inr result) => .ok result

@[simp] theorem forList_nil (body : α → σ → M (Sum σ β)) (done : σ → β) (s : σ) :
    forList body done [] s = .ok (done s) := rfl

theorem forList_cons (body : α → σ → M (Sum σ β)) (done : σ → β) (x : α) (xs : List α) (s : σ) :
    forList body done (x :: xs) s = match body x s with
      | .error e => .error e
      | .ok (.inl next) => forList body done xs next
      | .ok (.inr result) => .ok result := rfl

/-- A loop whose body only updates the state is a fold. -/
theorem forList_eq_foldl (f : σ → α → σ) (done : σ → β) (xs : List α) (s : σ) :
    forList (fun x s => .ok (.inl (f s x))) done xs s = .ok (done (xs.foldl f s)) := by
  induction xs generalizing s with
  | nil => rfl
  | cons x xs ih => simp [forList_cons, ih]

/-! ## Equality -/

/-- `==` of values with structural equality, which lists do not have. -/
@[simp] abbrev eq [BEq α] (a b : α) : Bool := a == b
@[simp] abbrev ne [BEq α] (a b : α) : Bool := a != b

/-! ## `int`

An `int` of the native VM has 64 bits, and its arithmetic wraps. -/

@[simp] abbrev add (a b : Int64) : Int64 := a + b
@[simp] abbrev sub (a b : Int64) : Int64 := a - b
@[simp] abbrev mul (a b : Int64) : Int64 := a * b
@[simp] abbrev neg (a : Int64) : Int64 := -a

/-- `abs()`. The smallest value has no positive counterpart and is its own result. -/
def abs (x : Int64) : Int64 := if x < 0 then -x else x

/-- `~/`, which truncates. The quotient of the smallest value by -1 is that value. -/
def tdiv (a b : Int64) : M Int64 :=
  if b == 0 then .error .divisionByZero else .ok (Int64.ofInt (Int.tdiv a.toInt b.toInt))

/-- `remainder`, which has the sign of `a`. -/
def rem (a b : Int64) : M Int64 :=
  if b == 0 then .error .divisionByZero else .ok (Int64.ofInt (Int.tmod a.toInt b.toInt))

/-- `%`, which is never negative. -/
def emod (a b : Int64) : M Int64 :=
  if b == 0 then .error .divisionByZero else .ok (Int64.ofInt (Int.emod a.toInt b.toInt))

/-- `<<`. Unlike in Lean, a distance above 63 shifts every bit out. -/
def shl (a b : Int64) : M Int64 :=
  if b < 0 then .error .argumentError else if b ≥ 64 then .ok 0 else .ok (a <<< b)

/-- `>>>` -/
def ushr (a b : Int64) : M Int64 :=
  if b < 0 then .error .argumentError
  else if b ≥ 64 then .ok 0
  else .ok (Int64.ofUInt64 (a.toUInt64 >>> b.toUInt64))

/-- `>>` -/
def sshr (a b : Int64) : M Int64 :=
  if b < 0 then .error .argumentError
  else if b ≥ 64 then .ok (if a < 0 then -1 else 0)
  else .ok (a >>> b)

@[simp] abbrev band (a b : Int64) : Int64 := a &&& b
@[simp] abbrev bor (a b : Int64) : Int64 := a ||| b
@[simp] abbrev bxor (a b : Int64) : Int64 := a ^^^ b
@[simp] abbrev bnot (a : Int64) : Int64 := ~~~a

@[simp] abbrev lt (a b : Int64) : Bool := decide (a < b)
@[simp] abbrev le (a b : Int64) : Bool := decide (a ≤ b)
@[simp] abbrev gt (a b : Int64) : Bool := decide (a > b)
@[simp] abbrev ge (a b : Int64) : Bool := decide (a ≥ b)

@[simp] abbrev isEven (a : Int64) : Bool := a &&& 1 == 0
@[simp] abbrev isOdd (a : Int64) : Bool := a &&& 1 != 0
@[simp] abbrev isNegative (a : Int64) : Bool := decide (a < 0)
def sign (a : Int64) : Int64 := if a < 0 then -1 else if a == 0 then 0 else 1

@[simp] theorem tdiv_zero (a : Int64) : tdiv a 0 = .error .divisionByZero := rfl
@[simp] theorem rem_zero (a : Int64) : rem a 0 = .error .divisionByZero := rfl
@[simp] theorem emod_zero (a : Int64) : emod a 0 = .error .divisionByZero := rfl

theorem tdiv_of_ne_zero {a b : Int64} (h : b ≠ 0) : tdiv a b = .ok (Int64.ofInt (Int.tdiv a.toInt b.toInt)) := by
  simp [tdiv, h]

theorem rem_of_ne_zero {a b : Int64} (h : b ≠ 0) : rem a b = .ok (Int64.ofInt (Int.tmod a.toInt b.toInt)) := by
  simp [rem, h]

theorem emod_of_ne_zero {a b : Int64} (h : b ≠ 0) : emod a b = .ok (Int64.ofInt (Int.emod a.toInt b.toInt)) := by
  simp [emod, h]

theorem shl_of_lt {a b : Int64} (nonneg : ¬ b < 0) (h : ¬ b ≥ 64) : shl a b = .ok (a <<< b) := by
  simp only [shl, nonneg, h, ↓reduceIte]

theorem abs_minValue : abs Int64.minValue = Int64.minValue := by decide
theorem tdiv_minValue_neg_one : tdiv Int64.minValue (-1) = .ok Int64.minValue :=
  congrArg Except.ok (by decide)
theorem rem_minValue_neg_one : rem Int64.minValue (-1) = .ok 0 := congrArg Except.ok (by decide)

/-! ## `BigInt` -/

@[simp] abbrev bigAdd (a b : Int) : Int := a + b
@[simp] abbrev bigSub (a b : Int) : Int := a - b
@[simp] abbrev bigMul (a b : Int) : Int := a * b
@[simp] abbrev bigNeg (a : Int) : Int := -a

def bigAbs (a : Int) : Int := if a < 0 then -a else a

def bigTdiv (a b : Int) : M Int := if b == 0 then .error .divisionByZero else .ok (Int.tdiv a b)
def bigRem (a b : Int) : M Int := if b == 0 then .error .divisionByZero else .ok (Int.tmod a b)
def bigEmod (a b : Int) : M Int := if b == 0 then .error .divisionByZero else .ok (Int.emod a b)

/-- `<<`. The distance is an `int`. -/
def bigShl (a : Int) (b : Int64) : M Int :=
  if b < 0 then .error .argumentError else .ok (a <<< b.toInt.toNat)

/-- `>>`, which rounds down. -/
def bigShr (a : Int) (b : Int64) : M Int :=
  if b < 0 then .error .argumentError else .ok (a >>> b.toInt.toNat)

/-- `&` of the two's complement with infinitely many bits. The bits of `negSucc n` are the inverse of those of `n`. -/
def bigBand : Int → Int → Int
  | .ofNat a, .ofNat b => .ofNat (a &&& b)
  | .ofNat a, .negSucc b => .ofNat (a ^^^ (a &&& b))
  | .negSucc a, .ofNat b => .ofNat (b ^^^ (b &&& a))
  | .negSucc a, .negSucc b => .negSucc (a ||| b)

def bigBxor : Int → Int → Int
  | .ofNat a, .ofNat b => .ofNat (a ^^^ b)
  | .ofNat a, .negSucc b => .negSucc (a ^^^ b)
  | .negSucc a, .ofNat b => .negSucc (a ^^^ b)
  | .negSucc a, .negSucc b => .ofNat (a ^^^ b)

@[simp] abbrev bigBnot (a : Int) : Int := ~~~a

def bigBor (a b : Int) : Int := ~~~(bigBand (~~~a) (~~~b))

@[simp] abbrev bigLt (a b : Int) : Bool := decide (a < b)
@[simp] abbrev bigLe (a b : Int) : Bool := decide (a ≤ b)
@[simp] abbrev bigGt (a b : Int) : Bool := decide (a > b)
@[simp] abbrev bigGe (a b : Int) : Bool := decide (a ≥ b)

@[simp] abbrev bigIsEven (a : Int) : Bool := a % 2 == 0
@[simp] abbrev bigIsOdd (a : Int) : Bool := a % 2 != 0
@[simp] abbrev bigIsNegative (a : Int) : Bool := decide (a < 0)
def bigSign (a : Int) : Int64 := if a < 0 then -1 else if a == 0 then 0 else 1

@[simp] theorem bigTdiv_zero (a : Int) : bigTdiv a 0 = .error .divisionByZero := rfl
@[simp] theorem bigRem_zero (a : Int) : bigRem a 0 = .error .divisionByZero := rfl
@[simp] theorem bigEmod_zero (a : Int) : bigEmod a 0 = .error .divisionByZero := rfl

theorem bigTdiv_of_ne_zero {a b : Int} (h : b ≠ 0) : bigTdiv a b = .ok (Int.tdiv a b) := by simp [bigTdiv, h]
theorem bigRem_of_ne_zero {a b : Int} (h : b ≠ 0) : bigRem a b = .ok (Int.tmod a b) := by simp [bigRem, h]
theorem bigEmod_of_ne_zero {a b : Int} (h : b ≠ 0) : bigEmod a b = .ok (Int.emod a b) := by simp [bigEmod, h]

/-! ## `String`

A Dart string is a sequence of UTF-16 code units. The model has the strings without unpaired surrogates. -/

@[simp] abbrev concat (a b : String) : String := a ++ b

/-- The number of code units of a character, which is 2 outside of the basic multilingual plane. -/
def utf16Width (c : Char) : Nat := if c.toNat < 65536 then 1 else 2

/-- `length` -/
def utf16Length (s : String) : Int64 := Int64.ofNat (s.toList.foldl (fun n c => n + utf16Width c) 0)

@[simp] abbrev isEmpty (s : String) : Bool := s == ""

/-! ## `List` -/

def listLength (xs : List α) : Int64 := Int64.ofNat xs.length

/-- `[]` -/
def listGet (xs : List α) (i : Int64) : M α :=
  if i < 0 then .error .indexOutOfRange
  else match xs[i.toInt.toNat]? with
       | some x => .ok x
       | none => .error .indexOutOfRange

@[simp] abbrev listIsEmpty (xs : List α) : Bool := xs.isEmpty
@[simp] abbrev listConcat (xs ys : List α) : List α := xs ++ ys

theorem listGet_of_lt {xs : List α} {i : Int64} (nonneg : ¬ i < 0) (h : i.toInt.toNat < xs.length) :
    listGet xs i = .ok xs[i.toInt.toNat] := by
  rw [listGet, ite_eq_right nonneg, List.getElem?_eq_getElem h]

/-! ## `null` -/

/-- `!` -/
def nullBang : Option α → M α
  | some x => .ok x
  | none => .error .nullCheck

/-- `??` whose right side neither throws nor is `null`. -/
@[simp] abbrev ifNull (x : Option α) (otherwise : α) : α := x.getD otherwise

@[simp] theorem nullBang_some (x : α) : nullBang (some x) = .ok x := rfl
@[simp] theorem nullBang_none : nullBang (none : Option α) = .error .nullCheck := rfl

end LeanDartLib.Dart
