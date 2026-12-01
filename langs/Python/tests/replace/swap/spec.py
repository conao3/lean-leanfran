from leanfran import lean
from swap.shapes import Deep, Point, Small

spec = lean(
    "spec",
    r"""
@[noinline] def succ (x : Int) : Int := x + 1

def succTwice (x : Int) : Int := succ (succ x)

def succAll (xs : List Int) : List Int := xs.map succ

@[noinline] def ten : Nat := 10

def tenTwice : Nat := ten + ten

@[noinline] def keep (p : Point) : Point := p

def keepTwice (p : Point) : Point := keep (keep p)

@[noinline] def pair (p : Int × Bool) (f : Float) : Bool × Float := (!p.2, f)

@[noinline] def same (x : Option Int) : Option Int := x

@[noinline] def small (s : Small) : Small := s

def smallTwice (s : Small) : Small := small (small s)

structure Bounded where
  x : Int
  ok : succ x ≤ 10

def bounded (b : Bounded) : Int := b.x

@[noinline] def ofOption (_x : Option (Option Int)) : Int := 1

@[noinline] def ofUnit (x : Option Unit) : Bool := x.isSome

@[noinline] def ofInt (x : Int) : Int := x

@[noinline] def ofTuple (t : Int × Int × Int) : Int := t.1

@[noinline] def ofDeep (d : Deep) : Int := d.path.1

@[noinline] def limited (x : Int) : Int := x

@[noinline] def wrapped (x : Int) : Int := x

@[noinline] def keyword (x : Int) : Int := x

@[noinline] def failing (x : Int) : Int := x

@[noinline] def length (xs : List Int) : Int := xs.length

def lengthAfter (xs : List Int) : Int := length xs + length (1 :: xs)

def anyInt (_x : Int) : Bool := true

def succ.spec (x : Int) : Int := x
""",
    models=[Point, Small, Deep],
)
