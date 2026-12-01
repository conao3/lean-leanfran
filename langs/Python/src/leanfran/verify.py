"""``@model``: bind a Python function to Lean specifications.

``@model(refines=spec.f)`` says the function computes ``spec.f`` (a function of a ``lean(...)``
block); ``requires=`` and ``ensures=`` name ``Bool`` functions of blocks (the precondition takes
the arguments, the postcondition the arguments and the result). ``leanfran check`` translates the
function into Lean and reports whether the obligations are proved; ``check_model`` runs the same
specifications as a property test with Hypothesis. The decorator returns the function unchanged.
"""

import inspect
import json
import os
import re
import typing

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


def strategy(annotation, metadata=()):
    """A Hypothesis strategy of the values of a parameter or field type."""
    import annotated_types as at
    from hypothesis import strategies as st
    from pydantic import BaseModel

    metadata = list(metadata)
    while typing.get_origin(annotation) is typing.Annotated:
        annotation, *more = typing.get_args(annotation)
        metadata.extend(more)
    if annotation is int:
        lo = hi = None
        for m in metadata:
            if isinstance(m, at.Ge):
                lo = m.ge if lo is None else max(lo, m.ge)
            elif isinstance(m, at.Gt):
                lo = m.gt + 1 if lo is None else max(lo, m.gt + 1)
            elif isinstance(m, at.Le):
                hi = m.le if hi is None else min(hi, m.le)
            elif isinstance(m, at.Lt):
                hi = m.lt - 1 if hi is None else min(hi, m.lt - 1)
        return st.integers(min_value=lo if lo is not None else -1000, max_value=hi if hi is not None else 1000)
    if annotation is bool:
        return st.booleans()
    if annotation is str:
        lo = max([m.min_length for m in metadata if isinstance(m, at.MinLen)], default=0)
        hi = min([m.max_length for m in metadata if isinstance(m, at.MaxLen)], default=lo + 8)
        return st.text(min_size=lo, max_size=hi)
    if annotation is float:
        return st.floats(allow_nan=False, allow_infinity=False, width=64)
    origin = typing.get_origin(annotation)
    if origin is list:
        (a,) = typing.get_args(annotation)
        return st.lists(strategy(a), max_size=8)
    if origin is tuple:
        return st.tuples(*(strategy(a) for a in typing.get_args(annotation)))
    args = typing.get_args(annotation)
    if args and type(None) in args:
        rest = [a for a in args if a is not type(None)]
        return st.none() | st.one_of(*(strategy(a) for a in rest))
    if isinstance(annotation, type) and issubclass(annotation, BaseModel):
        fields = {n: strategy(f.annotation, f.metadata) for n, f in annotation.model_fields.items()}
        return st.builds(annotation, **fields)
    raise TypeError(f"no strategy for {annotation!r}")


class PropertyFailure(AssertionError):
    pass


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
    return f"{type(e).__name__}: {text}" if text else type(e).__name__


class _Raised(Exception):
    def __init__(self, label, cause):
        self.label = label
        self.cause = cause


def _call(label, f, *args):
    """Calls the function or the specification; a generated specification runs its Lean body."""
    try:
        return getattr(f, "__lean_spec__", f)(*args)
    except Exception as e:
        raise _Raised(label, e) from e


def check_model(fn, max_examples=None, seed=None):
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
    arguments = st.tuples(*(strategy(hints[p]) for p in params))
    # Hypothesis ends when it has drawn every input; the unused integer lets it draw an input again.
    strategies = st.tuples(arguments, st.integers()).map(lambda drawn: drawn[0])
    accepted = 0
    rejected = 0
    failed_run = None

    def compare(args):
        """The label (or None), what failed and the line after the input, or None."""
        try:
            result = _call(None, fn, *args)
        except _Raised as e:
            error = _error(e.cause)
            shown = f"failed: {error}"
            if spec.refines is not None:
                expected = _call("refines", spec.refines, *args)
                return "refines", "mismatch", f"expected: {expected!r}, got: {shown}"
            if not spec.ensures:
                return None, "the function failed", f"error: {error}"
            label, predicate = next(iter(spec.ensures.items()))
            return label, f"{spec_name(predicate)} does not hold", f"result: {shown}"
        if spec.refines is not None:
            expected = _call("refines", spec.refines, *args)
            if result != expected:
                return "refines", "mismatch", f"expected: {expected!r}, got: {result!r}"
        for label, predicate in spec.ensures.items():
            if not _call(label, predicate, *args, result):
                return label, f"{spec_name(predicate)} does not hold", f"result: {result!r}"
        return None

    def property_(args):
        nonlocal accepted, rejected, failed_run
        try:
            if spec.requires is not None and not _call("requires", spec.requires, *args):
                if failed_run is None:
                    rejected += 1
                hypothesis.reject()
            failure = compare(args)
        except _Raised as e:
            failure = e.label, "the spec failed", f"error: {_error(e.cause)}"
        if failure is None:
            if failed_run is None:
                accepted += 1
            return
        if failed_run is None:
            failed_run = accepted
        label, what, detail = failure
        where = spec.qualname if label is None else f"{spec.qualname} [{label}]"
        shown = ", ".join(f"{p}={a!r}" for p, a in zip(params, args, strict=True))
        raise PropertyFailure(
            f"{where}: {what} (seed {seed}, run {failed_run})\n  input: {shown}\n  {detail}"
        ) from None

    # Hypothesis also ends when it discards too many inputs; the next round draws the inputs that remain.
    rounds = 0
    while accepted < max_examples and rejected <= 100 * max_examples:
        before = accepted, rejected
        run = hypothesis.settings(
            max_examples=max_examples - accepted,
            deadline=None,
            database=None,
            report_multiple_bugs=False,
            suppress_health_check=[hypothesis.HealthCheck.filter_too_much, hypothesis.HealthCheck.too_slow],
        )(hypothesis.seed(seed + rounds * (MAX_SEED + 1))(hypothesis.given(strategies)(property_)))
        try:
            run()
        except hypothesis.errors.Unsatisfiable:
            if (accepted, rejected) == before:
                raise
        rounds += 1
    if accepted < max_examples:
        raise PropertyFailure(
            f"{spec.qualname}: only {accepted} of {max_examples} inputs satisfied requires (seed {seed})"
        )


def check_module(module, max_examples=None, seed=None):
    """``check_model`` for every ``@model`` function of the module."""
    for spec in models_of(module):
        check_model(spec.fn, max_examples, seed)
