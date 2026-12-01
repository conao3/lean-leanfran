"""Functions that differ from their specifications only at boundary values, and functions that do not differ."""

from leanfran import Nat
from leanfran.types import Int64, UInt64
from leanfran.verify import model
from ops.spec import wrong


@model(refines=wrong.reflexive)
def nan(x: float) -> bool:
    return x == x  # noqa: PLR0124


@model(refines=wrong.negated)
def zero(x: float) -> float:
    return 0.0 - x


@model(refines=wrong.finite)
def infinity(x: float) -> bool:
    return x - x == 0.0


@model(refines=wrong.larger)
def zeros(x: float, y: float) -> float:
    return max(x, y)


@model(refines=wrong.same)
def through_float(x: Int64) -> Int64:
    return int(float(x)) if abs(x) < 2**63 - 2000 else x


@model(refines=wrong.halved)
def halved(n: Nat) -> Nat:
    return int(n / 2)


@model(refines=wrong.rounded)
def rounded(x: int) -> int:
    return round(x * 1.0)


@model(refines=wrong.is63)
def is_63(x: int) -> bool:
    return x == 2**63


@model(refines=wrong.isTop)
def top(x: UInt64) -> bool:
    return x == 2**64 - 1


@model(refines=wrong.above)
def truth(x: int) -> int:
    return x > 0


@model(refines=wrong.equal)
def identical(xs: list[float]) -> bool:
    return xs == xs  # noqa: PLR0124


@model(refines=wrong.count)
def cleared(xs: list[int]) -> Nat:
    xs.clear()
    return 0


@model(refines=wrong.count)
def distinct(xs: list[int]) -> Nat:
    return len(set(xs))


@model(refines=wrong.none)
def same_object(xs: list[list[int]]) -> bool:
    return any(a is b for i, a in enumerate(xs) for b in xs[:i])


@model(refines=wrong.none)
def equal_object(xs: list[list[int]]) -> bool:
    return any(a == b and a is not b for i, a in enumerate(xs) for b in xs[:i])


@model(refines=wrong.doubled)
def doubled(n: Nat) -> Nat:
    return n * 2


@model(refines=wrong.doubled)
def looped(n: Nat) -> Nat:
    total = 0
    for _ in range(n):
        total += 2
    return total
