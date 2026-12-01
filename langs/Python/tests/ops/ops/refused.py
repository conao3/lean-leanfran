"""Functions that are not translated; the docstring is the message."""
# ruff: noqa

import functools

from leanfran import Nat
from leanfran.types import Int64
from leanfran.verify import model
from ops.shapes import Item, Loose


def wrapping(f):
    @functools.wraps(f)
    def wrapper(*args):
        return f(*args) + 1

    return wrapper


def adding(f):
    return lambda *args: f(*args) + 1


@model()
def takes_nat(n: Nat) -> int:
    return n


@model()
def default(x: int, y: int = 1) -> int:
    return x + y


@model()
def keyword(*, x: int) -> int:
    return x


@model()
def same(xs: list[int]) -> list[int]:
    return xs


@adding
@model()
def decorated(x: int) -> int:
    return x


@model()
def assertion(x: int) -> int:
    """assert does nothing under `python -O`; use `if` and `raise`"""
    assert x > 0
    return x


@model()
def equal_floats(xs: list[float], ys: list[float]) -> bool:
    """unsupported comparison Eq of list[float] and list[float]"""
    return xs == ys


@model()
def equal_pairs(x: float, y: float) -> bool:
    """unsupported comparison NotEq of tuple[float, float] and tuple[float, float]"""
    return (x, y) != (y, x)


@model()
def member_float(x: float, xs: list[float]) -> bool:
    """unsupported comparison In of float and list[float]"""
    return x in xs


@model()
def order_floats(xs: list[float], ys: list[float]) -> bool:
    """unsupported comparison LtE of list[float] and list[float]"""
    return xs <= ys


@model()
def order_pairs(x: tuple[int, int], y: tuple[int, int]) -> bool:
    """unsupported comparison Lt of tuple[int, int] and tuple[int, int]"""
    return x < y


@model()
def order_options(x: int | None, y: int | None) -> bool:
    """unsupported comparison Lt of int | None and int | None"""
    return x < y


@model()
def least_option(x: int | None, y: int | None) -> int | None:
    """unsupported call min(int | None, int | None)"""
    return min(x, y)


@model()
def equal_models(x: Item, y: Item) -> bool:
    """unsupported comparison Eq of Item and Item"""
    return x == y


@model()
def member_model(x: Item, xs: list[Item]) -> bool:
    """unsupported comparison In of Item and list[Item]"""
    return x in xs


@model()
def attribute(x: Loose) -> int:
    """Loose.x is not read from the field"""
    return x.x


@model()
def bool_and_int(x: bool, y: int) -> bool:
    """values of the types bool and int"""
    return x == y


@model()
def int_and_float(x: int, y: float) -> bool:
    """values of the types int and float"""
    return x == y


@model()
def add_bool(x: bool) -> int:
    """unsupported operator Add on bool and bool"""
    return x + x


@model()
def add_float(x: float) -> float:
    """unsupported operator Add on float and int"""
    return x + 1


@model()
def int_for_float(x: int) -> float:
    """a value of type int in place of float"""
    return x


@model()
def bool_for_int(x: int) -> int:
    """a value of type bool in place of int"""
    return x > 0


@model()
def subtract_lists(xs: list[int], ys: list[int]) -> list[int]:
    """unsupported operator Sub on list[int] and list[int]"""
    return xs - ys


@model()
def negate_list(xs: list[int]) -> list[int]:
    """unsupported unary operator USub on list[int]"""
    return -xs


@model()
def truth(xs: list[int]) -> int:
    """a condition of type list[int]"""
    return 1 if xs else 0


@model()
def operand(x: int, y: int) -> int:
    """a condition of type int"""
    return x or y


@model()
def negated(x: int) -> bool:
    """unsupported unary operator Not on int"""
    return not x


@model()
def identity(x: int | None) -> bool:
    """unsupported comparison Is of int | None and None"""
    return x is None


@model()
def power(x: int, y: int) -> int:
    """unsupported operator Pow on int and int"""
    return x**y


@model()
def shift(x: int, y: int) -> int:
    """unsupported operator LShift on int and int"""
    return x << y


@model()
def divide(x: float, y: float) -> float:
    """unsupported operator Div on float and float"""
    return x / y


@model()
def floor_float(x: float, y: float) -> float:
    """unsupported operator FloorDiv on float and float"""
    return x // y


@model()
def sum_start(xs: list[int]) -> int:
    """unsupported call sum(list[int], int)"""
    return sum(xs, 10)


@model()
def sum_float(xs: list[float]) -> float:
    """unsupported call sum(list[float])"""
    return sum(xs)


@model()
def abs_float(x: float) -> float:
    """unsupported call abs(float)"""
    return abs(x)


@model()
def least_list(xs: list[int], ys: list[int]) -> list[int]:
    """unsupported call min(list[int], list[int])"""
    return min(xs, ys)


@model()
def no_arguments(x: int) -> int:
    """unsupported call len()"""
    return x + len()


@model()
def rounded(x: float) -> int:
    """unsupported call (only len, abs, min, max, sum and @model functions of the module)"""
    return round(x)


@model()
def converted(x: float) -> int:
    """unsupported call (only len, abs, min, max, sum and @model functions of the module)"""
    return int(x)


@model()
def ordered(xs: list[int]) -> list[int]:
    """unsupported call (only len, abs, min, max, sum and @model functions of the module)"""
    return sorted(xs)


@model()
def stepped(x: int) -> int:
    """range with a step is not supported"""
    for x in range(10, 0, -3):
        pass
    return x


@model()
def sliced(xs: list[int]) -> list[int]:
    """unsupported expression Slice"""
    return xs[1:]


@model()
def tuple_outside(t: tuple[int, int]) -> int:
    """the index of a tuple of 2 elements is not a literal from 0 to 1"""
    return t[2]


@model()
def tuple_negative(t: tuple[int, int]) -> int:
    """the index of a tuple of 2 elements is not a literal from 0 to 1"""
    return t[-1]


@model()
def tuple_nested(t: tuple[int, tuple[int, int]]) -> tuple[int, int, int]:
    """a value of type tuple[int, tuple[int, int]] in place of tuple[int, int, int]"""
    return t


@model()
def unpacked(t: tuple[int, int, int]) -> int:
    """2 names for a value of type tuple[int, int, int]"""
    a, b = t
    return a + b


@model()
def mapping(x: dict[int, int]) -> int:
    """unsupported type dict[int, int]"""
    return x[0]


@model()
def members(x: set[int]) -> int:
    """unsupported type set[int]"""
    return len(x)


@model()
def many(*xs: int) -> bool:
    """unsupported parameter *xs: int"""
    return xs == 3


@model()
def options(**xs: int) -> bool:
    """unsupported parameter **xs: int"""
    return xs == 3


@model()
async def later(x: int) -> int:
    """not a `def` statement"""
    return x


@model()
@wrapping
def wrapped(x: int) -> int:
    """a decorator below @model wraps the function"""
    return x


def outer(f):
    @model()
    def inner(x: int) -> int:
        """the function uses f of an outer function"""
        return f(x)

    return inner


outer(abs)


@model()
def recursive(n: Nat) -> int:
    """a recursive call, which Python ends at its recursion limit"""
    return 0 if n == 0 else recursive(n - 1)


@model()
def mutual(n: Nat) -> int:
    """a recursive call, which Python ends at its recursion limit"""
    return mutual_other(n)


@model()
def mutual_other(n: Nat) -> int:
    """a recursive call, which Python ends at its recursion limit"""
    return mutual(n)


@model()
def call_negative(x: int) -> int:
    """a Nat argument that is not a literal, len(), abs(), a Nat parameter or a Nat field"""
    return takes_nat(x - 5)


@model()
def call_shadowed(n: Nat, xs: list[int]) -> list[int]:
    """a Nat argument that is not a literal, len(), abs(), a Nat parameter or a Nat field"""
    return [takes_nat(n) for n in xs]


@model()
def call_default(x: int) -> int:
    """default takes 2 positional arguments"""
    return default(x)


@model()
def call_keyword(x: int) -> int:
    """keyword takes 1 positional arguments"""
    return keyword(x)


@model()
def call_named(x: int) -> int:
    """keyword arguments are not supported"""
    return default(x, y=2)


@model()
def call_decorated(x: int) -> int:
    """unsupported call (only len, abs, min, max, sum and @model functions of the module)"""
    return decorated(x)


@model()
def call_local(len: int, xs: list[int]) -> int:
    """the local variable len is called"""
    return len(xs)


@model()
def call_item(xs: list[int]) -> list[int]:
    """the local variable abs is called"""
    return [abs(abs) for abs in xs]


@model()
def else_of_for(x: int) -> int:
    """unsupported else of a loop"""
    for i in range(3):
        x += i
    else:
        x += 100
    return x


@model()
def else_of_while(x: int) -> int:
    """unsupported else of a loop"""
    while x < 0:
        x += 1
    else:
        x += 100
    return x


@model()
def after_branch(x: int) -> int:
    """y is not assigned in this block before"""
    if x < 0:
        y = 1
    return y


@model()
def after_loop(xs: list[int]) -> int:
    """x is not assigned in this block before"""
    for x in xs:
        pass
    return x


@model()
def type_change(x: int) -> bool:
    """a value of type bool in place of int"""
    y = 1
    y = x == 2
    return y


@model()
def no_end(x: int) -> int:
    """the function can end without a return"""
    if x > 0:
        return 1


@model()
def raise_call(x: int) -> int:
    """raise with an argument that is not a constant, a str, bool or float variable or an f-string of them"""
    raise ValueError(1 // x)


@model()
def raise_number(x: int) -> int:
    """raise with an argument that is not a constant, a str, bool or float variable or an f-string of them"""
    raise KeyError(f"{x}")


@model()
def raise_again(x: int) -> int:
    """raise of a value that is not an exception class or a call of one"""
    raise


@model()
def raise_function(x: int) -> int:
    """raise of a value that is not an exception class or a call of one"""
    raise takes_nat(x)


@model()
def failing_item(xs: list[int]) -> list[int]:
    """a list comprehension must not fail"""
    return [1 // x for x in xs]


@model()
def failing_condition(xs: list[int]) -> list[int]:
    """a list comprehension must not fail"""
    return [x for x in xs if 1 // x > 0]


@model()
def update_parameter(xs: list[int]) -> int:
    """append only to a list created in the function"""
    xs.append(1)
    return len(xs)


@model()
def extend_parameter(xs: list[int]) -> int:
    """augmented assignment to an undefined local"""
    xs2: int = 0
    ys += xs
    return xs2


@model()
def alias_parameter(xs: list[int]) -> int:
    """an update in place of ys, which another name or value may refer to"""
    ys = xs
    ys.append(1)
    return len(xs)


@model()
def alias_extended(x: int) -> int:
    """an update in place of ys, which another name or value may refer to"""
    xs = [x]
    ys = xs
    ys += [1]
    return len(xs)


@model()
def alias_stored(x: int) -> list[list[int]]:
    """an update in place of row, which another name or value may refer to"""
    row = [x]
    rows = [row]
    row.append(2)
    return rows


@model()
def alias_next_round(x: int) -> list[list[int]]:
    """an update in place of row, which another name or value may refer to"""
    row = [x]
    rows: list[list[int]] = []
    for i in range(2):
        row.append(i)
        rows.append(row)
    return rows


@model()
def alias_tuple(x: int) -> int:
    """an update in place of xs, which another name or value may refer to"""
    xs = [x]
    t = (xs, 1)
    xs.append(3)
    return len(t[0])


@model()
def alias_item(x: int) -> list[list[int]]:
    """an update in place of row, which another name or value may refer to"""
    row = [x]
    rows = [row for i in range(2)]
    row.append(3)
    return rows


@model()
def alias_element(rows: list[list[int]]) -> int:
    """an update in place of row, which another name or value may refer to"""
    row = rows[0]
    row.append(3)
    return len(rows[0])


@model()
def alias_choice(xs: list[int], c: bool) -> int:
    """an update in place of ys, which another name or value may refer to"""
    ys = xs if c else [1]
    ys.append(3)
    return len(xs)


@model()
def alias_result(x: int) -> int:
    """an update in place of xs, which another name or value may refer to"""
    xs = [x]
    ys = same(xs)
    xs.append(3)
    return len(ys)


@model()
def alias_field(x: Item) -> int:
    """an update in place of xs, which another name or value may refer to"""
    xs = x.xs
    xs.append(3)
    return len(x.xs)


@model()
def alias_loop(x: int) -> int:
    """an update in place of xs, which another name or value may refer to"""
    xs = [x]
    ys = [x]
    for i in range(x):
        xs.append(i)
        if i > 3:
            ys = xs
            break
    xs.append(1)
    return len(ys)


@model()
def update_in_loop(x: int) -> int:
    """an update of xs in a loop over it"""
    xs = [x]
    for y in xs:
        xs.append(y)
    return len(xs)


@model()
def extend_in_loop(x: int) -> int:
    """an update of xs in a loop over it"""
    xs = [x]
    for y in xs:
        xs += [y]
    return len(xs)


@model()
def constant(x: int) -> bool:
    """unsupported constant 1j"""
    return 1j == 1j


@model()
def debug(x: int) -> bool:
    """unknown name __debug__"""
    return __debug__


@model()
def true(x: int) -> bool:
    """the name true is used by the translation"""
    return x > 0


class Group:
    @staticmethod
    @model()
    def decide(x: bool) -> bool:
        """the name decide is used by the translation"""
        return not x

    @staticmethod
    @model()
    def mangled(x: int) -> int:
        """the name __hidden in a class"""
        return __hidden(x)


@model()
def range_of_bool(x: bool) -> int:
    """a value of type bool in place of int"""
    total = 0
    for i in range(x):
        total += i
    return total


@model()
def bounded(x: Int64) -> int:
    """unsupported call (only len, abs, min, max, sum and @model functions of the module)"""
    return divmod(x, 2)[0]
