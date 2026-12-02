from leanfran import lean
from leanfran.verify import model

spec = lean(
    "spec",
    """
def invertSpec (x : Bool) : Bool := !x
""",
)


@model(refines=spec.invertSpec)
def invert(x: bool) -> bool:
    return not x
