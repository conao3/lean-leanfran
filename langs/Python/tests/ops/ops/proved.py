from leanfran import Nat
from leanfran.verify import model
from ops.shapes import Item
from ops.spec import spec


@model(refines=spec.startsWithOne)
def starts_with_one(xs: list[int]) -> bool:
    return len(xs) > 0 and xs[0] == 1


@model(refines=spec.half)
def half(n: Nat) -> Nat:
    i = 0
    while 2 * (i + 1) <= n:
        i += 1
    return i


@model(ensures={"positive": spec.positive})
def above(r: int, x: int) -> int:
    if r == 0:
        raise ValueError("r")
    return x + r // r


@model(refines=spec.smaller)
def smaller(i: Item, j: Item) -> bool:
    return i.n - i.m < j.n - j.m
