"""``@model``: bind a Python function to Lean specifications.

``@model(refines=spec.f)`` says the function computes ``spec.f`` (a function of a ``lean(...)``
block); ``requires=`` and ``ensures=`` name ``Bool`` functions of blocks (the precondition takes
the arguments, the postcondition the arguments and the result). ``leanfran check`` translates the
function into Lean and reports whether the obligations are proved; ``check_model`` runs the same
specifications as a property test with Hypothesis. The decorator returns the function unchanged.
"""

import ast
import builtins
import copy
import enum
import inspect
import json
import math
import os
import re
import struct
import sys
import textwrap
import threading
import types
import typing

from .runtime import LeanPanic, raising_panics

REGISTRY = []


def label_problem(label):
    if label in ("refines", "returns_nat"):
        return f"the ensures label {label!r} is reserved"
    if not isinstance(label, str) or not re.fullmatch("[a-z][a-z0-9_]*", label):
        return f"the ensures label {label!r} does not match [a-z][a-z0-9_]*"
    return None


class ModelSpec:
    def __init__(self, fn, refines, requires, ensures):
        self.fn = fn
        self.refines = refines
        self.requires = requires
        self.ensures = {}
        # What is wrong with the arguments of the decorator.
        self.problem = None
        marks = ensures if isinstance(ensures, dict) else {"ensures": ensures} if ensures is not None else {}
        for label, mark in marks.items():
            problem = label_problem(label)
            if problem is None:
                self.ensures[label] = mark
            elif self.problem is None:
                self.problem = problem

    @property
    def qualname(self):
        return f"{self.fn.__module__}:{self.fn.__qualname__}"

    def specs(self):
        out = {}
        if self.refines is not None:
            out["refines"] = self.refines
        if self.requires is not None:
            out["requires"] = self.requires
        out.update(self.ensures)
        return out


def model(*, refines=None, requires=None, ensures=None):
    """Binds the decorated function to Lean specifications (see the module docstring)."""

    def deco(fn):
        spec = ModelSpec(fn, refines, requires, ensures)
        fn.__lean_model__ = spec
        REGISTRY.append(spec)
        return fn

    return deco


def models_of(module):
    return [v.__lean_model__ for v in vars(module).values() if callable(v) and hasattr(v, "__lean_model__")]


# ---------------------------------------------------------------------------
# Property tests


INTEGERS = sorted(
    {0, 1, -1} | {s * 2**k + d for k in (7, 8, 15, 16, 31, 32, 53, 63, 64) for s in (1, -1) for d in (-1, 0, 1)}
)
FLOATS = (
    *(0.0, -0.0, 1.0, -1.0, 0.1, math.nan, math.inf, -math.inf, 5e-324, 2.0**-1022, sys.float_info.max),
    *(2.0**53 - 1, 2.0**53, 2.0**63, 2.0**64),
)


def _bounds(metadata, step):
    """The least and the greatest value of the constraints of a number; ``step`` is added to an open bound."""
    import annotated_types as at

    lo = hi = None
    for m in metadata:
        least = m.ge if isinstance(m, at.Ge) else step(m.gt, 1) if isinstance(m, at.Gt) else None
        most = m.le if isinstance(m, at.Le) else step(m.lt, -1) if isinstance(m, at.Lt) else None
        if least is not None:
            lo = least if lo is None else max(lo, least)
        if most is not None:
            hi = most if hi is None else min(hi, most)
    return lo, hi


EDGES = [s * v for v in (2**31 - 1, 2**31, 2**53 - 1, 2**53, 2**53 + 1, 2**63 - 1, 2**63, 2**64) for s in (1, -1)]


def _integers(metadata, wide):
    """A number without both bounds is small, as a loop may run over it, unless ``wide``."""
    from hypothesis import strategies as st

    lo, hi = _bounds([_whole(m) for m in metadata], lambda v, d: v + d)
    least = min(-1000, 0 if hi is None else hi - 1000) if lo is None else lo
    most = max(1000, least + 1000) if hi is None else hi
    values = st.integers(min_value=least, max_value=most)
    bounded = lo is not None and hi is not None
    if not bounded and not wide:
        return values
    edges = (lo, lo + 1, *INTEGERS, hi - 1, hi) if bounded else EDGES
    edges = st.sampled_from([v for v in edges if (lo is None or lo <= v) and (hi is None or v <= hi)] or [least])
    return values | edges


FAST_CALLS = ("abs", "bool", "divmod", "float", "int", "len", "max", "min", "repr", "round", "str")
FAST_MATH = ("ceil", "copysign", "fabs", "floor", "fmod", "isfinite", "isinf", "isnan", "isqrt", "sqrt", "trunc")
FAST_NODES = (
    *(ast.arguments, ast.arg, ast.expr_context, ast.operator, ast.unaryop, ast.boolop, ast.cmpop, ast.keyword),
    *(ast.FunctionDef, ast.Return, ast.Assign, ast.AnnAssign, ast.AugAssign, ast.If, ast.Raise, ast.Assert, ast.Pass),
    *(ast.Expr, ast.Constant, ast.Name, ast.Attribute, ast.Subscript, ast.Tuple, ast.UnaryOp, ast.BinOp, ast.BoolOp),
    *(ast.Compare, ast.IfExp, ast.JoinedStr, ast.FormattedValue),
)


def _fast(fn, seen=()):
    """Whether a call of the function takes a short time for large numbers: it has no loop, no call other than
    those of ``FAST_CALLS`` and of functions like it, and makes no number or list of a length that a number gives."""
    if not isinstance(fn, types.FunctionType) or fn in seen or hasattr(fn, "__wrapped__"):
        return False
    try:
        tree = ast.parse(textwrap.dedent(inspect.getsource(fn)))
    except (OSError, SyntaxError):
        return False
    if len(tree.body) != 1 or not isinstance(tree.body[0], ast.FunctionDef):
        return False
    hints = typing.get_type_hints(fn)
    sequences = any(t not in (int, float, bool) for p, t in hints.items() if p != "return") or any(
        isinstance(n, ast.Tuple) or isinstance(n, ast.Constant) and isinstance(n.value, str | bytes)
        for n in ast.walk(tree)
    )

    def fast(n):
        if isinstance(n, ast.Call):
            f = n.func
            if isinstance(f, ast.Attribute):
                known = isinstance(f.value, ast.Name) and f.value.id == "math" and f.attr in FAST_MATH
                return known and fn.__globals__.get("math") is math
            if not isinstance(f, ast.Name) or f.id in fn.__code__.co_varnames:
                return False
            target = fn.__globals__.get(f.id, fn.__builtins__.get(f.id))
            if isinstance(target, type) and issubclass(target, BaseException):
                return True
            return f.id in FAST_CALLS and target is getattr(builtins, f.id) or _fast(target, (*seen, fn))
        if isinstance(n, ast.BinOp | ast.AugAssign):
            if isinstance(n.op, ast.Pow | ast.LShift):
                return isinstance(n, ast.BinOp) and all(
                    isinstance(v, ast.Constant) and isinstance(v.value, int) and v.value <= 64
                    for v in (n.left, n.right)
                )
            return not (isinstance(n.op, ast.Mult) and sequences)
        return isinstance(n, FAST_NODES)

    node = tree.body[0]
    return all(fast(n) for stmt in node.body for n in ast.walk(stmt) if not _docstring(stmt))


def _docstring(stmt):
    return isinstance(stmt, ast.Expr) and isinstance(stmt.value, ast.Constant)


STEPS = 100_000


class _TooLong(BaseException):
    pass


def _limited(f, *args):
    """Calls a specification on large numbers; raises ``_TooLong`` after ``STEPS`` calls and jumps of Python code."""
    monitoring = sys.monitoring
    tool = next((i for i in (3, 4, 5, 2, 1) if monitoring.get_tool(i) is None), None)
    if tool is None:
        raise _TooLong
    steps = 0
    thread = threading.get_ident()

    def step(*_):
        nonlocal steps
        if threading.get_ident() == thread:
            steps += 1
            if steps > STEPS:
                raise _TooLong

    events = (monitoring.events.PY_START, monitoring.events.JUMP)
    monitoring.use_tool_id(tool, "leanfran")
    try:
        for event in events:
            monitoring.register_callback(tool, event, step)
        monitoring.set_events(tool, events[0] | events[1])
        return f(*args)
    except (MemoryError, OverflowError, RecursionError):
        raise _TooLong from None
    finally:
        monitoring.set_events(tool, 0)
        for event in events:
            monitoring.register_callback(tool, event, None)
        monitoring.free_tool_id(tool)


def _large(v):
    from pydantic import BaseModel

    if isinstance(v, list | tuple):
        return any(_large(x) for x in v)
    if isinstance(v, BaseModel):
        return any(_large(x) for x in vars(v).values())
    return isinstance(v, int) and abs(v) >= EDGES[0]


def _whole(m):
    """The constraint of an int with the integer that the bound means."""
    import annotated_types as at

    for cls, name, whole in (
        (at.Ge, "ge", math.ceil), (at.Gt, "gt", math.floor), (at.Le, "le", math.floor), (at.Lt, "lt", math.ceil),
    ):  # fmt: skip
        if isinstance(m, cls):
            v = getattr(m, name)
            return m if isinstance(v, int) else cls(whole(v)) if math.isfinite(v) else None
    return m


def _floats(metadata):
    from hypothesis import strategies as st

    def step(v, d):
        return math.nextafter(v, d * math.inf)

    lo, hi = _bounds(metadata, step)
    finite = any(getattr(m, "allow_inf_nan", None) is False for m in metadata)
    if lo is None and hi is None and not finite:
        return st.floats() | st.sampled_from(FLOATS)
    values = st.floats(
        min_value=None if lo is None else float(lo),
        max_value=None if hi is None else float(hi),
        allow_nan=False,
        allow_infinity=False if finite else None,
    )
    low, high = -math.inf if lo is None else float(lo), math.inf if hi is None else float(hi)
    edges = [v for v in (low, high, *FLOATS) if low <= v <= high and (math.isfinite(v) or not finite)]
    return values | st.sampled_from(edges) if edges else values


def _lists(item, lo, hi):
    """Lists, some of them with an element again: the same object, or another object of the same value."""
    from hypothesis import strategies as st

    hi = lo + 8 if hi is None else hi

    def repeat(drawn):
        xs, again = drawn
        for i, same in again:
            if xs and len(xs) < hi:
                x = xs[i % len(xs)]
                xs = [*xs, x if same else _another(x)]
        return xs

    again = st.lists(st.tuples(st.integers(0, 7), st.booleans()), max_size=2)
    return st.tuples(st.lists(item, min_size=lo, max_size=hi), again).map(repeat)


def _another(x):
    return struct.unpack("d", struct.pack("d", x))[0] if isinstance(x, float) else copy.deepcopy(x)


def strategy(annotation, metadata=(), wide=False):
    """A Hypothesis strategy of the values of a parameter or field type; ``wide`` says that an ``int``
    without both bounds can be large."""
    import annotated_types as at
    import hypothesis
    from hypothesis import strategies as st
    from pydantic import BaseModel, ValidationError

    metadata = list(metadata)
    while typing.get_origin(annotation) is typing.Annotated:
        annotation, *more = typing.get_args(annotation)
        metadata.extend(more)
    metadata = list(_constraints(metadata))
    lo = max([m.min_length for m in metadata if isinstance(m, at.MinLen)], default=0)
    hi = min([m.max_length for m in metadata if isinstance(m, at.MaxLen)], default=None)
    if annotation is int:
        return _integers(metadata, wide)
    if annotation is bool:
        return st.booleans()
    if annotation is str:
        return st.text(min_size=lo, max_size=lo + 8 if hi is None else hi)
    if annotation is float:
        return _floats(metadata)
    origin = typing.get_origin(annotation)
    args = typing.get_args(annotation)
    if origin is list:
        return _lists(strategy(args[0], (), wide), lo, hi)
    if origin is tuple:
        return st.tuples(*(strategy(a, (), wide) for a in args))
    if origin is typing.Literal:
        return st.sampled_from(args)
    if origin in (typing.Union, types.UnionType):
        return st.one_of(*(st.none() if a is type(None) else strategy(a, metadata, wide) for a in args))
    if annotation is type(None):
        return st.none()
    if isinstance(annotation, type) and issubclass(annotation, enum.Enum):
        return st.sampled_from(list(annotation))
    if isinstance(annotation, type) and issubclass(annotation, BaseModel):

        @st.composite
        def build(draw):
            values = {n: draw(strategy(f.annotation, f.metadata, wide)) for n, f in annotation.model_fields.items()}
            try:
                return annotation(**values)
            except ValidationError:
                hypothesis.reject()

        return build()
    raise TypeError(f"no strategy for {annotation!r}")


def _constraints(metadata):
    import annotated_types as at

    for m in metadata:
        if isinstance(m, at.GroupedMetadata):
            yield from _constraints(m)
        elif hasattr(m, "metadata") and isinstance(m.metadata, list):
            yield from _constraints(m.metadata)
        else:
            yield m


def _same(got, expected):
    """Whether a result is the value of the specification: the types of both and the sign of a zero count,
    and a NaN is a NaN."""
    from pydantic import BaseModel

    if isinstance(expected, bool) or isinstance(got, bool):
        return got is expected
    if isinstance(expected, float) and isinstance(got, float):
        if math.isnan(expected) or math.isnan(got):
            return math.isnan(expected) and math.isnan(got)
        return got == expected and math.copysign(1, got) == math.copysign(1, expected)
    if isinstance(expected, list | tuple):
        if not isinstance(got, list if isinstance(expected, list) else tuple) or len(got) != len(expected):
            return False
        return all(_same(g, e) for g, e in zip(got, expected, strict=True))
    if isinstance(expected, BaseModel):
        if not isinstance(got, type(expected)):
            return False
        return all(_same(getattr(got, n, None), getattr(expected, n, None)) for n in type(expected).model_fields)
    if isinstance(expected, int) and not isinstance(expected, enum.Enum) and not isinstance(got, int):
        return False
    return got == expected


class PropertyFailure(AssertionError):
    pass


class _SampleFailure(PropertyFailure):
    def __init__(self, inputs, failure):
        self.inputs = inputs
        self.failure = failure
        super().__init__(*failure)


MAX_RUNS = 2**31 - 1
MAX_SEED = 2**63 - 1


def _setting(value, argument, variable, default, least, most):
    """The argument, or else the environment variable, or else the default."""
    if value is None:
        text = os.environ.get(variable)
        if not text:
            return default
        name, shown = variable, json.dumps(text, ensure_ascii=False)
        valid = text.isascii() and text.isdecimal()
        value = int(text) if valid else None
    else:
        name, shown = argument, repr(value)
        valid = isinstance(value, int) and not isinstance(value, bool)
    if not valid or not least <= value <= most:
        raise ValueError(f"leanfran: {name} must be a decimal number between {least} and {most} (got {shown})")
    return value


def spec_name(spec):
    """The Lean name of a spec as its block writes it: without the namespace of the block."""
    name = getattr(spec, "__lean_name__", None) or getattr(spec, "__name__", repr(spec))
    return name.removeprefix(f"{getattr(spec, '__lean_module__', None)}.")


def _error(e):
    text = str(e)
    if isinstance(e, LeanPanic):
        return f"panic: {text}"
    return f"{type(e).__name__}: {text}" if text else type(e).__name__


class _Raised(Exception):
    def __init__(self, label, cause):
        self.label = label
        self.cause = cause


def _call(label, f, *args, limited=False):
    """Calls the function or the specification; a generated specification runs its Lean body."""
    f = getattr(f, "__lean_spec__", f)
    try:
        if label is None:
            return f(*args)
        with raising_panics():
            return _limited(f, *args) if limited else f(*args)
    except Exception as e:
        raise _Raised(label, e) from e


def _smaller_integer(value):
    yield 0
    magnitude = abs(value)
    sign = -1 if value < 0 else 1
    for i in range(magnitude.bit_length() - 1, -1, -1):
        step = 1 << i
        if step < magnitude:
            yield sign * (magnitude - step)


def _shrink_wide_integers(inputs, failure, hints, test):
    remaining = 1000
    for i, hint in enumerate(hints):
        if hint is not int or type(inputs[i]) is not int:
            continue
        while inputs[i] and remaining:
            for value in _smaller_integer(inputs[i]):
                candidate = (*inputs[:i], value, *inputs[i + 1 :])
                remaining -= 1
                _, next_failure = test(candidate, force_limit=True)
                if next_failure is not None and next_failure[:2] == failure[:2]:
                    inputs, failure = candidate, next_failure
                    break
                if not remaining:
                    break
            else:
                break
    return inputs, failure


class _SometimesFailure(BaseException):
    """Stop Hypothesis without replaying or shrinking a predicate exception."""


def check_model(
    fn, max_examples=None, seed=None, *, sometimes: dict[str, typing.Callable[..., typing.Any]] | None = None
):
    """Runs the function against its specifications on generated arguments; raises on a counterexample.

    Without the arguments, ``$LEANFRAN_RUNS`` (200 by default) is the number of arguments that satisfy
    ``requires`` and ``$LEANFRAN_SEED`` (1 by default) is the seed.
    """
    import hypothesis
    from hypothesis import strategies as st

    max_examples = _setting(max_examples, "max_examples", "LEANFRAN_RUNS", 200, 1, MAX_RUNS)
    seed = _setting(seed, "seed", "LEANFRAN_SEED", 1, 0, MAX_SEED)
    spec = fn.__lean_model__
    if spec.problem is not None:
        raise ValueError(f"{spec.qualname}: {spec.problem}")
    hints = typing.get_type_hints(fn, include_extras=True)
    params = list(inspect.signature(fn).parameters)
    wide = _fast(fn)
    arguments = st.tuples(*(strategy(hints[p], (), wide) for p in params))
    # Hypothesis ends when it has drawn every input; the unused integer lets it draw an input again.
    strategies = st.tuples(arguments, st.integers()).map(lambda drawn: drawn[0])
    predicates = sometimes or {}
    reached = set()
    accepted = 0
    rejected = 0
    skipped = 0
    failed_run = None

    def compare(args, limited):
        """The label (or None), what failed and the line after the input, or None."""
        try:
            result = _call(None, fn, *copy.deepcopy(args))
        except _Raised as e:
            error = _error(e.cause)
            shown = f"failed: {error}"
            if spec.refines is not None:
                expected = _call("refines", spec.refines, *args, limited=limited)
                return "refines", "mismatch", f"expected: {expected!r}, got: {shown}"
            if not spec.ensures:
                return None, "the function failed", f"error: {error}"
            label, predicate = next(iter(spec.ensures.items()))
            return label, f"{spec_name(predicate)} does not hold", f"result: {shown}"
        if spec.refines is not None:
            expected = _call("refines", spec.refines, *args, limited=limited)
            if not _same(result, expected):
                return "refines", "mismatch", f"expected: {expected!r}, got: {result!r}"
        for label, predicate in spec.ensures.items():
            if not _call(label, predicate, *args, result, limited=limited):
                return label, f"{spec_name(predicate)} does not hold", f"result: {result!r}"
        if failed_run is None:
            for label, predicate in predicates.items():
                try:
                    if predicate(*args, result):
                        reached.add(label)
                except Exception as e:
                    shown = ", ".join(f"{p}={a!r}" for p, a in zip(params, args, strict=True))
                    raise _SometimesFailure(
                        f"{spec.qualname} [{label}]: the sometimes predicate failed (seed {seed}, run {accepted})\n"
                        f"  input: {shown}\n  error: {_error(e)}"
                    ) from e
        return None

    def test(args, *, force_limit=False):
        try:
            limited = force_limit or _large(args)
            if spec.requires is not None and not _call("requires", spec.requires, *args, limited=limited):
                return False, None
            return True, compare(args, limited)
        except _Raised as e:
            return True, (e.label, "the spec failed", f"error: {_error(e.cause)}")
        except _TooLong:
            return None, None

    def property_(args):
        nonlocal accepted, rejected, skipped, failed_run
        allowed, failure = test(args)
        if not allowed:
            if failed_run is None:
                if allowed is None:
                    skipped += 1
                else:
                    rejected += 1
            hypothesis.reject()
        if failure is None:
            if failed_run is None:
                accepted += 1
            return
        if failed_run is None:
            failed_run = accepted
        raise _SampleFailure(args, failure)

    # Hypothesis also ends when it discards too many inputs; the next round draws the inputs that remain.
    rounds = 0
    while accepted < max_examples and rejected + skipped <= 100 * max_examples:
        before = accepted, rejected, skipped
        run = hypothesis.settings(
            max_examples=max_examples - accepted,
            deadline=None,
            database=None,
            report_multiple_bugs=False,
            suppress_health_check=[hypothesis.HealthCheck.filter_too_much, hypothesis.HealthCheck.too_slow],
        )(hypothesis.seed(seed + rounds * (MAX_SEED + 1))(hypothesis.given(strategies)(property_)))
        try:
            run()
        except _SometimesFailure as error:
            raise PropertyFailure(str(error)) from error.__cause__
        except _SampleFailure as error:
            inputs, failure = error.inputs, error.failure
            if wide and _large(inputs):
                inputs, failure = _shrink_wide_integers(inputs, failure, [hints[p] for p in params], test)
            label, what, detail = failure
            where = spec.qualname if label is None else f"{spec.qualname} [{label}]"
            shown = ", ".join(f"{p}={a!r}" for p, a in zip(params, inputs, strict=True))
            raise PropertyFailure(
                f"{where}: {what} (seed {seed}, run {failed_run})\n  input: {shown}\n  {detail}"
            ) from None
        except hypothesis.errors.Unsatisfiable:
            if (accepted, rejected, skipped) == before:
                raise
        rounds += 1
    if accepted < max_examples:
        conditions = ["satisfied requires"] if rejected or not skipped else []
        if skipped:
            conditions.append(f"finished within {STEPS} specification steps")
        raise PropertyFailure(
            f"{spec.qualname}: only {accepted} of {max_examples} inputs {' and '.join(conditions)} (seed {seed})"
        )
    for label in predicates:
        if label not in reached:
            raise PropertyFailure(
                f"{spec.qualname} [{label}]: sometimes predicate was not reached in {max_examples} inputs (seed {seed})"
            )


def check_module(module, max_examples=None, seed=None, *, sometimes=None):
    """``check_model`` for every ``@model`` function of the module."""
    failures = []
    for spec in models_of(module):
        try:
            check_model(spec.fn, max_examples, seed, sometimes=sometimes)
        except PropertyFailure as error:
            failures.append(error)
    if len(failures) == 1:
        raise failures[0]
    if failures:
        raise PropertyFailure("\n".join(map(str, failures)))
