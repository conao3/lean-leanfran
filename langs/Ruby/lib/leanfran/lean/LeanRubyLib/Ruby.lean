namespace Ruby

inductive Exc where
  | divisionByZero
  | indexOutOfBounds
  | range
  | thrown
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

def div (x y : Int) : M Int :=
  if y == 0 then .error .divisionByZero else .ok (x.fdiv y)

def rem (x y : Int) : M Int :=
  if y == 0 then .error .divisionByZero else .ok (x.fmod y)

def branch (b : Bool) (yes no : Unit → M α) : M α :=
  if b then yes () else no ()

def get (xs : Array α) (i : Int) : M α :=
  let j := if i < 0 then i + xs.size else i
  if j < 0 then .error .indexOutOfBounds else
    match xs[j.toNat]? with
    | some v => .ok v
    | none => .error .indexOutOfBounds

def length (s : String) : Int := s.length

def atChar (s : String) (i : Int) : M String :=
  String.singleton <$> get s.toList.toArray i

def slice (s : String) (start count : Int) : M String :=
  let i := if start < 0 then start + s.length else start
  if i < 0 || i > (s.length : Int) || count < 0 then .error .indexOutOfBounds
  else .ok (String.ofList ((s.toList.drop i.toNat).take count.toNat))

def nat (x : Int) : M Nat := if x < 0 then .error .range else .ok x.toNat

def int8 (x : Int) : M Int8 :=
  if -(2 ^ (8 - 1)) ≤ x ∧ x < 2 ^ (8 - 1) then .ok (Int8.ofInt x) else .error .range

def uint8 (x : Int) : M UInt8 :=
  if 0 ≤ x ∧ x < 2 ^ 8 then .ok (UInt8.ofNat x.toNat) else .error .range

def int16 (x : Int) : M Int16 :=
  if -(2 ^ (16 - 1)) ≤ x ∧ x < 2 ^ (16 - 1) then .ok (Int16.ofInt x) else .error .range

def uint16 (x : Int) : M UInt16 :=
  if 0 ≤ x ∧ x < 2 ^ 16 then .ok (UInt16.ofNat x.toNat) else .error .range

def int32 (x : Int) : M Int32 :=
  if -(2 ^ (32 - 1)) ≤ x ∧ x < 2 ^ (32 - 1) then .ok (Int32.ofInt x) else .error .range

def uint32 (x : Int) : M UInt32 :=
  if 0 ≤ x ∧ x < 2 ^ 32 then .ok (UInt32.ofNat x.toNat) else .error .range

def int64 (x : Int) : M Int64 :=
  if -(2 ^ (64 - 1)) ≤ x ∧ x < 2 ^ (64 - 1) then .ok (Int64.ofInt x) else .error .range

def uint64 (x : Int) : M UInt64 :=
  if 0 ≤ x ∧ x < 2 ^ 64 then .ok (UInt64.ofNat x.toNat) else .error .range

end Ruby
