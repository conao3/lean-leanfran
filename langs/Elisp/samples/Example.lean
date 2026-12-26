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

end Example
