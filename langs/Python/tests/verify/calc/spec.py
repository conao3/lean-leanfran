from leanfran import lean

arith = lean("arith", "def half (n : Nat) : Nat := n / 2")

spec = lean(
    "spec",
    r"""
def clampSpec (x lo hi : Int) : Int := max lo (min hi x)

def ordered (_x lo hi : Int) : Bool := lo ≤ hi

def inRange (_x lo hi : Int) (r : Int) : Bool := lo ≤ r && r ≤ hi

@[noinline] def sumTo (n : Nat) : Nat := half (n * (n + 1))

def twice (n : Nat) : Nat := sumTo n + sumTo n
""",
    uses=["arith"],
)

lists = lean(
    "lists",
    r"""
def firstOr (xs : List Int) (d : Int) : Int := xs.headD d

def nonneg (_xs : List Int) (r : Int) : Bool := 0 ≤ r
""",
)

unmarked = lean("unmarked", "def answer : Nat := 42")
