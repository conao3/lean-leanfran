import Clj.Model

/-!
# Models of `clojure.core`

Each Clojure function is a Lean function in the namespace `Clj`. A function
that Clojure applies to several kinds of values goes through a type class whose
instances are the types on which Lean can state what Clojure does: `Sub` has an
`Int` instance and no `Nat` one, because `(- 3 5)` is `-2`.

The models describe the values a Clojure function returns. A model of a function
that throws for some arguments (division by zero, an index out of range) takes a
proof that the call returns, which `clj_side` finds in the conditions around the
call. The one exception is the `ArithmeticException` of `+`, `-`, `*`, `inc` and
`dec` on a `Long` overflow, where the model returns the integer.

`clj_body` (`Clj.Model`) elaborates the body of the model of a Clojure function and
checks that it consists of these models.
-/

namespace Clj

/-- Proves that a call of a Clojure function returns, from the conditions around
    the call. -/
macro "clj_side" : tactic => `(tactic| first
  | exact True.intro
  | decide
  | omega
  | (simp only [clj_simp]; omega)
  | (simp_all [clj_simp]; done)
  | (simp_all [clj_simp]; omega)
  | fail "cannot prove that this call of a Clojure function does not throw")

/-! ## Truthiness and `nil` -/

class Truthy (α : Type u) where
  truthy : α → Bool

export Truthy (truthy)

/-- For the types without `nil` and `false`, which `clj_body` checks. -/
instance (priority := low) truthyData : Truthy α := ⟨fun _ => true⟩
instance : Truthy Bool := ⟨id⟩
instance [Truthy α] : Truthy (Option α) := ⟨fun
  | none => false
  | some a => truthy a⟩

@[simp, clj_simp] theorem truthy_bool (b : Bool) : truthy b = b := rfl
@[simp, clj_simp] theorem truthy_none [Truthy α] : truthy (none : Option α) = false := rfl
@[simp, clj_simp] theorem truthy_some [Truthy α] (a : α) : truthy (some a) = truthy a := rfl
@[simp, clj_simp] theorem truthy_ite [Decidable p] [Truthy α] (a : α) :
    truthy (if p then none else some a) = (!decide p && truthy a) := by split <;> simp_all
@[simp, clj_simp] theorem truthy_nat (a : Nat) : truthy a = true := rfl
@[simp, clj_simp] theorem truthy_int (a : Int) : truthy a = true := rfl
@[simp, clj_simp] theorem truthy_string (a : String) : truthy a = true := rfl
@[simp, clj_simp] theorem truthy_char (a : Char) : truthy a = true := rfl
@[simp, clj_simp] theorem truthy_list (a : List α) : truthy a = true := rfl
@[simp, clj_simp] theorem truthy_array (a : Array α) : truthy a = true := rfl

/-- The types without a value that is Clojure's `nil`, which `clj_body` checks. The
    elements that a Clojure function returns, or else `nil`, are of such a type:
    Clojure does not tell a missing element from one that is `nil`. -/
class NonNil (α : Type u)

instance (priority := low) nonNilData : NonNil α := {}

class IsNil (α : Type u) where
  isNil : α → Bool

instance (priority := low) [NonNil α] : IsNil α := ⟨fun _ => false⟩
instance : IsNil (Option α) := ⟨Option.isNone⟩

def «nil?» [IsNil α] (x : α) : Bool := IsNil.isNil x
def «some?» [IsNil α] (x : α) : Bool := !IsNil.isNil x
def not [Truthy α] (x : α) : Bool := !truthy x

@[simp, clj_simp] theorem nil?_option (x : Option α) : «nil?» x = x.isNone := rfl
@[simp, clj_simp] theorem some?_option (x : Option α) : «some?» x = x.isSome := by
  cases x <;> rfl
@[simp, clj_simp] theorem not_eq [Truthy α] (x : α) : not x = !truthy x := rfl

/-- The value of `x` where it is truthy: the element of `some`, and other
    values as they are. A Clojure local tested by `if` stands for this in the
    branch where it is truthy. -/
class Unwrap (α : Type u) (β : outParam (Type u)) [Truthy α] where
  unwrap : (x : α) → truthy x = true → β

instance (priority := low) unwrapSelf [Truthy α] : Unwrap α α := ⟨fun x _ => x⟩
instance [Truthy α] : Unwrap (Option α) α := ⟨fun x h => x.get (by cases x <;> simp_all)⟩

@[simp, clj_simp] theorem unwrap_some [Truthy α] (a : α) (h : truthy (some a) = true) : Unwrap.unwrap (some a) h = a := rfl
@[simp, clj_simp] theorem unwrap_self [Truthy α] (x : α) (h : truthy x = true) :
    @Unwrap.unwrap α α _ unwrapSelf x h = x := rfl

/-! ## Equality -/

/-- The `BEq` instances that are Clojure's `=`: equality of the values. The doubles
    have none, since `=` of two `##NaN` depends on whether they are one object. -/
class Same (α : Type u) [BEq α] : Prop

instance [BEq α] [LawfulBEq α] : Same α := {}
instance [BEq α] [Same α] : Same (List α) := {}
instance [BEq α] [Same α] : Same (Array α) := {}
instance [BEq α] [Same α] : Same (Option α) := {}
instance [BEq α] [BEq β] [Same α] [Same β] : Same (α × β) := {}

def eq [BEq α] [Same α] (a b : α) : Bool := a == b
def notEq [BEq α] [Same α] (a b : α) : Bool := !(a == b)

@[simp, clj_simp] theorem eq_eq [BEq α] [Same α] (a b : α) : eq a b = (a == b) := rfl
@[simp, clj_simp] theorem notEq_eq [BEq α] [Same α] (a b : α) : notEq a b = !(a == b) := rfl

/-! ## Numbers

`Arith` covers the operations whose Clojure result on non-negative integers is
a non-negative integer. `Sub` (`-`, `dec`) is for `Int` and `Float` only, and
`Integral` for `Nat` and `Int` only. -/

class Arith (α : Type) where
  add : α → α → α
  mul : α → α → α
  inc : α → α
  lt : α → α → Bool
  le : α → α → Bool
  numEq : α → α → Bool
  zero? : α → Bool
  pos? : α → Bool
  neg? : α → Bool

instance : Arith Nat where
  add := Nat.add
  mul := Nat.mul
  inc n := n + 1
  lt a b := decide (a < b)
  le a b := decide (a ≤ b)
  numEq a b := a == b
  zero? n := n == 0
  pos? n := n != 0
  neg? _ := false

instance : Arith Int where
  add := Int.add
  mul := Int.mul
  inc n := n + 1
  lt a b := decide (a < b)
  le a b := decide (a ≤ b)
  numEq a b := a == b
  zero? n := n == 0
  pos? n := decide (0 < n)
  neg? n := decide (n < 0)

/-- `Float` follows IEEE 754 as Java's doubles do. -/
instance : Arith Float where
  add := Float.add
  mul := Float.mul
  inc x := x + 1
  lt a b := decide (a < b)
  le a b := decide (a ≤ b)
  numEq a b := a == b
  zero? x := x == 0
  pos? x := decide (0 < x)
  neg? x := decide (x < 0)

class Sub (α : Type) where
  sub : α → α → α
  neg : α → α
  dec : α → α

instance : Sub Int where
  sub := Int.sub
  neg := Int.neg
  dec n := n - 1

instance : Sub Float where
  sub := Float.sub
  neg := Float.neg
  dec x := x - 1

/-- `quot` of `Long/MIN_VALUE` by -1 is `Long/MIN_VALUE` when the two are `Long`s, and
    2^63 when one is a `BigInt`. `max` and `min` of `0.0` and `-0.0` depend on
    whether the two are primitive. -/
class Integral (α : Type) extends Arith α where
  quotOk : α → α → Prop
  remOk : α → Prop
  quot : α → α → α
  rem : α → α → α
  mod : α → α → α
  max : α → α → α
  min : α → α → α
  even? : α → Bool

instance : Integral Nat where
  quotOk _ b := b ≠ 0
  remOk b := b ≠ 0
  quot := Nat.div
  rem := Nat.mod
  mod := Nat.mod
  max := Nat.max
  min := Nat.min
  even? n := n % 2 == 0

instance : Integral Int where
  quotOk a b := b ≠ 0 ∧ (b = -1 → a ≠ -9223372036854775808)
  remOk b := b ≠ 0
  quot := Int.tdiv
  rem := Int.tmod
  mod := Int.fmod
  max := Max.max
  min := Min.min
  even? n := n % 2 == 0

@[clj_simp] theorem quotOk_nat (a b : Nat) : Integral.quotOk a b ↔ b ≠ 0 := Iff.rfl
@[clj_simp] theorem remOk_nat (b : Nat) : Integral.remOk b ↔ b ≠ 0 := Iff.rfl
@[clj_simp] theorem quotOk_int (a b : Int) : Integral.quotOk a b ↔ b ≠ 0 ∧ (b = -1 → a ≠ -9223372036854775808) := Iff.rfl
@[clj_simp] theorem remOk_int (b : Int) : Integral.remOk b ↔ b ≠ 0 := Iff.rfl

export Arith (add mul inc lt le numEq zero? pos? neg?)
export Sub (sub neg dec)
export Integral (max min even?)

def quot [Integral α] (a b : α) (_ : Integral.quotOk a b := by clj_side) : α := Integral.quot a b
def rem [Integral α] (a b : α) (_ : Integral.remOk b := by clj_side) : α := Integral.rem a b
def mod [Integral α] (a b : α) (_ : Integral.remOk b := by clj_side) : α := Integral.mod a b

/-- `/` of a double by a double literal that is not zero: a boxed zero throws, and a
    primitive one gives an infinity. On integers Clojure returns ratios, which have
    no model. -/
class Div (α : Type) where
  div : α → α → α

instance : Div Float := ⟨Float.div⟩

def div [Div α] (a b : α) : α := Div.div a b

/-- A number: `(+ x)` throws for other values. -/
def num [Arith α] (x : α) : α := x

def gt [Arith α] (a b : α) : Bool := lt b a
def ge [Arith α] (a b : α) : Bool := le b a
def odd? [Integral α] (n : α) : Bool := !even? n

section
variable (a b : Nat)
@[simp, clj_simp] theorem add_nat : add a b = a + b := rfl
@[simp, clj_simp] theorem mul_nat : mul a b = a * b := rfl
@[simp, clj_simp] theorem inc_nat : inc a = a + 1 := rfl
@[simp, clj_simp] theorem quot_nat (h : Integral.quotOk a b) : quot a b h = a / b := rfl
@[simp, clj_simp] theorem rem_nat (h : Integral.remOk b) : rem a b h = a % b := rfl
@[simp, clj_simp] theorem mod_nat (h : Integral.remOk b) : mod a b h = a % b := rfl
@[simp, clj_simp] theorem lt_nat : lt a b = decide (a < b) := rfl
@[simp, clj_simp] theorem le_nat : le a b = decide (a ≤ b) := rfl
@[simp, clj_simp] theorem numEq_nat : numEq a b = (a == b) := rfl
@[simp, clj_simp] theorem max_nat : max a b = Max.max a b := rfl
@[simp, clj_simp] theorem min_nat : min a b = Min.min a b := rfl
@[simp, clj_simp] theorem zero?_nat : zero? a = (a == 0) := rfl
@[simp, clj_simp] theorem pos?_nat : pos? a = (a != 0) := rfl
@[simp, clj_simp] theorem neg?_nat : neg? a = false := rfl
@[simp, clj_simp] theorem even?_nat : even? a = (a % 2 == 0) := rfl
end

section
variable (a b : Int)
@[simp, clj_simp] theorem add_int : add a b = a + b := rfl
@[simp, clj_simp] theorem mul_int : mul a b = a * b := rfl
@[simp, clj_simp] theorem inc_int : inc a = a + 1 := rfl
@[simp, clj_simp] theorem quot_int (h : Integral.quotOk a b) : quot a b h = a.tdiv b := rfl
@[simp, clj_simp] theorem rem_int (h : Integral.remOk b) : rem a b h = a.tmod b := rfl
@[simp, clj_simp] theorem mod_int (h : Integral.remOk b) : mod a b h = a.fmod b := rfl
@[simp, clj_simp] theorem lt_int : lt a b = decide (a < b) := rfl
@[simp, clj_simp] theorem le_int : le a b = decide (a ≤ b) := rfl
@[simp, clj_simp] theorem numEq_int : numEq a b = (a == b) := rfl
@[simp, clj_simp] theorem max_int : max a b = Max.max a b := rfl
@[simp, clj_simp] theorem min_int : min a b = Min.min a b := rfl
@[simp, clj_simp] theorem zero?_int : zero? a = (a == 0) := rfl
@[simp, clj_simp] theorem pos?_int : pos? a = decide (0 < a) := rfl
@[simp, clj_simp] theorem neg?_int : neg? a = decide (a < 0) := rfl
@[simp, clj_simp] theorem even?_int : even? a = (a % 2 == 0) := rfl
@[simp, clj_simp] theorem sub_int : sub a b = a - b := rfl
@[simp, clj_simp] theorem neg_int : neg a = -a := rfl
@[simp, clj_simp] theorem dec_int : dec a = a - 1 := rfl
end

@[simp, clj_simp] theorem num_eq [Arith α] (x : α) : num x = x := rfl
@[simp, clj_simp] theorem gt_eq [Arith α] (a b : α) : gt a b = lt b a := rfl
@[simp, clj_simp] theorem ge_eq [Arith α] (a b : α) : ge a b = le b a := rfl
@[simp, clj_simp] theorem odd?_eq [Integral α] (a : α) : odd? a = !even? a := rfl

/-! ## Sequences

Clojure's sequence functions take any collection. `Seqable` gives the elements
of a `List` or an `Array` in order, and the functions return what Clojure
returns: a seq (`List`) from `map`, a vector (`Array`) from `vec`. -/

class Seqable (c : Type u) (α : outParam (Type u)) where
  toList : c → List α

export Seqable (toList)

instance : Seqable (List α) α := ⟨id⟩
instance : Seqable (Array α) α := ⟨Array.toList⟩

/-- The rest arguments of a Clojure function: a list, or `nil` when there are none. -/
structure Rest (α : Type u) where
  list : List α

instance : Seqable (Rest α) α := ⟨Rest.list⟩

@[simp, clj_simp] theorem toList_rest (xs : List α) : toList (Rest.mk xs) = xs := rfl

/-- The calls of functions that take a number of elements or an index, which return
    for a number below 2^31, and for one up to the length of a vector, which is below
    2^31 too. `nthrest` of a vector and 0 is the vector. -/
class Index (c : Type u) (α : outParam (Type u)) [Seqable c α] where
  nthOk : c → Nat → Prop
  nth_lt : nthOk x i → i < (toList x).length
  dropOk : c → Nat → Prop
  nthrestOk : c → Nat → Prop

instance : Index (List α) α where
  nthOk xs i := i < xs.length ∧ i < 2147483648
  nth_lt h := h.1
  dropOk _ n := n < 2147483648
  nthrestOk _ n := n < 2147483648
instance : Index (Array α) α where
  nthOk xs i := i < xs.size
  nth_lt h := by simpa [toList] using h
  dropOk xs n := n < 2147483648 ∨ n ≤ xs.size
  nthrestOk xs n := 0 < n ∧ (n < 2147483648 ∨ n ≤ xs.size)

instance : Index (Rest α) α where
  nthOk xs i := i < xs.list.length ∧ i < 2147483648
  nth_lt h := h.1
  dropOk _ n := n < 2147483648
  nthrestOk _ _ := False

@[clj_simp] theorem nthOk_rest (xs : List α) (i : Nat) :
    Index.nthOk (Rest.mk xs) i ↔ i < xs.length ∧ i < 2147483648 := Iff.rfl
@[clj_simp] theorem dropOk_rest (xs : Rest α) (n : Nat) : Index.dropOk xs n ↔ n < 2147483648 := Iff.rfl
@[clj_simp] theorem nthOk_list (xs : List α) (i : Nat) : Index.nthOk xs i ↔ i < xs.length ∧ i < 2147483648 := Iff.rfl
@[clj_simp] theorem dropOk_list (xs : List α) (n : Nat) : Index.dropOk xs n ↔ n < 2147483648 := Iff.rfl
@[clj_simp] theorem nthrestOk_list (xs : List α) (n : Nat) : Index.nthrestOk xs n ↔ n < 2147483648 := Iff.rfl
@[clj_simp] theorem nthOk_array (xs : Array α) (i : Nat) : Index.nthOk xs i ↔ i < xs.size := Iff.rfl
@[clj_simp] theorem dropOk_array (xs : Array α) (n : Nat) : Index.dropOk xs n ↔ n < 2147483648 ∨ n ≤ xs.size := Iff.rfl
@[clj_simp] theorem nthrestOk_array (xs : Array α) (n : Nat) :
    Index.nthrestOk xs n ↔ 0 < n ∧ (n < 2147483648 ∨ n ≤ xs.size) := Iff.rfl

@[simp, clj_simp] theorem toList_list (xs : List α) : toList xs = xs := rfl
@[simp, clj_simp] theorem toList_array (xs : Array α) : toList xs = xs.toList := rfl

variable [Seqable c α]

def first [NonNil α] (x : c) : Option α := (toList x).head?
def rest (x : c) : List α := (toList x).tail
def next (x : c) : Option (List α) :=
  match (toList x).tail with
  | [] => none
  | t => some t
def seq (x : c) : Option (List α) :=
  match toList x with
  | [] => none
  | xs => some xs
/-- The number of elements, for sequences and also for maps and sets, which
    have no order to list them in. -/
class Size (c : Type u) where
  size : c → Nat

instance (priority := low) [Seqable c α] : Size c := ⟨fun x => (toList x).length⟩

def count [Size c'] (x : c') : Nat := Size.size x
def «empty?» [Size c'] (x : c') : Bool := Size.size x == 0
def map (f : α → β) (x : c) : List β := (toList x).map f
def filter [Truthy β] (p : α → β) (x : c) : List α := (toList x).filter fun a => truthy (p a)
def remove [Truthy β] (p : α → β) (x : c) : List α := (toList x).filter fun a => !truthy (p a)
def reduce (f : β → α → β) (init : β) (x : c) : β := (toList x).foldl f init
def take (n : Nat) (x : c) : List α := (toList x).take n
def drop [Index c α] (n : Nat) (x : c) (_ : Index.dropOk x n := by clj_side) : List α := (toList x).drop n
def reverse (x : c) : List α := (toList x).reverse
def vec (x : c) : Array α := (toList x).toArray
def cons (a : α) (x : c) : List α := a :: toList x
def concat [Seqable d α] (x : c) (y : d) : List α := toList x ++ toList y
def nth [Index c α] (x : c) (i : Nat) (h : Index.nthOk x i := by clj_side) : α := (toList x)[i]'(Index.nth_lt h)
def nth3 (x : c) (i : Nat) (notFound : α) (_ : i < 2147483648 := by clj_side) : α := (toList x)[i]?.getD notFound
def nthrest [Index c α] (x : c) (n : Nat) (_ : Index.nthrestOk x n := by clj_side) : List α := (toList x).drop n
def nthnext [Index c α] (x : c) (n : Nat) (_ : Index.dropOk x n := by clj_side) : Option (List α) :=
  match (toList x).drop n with
  | [] => none
  | t => some t

@[simp, clj_simp] theorem first_eq [NonNil α] (x : c) : first x = (toList x).head? := rfl
@[simp, clj_simp] theorem rest_eq (x : c) : rest x = (toList x).tail := rfl
@[simp, clj_simp] theorem count_eq (x : c) : count x = (toList x).length := rfl
@[simp, clj_simp] theorem empty?_eq (x : c) : «empty?» x = (toList x).isEmpty := by
  cases h : toList x <;> simp_all [«empty?», Size.size]
@[simp, clj_simp] theorem map_eq (f : α → β) (x : c) : map f x = (toList x).map f := rfl
@[simp, clj_simp] theorem filter_eq [Truthy β] (p : α → β) (x : c) :
    filter p x = (toList x).filter fun a => truthy (p a) := rfl
@[simp, clj_simp] theorem remove_eq [Truthy β] (p : α → β) (x : c) :
    remove p x = (toList x).filter fun a => !truthy (p a) := rfl
@[simp, clj_simp] theorem reduce_eq (f : β → α → β) (init : β) (x : c) :
    reduce f init x = (toList x).foldl f init := rfl
@[simp, clj_simp] theorem take_eq (n : Nat) (x : c) : take n x = (toList x).take n := rfl
@[simp, clj_simp] theorem drop_eq [Index c α] (n : Nat) (x : c) (h : Index.dropOk x n) : drop n x h = (toList x).drop n := rfl
@[simp, clj_simp] theorem reverse_eq (x : c) : reverse x = (toList x).reverse := rfl
@[simp, clj_simp] theorem vec_eq (x : c) : vec x = (toList x).toArray := rfl
@[simp, clj_simp] theorem cons_eq (a : α) (x : c) : cons a x = a :: toList x := rfl
@[simp, clj_simp] theorem concat_eq [Seqable d α] (x : c) (y : d) : concat x y = toList x ++ toList y := rfl
@[simp, clj_simp] theorem nth_eq [Index c α] (x : c) (i : Nat) (h : Index.nthOk x i) : nth x i h = (toList x)[i]'(Index.nth_lt h) := rfl
@[simp, clj_simp] theorem nth3_eq (x : c) (i : Nat) (d : α) (h : i < 2147483648) : nth3 x i d h = (toList x)[i]?.getD d := rfl
@[simp, clj_simp] theorem nthrest_eq [Index c α] (x : c) (n : Nat) (h : Index.nthrestOk x n) : nthrest x n h = (toList x).drop n := rfl
@[simp, clj_simp] theorem nthnext_eq [Index c α] (x : c) (n : Nat) (h : Index.dropOk x n) :
    nthnext x n h = if (toList x).drop n = [] then none else some ((toList x).drop n) := by
  unfold nthnext; split <;> simp_all

@[simp, clj_simp] theorem next_eq (x : c) :
    next x = if (toList x).tail = [] then none else some (toList x).tail := by
  unfold next; split <;> simp_all

@[simp, clj_simp] theorem seq_eq (x : c) :
    seq x = if toList x = [] then none else some (toList x) := by
  unfold seq; split <;> simp_all

theorem count_rest_lt [NonNil α] {x : c} {a : α} (h : first x = some a) : count (rest x) < count x := by
  simp only [first_eq, count_eq, rest_eq, toList_list] at *
  cases hx : toList x with
  | nil => simp [hx] at h
  | cons _ t => simp

theorem count_next_lt {x : c} {t : List α} (h : next x = some t) : count t < count x := by
  simp only [next_eq, count_eq, toList_list] at *
  split at h
  · simp at h
  · cases h
    cases hx : toList x with
    | nil => simp_all
    | cons _ t => simp

@[grind →] theorem length_pos_of_head? {xs : List α} {a : α} (h : xs.head? = some a) : 0 < xs.length := by
  cases xs <;> simp_all

theorem sizeOf_tail_lt [SizeOf α] {xs : List α} {a : α} (h : xs.head? = some a) : sizeOf xs.tail < sizeOf xs := by
  cases xs with
  | nil => simp at h
  | cons _ t => simp; omega

theorem sizeOf_next_lt [SizeOf α] {xs : List α} {t : List α} (h : next xs = some t) : sizeOf t < sizeOf xs := by
  simp only [next_eq, toList_list] at h
  split at h
  · simp at h
  · cases h
    cases xs with
    | nil => simp_all
    | cons _ t => simp; omega

def range (n : Nat) : List Nat := List.range n
def range2 (a b : Nat) : List Nat := List.range' a (b - a)

@[simp, clj_simp] theorem range_eq (n : Nat) : range n = List.range n := rfl
@[simp, clj_simp] theorem range2_eq (a b : Nat) : range2 a b = List.range' a (b - a) := rfl

/-! ## Collections -/

/-- A two-element vector literal: a pair, or a vector of two elements. -/
class Vec2 (α : Type u) (β : Type v) (γ : Type w) where
  vec2 : α → β → γ

instance : Vec2 α β (α × β) := ⟨Prod.mk⟩
@[default_instance] instance : Vec2 α α (Array α) := ⟨fun a b => #[a, b]⟩

def vec2 [Vec2 α β γ] (a : α) (b : β) : γ := Vec2.vec2 a b

@[simp, clj_simp] theorem vec2_pair (a : α) (b : β) : (vec2 a b : α × β) = (a, b) := rfl
@[simp, clj_simp] theorem vec2_array (a b : α) : (vec2 a b : Array α) = #[a, b] := rfl

/-- Element `i` of a destructured sequential value: the components of a pair,
    and `Option` elements of a list or vector, which Clojure binds to `nil`
    past the end. -/
class Pos (c : Type u) (i : Nat) (β : outParam (Type v)) where
  pos : c → β

instance : Pos (α × β) 0 α := ⟨Prod.fst⟩
instance : Pos (α × β) 1 β := ⟨Prod.snd⟩
instance (priority := low) [Seqable c α] [NonNil α] : Pos c i (Option α) := ⟨fun x => (toList x)[i]?⟩

def elem (i : Nat) [Pos c i β] (x : c) : β := Pos.pos (i := i) x

@[simp, clj_simp] theorem elem_fst (p : α × β) : elem 0 p = p.1 := rfl
@[simp, clj_simp] theorem elem_snd (p : α × β) : elem 1 p = p.2 := rfl
@[simp, clj_simp] theorem elem_list [NonNil α] (i : Nat) (xs : List α) : elem i xs = xs[i]? := rfl
@[simp, clj_simp] theorem elem_array [NonNil α] (i : Nat) (xs : Array α) : elem i xs = xs.toList[i]? := rfl

class Conj (c : Type u) (α : outParam (Type u)) where
  conj : c → α → c

export Conj (conj)

instance : Conj (List α) α := ⟨fun xs a => a :: xs⟩
instance : Conj (Array α) α := ⟨Array.push⟩

@[simp, clj_simp] theorem conj_list (xs : List α) (a : α) : conj xs a = a :: xs := rfl
@[simp, clj_simp] theorem conj_array (xs : Array α) (a : α) : conj xs a = xs.push a := rfl

def into [Conj d α] (to : d) (x : c) : d := (toList x).foldl conj to

@[simp, clj_simp] theorem into_eq [Conj d α] (to : d) (x : c) : into to x = (toList x).foldl conj to := rfl

class Get (c : Type u) (k : outParam (Type v)) (α : outParam (Type w)) where
  get : c → k → Option α
  contains : c → k → Bool

/-- The index Clojure uses for an integer key of a vector: `intValue`, the low
    32 bits as a signed `int`, with negative indices missing. -/
def intIndex (i : Nat) : Option Nat :=
  let m := i % 2 ^ 32
  if m < 2 ^ 31 then some m else none

@[simp, clj_simp] theorem intIndex_small {i : Nat} (h : i < 2 ^ 31) : intIndex i = some i := by
  unfold intIndex
  have : i % 2 ^ 32 = i := Nat.mod_eq_of_lt (by omega)
  simp [this, h]

instance : Get (Array α) Nat α where
  get xs i := (intIndex i).bind fun m => xs[m]?
  contains xs i := match intIndex i with
    | some m => decide (m < xs.size)
    | none => false

def get [Get c' k β] [NonNil β] (x : c') (i : k) : Option β := Get.get x i
def get3 [Get c' k β] (x : c') (i : k) (notFound : β) : β := (Get.get x i).getD notFound
def «contains?» [Get c' k β] (x : c') (i : k) : Bool := Get.contains x i

@[simp, clj_simp] theorem get_array [NonNil α] {xs : Array α} {i : Nat} (h : i < 2 ^ 31) : get xs i = xs[i]? := by
  simp [get, Get.get, intIndex_small h]
@[simp, clj_simp] theorem get3_array {xs : Array α} {i : Nat} {d : α} (h : i < 2 ^ 31) : get3 xs i d = xs[i]?.getD d := by
  simp [get3, Get.get, intIndex_small h]
@[simp, clj_simp] theorem contains?_array {xs : Array α} {i : Nat} (h : i < 2 ^ 31) :
    «contains?» xs i = decide (i < xs.size) := by
  simp [«contains?», Get.contains, intIndex_small h]

/-! ## More sequence functions -/

/-- A value as Clojure's `keep` and `some` see it: `nil` for `none`, and other
    values as they are. -/
class Opt (β : Type u) (γ : outParam (Type u)) where
  opt : β → Option γ

instance : Opt (Option γ) γ := ⟨id⟩
instance (priority := low) optSelf [NonNil β] : Opt β β := ⟨some⟩

@[simp, clj_simp] theorem opt_option (x : Option γ) : Opt.opt x = x := rfl
@[simp, clj_simp] theorem opt_self [NonNil β] (x : β) : @Opt.opt β β optSelf x = some x := rfl

def someBy [Truthy β] [Opt β γ] (p : α → β) (x : c) : Option γ := (((toList x).map p).find? truthy).bind Opt.opt
def «every?» [Truthy β] (p : α → β) (x : c) : Bool := (toList x).all fun a => truthy (p a)
def «notEvery?» [Truthy β] (p : α → β) (x : c) : Bool := !(toList x).all fun a => truthy (p a)
def «notAny?» [Truthy β] (p : α → β) (x : c) : Bool := !(toList x).any fun a => truthy (p a)
def mapcat [Seqable d β] (f : α → d) (x : c) : List β := (toList x).flatMap fun a => toList (f a)
def keep [Opt β γ] (f : α → β) (x : c) : List γ := (toList x).filterMap fun a => Opt.opt (f a)
def mapIndexed (f : Nat → α → β) (x : c) : List β := ((toList x).zipIdx).map fun (a, i) => f i a
def keepIndexed [Opt β γ] (f : Nat → α → β) (x : c) : List γ :=
  ((toList x).zipIdx).filterMap fun (a, i) => Opt.opt (f i a)
def last [NonNil α] (x : c) : Option α := (toList x).getLast?
def butlast (x : c) : Option (List α) :=
  match (toList x).dropLast with
  | [] => none
  | t => some t
def takeWhile [Truthy β] (p : α → β) (x : c) : List α := (toList x).takeWhile fun a => truthy (p a)
def dropWhile [Truthy β] (p : α → β) (x : c) : List α := (toList x).dropWhile fun a => truthy (p a)
def splitAt [Index c α] (n : Nat) (x : c) (_ : Index.dropOk x n := by clj_side) : List α × List α := ((toList x).take n, (toList x).drop n)
def interpose (sep : α) (x : c) : List α := (toList x).intersperse sep
def interleave [Seqable d α] (x : c) (y : d) : List α :=
  ((toList x).zip (toList y)).flatMap fun (a, b) => [a, b]
def distinct [BEq α] [Same α] (x : c) : List α := (toList x).eraseDups
def mapv (f : α → β) (x : c) : Array β := ((toList x).map f).toArray
def filterv [Truthy β] (p : α → β) (x : c) : Array α := ((toList x).filter fun a => truthy (p a)).toArray
def reduce1 (f : α → α → α) (x : c) (h : toList x ≠ [] := by clj_side) : α :=
  match toList x, h with
  | a :: t, _ => t.foldl f a

/-- Chunks of `n` elements; `partition` drops a shorter last chunk. For `n = 0`
    Clojure returns infinitely many empty ones. -/
def chunks (n : Nat) : List α → List (List α)
  | [] => []
  | xs@(_ :: _) => if _h : n = 0 then [] else xs.take n :: chunks n (xs.drop n)
termination_by xs => xs.length
decreasing_by simp_all; omega

def partitionAll (n : Nat) (x : c) (_ : 0 < n ∧ n < 2147483648 := by clj_side) : List (List α) := chunks n (toList x)
def partition (n : Nat) (x : c) (_ : 0 < n := by clj_side) : List (List α) := (chunks n (toList x)).filter fun p => p.length == n

@[simp, clj_simp] theorem someBy_eq [Truthy β] [Opt β γ] (p : α → β) (x : c) :
    someBy p x = (((toList x).map p).find? truthy).bind Opt.opt := rfl
@[simp, clj_simp] theorem every?_eq [Truthy β] (p : α → β) (x : c) : «every?» p x = (toList x).all fun a => truthy (p a) := rfl
@[simp, clj_simp] theorem mapcat_eq [Seqable d β] (f : α → d) (x : c) : mapcat f x = (toList x).flatMap fun a => toList (f a) := rfl
@[simp, clj_simp] theorem keep_eq [Opt β γ] (f : α → β) (x : c) : keep f x = (toList x).filterMap fun a => Opt.opt (f a) := rfl
@[simp, clj_simp] theorem last_eq [NonNil α] (x : c) : last x = (toList x).getLast? := rfl
@[simp, clj_simp] theorem takeWhile_eq [Truthy β] (p : α → β) (x : c) : takeWhile p x = (toList x).takeWhile fun a => truthy (p a) := rfl
@[simp, clj_simp] theorem dropWhile_eq [Truthy β] (p : α → β) (x : c) : dropWhile p x = (toList x).dropWhile fun a => truthy (p a) := rfl
@[simp, clj_simp] theorem splitAt_eq [Index c α] (n : Nat) (x : c) (h : Index.dropOk x n) : splitAt n x h = ((toList x).take n, (toList x).drop n) := rfl
@[simp, clj_simp] theorem distinct_eq [BEq α] [Same α] (x : c) : distinct x = (toList x).eraseDups := rfl
@[simp, clj_simp] theorem mapv_eq (f : α → β) (x : c) : mapv f x = ((toList x).map f).toArray := rfl

/-- The UTF-16 code units of a string. -/
def utf16 (s : String) : List Nat :=
  s.toList.flatMap fun c =>
    let n := c.toNat
    if n < 0x10000 then [n] else [0xD800 + (n - 0x10000) / 0x400, 0xDC00 + (n - 0x10000) % 0x400]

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

/-- Clojure's `compare`, which orders strings by their UTF-16 code units. -/
class Compare (α : Type u) where
  lt : α → α → Bool

instance : Compare Nat := ⟨fun a b => decide (a < b)⟩
instance : Compare Int := ⟨fun a b => decide (a < b)⟩
instance : Compare Bool := ⟨fun a b => !a && b⟩
instance : Compare Char := ⟨fun a b => decide (a < b)⟩
instance : Compare String := ⟨fun a b => decide (utf16 a < utf16 b)⟩

/-- `sort` is stable, as Clojure's: equal elements keep their order. -/
def sort [Compare α] (x : c) : List α := (toList x).mergeSort fun a b => !Compare.lt b a
def sortBy [Compare β] (k : α → β) (x : c) : List α := (toList x).mergeSort fun a b => !Compare.lt (k b) (k a)
def maxKey [Arith β] (k : α → β) (a b : α) : α := if lt (k b) (k a) then a else b
def minKey [Arith β] (k : α → β) (a b : α) : α := if lt (k a) (k b) then a else b

/-- `not-empty`: the collection, or `nil` when it is empty. -/
def notEmpty [Size c'] (x : c') : Option c' := if «empty?» x then none else some x

class Empty (c : Type u) where
  empty : c → c

instance : Empty (List α) := ⟨fun _ => []⟩
instance : Empty (Array α) := ⟨fun _ => #[]⟩

def empty [Empty c'] (x : c') : c' := Empty.empty x

def subvec (v : Array α) (start stop : Nat) (_ : start ≤ stop ∧ stop ≤ v.size := by clj_side) : Array α := v.extract start stop

/-! ## Maps and sets

`Map κ ν` is an association list without duplicate keys and `Set α` a list
without duplicates, in the order the operations put them in. Clojure's hash
maps and sets order their elements by hash, so the models give no ordered view
of them (`keys`, `vals`, `seq`), and hide the lists; their equality `==` ignores
the order, as Clojure's `=` does. -/

structure Map (κ : Type u) (ν : Type v) where
  private mk ::
  private entries : List (κ × ν)

structure Set (α : Type u) where
  private mk ::
  private elems : List α

namespace Map

def empty : Map κ ν := ⟨[]⟩
def size (m : Map κ ν) : Nat := m.entries.length
def get [BEq κ] (m : Map κ ν) (k : κ) : Option ν := (m.entries.find? fun e => e.1 == k).map (·.2)
def contains [BEq κ] (m : Map κ ν) (k : κ) : Bool := m.entries.any fun e => e.1 == k
def erase [BEq κ] (m : Map κ ν) (k : κ) : Map κ ν := ⟨m.entries.filter fun e => !(e.1 == k)⟩
def insert [BEq κ] (m : Map κ ν) (k : κ) (v : ν) : Map κ ν := ⟨(k, v) :: (m.erase k).entries⟩
def ofList [BEq κ] (kvs : List (κ × ν)) : Map κ ν := kvs.foldl (fun m e => m.insert e.1 e.2) empty

end Map

namespace Set

def empty : Set α := ⟨[]⟩
def size (s : Set α) : Nat := s.elems.length
def contains [BEq α] (s : Set α) (a : α) : Bool := s.elems.contains a
def insert [BEq α] (s : Set α) (a : α) : Set α := if s.contains a then s else ⟨s.elems ++ [a]⟩
def erase [BEq α] (s : Set α) (a : α) : Set α := ⟨s.elems.filter fun b => !(b == a)⟩
def ofList [BEq α] (xs : List α) : Set α := xs.foldl insert empty

end Set

instance [BEq κ] [BEq ν] : BEq (Map κ ν) :=
  ⟨fun a b => a.entries.length == b.entries.length && a.entries.all fun e => b.get e.1 == some e.2⟩
instance [BEq α] : BEq (Set α) :=
  ⟨fun a b => a.elems.length == b.elems.length && a.elems.all b.contains⟩
instance [BEq κ] [BEq ν] [Same κ] [Same ν] : Same (Map κ ν) := {}
instance [BEq α] [Same α] : Same (Set α) := {}

namespace Map

@[simp, clj_simp] theorem get_empty [BEq κ] (k : κ) : (empty : Map κ ν).get k = none := rfl

@[simp, clj_simp] theorem get_insert_self [BEq κ] [ReflBEq κ] (m : Map κ ν) (k : κ) (v : ν) :
    (m.insert k v).get k = some v := by
  simp [insert, get]

@[simp, clj_simp] theorem get_insert_ne [BEq κ] [LawfulBEq κ] (m : Map κ ν) {k k' : κ} (v : ν) (h : k ≠ k') :
    (m.insert k v).get k' = m.get k' := by
  simp only [insert, get, erase, List.find?_cons]
  have hk : (k == k') = false := by simpa using h
  simp only [hk]
  congr 1
  induction m.entries with
  | nil => rfl
  | cons a t ih =>
    by_cases ha : a.1 = k
    · subst ha; simp [hk, ih]
    · simp [List.find?_cons, ha, ih]

end Map

instance : Inhabited (Map κ ν) := ⟨Map.empty⟩
instance : Inhabited (Set α) := ⟨Set.empty⟩

instance : Size (Map κ ν) := ⟨Map.size⟩
instance : Size (Set α) := ⟨Set.size⟩
instance [BEq κ] [Same κ] : Conj (Map κ ν) (κ × ν) := ⟨fun m e => m.insert e.1 e.2⟩
instance [BEq α] [Same α] : Conj (Set α) α := ⟨Set.insert⟩
instance [BEq κ] [Same κ] : Get (Map κ ν) κ ν := ⟨Map.get, Map.contains⟩
instance [BEq α] [Same α] : Get (Set α) α α := ⟨fun s a => if s.contains a then some a else none, Set.contains⟩

/-- `assoc`, with the calls that return: a vector takes an index up to its length,
    which appends. -/
class Assoc (c : Type u) (κ : outParam (Type v)) (ν : outParam (Type w)) where
  ok : c → κ → Prop
  assoc : (x : c) → (k : κ) → ν → ok x k → c

instance [BEq κ] [Same κ] : Assoc (Map κ ν) κ ν := ⟨fun _ _ => True, fun m k v _ => m.insert k v⟩
instance : Assoc (Array α) Nat α :=
  ⟨fun v i => i ≤ v.size, fun v i x _ => if h : i < v.size then v.set i x h else v.push x⟩

@[clj_simp] theorem assocOk_map [BEq κ] [Same κ] (m : Map κ ν) (k : κ) : Assoc.ok m k ↔ True := Iff.rfl
@[clj_simp] theorem assocOk_array (v : Array α) (i : Nat) : Assoc.ok v i ↔ i ≤ v.size := Iff.rfl

def assoc [Assoc c' κ ν] (x : c') (k : κ) (v : ν) (h : Assoc.ok x k := by clj_side) : c' := Assoc.assoc x k v h
def dissoc [BEq κ] [Same κ] (m : Map κ ν) (k : κ) : Map κ ν := m.erase k
def disj [BEq α] [Same α] (s : Set α) (a : α) : Set α := s.erase a
/-- `update` with a key that is not a structure field. On a map the function
    takes the value or `nil` for a missing key. On a vector it takes the element,
    and `nil` at an index that is not below `count`, which has no model. -/
class Update (c : Type u) (κ : outParam (Type v)) (φ : outParam (Type w)) where
  ok : c → κ → Prop
  update : (x : c) → (k : κ) → φ → ok x k → c

instance [BEq κ] [Same κ] [NonNil ν] : Update (Map κ ν) κ (Option ν → ν) :=
  ⟨fun _ _ => True, fun m k f _ => m.insert k (f (m.get k))⟩
instance : Update (Array α) Nat (α → α) := ⟨fun v i => i < v.size, fun v i f h => v.set i (f v[i]) h⟩

@[clj_simp] theorem updateOk_map [BEq κ] [Same κ] [NonNil ν] (m : Map κ ν) (k : κ) : Update.ok m k ↔ True := Iff.rfl
@[clj_simp] theorem updateOk_array (v : Array α) (i : Nat) : Update.ok v i ↔ i < v.size := Iff.rfl

def update [Update c' κ φ] (x : c') (k : κ) (f : φ) (h : Update.ok x k := by clj_side) : c' := Update.update x k f h
def merge [BEq κ] [Same κ] (a b : Map κ ν) : Map κ ν := b.entries.foldl (fun m e => m.insert e.1 e.2) a
def selectKeys [BEq κ] [Same κ] (m : Map κ ν) (ks : c) [Seqable c κ] : Map κ ν :=
  ⟨m.entries.filter fun e => (toList ks).contains e.1⟩
def entry (k : κ) (v : ν) : κ × ν := (k, v)
/-- A map of the entries in their order, as `hash-map` makes it. A map literal with
    equal keys throws. -/
def mapOf [BEq κ] [Same κ] (kvs : List (κ × ν)) : Map κ ν := Map.ofList kvs
def setOf [BEq α] [Same α] (xs : List α) : Set α := Set.ofList xs
def toSet [BEq α] [Same α] (x : c) : Set α := Set.ofList (toList x)
def frequencies [BEq α] [Same α] (x : c) : Map α Nat :=
  (toList x).foldl (fun m a => m.insert a ((m.get a).getD 0 + 1)) Map.empty
def groupBy [BEq β] [Same β] (f : α → β) (x : c) : Map β (Array α) :=
  (toList x).foldl (fun m a => m.insert (f a) (((m.get (f a)).getD #[]).push a)) Map.empty
def union [BEq α] [Same α] (a b : Set α) : Set α := b.elems.foldl Set.insert a
def intersection [BEq α] [Same α] (a b : Set α) : Set α := ⟨a.elems.filter b.contains⟩
def difference [BEq α] [Same α] (a b : Set α) : Set α := ⟨a.elems.filter fun x => !b.contains x⟩

@[simp, clj_simp] theorem get_map [BEq κ] [Same κ] [NonNil ν] (m : Map κ ν) (k : κ) : get m k = m.get k := rfl
@[simp, clj_simp] theorem get3_map [BEq κ] [Same κ] (m : Map κ ν) (k : κ) (d : ν) : get3 m k d = (m.get k).getD d := rfl
@[simp, clj_simp] theorem contains?_map [BEq κ] [Same κ] (m : Map κ ν) (k : κ) : «contains?» m k = m.contains k := rfl
@[simp, clj_simp] theorem contains?_set [BEq α] [Same α] (s : Set α) (a : α) : «contains?» s a = s.contains a := rfl
@[simp, clj_simp] theorem count_map (m : Map κ ν) : count m = m.size := rfl
@[simp, clj_simp] theorem count_set (s : Set α) : count s = s.size := rfl
@[simp, clj_simp] theorem assoc_map [BEq κ] [Same κ] (m : Map κ ν) (k : κ) (v : ν) (h : Assoc.ok m k) :
    assoc m k v h = m.insert k v := rfl
@[simp, clj_simp] theorem update_map [BEq κ] [Same κ] [NonNil ν] (m : Map κ ν) (k : κ) (f : Option ν → ν) (h : Update.ok m k) :
    update m k f h = m.insert k (f (m.get k)) := rfl

/-! ## Strings -/

/-- `str` prints a collection as `pr` does, which depends on `*print-length*`,
    `*print-level*`, and `*print-readably*`: a collection has no instance. -/
class Str (α : Type u) where
  str : α → String

instance : Str String := ⟨id⟩
instance : Str Nat := ⟨toString⟩
instance : Str Int := ⟨toString⟩
instance : Str Bool := ⟨fun b => if b then "true" else "false"⟩
instance : Str Char := ⟨String.singleton⟩
instance [Str α] : Str (Option α) := ⟨fun | none => "" | some a => Str.str a⟩

def str [Str α] (x : α) : String := Str.str x

@[simp, clj_simp] theorem str_string (s : String) : str s = s := rfl

/-- The number of the UTF-16 code units of a character. -/
def units (c : Char) : Nat := if c.toNat < 0x10000 then 1 else 2

/-- `count` of a string: the number of its UTF-16 code units. A string is no
    `Seqable`: the elements that Clojure takes it apart into are code units,
    and a half of a character above U+FFFF is no `Char`. -/
instance : Size String := ⟨fun s => (s.toList.map units).sum⟩

@[simp, clj_simp] theorem count_string (s : String) : count s = (s.toList.map units).sum := rfl
theorem units_of_lt {c : Char} (h : c.toNat < 0x10000) : units c = 1 := by simp [units, h]
theorem count_string_of_lt {s : String} (h : ∀ c ∈ s.toList, c.toNat < 0x10000) : count s = s.toList.length := by
  have (cs : List Char) : (∀ c ∈ cs, c.toNat < 0x10000) → (cs.map units).sum = cs.length := by
    induction cs with
    | nil => simp
    | cons c cs ih =>
      intro h
      simp [units_of_lt (h c (by simp)), ih fun c hc => h c (by simp [hc])]
      omega
  simpa using this s.toList h
@[simp, clj_simp] theorem empty?_string (s : String) : «empty?» s = s.toList.isEmpty := by
  cases h : s.toList with
  | nil => simp [«empty?», Size.size, h]
  | cons c cs =>
    simp only [«empty?», Size.size, h, List.map_cons, List.sum_cons, List.isEmpty_cons, beq_eq_false_iff_ne]
    unfold units
    split <;> omega

namespace Str'

/-- `Character/isWhitespace`. -/
def isWhitespace (c : Char) : Bool :=
  let n := c.toNat
  (9 ≤ n && n ≤ 13) || (28 ≤ n && n ≤ 32) || n == 0x1680 || (0x2000 ≤ n && n ≤ 0x2006) ||
    (0x2008 ≤ n && n ≤ 0x200A) || n == 0x2028 || n == 0x2029 || n == 0x205F || n == 0x3000

def trim (s : String) : String :=
  String.ofList (((s.toList.dropWhile isWhitespace).reverse.dropWhile isWhitespace).reverse)
def triml (s : String) : String := String.ofList (s.toList.dropWhile isWhitespace)
def trimr (s : String) : String := String.ofList ((s.toList.reverse.dropWhile isWhitespace).reverse)
def blank? (s : Option String) : Bool :=
  match s with
  | none => true
  | some s => s.toList.all isWhitespace
def startsWith? (s pre : String) : Bool := pre.toList.isPrefixOf s.toList
def endsWith? (s suf : String) : Bool := suf.toList.isSuffixOf s.toList
def includes? (s sub : String) : Bool := (s.splitOn sub).length > 1 || sub.isEmpty
def join (sep : String) [Str α] (x : c) : String := sep.intercalate ((toList x).map Str.str)
/-- `(reduce str xs)`, which returns the element of a collection of one as it is. -/
def concatAll [Seqable c String] (x : c) : String := String.join (toList x)
def join1 [Str α] (x : c) : String := String.join ((toList x).map Str.str)
/-- `split` on a regular expression of plain characters, which removes the
    trailing empty strings as Java's `String.split` does. The empty one splits
    a character above U+FFFF. -/
def split (s sep : String) (_ : sep ≠ "" := by decide) : Array String :=
  if s.isEmpty then #[""]
  else ((s.splitOn sep).reverse.dropWhile String.isEmpty).reverse.toArray
/-- `replace` of a string. The empty one is also between the halves of a
    character above U+FFFF. -/
def replace (s match_ replacement : String) (_ : match_ ≠ "" := by decide) : String :=
  replacement.intercalate (s.splitOn match_)

end Str'

end Clj

/-- Termination of recursion on `(rest xs)` or `(next xs)` under
    `(if-let [y (first xs)] ...)` and `(if-let [t (next xs)] ...)`. -/
macro_rules
  | `(tactic| decreasing_trivial) =>
    `(tactic| (have := Clj.count_rest_lt ‹Clj.first _ = some _›; simp_all <;> omega))
macro_rules
  | `(tactic| decreasing_trivial) =>
    `(tactic| (have := Clj.count_next_lt ‹Clj.next _ = some _›; simp_all <;> omega))
macro_rules
  | `(tactic| decreasing_trivial) =>
    `(tactic| (simp only [Clj.first_eq, Clj.rest_eq, Clj.toList_list] at *; exact Clj.sizeOf_tail_lt ‹_›))
macro_rules
  | `(tactic| decreasing_trivial) => `(tactic| exact Clj.sizeOf_next_lt ‹_›)
macro_rules
  | `(tactic| decreasing_trivial) => `(tactic| (simp_all <;> omega))

/-- `clj_checks N` defines, in the current namespace, the functions that the
    namespace `N` holds. The code generated for the block that says so holds
    the models that `leanfran.typed/check` runs. -/
elab "clj_checks " ns:ident : command => do
  let names := (← Lean.getEnv).constants.fold (init := #[]) fun acc n c =>
    if n.getPrefix == ns.getId && c.isDefinition then acc.push n else acc
  for n in names.qsort (·.toString < ·.toString) do
    Lean.Elab.Command.elabCommand (← `(def $(Lean.mkIdent (.mkSimple n.getString!)) := @$(Lean.mkCIdent n)))

/-- `clj_optional cs clj_else es clj_end` elaborates the commands `cs`, or `es`
    when one of `cs` has an error, which is not reported. -/
elab "clj_optional" cs:command* "clj_else" es:command* "clj_end" : command => do
  let before ← get
  let options := Lean.Elab.async.set (← Lean.getOptions) false
  let ok ← try
      Lean.Elab.Command.withScope (fun scope => {scope with opts := options}) do
        for c in cs do Lean.Elab.Command.elabCommand c
      pure !(← get).messages.hasErrors
    catch _ => pure false
  unless ok do
    set before
    for e in es do Lean.Elab.Command.elabCommand e
