from leanfran import lean
from ops.shapes import Item

spec = lean(
    "spec",
    r"""
def startsWithOne (xs : List Int) : Bool := xs.head? == some 1

def half (n : Nat) : Nat := n / 2

def positive (_r x r : Int) : Bool := x < r

def smaller (i j : Item) : Bool := decide ((i.n : Int) - i.m < j.n - j.m)
""",
    models=[Item],
)

wrong = lean(
    "wrong",
    r"""
def reflexive (_x : Float) : Bool := true

def negated (x : Float) : Float := -x

def finite (x : Float) : Bool := x == x

def same (x : Int64) : Int64 := x

def halved (n : Nat) : Nat := n / 2

def rounded (x : Int) : Int := x

def is63 (_x : Int) : Bool := false

def doubled : Nat → Nat
  | 0 => 0
  | n + 1 => doubled n + 2

def isTop (_x : UInt64) : Bool := false

def above (x : Int) : Int := if x > 0 then 1 else 0

def equal (xs : List Float) : Bool := xs == xs

def count (xs : List Int) : Nat := xs.length

def none (_xs : List (List Int)) : Bool := false

def larger (x y : Float) : Float := if x ≤ y then y else x
""",
)
