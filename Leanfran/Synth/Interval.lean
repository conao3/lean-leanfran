import Std.Data.HashMap

namespace Leanfran.Synth

/-- The integers from `lo` to `hi`. -/
structure Interval where
  lo : Int
  hi : Int
  deriving BEq, DecidableEq, Hashable, Inhabited, Repr

namespace Interval

def signedBounds (w : Nat) : Interval := ⟨-(2 ^ (w - 1)), 2 ^ (w - 1) - 1⟩
def unsignedBounds (w : Nat) : Interval := ⟨0, 2 ^ w - 1⟩

def int8Bounds : Interval := signedBounds 8
def int16Bounds : Interval := signedBounds 16
def int32Bounds : Interval := signedBounds 32
def int64Bounds : Interval := signedBounds 64
def int128Bounds : Interval := signedBounds 128
def uint8Bounds : Interval := unsignedBounds 8
def uint16Bounds : Interval := unsignedBounds 16
def uint32Bounds : Interval := unsignedBounds 32
/-- Neither database holds a string of 2^31 bytes. -/
def strLenBounds : Interval := ⟨0, 2 ^ 31 - 1⟩

def const (n : Int) : Interval := ⟨n, n⟩
def contains (a : Interval) (n : Int) : Bool := a.lo ≤ n && n ≤ a.hi
def containsZero (a : Interval) : Bool := a.contains 0
/-- Whether `a` lies in `b`. -/
def within (a b : Interval) : Bool := b.lo ≤ a.lo && a.hi ≤ b.hi
def fitsSigned (a : Interval) (w : Nat) : Bool := a.within (signedBounds w)
def fitsUnsigned (a : Interval) (w : Nat) : Bool := a.within (unsignedBounds w)
def isConst? (a : Interval) : Option Int := if a.lo == a.hi then some a.lo else none

def join (a b : Interval) : Interval := ⟨min a.lo b.lo, max a.hi b.hi⟩

/-- The smallest interval with all the values, or 0 for none. -/
def hull : List Int → Interval
  | [] => const 0
  | n :: ns => ns.foldl (fun acc n => acc.join (const n)) (const n)

def add (a b : Interval) : Interval := ⟨a.lo + b.lo, a.hi + b.hi⟩
def sub (a b : Interval) : Interval := ⟨a.lo - b.hi, a.hi - b.lo⟩
def mul (a b : Interval) : Interval := hull [a.lo * b.lo, a.lo * b.hi, a.hi * b.lo, a.hi * b.hi]
def neg (a : Interval) : Interval := ⟨-a.hi, -a.lo⟩
def intMin (a b : Interval) : Interval := ⟨min a.lo b.lo, min a.hi b.hi⟩
def intMax (a b : Interval) : Interval := ⟨max a.lo b.lo, max a.hi b.hi⟩

/-- The divisors at which a quotient that rounds monotonically takes its extreme values, and 0. -/
private def extremeDivisors (b : Interval) : List Int := [b.lo, b.hi, -1, 0, 1].filter b.contains

/-- For divisors of one sign the quotient is monotone in each operand, so the corners bound it. -/
private def quotient (div : Int → Int → Int) (a b : Interval) : Interval :=
  hull ((extremeDivisors b).flatMap fun d => [div a.lo d, div a.hi d])

def tdiv : Interval → Interval → Interval := quotient Int.tdiv
def ediv : Interval → Interval → Interval := quotient Int.ediv

/-- The largest absolute value of a remainder by a divisor other than 0. -/
private def maxRemainder (b : Interval) : Int := max 0 (max b.lo.natAbs b.hi.natAbs - 1 : Int)

/-- The remainder has the sign of the dividend, and its absolute value is not larger. -/
def tmod (a b : Interval) : Interval :=
  let m := maxRemainder b
  let r : Interval := ⟨max (min a.lo 0) (-m), min (max a.hi 0) m⟩
  if b.containsZero then r.join a else r

def emod (a b : Interval) : Interval :=
  let r : Interval := ⟨0, maxRemainder b⟩
  if b.containsZero then r.join a else r

def wrapBounds (w : Nat) (signed : Bool) : Interval := if signed then signedBounds w else unsignedBounds w

def wrap (a : Interval) (w : Nat) (signed : Bool) : Interval :=
  let bounds := wrapBounds w signed
  if a.within bounds then a else bounds

end Interval

end Leanfran.Synth
