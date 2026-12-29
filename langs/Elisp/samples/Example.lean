namespace Example

structure Point where
  x : Int
  visible : Bool
  label : String

inductive Tree where
  | empty
  | leaf (value : Nat)
  | fork (left right : Tree)

def score : Tree → Nat
  | .empty => 0
  | .leaf n => n
  | .fork a b => score a + score b

def move (p : Point) (delta : Int) : Point :=
  { x := p.x + delta, visible := !p.visible, label := p.label ++ "!" }

def total (xs : List Nat) : Nat := xs.foldl (· + ·) 0
def offsets (xs : List Nat) (delta : Nat) := xs.map (· + delta)
def square (x : Nat) := x * x
def sub (x y : Nat) := x - y
def div (x y : Int) := x / y
def rem (x y : Int) := x % y
def length (s : String) := s.length
def quote (s : String) := "λ\n\t\"\\" ++ s
def bigger (x y : Nat) := decide (x > y)
def choose (ok : Bool) (n : Nat) := if ok then Tree.leaf n else Tree.empty

def count (xs : List Bool) := xs.length
def reverse (xs : List String) := xs.reverse
def power (n : Nat) := 2 ^ n
def quotient (n d : Nat) := n / d
def residue (n d : Nat) := n % d
def magnitude (n : Int) := n.natAbs
def signed (n : Nat) : Int := -(n : Int)
def literal : Nat := 1234567890123456789012345678901234567890

structure Flag where
  enabled : Bool

def toggle (x : Flag) : Flag := ⟨!x.enabled⟩

inductive Color where
  | red | blue

def flip : Color → Color
  | .red => .blue
  | .blue => .red

inductive Token where
  | value (n : Nat)

def token (n : Nat) := Token.value n
def readToken : Token → Nat
  | .value n => n

@[noinline] private def twice (f : Nat → Nat) (n : Nat) := f (f n)
def advance (step n : Nat) := twice (· + step) n

def compose : Nat → (Nat → Nat) → Nat → Nat
  | 0, k, x => k x
  | n + 1, k, x => compose n (fun y => k (y + n)) x
def composed (n x : Nat) := compose n (· * 2) x

def describe (n : Nat) (x : Int) (ok : Bool) := s!"{n} {x} {ok}"
def gcd (a b : Nat) := Nat.gcd a b
def log2 (n : Nat) := Nat.log2 n
def tdiv (x y : Int) := x.tdiv y
def tmod (x y : Int) := x.tmod y
def fdiv (x y : Int) := x.fdiv y
def fmod (x y : Int) := x.fmod y
def bits (a b : Nat) := [a &&& b, a ||| b, a ^^^ b, a <<< b, a >>> b]
def split : Int → Nat
  | .ofNat n => n
  | .negSucc n => n + 100

def before (a b : String) := decide (a < b)
def bytes (s : String) := s.utf8ByteSize
def join (xs : List String) := ", ".intercalate xs
def symbols := "🙂\x01\x7f\u0085é"

def sumUntil (xs : List Nat) : Nat := Id.run do
  let mut sum := 0
  for x in xs do
    if x == 5 then continue
    if x == 9 then break
    sum := sum + x
  return sum

inductive Mix where
  | none
  | mixed (first : Bool) (n : Nat) (last : Bool)
  | text (s : String)

def mix : Mix → Mix
  | .none => .mixed true 3 false
  | .mixed a n b => .mixed b (n + 1) a
  | .text s => .text (s ++ s)

structure Config where
  name : String
  ports : List Nat
  limits : Option (Nat × Nat)
  active : Bool
  hidden : Bool

def update (c : Config) : Config :=
  { c with ports := c.ports.mergeSort, active := c.hidden, hidden := !c.active }

/-- Return the next byte, wrapping at 255. -/
def nextByte (x : UInt8) := x + 1
def subWord (x : UInt16) := x - 1
def shiftWord (x : UInt32) := (x <<< 35) ^^^ x
def mulWord (x : UInt64) := x * 3
def flipWord (x : USize) := ~~~x
def addSigned (x : Int8) := x + 1
def negSigned (x : Int16) := -x
def shiftSigned (x : Int32) := x >>> 33
def divSigned (x y : Int64) := x / y
def widenSigned (x : ISize) := x.toInt
def code (c : Char) := c.toNat
def doubleFloat (x : Float) := x + x
def keepUnit (x : Unit) := x
def index (x : Fin 5) := x.val
def maybeFlag (x : Option Bool) := x
def outcome (x : Except String (Nat × Bool)) := x
def appendIndex (xs : Array Int8) := (xs.map fun x => x + 1).push (Int8.ofNat xs.size)
def appendByte (xs : ByteArray) := xs.push xs.size.toUInt8

structure Interval where
  lo : Nat
  hi : Nat
  ordered : lo ≤ hi

def span (r : Interval) := r.hi - r.lo
def positive (n : { n : Nat // n > 0 }) := n

mutual
  @[noinline] partial def ping (n acc : Nat) : Nat :=
    if n = 0 then acc else pong (n - 1) (acc + 2)
  @[noinline] partial def pong (n acc : Nat) : Nat :=
    if n = 0 then acc else ping (n - 1) (acc + 3)
end

end Example
