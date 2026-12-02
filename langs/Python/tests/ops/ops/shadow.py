"""Functions that use a name of the module in place of a builtin; the docstring is the message."""
# ruff: noqa

from leanfran.verify import model


def len(x):
    return 42


def range(n):
    return [50]


def rebind():
    global later

    def later(x):
        return 7


@model()
def later(x: int) -> int:
    return x


@model()
def abs(x: int) -> int:
    return 7


@model()
def length(xs: list[int]) -> int:
    """unsupported call (only len, abs, min, max, sum and @model functions of the module)"""
    return len(xs)


@model()
def loop(x: int) -> int:
    """unsupported call (only len, abs, min, max, sum and @model functions of the module)"""
    for i in range(3):
        x += i
    return x


@model()
def rebound(x: int) -> int:
    """a function of the module assigns the global name later"""
    return later(x)


@model()
def own(x: int) -> int:
    return abs(x)
