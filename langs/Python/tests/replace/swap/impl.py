import functools

from leanfran import Nat
from leanfran.verify import model
from swap.shapes import Deep, Point, Small
from swap.spec import spec


@model(refines=spec.succ)
def succ(x: int) -> int:
    return x + 1


@model(refines=spec.ten)
def ten() -> int:
    return 10


@model(refines=spec.keep)
def keep(p: Point) -> Point:
    return p


@model(refines=spec.pair)
def pair(p: tuple[int, bool], f: float) -> tuple[bool, float]:
    return (not p[1], f)


@model(refines=spec.same)
def same(x: int | None) -> int | None:
    return x


@model(refines=spec.small)
def small(s: Small) -> Small:
    return s


@model(refines=spec.ofUnit)
def of_unit(x: None) -> bool:
    return True


@model(refines=spec.ofOption)
def of_option(x: int | None) -> int:
    return 1


@model(refines=spec.ofInt)
def of_nat(n: Nat) -> int:
    return n


@model(refines=spec.ofTuple)
def of_tuple(t: tuple[int, int, int]) -> int:
    return t[0]


@model(refines=spec.ofDeep)
def of_deep(d: Deep) -> int:
    return d.path[0]


@model(refines=spec.limited, requires=spec.anyInt)
def limited(x: int) -> int:
    return x


@functools.cache
@model(refines=spec.wrapped)
def wrapped(x: int) -> int:
    return x


@model(refines=spec.keyword)
def keyword(*, x: int) -> int:
    return x


@model(refines=spec.failing)
def failing(x: int) -> int:
    return x


@model(refines=spec.length)
def length(xs: list[int]) -> int:
    return len(xs)
