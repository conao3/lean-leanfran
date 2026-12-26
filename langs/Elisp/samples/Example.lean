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

end Example
