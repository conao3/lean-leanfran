namespace Ts

inductive Exc where
  | error (name : String) (message : String)
  | undefinedValue
  | zeroDivision
  | unsafeInteger
  | negativeNat
  deriving Repr, DecidableEq

abbrev M := Except Exc

/-- A run ends with a value of `p` or with an error that JavaScript throws. -/
def Holds (m : M α) (p : α → Prop) : Prop :=
  match m with
  | .ok a => p a
  | .error (.error _ _) => True
  | .error _ => False

/-- The integers that a `number` holds exactly with both neighbours. -/
def Safe (n : Int) : Prop := -9007199254740991 ≤ n ∧ n ≤ 9007199254740991

instance (n : Int) : Decidable (Safe n) := inferInstanceAs (Decidable (_ ∧ _))

def checked (p : α → Prop) [DecidablePred p] (a : α) : M α :=
  if p a then pure a else throw .unsafeInteger

/-- The result of an operation of `number`. -/
def safe (n : Int) : M Int := checked Safe n

/-- An integer as the `Nat` that a function or a field takes. -/
def toNat (n : Int) : M Nat := if n < 0 then throw .negativeNat else pure n.toNat

def index (xs : List α) (i : Int) : Option α :=
  if i < 0 then none else xs[i.toNat]?

def get (xs : List α) (i : Int) : M α :=
  match index xs i with
  | some v => pure v
  | none => throw .undefinedValue

def unwrap (o : Option α) : M α :=
  match o with
  | some v => pure v
  | none => throw .undefinedValue

def floorDiv (a b : Int) : M Int := if b = 0 then throw .zeroDivision else pure (Int.fdiv a b)

def truncDiv (a b : Int) : M Int := if b = 0 then throw .zeroDivision else pure (Int.tdiv a b)

def rem (a b : Int) : M Int := if b = 0 then throw .zeroDivision else pure (Int.tmod a b)

def bigDiv (a b : Int) : M Int :=
  if b = 0 then throw (.error "RangeError" "Division by zero") else pure (Int.tdiv a b)

def bigRem (a b : Int) : M Int :=
  if b = 0 then throw (.error "RangeError" "Division by zero") else pure (Int.tmod a b)

def range (a b : Int) : List Int := (List.range (b - a).toNat).map fun (k : Nat) => a + (k : Int)

def abs (a : Int) : Int := if a < 0 then -a else a

def length (xs : List α) : Int := xs.length

/-- `includes` of the values of an enum. -/
def mem [DecidableEq α] (xs : List α) (a : α) : Bool := xs.any fun x => decide (x = a)

def strLength (s : String) : Int :=
  (s.toList.map fun c => if c.toNat ≥ 0x10000 then (2 : Int) else 1).sum

def utf16 (s : String) : List Nat :=
  s.toList.flatMap fun c =>
    let n := c.toNat
    if n < 0x10000 then [n] else [0xD800 + (n - 0x10000) / 0x400, 0xDC00 + (n - 0x10000) % 0x400]

def strLt (s t : String) : Bool := decide (utf16 s < utf16 t)

def strLe (s t : String) : Bool := !strLt t s

def strGt (s t : String) : Bool := strLt t s

def strGe (s t : String) : Bool := !strLt s t

def startsWith (s t : String) : Bool := t.toList.isPrefixOf s.toList

def endsWith (s t : String) : Bool := t.toList.isSuffixOf s.toList

def includes (s t : String) : Bool :=
  (List.range (s.length + 1)).any fun i => t.toList.isPrefixOf (s.toList.drop i)

theorem utf16_of_lt {s : String} (h : ∀ c ∈ s.toList, c.toNat < 0x10000) : utf16 s = s.toList.map Char.toNat := by
  have (cs : List Char) : (∀ c ∈ cs, c.toNat < 0x10000) →
      (cs.flatMap fun c =>
        let n := c.toNat
        if n < 0x10000 then [n] else [0xD800 + (n - 0x10000) / 0x400, 0xDC00 + (n - 0x10000) % 0x400]) =
        cs.map Char.toNat := by
    induction cs with
    | nil => simp
    | cons c cs ih =>
      intro h
      simp only [List.flatMap_cons, List.map_cons, ite_eq_left (h c (by simp))]
      rw [ih fun c hc => h c (by simp [hc])]
      rfl
  exact this s.toList h

theorem length_le_strLength (s : String) : (s.length : Int) ≤ strLength s := by
  have (cs : List Char) :
      (cs.length : Int) ≤ (cs.map fun c => if c.toNat ≥ 0x10000 then (2 : Int) else 1).sum := by
    induction cs with
    | nil => simp
    | cons c cs ih => simp only [List.length_cons, List.map_cons, List.sum_cons]; split <;> omega
  exact this s.toList

theorem strLength_le (s : String) : strLength s ≤ 2 * (s.length : Int) := by
  have (cs : List Char) :
      (cs.map fun c => if c.toNat ≥ 0x10000 then (2 : Int) else 1).sum ≤ 2 * (cs.length : Int) := by
    induction cs with
    | nil => simp
    | cons c cs ih => simp only [List.length_cons, List.map_cons, List.sum_cons]; split <;> omega
  exact this s.toList

def strInt (n : Int) : String := toString n

def strBool (b : Bool) : String := if b then "true" else "false"

@[simp] theorem holds_ok (a : α) (p : α → Prop) : Holds (.ok a) p ↔ p a := Iff.rfl

@[simp] theorem holds_pure (a : α) (p : α → Prop) : Holds (pure a) p ↔ p a := Iff.rfl

@[simp] theorem holds_error (name message : String) (p : α → Prop) :
    Holds (.error (.error name message)) p ↔ True := Iff.rfl

theorem holds_iff (m : M α) (p : α → Prop) :
    Holds m p ↔ (∀ a, m = .ok a → p a) ∧ ∀ e, m = .error e → ∃ name message, e = .error name message := by
  cases m with
  | ok a => simp [Holds]
  | error e => cases e <;> simp [Holds]

@[simp] theorem mem_eq [DecidableEq α] (xs : List α) (a : α) : mem xs a = decide (a ∈ xs) := by
  induction xs with
  | nil => rfl
  | cons x xs ih =>
    rw [mem] at ih
    simp [mem, ih, eq_comm (a := a)]

theorem safe_iff (n : Int) : Safe n ↔ -9007199254740991 ≤ n ∧ n ≤ 9007199254740991 := Iff.rfl

theorem checked_ok {p : α → Prop} [DecidablePred p] {a : α} (h : p a) : checked p a = .ok a := by
  simp [checked, h]; rfl

theorem safe_ok {n : Int} (h : Safe n) : safe n = .ok n := checked_ok h

theorem safe_eq_ok (n m : Int) : safe n = .ok m ↔ Safe n ∧ n = m := by
  unfold safe checked
  split
  · rename_i h; simp [h, pure, Except.pure]
  · rename_i h; simp [h, throw, throwThe, MonadExceptOf.throw]

theorem toNat_ok {n : Int} (h : 0 ≤ n) : toNat n = .ok n.toNat := by
  simp [toNat, Int.not_lt.mpr h]; rfl

@[simp] theorem length_eq (xs : List α) : length xs = (xs.length : Int) := rfl

@[simp] theorem range_mem (a b i : Int) : i ∈ range a b ↔ a ≤ i ∧ i < b := by
  simp only [range, List.mem_map, List.mem_range]
  constructor
  · rintro ⟨k, hk, rfl⟩; omega
  · intro h; exact ⟨(i - a).toNat, by omega, by omega⟩

theorem range_succ (a b : Int) (h : a ≤ b) : range a (b + 1) = range a b ++ [b] := by
  simp only [range]
  have h1 : (b + 1 - a).toNat = (b - a).toNat + 1 := by omega
  rw [h1, List.range_succ, List.map_append]
  simp only [List.map_cons, List.map_nil, List.append_cancel_left_eq, List.cons.injEq, and_true]
  omega

@[simp] theorem index_nil (i : Int) : index ([] : List α) i = none := by
  unfold index; split <;> simp

theorem abs_nonneg (a : Int) : 0 ≤ abs a := by
  unfold abs; split <;> omega

end Ts
