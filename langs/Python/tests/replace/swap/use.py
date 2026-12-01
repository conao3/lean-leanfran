from leanfran import lean

use = lean(
    "use",
    r"""
def keepSum (x : Int) : Int := (LeanPythonEmbed.swap.spec.spec.keep ⟨x, some 2, [("a", true)]⟩).x + succ x
""",
    uses=["swap.spec:spec"],
)
