/-! The pure fragment of Kotlin/JVM on which the translation of host functions is based. -/

namespace Kotlin

inductive Exc where
  | divisionByZero
  | indexOutOfBounds
  | nullPointer
  | noWhenBranch
  /-- A string with an unpaired surrogate, or longer than the JVM allows. -/
  | invalidString
  | empty
  | thrown
  /-- The fuel of a loop or of a recursive function ran out. -/
  | exhausted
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

@[simp] theorem ok_bind (x : α) (f : α → M β) : ((.ok x : M α) >>= f) = f x := rfl

@[simp] theorem error_bind (e : Exc) (f : α → M β) : ((.error e : M α) >>= f) = .error e := rfl

/-! ## Loops -/

/-- A step returns the next state, or the result of the loop. An exhausted loop cannot witness a refinement. -/
def loop (step : σ → M (Sum σ α)) : Nat → σ → M α
  | 0, _ => .error .exhausted
  | n + 1, state =>
    match step state with
    | .error e => .error e
    | .ok (.inl next) => loop step n next
    | .ok (.inr result) => .ok result

@[simp] theorem loop_zero (step : σ → M (Sum σ α)) (s : σ) : loop step 0 s = .error .exhausted := rfl

theorem loop_succ (step : σ → M (Sum σ α)) (n : Nat) (s : σ) :
    loop step (n + 1) s = match step s with
      | .error e => .error e
      | .ok (.inl next) => loop step n next
      | .ok (.inr result) => .ok result := rfl

/-- The result of a loop has the property that each of its steps keeps. -/
theorem loop_invariant (step : σ → M (Sum σ α)) (inv : σ → Prop) (post : α → Prop)
    (next : ∀ s s', inv s → step s = .ok (.inl s') → inv s')
    (stop : ∀ s r, inv s → step s = .ok (.inr r) → post r) :
    ∀ n s r, inv s → loop step n s = .ok r → post r
  | 0, _, _, _, h => by simp at h
  | n + 1, s, r, hs, h => by
    rw [loop_succ] at h
    split at h
    · simp at h
    · rename_i s' hstep; exact loop_invariant step inv post next stop n s' r (next s s' hs hstep) h
    · rename_i r' hstep; cases h; exact stop s _ hs hstep

/-- `for` over a list. `done` makes the result of a loop that ends without `break` or `return`. -/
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

/-- The ranges and progressions of all integer types. `last` is an element unless the progression is empty. -/
structure Progression where
  first : Int
  last : Int
  step : Int
  deriving DecidableEq, Repr

namespace Progression

/-- `fromClosedRange`, which moves the end to the last element. -/
def close (first last step : Int) : Progression :=
  { first, step
    last :=
      if step > 0 then if first < last then last - (last - first) % step else last
      else if last < first then last + (first - last) % (-step) else last }

def rangeTo (first last : Int) : Progression := ⟨first, last, 1⟩

/-- `until`. The end of an unsigned or a signed type has no predecessor when it is the smallest value. -/
def rangeUntil (none : Progression) (min first last : Int) : Progression :=
  if last ≤ min then none else ⟨first, last - 1, 1⟩

def downTo (first last : Int) : Progression := ⟨first, last, -1⟩

def withStep (p : Progression) (step : Int) : M Progression :=
  if step ≤ 0 then .error .thrown else .ok (close p.first p.last (if p.step > 0 then step else -step))

def reversed (p : Progression) : Progression := close p.last p.first (-p.step)

def isEmpty (p : Progression) : Bool :=
  if p.step > 0 then decide (p.last < p.first) else decide (p.first < p.last)

/-- `contains` of a range. -/
def contains (p : Progression) (x : Int) : Bool := decide (p.first ≤ x) && decide (x ≤ p.last)

/-- The iteration ends after this many elements. It never steps past `last`, also at the largest value of the type. -/
def count (p : Progression) : Nat := if p.isEmpty then 0 else ((p.last - p.first) / p.step).toNat + 1

end Progression

/-- `for` over the `n` elements from `x`. -/
def forSteps (ofInt : Int → α) (step : Int) (body : α → σ → M (Sum σ β)) (done : σ → β) : Nat → Int → σ → M β
  | 0, _, state => .ok (done state)
  | n + 1, x, state =>
    match body (ofInt x) state with
    | .error e => .error e
    | .ok (.inl next) => forSteps ofInt step body done n (x + step) next
    | .ok (.inr result) => .ok result

/-- `for` over a progression, which needs no fuel. -/
def forProgression (ofInt : Int → α) (body : α → σ → M (Sum σ β)) (done : σ → β) (p : Progression) (state : σ) : M β :=
  forSteps ofInt p.step body done p.count p.first state

@[simp] theorem forSteps_zero (ofInt : Int → α) (step : Int) (body : α → σ → M (Sum σ β)) (done : σ → β) (x : Int)
    (s : σ) : forSteps ofInt step body done 0 x s = .ok (done s) := rfl

theorem forSteps_succ (ofInt : Int → α) (step : Int) (body : α → σ → M (Sum σ β)) (done : σ → β) (n : Nat) (x : Int)
    (s : σ) :
    forSteps ofInt step body done (n + 1) x s = match body (ofInt x) s with
      | .error e => .error e
      | .ok (.inl next) => forSteps ofInt step body done n (x + step) next
      | .ok (.inr result) => .ok result := rfl

theorem forProgression_empty (ofInt : Int → α) (body : α → σ → M (Sum σ β)) (done : σ → β) (p : Progression) (s : σ)
    (h : p.isEmpty = true) : forProgression ofInt body done p s = .ok (done s) := by
  simp [forProgression, Progression.count, h]

/-! ## Integers

The arithmetic of Lean's fixed-width integers wraps, and the quotient of the smallest value by -1 is that value, as on
the JVM. Shift distances use the low 5 or 6 bits. -/

def compare [LT α] [DecidableLT α] [DecidableEq α] (x y : α) : Int32 :=
  if x < y then -1 else if x = y then 0 else 1

namespace I32

def div (x y : Int32) : M Int32 := if y = 0 then .error .divisionByZero else .ok (x / y)
def rem (x y : Int32) : M Int32 := if y = 0 then .error .divisionByZero else .ok (x % y)
def floorDiv (x y : Int32) : M Int32 :=
  if y = 0 then .error .divisionByZero else .ok (.ofInt (x.toInt.fdiv y.toInt))
def mod (x y : Int32) : M Int32 := if y = 0 then .error .divisionByZero else .ok (.ofInt (x.toInt.fmod y.toInt))
def shl (x : Int32) (y : Int32) : Int32 := x <<< (y &&& 31)
def shr (x : Int32) (y : Int32) : Int32 := x >>> (y &&& 31)
def ushr (x : Int32) (y : Int32) : Int32 := (x.toUInt32 >>> (y.toUInt32 &&& 31)).toInt32

@[simp] theorem div_zero (x : Int32) : div x 0 = .error .divisionByZero := rfl
@[simp] theorem rem_zero (x : Int32) : rem x 0 = .error .divisionByZero := rfl
theorem div_of_ne_zero {x y : Int32} (h : y ≠ 0) : div x y = .ok (x / y) := ite_eq_right h
theorem rem_of_ne_zero {x y : Int32} (h : y ≠ 0) : rem x y = .ok (x % y) := ite_eq_right h
theorem div_min_neg_one : div Int32.minValue (-1) = .ok Int32.minValue := congrArg Except.ok (by decide)
theorem rem_min_neg_one : rem Int32.minValue (-1) = .ok 0 := congrArg Except.ok (by decide)

end I32

namespace I64

def div (x y : Int64) : M Int64 := if y = 0 then .error .divisionByZero else .ok (x / y)
def rem (x y : Int64) : M Int64 := if y = 0 then .error .divisionByZero else .ok (x % y)
def floorDiv (x y : Int64) : M Int64 :=
  if y = 0 then .error .divisionByZero else .ok (.ofInt (x.toInt.fdiv y.toInt))
def mod (x y : Int64) : M Int64 := if y = 0 then .error .divisionByZero else .ok (.ofInt (x.toInt.fmod y.toInt))
def shl (x : Int64) (y : Int32) : Int64 := x <<< (y.toInt64 &&& 63)
def shr (x : Int64) (y : Int32) : Int64 := x >>> (y.toInt64 &&& 63)
def ushr (x : Int64) (y : Int32) : Int64 := (x.toUInt64 >>> (y.toInt64.toUInt64 &&& 63)).toInt64

@[simp] theorem div_zero (x : Int64) : div x 0 = .error .divisionByZero := rfl
@[simp] theorem rem_zero (x : Int64) : rem x 0 = .error .divisionByZero := rfl
theorem div_of_ne_zero {x y : Int64} (h : y ≠ 0) : div x y = .ok (x / y) := ite_eq_right h
theorem rem_of_ne_zero {x y : Int64} (h : y ≠ 0) : rem x y = .ok (x % y) := ite_eq_right h
theorem div_min_neg_one : div Int64.minValue (-1) = .ok Int64.minValue := congrArg Except.ok (by decide)
theorem rem_min_neg_one : rem Int64.minValue (-1) = .ok 0 := congrArg Except.ok (by decide)

end I64

namespace U32

def div (x y : UInt32) : M UInt32 := if y = 0 then .error .divisionByZero else .ok (x / y)
def rem (x y : UInt32) : M UInt32 := if y = 0 then .error .divisionByZero else .ok (x % y)
def shl (x : UInt32) (y : Int32) : UInt32 := x <<< (y.toUInt32 &&& 31)
def shr (x : UInt32) (y : Int32) : UInt32 := x >>> (y.toUInt32 &&& 31)
def ofInt (x : Int) : UInt32 := .ofNat x.toNat

@[simp] theorem div_zero (x : UInt32) : div x 0 = .error .divisionByZero := rfl
@[simp] theorem rem_zero (x : UInt32) : rem x 0 = .error .divisionByZero := rfl
theorem div_of_ne_zero {x y : UInt32} (h : y ≠ 0) : div x y = .ok (x / y) := ite_eq_right h
theorem rem_of_ne_zero {x y : UInt32} (h : y ≠ 0) : rem x y = .ok (x % y) := ite_eq_right h

end U32

namespace U64

def div (x y : UInt64) : M UInt64 := if y = 0 then .error .divisionByZero else .ok (x / y)
def rem (x y : UInt64) : M UInt64 := if y = 0 then .error .divisionByZero else .ok (x % y)
def shl (x : UInt64) (y : Int32) : UInt64 := x <<< (y.toInt64.toUInt64 &&& 63)
def shr (x : UInt64) (y : Int32) : UInt64 := x >>> (y.toInt64.toUInt64 &&& 63)
def ofInt (x : Int) : UInt64 := .ofNat x.toNat

@[simp] theorem div_zero (x : UInt64) : div x 0 = .error .divisionByZero := rfl
@[simp] theorem rem_zero (x : UInt64) : rem x 0 = .error .divisionByZero := rfl
theorem div_of_ne_zero {x y : UInt64} (h : y ≠ 0) : div x y = .ok (x / y) := ite_eq_right h
theorem rem_of_ne_zero {x y : UInt64} (h : y ≠ 0) : rem x y = .ok (x % y) := ite_eq_right h

end U64

/-- `BigInteger.divide`, which truncates. -/
def bigDiv (x y : Int) : M Int := if y = 0 then .error .divisionByZero else .ok (x.tdiv y)

/-- `BigInteger.remainder`. -/
def bigRem (x y : Int) : M Int := if y = 0 then .error .divisionByZero else .ok (x.tmod y)

def abs [Neg α] [OfNat α 0] [LT α] [DecidableLT α] (x : α) : α := if x < 0 then -x else x

def maxOf [LT α] [DecidableLT α] (x y : α) : α := if x < y then y else x

def minOf [LT α] [DecidableLT α] (x y : α) : α := if y < x then y else x

def coerceIn [LT α] [DecidableLT α] (x low high : α) : M α :=
  if high < low then .error .thrown else .ok (if x < low then low else if high < x then high else x)

/-! ## Null and exceptions -/

/-- `!!`, and the value of a smart cast. -/
def notNull : Option α → M α
  | some x => .ok x
  | none => .error .nullPointer

@[simp] theorem notNull_some (x : α) : notNull (some x) = .ok x := rfl
@[simp] theorem notNull_none : notNull (none : Option α) = .error .nullPointer := rfl

/-- `require` and `check`. -/
def require (condition : Bool) : M Unit := if condition then .ok () else .error .thrown

@[simp] theorem require_true : require true = .ok () := rfl
@[simp] theorem require_false : require false = .error .thrown := rfl

/-- `requireNotNull` and `checkNotNull`. -/
def requireNotNull : Option α → M α
  | some x => .ok x
  | none => .error .thrown

/-! ## Lists -/

def get (xs : List α) (i : Int32) : M α :=
  if i < 0 then .error .indexOutOfBounds
  else match xs[i.toInt.toNat]? with
       | some x => .ok x
       | none => .error .indexOutOfBounds

def getOrNull (xs : List α) (i : Int32) : Option α := if i < 0 then none else xs[i.toInt.toNat]?

def first : List α → M α
  | x :: _ => .ok x
  | [] => .error .empty

def last (xs : List α) : M α :=
  match xs.getLast? with
  | some x => .ok x
  | none => .error .empty

theorem get_of_lt {xs : List α} {i : Int32} (nonneg : ¬ i < 0) (h : i.toInt.toNat < xs.length) :
    get xs i = .ok xs[i.toInt.toNat] := by
  rw [get, ite_eq_right nonneg, List.getElem?_eq_getElem h]

/-! ## Strings

A Kotlin string is a sequence of UTF-16 code units. -/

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

def substring (s : String) (first last : Int32) : M String :=
  if first < 0 || first > last || last.toInt.toNat > units s then .error .indexOutOfBounds
  -- An empty string has no surrogate, also between the two of a pair.
  else if first = last then .ok ""
  else do
    let beginPos ← offset s.toList first.toInt.toNat
    let endPos ← offset s.toList last.toInt.toNat
    return String.ofList ((s.toList.take endPos).drop beginPos)

def concat (a b : String) : M String :=
  if units a + units b > 2147483647 then .error .invalidString else .ok (a ++ b)

theorem concat_of_le {a b : String} (h : units a + units b ≤ 2147483647) : concat a b = .ok (a ++ b) :=
  ite_eq_right (Nat.not_lt.mpr h)

/-- The text of a value that may be null in a string template. -/
def text [ToString α] : Option α → String
  | some x => toString x
  | none => "null"

end Kotlin
