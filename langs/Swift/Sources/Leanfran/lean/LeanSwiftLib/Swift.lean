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

instance [Fixed α] : Arithmetic α := ⟨add, sub, mul, div⟩
instance : Arithmetic Float :=
  ⟨fun x y => .ok (x + y), fun x y => .ok (x - y), fun x y => .ok (x * y), fun x y => .ok (x / y)⟩
instance : Arithmetic Float32 :=
  ⟨fun x y => .ok (x + y), fun x y => .ok (x - y), fun x y => .ok (x * y), fun x y => .ok (x / y)⟩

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

end Swift
