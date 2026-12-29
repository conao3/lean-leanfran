namespace Contract

abbrev Label := String
structure Row where
  label : Label
  active : Bool
  count : Nat
  delta : Int

inductive Choice where
  | empty
  | row (value : Row)

structure Ticket where
  count : Nat
  positive : 0 < count
  limited : count ≤ 7
  allowed : count ≠ 4
  label : String
  short : label.length < 4

structure Impossible where
  n : Nat
  valid : ∀ m : Nat, m ≤ n

structure Envelope where
  payload : List Impossible

inductive Evidence where
  | accepted (n : Nat) (valid : ∀ m : Nat, m ≤ n)

abbrev Unbounded := { n : Nat // ∀ m : Nat, m ≤ n }

def envelope (x : Envelope) := x
def evidence (x : Evidence) := x
def unbounded (x : Option Unbounded) := x
/-- Return the row unchanged. -/
def record (x : Row) := x
def variant (x : Choice) := x
def containers (x : List (Array (Option UInt8))) := x
def nested (x : Option (Option Nat)) := x
abbrev MaybeNat := Option Nat
structure Patch where
  value : Option MaybeNat

def aliasResult (n : Nat) : Option MaybeNat := some (some n)
def patchValue (p : Patch) := p
def optionalUnit (x : Option Unit) := x
def finite (x : Fin 256) := x
def widths (x : UInt8) (y : Int8) (z : UInt64) (w : Int64) := (x, y, z, w)
def refined (x : { n : Nat // n < 5 }) := x
def checked (x : Ticket) := x
def undecidable (x : Impossible) := x
def higher (x : Nat → Nat) := x 3
def binary (payload : ByteArray) : IO ByteArray := pure payload
def basic (value : Nat) : BaseIO Nat := pure value
end Contract
