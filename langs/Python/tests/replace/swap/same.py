from leanfran import lean
from leanfran.verify import model

local = lean(
    "local",
    """
@[noinline] def inc (x : Int) : Int := x + 1

def incTwice (x : Int) : Int := inc (inc x)
""",
)


@model(refines=local.inc)
def inc(x: int) -> int:
    return x + 1
