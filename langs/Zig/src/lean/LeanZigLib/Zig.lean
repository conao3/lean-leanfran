/-!
The operations of Zig 0.17 on fixed-width integers and `Bool`, as the translation of a function uses them.
A checked operation computes in ℤ. An illegal behavior that Debug and ReleaseSafe detect is a `Trap`.
-/

namespace LeanZigLib

inductive Trap where
  | panic (msg : String)
  | overflow
  | divisionByZero
  | shiftOverflow
  | fuelExhausted
  deriving BEq, Repr, DecidableEq

abbrev M (α : Type) := Except Trap α

/-- The postcondition `p` holds for the result, and the computation does not trap. -/
def Ensures (computation : M α) (p : α → Bool) : Prop :=
  match computation with
  | .ok x => p x = true
  | .error _ => False

/-! ## Control -/

def panic (msg : String) : M α := .error (.panic msg)

def orElse (value : Option α) (fallback : Unit → M α) : M α :=
  match value with
  | some x => .ok x
  | none => fallback ()

def unwrap (value : Option α) : M α :=
  orElse value (fun _ => panic "attempt to use null value")

def unreachableTrap : M α := .error (.panic "unreachable")

/-- Runs `step` until it is `done`, at most `fuel` times. -/
def loop (fuel : Nat) (init : σ) (step : σ → M (ForInStep σ)) : M σ :=
  match fuel with
  | 0 => .error .fuelExhausted
  | n + 1 =>
    match step init with
    | .ok (.yield next) => loop n next step
    | .ok (.done result) => .ok result
    | .error trap => .error trap

/-- The fuel of a translated `while`: more than the values of any one counter. -/
def loopFuel : Nat := 2 ^ 64

/-! ## Integers -/

/-- The integers `u8` to `u64` and `i8` to `i64`, as the Lean type of the same width. -/
class Fixed (α : Type) where
  width : Nat
  minValue : Int
  maxValue : Int
  toInt : α → Int
  ofInt : Int → α

instance : Fixed UInt8 := ⟨8, 0, 2 ^ 8 - 1, fun x => x.toNat, UInt8.ofInt⟩
instance : Fixed UInt16 := ⟨16, 0, 2 ^ 16 - 1, fun x => x.toNat, UInt16.ofInt⟩
instance : Fixed UInt32 := ⟨32, 0, 2 ^ 32 - 1, fun x => x.toNat, UInt32.ofInt⟩
instance : Fixed UInt64 := ⟨64, 0, 2 ^ 64 - 1, fun x => x.toNat, UInt64.ofInt⟩
instance : Fixed Int8 := ⟨8, -2 ^ 7, 2 ^ 7 - 1, Int8.toInt, Int8.ofInt⟩
instance : Fixed Int16 := ⟨16, -2 ^ 15, 2 ^ 15 - 1, Int16.toInt, Int16.ofInt⟩
instance : Fixed Int32 := ⟨32, -2 ^ 31, 2 ^ 31 - 1, Int32.toInt, Int32.ofInt⟩
instance : Fixed Int64 := ⟨64, -2 ^ 63, 2 ^ 63 - 1, Int64.toInt, Int64.ofInt⟩

section
variable {α : Type} [f : Fixed α]

/-- `n` as a value of the type, which traps outside its range. -/
def checked (n : Int) : M α :=
  if f.minValue ≤ n ∧ n ≤ f.maxValue then .ok (f.ofInt n) else .error .overflow

/-- `n` as the closest value of the type. -/
def saturate (n : Int) : α := f.ofInt (max f.minValue (min f.maxValue n))

/-- `x + y` -/
def add (x y : α) : M α := checked (f.toInt x + f.toInt y)
/-- `x - y` -/
def sub (x y : α) : M α := checked (f.toInt x - f.toInt y)
/-- `x * y` -/
def mul (x y : α) : M α := checked (f.toInt x * f.toInt y)
/-- `-x` -/
def neg (x : α) : M α := checked (-f.toInt x)

/-- `x +% y` -/
def wrapAdd [Add α] (x y : α) : α := x + y
/-- `x -% y` -/
def wrapSub [Sub α] (x y : α) : α := x - y
/-- `x *% y` -/
def wrapMul [Mul α] (x y : α) : α := x * y
/-- `-%x` -/
def wrapNeg [Neg α] (x : α) : α := -x

/-- `x +| y` -/
def satAdd (x y : α) : α := saturate (f.toInt x + f.toInt y)
/-- `x -| y` -/
def satSub (x y : α) : α := saturate (f.toInt x - f.toInt y)
/-- `x *| y` -/
def satMul (x y : α) : α := saturate (f.toInt x * f.toInt y)

/-- A division by `op`, which traps for the divisor 0 and for the lowest value over -1. -/
def divide (op : Int → Int → Int) (x y : α) : M α :=
  if f.toInt y = 0 then .error .divisionByZero
  else if f.toInt x = f.minValue ∧ f.toInt y = -1 then .error .overflow
  else .ok (f.ofInt (op (f.toInt x) (f.toInt y)))

/-- `x / y` of unsigned integers. -/
def uDiv [Div α] (x y : α) : M α := if f.toInt y = 0 then .error .divisionByZero else .ok (x / y)
/-- `x % y` of unsigned integers. -/
def uMod [Mod α] (x y : α) : M α := if f.toInt y = 0 then .error .divisionByZero else .ok (x % y)
/-- `@divTrunc(x, y)` -/
def divTrunc (x y : α) : M α := divide Int.tdiv x y
/-- `@rem(x, y)`, with the sign of `x`. -/
def rem (x y : α) : M α := divide Int.tmod x y
/-- `@divFloor(x, y)` -/
def divFloor (x y : α) : M α := divide Int.fdiv x y
/-- `@mod(x, y)`, with the sign of `y`: Zig 0.17.1 computes it for a negative divisor too. -/
def mod (x y : α) : M α := divide Int.fmod x y

/-- `x & y` -/
def bitAnd [AndOp α] (x y : α) : α := x &&& y
/-- `x | y` -/
def bitOr [OrOp α] (x y : α) : α := x ||| y
/-- `x ^ y` -/
def bitXor [XorOp α] (x y : α) : α := x ^^^ y
/-- `~x` -/
def bitNot [Complement α] (x : α) : α := ~~~x

/-- `x << k` without the bits above the width, which traps unless `0 ≤ k < width`. -/
def shl [ShiftLeft α] {β : Type} [g : Fixed β] (x : α) (k : β) : M α :=
  if 0 ≤ g.toInt k ∧ g.toInt k < f.width then .ok (x <<< f.ofInt (g.toInt k)) else .error .shiftOverflow
/-- `x >> k`, arithmetic for signed integers, which traps unless `0 ≤ k < width`. -/
def shr [ShiftRight α] {β : Type} [g : Fixed β] (x : α) (k : β) : M α :=
  if 0 ≤ g.toInt k ∧ g.toInt k < f.width then .ok (x >>> f.ofInt (g.toInt k)) else .error .shiftOverflow

/-- `@min(x, y)` -/
def min (x y : α) : α := if f.toInt x ≤ f.toInt y then x else y
/-- `@max(x, y)` -/
def max (x y : α) : α := if f.toInt x ≤ f.toInt y then y else x

/-- `@as(β, @intCast(x))` -/
def intCast (β : Type) [Fixed β] (x : α) : M β := checked (f.toInt x)
/-- `@as(β, @truncate(x))` -/
def truncate (β : Type) [g : Fixed β] (x : α) : β := g.ofInt (f.toInt x)
end

/-! ## Lemmas -/

/-- The operations of Lean on the type agree with those on ℤ. -/
class LawfulFixed (α : Type) [f : Fixed α] [Add α] [Sub α] [Mul α] [Neg α] : Prop where
  ofInt_toInt (x : α) : f.ofInt (f.toInt x) = x
  ofInt_add (x y : α) : f.ofInt (f.toInt x + f.toInt y) = x + y
  ofInt_sub (x y : α) : f.ofInt (f.toInt x - f.toInt y) = x - y
  ofInt_mul (x y : α) : f.ofInt (f.toInt x * f.toInt y) = x * y
  ofInt_neg (x : α) : f.ofInt (-f.toInt x) = -x
  toInt_ofInt (n : Int) (h : f.minValue ≤ n ∧ n ≤ f.maxValue) : f.toInt (f.ofInt n) = n
  toInt_range (x : α) : f.minValue ≤ f.toInt x ∧ f.toInt x ≤ f.maxValue

local macro "lawful_unsigned" T:ident : tactic => `(tactic| (
  have cast (x : $T) : ($(Lean.mkIdent (T.getId ++ `ofInt)) (x.toNat : Int)) = x := by
    apply $(Lean.mkIdent (T.getId ++ `toNat_inj)).mp
    have := x.toNat_lt
    simp only [$(Lean.mkIdent (T.getId ++ `ofInt)):ident, $(Lean.mkIdent (T.getId ++ `toNat_ofNat')):ident]
    omega
  constructor
  · exact cast
  · intro x y
    exact ($(Lean.mkIdent (T.getId ++ `ofInt_add)) _ _).trans (congr (congrArg _ (cast x)) (cast y))
  · intro x y
    show $(Lean.mkIdent (T.getId ++ `ofInt)) ((x.toNat : Int) - y.toNat) = x - y
    apply $(Lean.mkIdent (T.getId ++ `toNat_inj)).mp
    have := x.toNat_lt
    have := y.toNat_lt
    simp only [$(Lean.mkIdent (T.getId ++ `ofInt)):ident, $(Lean.mkIdent (T.getId ++ `toNat_ofNat')):ident,
      $(Lean.mkIdent (T.getId ++ `toNat_sub)):ident]
    omega
  · intro x y
    exact ($(Lean.mkIdent (T.getId ++ `ofInt_mul)) _ _).trans (congr (congrArg _ (cast x)) (cast y))
  · intro x
    show $(Lean.mkIdent (T.getId ++ `ofInt)) (-(x.toNat : Int)) = -x
    apply $(Lean.mkIdent (T.getId ++ `toNat_inj)).mp
    have := x.toNat_lt
    simp only [$(Lean.mkIdent (T.getId ++ `ofInt)):ident, $(Lean.mkIdent (T.getId ++ `toNat_ofNat')):ident,
      $(Lean.mkIdent (T.getId ++ `toNat_neg)):ident, $(Lean.mkIdent (T.getId ++ `size)):ident]
    omega
  · intro n h
    simp only [Fixed.minValue, Fixed.maxValue] at h
    show (($(Lean.mkIdent (T.getId ++ `ofInt)) n).toNat : Int) = n
    simp only [$(Lean.mkIdent (T.getId ++ `ofInt)):ident, $(Lean.mkIdent (T.getId ++ `toNat_ofNat')):ident]
    omega
  · intro x
    have := x.toNat_lt
    simp only [Fixed.minValue, Fixed.maxValue, Fixed.toInt]
    omega))

local macro "lawful_signed" T:ident : tactic => `(tactic| (
  have cast (x : $T) : $(Lean.mkIdent (T.getId ++ `ofInt)) x.toInt = x := $(Lean.mkIdent (T.getId ++ `ofInt_toInt)) x
  constructor
  · exact cast
  · intro x y
    exact ($(Lean.mkIdent (T.getId ++ `ofInt_add)) _ _).trans (congr (congrArg _ (cast x)) (cast y))
  · intro x y
    exact ($(Lean.mkIdent (T.getId ++ `ofInt_sub)) _ _).trans (congr (congrArg _ (cast x)) (cast y))
  · intro x y
    exact ($(Lean.mkIdent (T.getId ++ `ofInt_mul)) _ _).trans (congr (congrArg _ (cast x)) (cast y))
  · intro x
    exact ($(Lean.mkIdent (T.getId ++ `ofInt_neg)) _).trans (congrArg _ (cast x))
  · intro n h
    simp only [Fixed.minValue, Fixed.maxValue] at h
    exact $(Lean.mkIdent (T.getId ++ `toInt_ofInt_of_le)) (by omega) (by omega)
  · intro x
    have := x.le_toInt
    have := x.toInt_lt
    simp only [Fixed.minValue, Fixed.maxValue, Fixed.toInt]
    omega))

instance : LawfulFixed UInt8 := by lawful_unsigned UInt8
instance : LawfulFixed UInt16 := by lawful_unsigned UInt16
instance : LawfulFixed UInt32 := by lawful_unsigned UInt32
instance : LawfulFixed UInt64 := by lawful_unsigned UInt64
instance : LawfulFixed Int8 := by lawful_signed Int8
instance : LawfulFixed Int16 := by lawful_signed Int16
instance : LawfulFixed Int32 := by lawful_signed Int32
instance : LawfulFixed Int64 := by lawful_signed Int64

@[simp] theorem toInt_u8 (x : UInt8) : Fixed.toInt x = x.toNat := rfl
@[simp] theorem toInt_u16 (x : UInt16) : Fixed.toInt x = x.toNat := rfl
@[simp] theorem toInt_u32 (x : UInt32) : Fixed.toInt x = x.toNat := rfl
@[simp] theorem toInt_u64 (x : UInt64) : Fixed.toInt x = x.toNat := rfl
@[simp] theorem toInt_i8 (x : Int8) : Fixed.toInt x = x.toInt := rfl
@[simp] theorem toInt_i16 (x : Int16) : Fixed.toInt x = x.toInt := rfl
@[simp] theorem toInt_i32 (x : Int32) : Fixed.toInt x = x.toInt := rfl
@[simp] theorem toInt_i64 (x : Int64) : Fixed.toInt x = x.toInt := rfl

@[simp] theorem min_u8 : Fixed.minValue UInt8 = 0 := rfl
@[simp] theorem min_u16 : Fixed.minValue UInt16 = 0 := rfl
@[simp] theorem min_u32 : Fixed.minValue UInt32 = 0 := rfl
@[simp] theorem min_u64 : Fixed.minValue UInt64 = 0 := rfl
@[simp] theorem min_i8 : Fixed.minValue Int8 = -128 := rfl
@[simp] theorem min_i16 : Fixed.minValue Int16 = -32768 := rfl
@[simp] theorem min_i32 : Fixed.minValue Int32 = -2147483648 := rfl
@[simp] theorem min_i64 : Fixed.minValue Int64 = -9223372036854775808 := rfl
@[simp] theorem max_u8 : Fixed.maxValue UInt8 = 255 := rfl
@[simp] theorem max_u16 : Fixed.maxValue UInt16 = 65535 := rfl
@[simp] theorem max_u32 : Fixed.maxValue UInt32 = 4294967295 := rfl
@[simp] theorem max_u64 : Fixed.maxValue UInt64 = 18446744073709551615 := rfl
@[simp] theorem max_i8 : Fixed.maxValue Int8 = 127 := rfl
@[simp] theorem max_i16 : Fixed.maxValue Int16 = 32767 := rfl
@[simp] theorem max_i32 : Fixed.maxValue Int32 = 2147483647 := rfl
@[simp] theorem max_i64 : Fixed.maxValue Int64 = 9223372036854775807 := rfl

@[simp, grind =] theorem bind_ok {α β : Type} (a : α) (f : α → M β) : ((Except.ok a : M α) >>= f) = f a := rfl

@[simp, grind =] theorem bind_error {α β : Type} (t : Trap) (f : α → M β) : ((Except.error t : M α) >>= f) = .error t := rfl

@[simp, grind =] theorem pure_ok {α : Type} (a : α) : (pure a : M α) = .ok a := rfl

@[simp, grind =] theorem ensures_ok {α : Type} (a : α) (p : α → Bool) : Ensures (.ok a) p = (p a = true) := rfl

section
variable {α : Type} [f : Fixed α]

theorem checked_ok {n : Int} (h : f.minValue ≤ n ∧ n ≤ f.maxValue) : checked (α := α) n = .ok (f.ofInt n) :=
  ite_eq_left h

theorem intCast_ok {β : Type} [g : Fixed β] {x : α} (h : g.minValue ≤ f.toInt x ∧ f.toInt x ≤ g.maxValue) :
    intCast β x = .ok (g.ofInt (f.toInt x)) :=
  checked_ok h

theorem divide_ok {op : Int → Int → Int} {x y : α} (h0 : f.toInt y ≠ 0)
    (h : ¬(f.toInt x = f.minValue ∧ f.toInt y = -1)) :
    divide op x y = .ok (f.ofInt (op (f.toInt x) (f.toInt y))) := by
  unfold divide; rw [ite_eq_right h0, ite_eq_right h]

theorem divTrunc_ok {x y : α} (h0 : f.toInt y ≠ 0) (h : ¬(f.toInt x = f.minValue ∧ f.toInt y = -1)) :
    divTrunc x y = .ok (f.ofInt ((f.toInt x).tdiv (f.toInt y))) := divide_ok h0 h

theorem rem_ok {x y : α} (h0 : f.toInt y ≠ 0) (h : ¬(f.toInt x = f.minValue ∧ f.toInt y = -1)) :
    rem x y = .ok (f.ofInt ((f.toInt x).tmod (f.toInt y))) := divide_ok h0 h

theorem divFloor_ok {x y : α} (h0 : f.toInt y ≠ 0) (h : ¬(f.toInt x = f.minValue ∧ f.toInt y = -1)) :
    divFloor x y = .ok (f.ofInt ((f.toInt x).fdiv (f.toInt y))) := divide_ok h0 h

theorem mod_ok {x y : α} (h0 : f.toInt y ≠ 0) (h : ¬(f.toInt x = f.minValue ∧ f.toInt y = -1)) :
    mod x y = .ok (f.ofInt ((f.toInt x).fmod (f.toInt y))) := divide_ok h0 h

theorem uDiv_ok [Div α] {x y : α} (h : f.toInt y ≠ 0) : uDiv x y = .ok (x / y) := ite_eq_right h

theorem uMod_ok [Mod α] {x y : α} (h : f.toInt y ≠ 0) : uMod x y = .ok (x % y) := ite_eq_right h

theorem shl_ok [ShiftLeft α] {β : Type} [g : Fixed β] {x : α} {k : β}
    (h : 0 ≤ g.toInt k ∧ g.toInt k < f.width) : shl x k = .ok (x <<< f.ofInt (g.toInt k)) := ite_eq_left h

theorem shr_ok [ShiftRight α] {β : Type} [g : Fixed β] {x : α} {k : β}
    (h : 0 ≤ g.toInt k ∧ g.toInt k < f.width) : shr x k = .ok (x >>> f.ofInt (g.toInt k)) := ite_eq_left h

variable [Add α] [Sub α] [Mul α] [Neg α] [LawfulFixed α]

theorem add_ok {x y : α} (h : f.minValue ≤ f.toInt x + f.toInt y ∧ f.toInt x + f.toInt y ≤ f.maxValue) :
    add x y = .ok (x + y) := by
  unfold add; rw [checked_ok h, LawfulFixed.ofInt_add]

theorem sub_ok {x y : α} (h : f.minValue ≤ f.toInt x - f.toInt y ∧ f.toInt x - f.toInt y ≤ f.maxValue) :
    sub x y = .ok (x - y) := by
  unfold sub; rw [checked_ok h, LawfulFixed.ofInt_sub]

theorem mul_ok {x y : α} (h : f.minValue ≤ f.toInt x * f.toInt y ∧ f.toInt x * f.toInt y ≤ f.maxValue) :
    mul x y = .ok (x * y) := by
  unfold mul; rw [checked_ok h, LawfulFixed.ofInt_mul]

theorem neg_ok {x : α} (h : f.minValue ≤ -f.toInt x ∧ -f.toInt x ≤ f.maxValue) : neg x = .ok (-x) := by
  unfold neg; rw [checked_ok h, LawfulFixed.ofInt_neg]

theorem toInt_add {x y : α} (h : f.minValue ≤ f.toInt x + f.toInt y ∧ f.toInt x + f.toInt y ≤ f.maxValue) :
    f.toInt (x + y) = f.toInt x + f.toInt y := by
  rw [← LawfulFixed.ofInt_add, LawfulFixed.toInt_ofInt _ h]

theorem toInt_sub {x y : α} (h : f.minValue ≤ f.toInt x - f.toInt y ∧ f.toInt x - f.toInt y ≤ f.maxValue) :
    f.toInt (x - y) = f.toInt x - f.toInt y := by
  rw [← LawfulFixed.ofInt_sub, LawfulFixed.toInt_ofInt _ h]

theorem toInt_mul {x y : α} (h : f.minValue ≤ f.toInt x * f.toInt y ∧ f.toInt x * f.toInt y ≤ f.maxValue) :
    f.toInt (x * y) = f.toInt x * f.toInt y := by
  rw [← LawfulFixed.ofInt_mul, LawfulFixed.toInt_ofInt _ h]
end

theorem loop_yield {fuel : Nat} {s next : σ} {step : σ → M (ForInStep σ)} (h : step s = .ok (.yield next)) :
    loop (fuel + 1) s step = loop fuel next step := by
  simp only [loop, h]

theorem loop_done {fuel : Nat} {s result : σ} {step : σ → M (ForInStep σ)} (h : step s = .ok (.done result)) :
    loop (fuel + 1) s step = .ok result := by
  simp only [loop, h]

/-- A loop ends without a trap when each step keeps `inv` and decreases `measure`, or is done with `post`. -/
theorem loop_ok {step : σ → M (ForInStep σ)} (inv post : σ → Prop) (measure : σ → Nat)
    (h : ∀ s, inv s → (∃ next, step s = .ok (.yield next) ∧ inv next ∧ measure next < measure s) ∨
      ∃ result, step s = .ok (.done result) ∧ post result) :
    ∀ (fuel : Nat) (s : σ), inv s → measure s < fuel → ∃ result, loop fuel s step = .ok result ∧ post result := by
  intro fuel
  induction fuel with
  | zero => intro s _ hm; omega
  | succ n ih =>
    intro s hs hm
    rcases h s hs with ⟨next, hstep, hinv, hlt⟩ | ⟨result, hstep, hpost⟩
    · rw [loop_yield hstep]; exact ih next hinv (by omega)
    · exact ⟨result, loop_done hstep, hpost⟩

/-- `loop_ok` for a goal about the rest of the function: `refine loop_bind inv post measure ?_ ?_ ?_ ?_`. -/
theorem loop_bind {step : σ → M (ForInStep σ)} {fuel : Nat} {s : σ} {rest : σ → M β} {goal : M β}
    (inv post : σ → Prop) (measure : σ → Nat) (start : inv s) (enough : measure s < fuel)
    (h : ∀ s, inv s → (∃ next, step s = .ok (.yield next) ∧ inv next ∧ measure next < measure s) ∨
      ∃ result, step s = .ok (.done result) ∧ post result)
    (after : ∀ result, post result → rest result = goal) : (loop fuel s step >>= rest) = goal := by
  have ⟨result, hloop, hpost⟩ := loop_ok inv post measure h fuel s start enough
  rw [hloop]; exact after result hpost

end LeanZigLib
