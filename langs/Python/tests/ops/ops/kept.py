"""Functions whose translation `test_operations` runs on the values of their parameter types."""

from leanfran import Nat
from leanfran.verify import model
from ops.shapes import Item


@model()
def arithmetic(x: int, y: int) -> list[int]:
    return [x + y, x - y, x * y, -x, abs(x), min(x, y), max(x, y)]


@model()
def floor_division(x: int, y: int) -> tuple[int, int]:
    return (x // y, x % y)


@model()
def compare_int(x: int, y: int) -> list[bool]:
    return [x == y, x != y, x < y, x <= y, x > y, x >= y]


@model()
def compare_bool(x: bool, y: bool) -> list[bool]:
    return [x == y, x != y, x < y, x <= y, x > y, x >= y, min(x, y), max(x, y), not x, x and y, x or y]


@model()
def arithmetic_float(x: float, y: float) -> list[float]:
    return [x + y, x - y, x * y, -x, min(x, y), max(x, y)]


@model()
def compare_float(x: float, y: float) -> list[bool]:
    return [x == y, x != y, x < y, x <= y, x > y, x >= y]


@model()
def literals(x: float) -> list[float]:
    return [x, 0.0, -0.0, 0.1, 1e16, 1e22, 1e23, 5e-324, 3e-324, 2.5e-324, 2.2250738585072014e-308, 1e400]


@model()
def large_literals(x: int) -> list[int]:
    return [x, 9007199254740993, -18446744073709551616]


@model()
def compare_list(x: list[int], y: list[int]) -> list[bool]:
    return [x == y, x != y, x < y, x <= y, x > y, x >= y, x == [], [] < y]


@model()
def compare_nested(x: list[list[int]], y: list[list[int]]) -> list[bool]:
    return [x == y, x < y, x >= y, [1] in x, [] not in y]


@model()
def compare_tuple(x: tuple[int, bool], y: tuple[int, bool]) -> list[bool]:
    return [x == y, x != y, x in [y]]


@model()
def compare_option(x: int | None, y: int | None) -> list[bool]:
    return [x == y, x != y, x == None, x == 1, x in [y, None], 1 in [x]]


@model()
def compare_option_float(x: float | None, y: float | None) -> list[bool]:
    return [x == y, x != y, x == 0.0]


@model()
def member(x: int, xs: list[int]) -> tuple[bool, bool]:
    return (x in xs, x not in xs)


@model()
def index(xs: list[int], i: int) -> int:
    return xs[i]


@model()
def lengths(xs: list[int], ys: list[list[int]]) -> list[int]:
    return [len(xs), len(ys), sum(xs), len(xs + xs), len([])]


@model()
def comprehensions(xs: list[int], n: Nat) -> list[list[int]]:
    return [[x * 2 for x in xs if x > 0 if x != 2], [n + i for i in range(-n, 3)], [xs for xs in xs]]


@model()
def lazy_and(x: int) -> bool:
    return x != 0 and 10 // x > 1


@model()
def lazy_or(x: int, y: int) -> bool:
    return x == 0 or 10 // x > 1 or y // (x - 1) == 0


@model()
def lazy_chain(x: int, y: int) -> bool:
    return 0 < x < 10 // x != y % (x - 1)


@model()
def lazy_choice(xs: list[int], i: int) -> int:
    return xs[i] if 0 <= i < len(xs) else 7 % i


@model()
def operand_order(xs: list[int], i: int) -> bool:
    return xs[i] in [1 // i]


@model()
def argument_order(xs: list[int], i: int) -> int:
    return max(xs[i], 1 // i)


@model()
def reassigned(x: int, n: Nat) -> int:
    x = max(x, 0)
    while n > 3:
        n -= 2
        x += n
    n *= 10
    return x + n


@model()
def loop_variable(xs: list[int], x: int) -> int:
    for x in xs:  # noqa: PLR1704
        if x < 0:
            break
    return x


@model()
def loop_variable_assigned(xs: list[int]) -> int:
    total = 0
    for x in xs:
        if x < 0:
            x = 100
        total += x
    return total


@model()
def nested_loops(xs: list[int]) -> int:
    total = 0
    for i in xs:
        for i in range(3):
            if i == 2:
                continue
            total += i
        total += i * 10
    return total


@model()
def while_return(x: int) -> int:
    i = 0
    while True:
        i += 1
        if i * i > abs(x) or i == 9:
            return i


@model()
def while_fails(xs: list[int]) -> int:
    i = 0
    while xs[i] != 0:
        i += 1
    return i


@model()
def exceptions(x: int, s: str) -> int:
    if x == 0:
        raise ValueError("zero")
    if x == 1:
        raise ValueError(f"{x} is {s!r}")
    if x == 2:
        raise ArithmeticError(s)
    if x == -1:
        raise KeyError("minus one")
    if x < 0:
        raise IndexError
    if x < 100:
        raise ZeroDivisionError("small") from None
    if x < 9007199254740992:
        raise AssertionError
    return x


@model()
def no_return(x: int) -> int | None:
    if x > 0:
        return x


@model()
def no_value(x: int) -> None:
    if x // 1 > 0:
        return


@model()
def swapped(x: int, y: int) -> tuple[int, int, int]:
    a, b = x, y
    a, b = b, a
    c, c = a, b  # noqa: PLW0128
    return (a, b, c)


@model()
def triple(t: tuple[int, int, int]) -> tuple[int, int]:
    a, b, c = t
    return (t[2] + a, b * 2 + c)


@model()
def appended(xs: list[int]) -> list[list[int]]:
    out: list[list[int]] = []
    row = [0]
    for x in xs:
        row = row + [x]
        row.append(x)
        row += [x, 1]
        out.append(row)
        row = []
    return out


@model()
def names(true: bool, none: int | None, some: int, decide: int, Py: int, _: int) -> tuple[bool, int | None, int]:
    return (True if some < decide else true, None, Py // 1 + _)


@model()
def callee(n: Nat, x: int) -> int:
    return n + x // 2


@model()
def caller(xs: list[int], n: Nat) -> int:
    return callee(n, 3) + callee(len(xs) + 2 * n, -3) + callee(abs(-5), 0)


@model()
def compare_bools(x: list[bool], y: list[bool]) -> list[bool]:
    return [x == y, x < y, x <= y, x > y, x >= y, True in x]


@model()
def compare_texts(x: list[str], y: list[str]) -> list[bool]:
    return [x == y, x < y, x <= y, x > y, x >= y, "😀" in x]


@model()
def compare_none_items(x: list[int | None], y: list[int | None]) -> list[bool]:
    return [x == y, x != y, None in x, 1 not in y]


@model()
def member_pair(x: int, b: bool, xs: list[tuple[int, bool]]) -> list[bool]:
    return [(x, b) in xs, xs == [(x, b)]]


@model()
def augmented(x: int, y: int) -> int:
    z = x
    z += 3
    z -= y
    z *= 5
    z %= y
    z //= y
    return z


@model()
def augmented_text(s: str, n: Nat) -> str:
    out = ""
    for _ in range(n):
        out += s
    s += out
    return s


@model()
def augmented_float(xs: list[float], x: float) -> float:
    for y in xs:
        x += y
        x *= 2.0
        x -= 1.0
    return x


@model()
def fields(i: Item, j: Item) -> list[bool]:
    return [
        i.n - i.m < j.n - j.m,
        i.x - i.n == j.m,
        min(i.n - i.m, i.n) == i.m - i.n,
        [i.n - i.m] < [j.n],
        i.pair[1] - j.pair[1] < i.pair[1] - i.pair[1],
        i.least == 2,
        i.least == j.least,
        i.ratio < j.ratio,
        i.xs == j.xs,
        (i.n - i.m) // 2 < 0,
    ]


@model()
def field_items(i: Item) -> int:
    total = 0
    for x in i.xs:
        total = x - 5
    return total + (i.xs[0] - i.xs[1]) * 100 + sum([x - 9 for x in i.xs]) + sum(i.xs)


@model()
def field_values(i: Item) -> tuple[int | None, tuple[int, int]]:
    return (i.least, i.pair)
