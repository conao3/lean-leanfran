"""`@model`, `leanfran check` and `leanfran status`, and property tests against the Lean specs."""

import ast
import json
import os
import re
import shutil
import subprocess
import sys
from typing import Annotated

import pytest
from annotated_types import Ge
from conftest import CLI, ROOT

from leanfran import verify
from leanfran.verify import check_model, model


def test_wide_shrink_limits_spec_on_intermediate_inputs(monkeypatch):
    from hypothesis import strategies as st

    wide = verify.EDGES[0]
    monkeypatch.setattr(verify, "_fast", lambda _: True)
    monkeypatch.setattr(verify, "strategy", lambda *_: st.just(wide))
    monkeypatch.setattr(verify, "STEPS", 100)
    visits = []

    def spec(x):
        if 0 < x < wide:
            visits.append(x)
            for _ in range(1000):
                pass
        return 0

    @model(refines=spec)
    def wrong(x: int) -> int:
        return int(x != 0)

    with pytest.raises(verify.PropertyFailure, match=rf"input: x={wide}\n"):
        check_model(wrong, max_examples=1)
    assert visits


def test_specs_that_take_too_many_steps_fail(monkeypatch):
    monkeypatch.setattr(verify, "STEPS", 100)

    def spec(n):
        for _ in range(1000):
            pass
        return n

    @model(refines=spec)
    def same(n: Annotated[int, Ge(10**15)]) -> int:
        return n

    @model(refines=spec, requires=lambda n: n % 2 == 0)
    def even(n: Annotated[int, Ge(10**15)]) -> int:
        return n

    steps = "finished within 100 specification steps (seed 1)"
    for fn, reason in ((same, steps), (even, f"satisfied requires and {steps}")):
        message = f"{fn.__lean_model__.qualname}: only 0 of 3 inputs {reason}"
        with pytest.raises(verify.PropertyFailure, match=f"^{re.escape(message)}$"):
            check_model(fn, max_examples=3, seed=1)


def test_large_constrained_input_limits_spec_for_loop(monkeypatch):
    monkeypatch.setattr(verify, "STEPS", 100)

    def spec(n):
        for _ in range(1000):
            pass
        return n

    @model(refines=spec)
    def same(n: Annotated[int, Ge(10**15)]) -> int:
        for _ in range(1):
            n *= 1
        return n

    assert not verify._fast(same)
    with pytest.raises(verify.PropertyFailure, match="only 0 of 1 inputs finished within 100 specification steps"):
        check_model(same, max_examples=1)


def test_sometimes_counts_accepted_inputs():
    @model(refines=lambda n: n + 1, requires=lambda n: n >= 0)
    def succ(n: int) -> int:
        return n + 1

    seen = []

    def valid(n, result):
        seen.append((n, result))
        return len(seen) == 1

    check_model(succ, 3, 7, sometimes={"valid": lambda n, result: result == n + 1})
    with pytest.raises(verify.PropertyFailure) as error:
        check_model(succ, 10, 7, sometimes={"first": valid, "negative": lambda n, result: n < 0})
    assert len(seen) == 10
    assert all(n >= 0 and result == n + 1 for n, result in seen)
    assert str(error.value) == (
        f"{succ.__lean_model__.qualname} [negative]: sometimes predicate was not reached in 10 inputs (seed 7)"
    )


def test_sometimes_reports_predicate_error():
    @model(refines=lambda n: n)
    def same(n: int) -> int:
        return n

    seen = []

    def broken(n, result):
        seen.append(n)
        raise ValueError("broken")

    with pytest.raises(verify.PropertyFailure) as error:
        check_model(same, 3, 7, sometimes={"check": broken})
    assert len(seen) == 1
    assert str(error.value) == (
        f"{same.__lean_model__.qualname} [check]: the sometimes predicate failed (seed 7, run 0)\n"
        f"  input: n={seen[0]}\n  error: ValueError: broken"
    )


def execute(cmd, cwd):
    env = {**os.environ, "LEANFRAN_CLI": str(CLI), "PYTHONPATH": str(cwd)}
    return subprocess.run(cmd, cwd=cwd, env=env, capture_output=True, text=True, check=False)


def run(args, cwd):
    return execute([str(CLI), "--lang", "python", *args], cwd)


@pytest.fixture(scope="module")
def project(tmp_path_factory):
    d = tmp_path_factory.mktemp("verify")
    for name in ("calc", "lean", "pyproject.toml"):
        src = ROOT / "tests/verify" / name
        if src.is_dir():
            shutil.copytree(src, d / name, ignore=shutil.ignore_patterns("_lean", "__pycache__"))
        else:
            shutil.copy(src, d / name)
    r = run(["check"], d)
    assert r.returncode == 0, r.stderr
    return d


@pytest.fixture(scope="module")
def swap(tmp_path_factory):
    """A project whose specifications are replaced, with functions that are wrong since the check."""
    d = tmp_path_factory.mktemp("replace") / "swap"
    shutil.copytree(ROOT / "tests/replace", d, ignore=shutil.ignore_patterns("_lean", "__pycache__", ".leanfran"))
    r = run(["check", "--require", "proved"], d)
    assert r.returncode == 0, r.stdout + r.stderr
    for module in ("impl", "same"):
        path = d / f"swap/{module}.py"
        path.write_text(path.read_text().replace("    return x + 1\n", "    return x + 1001\n"))
    edits = {
        "    return 10\n": "    return 1010\n",
        "    return p\n": "    return Point(x=p.x + 1000, y=p.y, tags=p.tags)\n",
        "(not p[1], f)": "(not p[1], f + 1000)",
        "    return s\n": "    return Small.model_construct(n=s.n + 10)\n",
        "    return len(xs)\n": "    return len(xs) + 1000\n",
        "def failing(x: int) -> int:\n": "def failing(x: int) -> int:\n    raise AttributeError(x)\n",
    }
    impl = d / "swap/impl.py"
    text = impl.read_text()
    for old, new in edits.items():
        assert text.count(old) == 1, old
        text = text.replace(old, new)
    impl.write_text(text)
    return d


def program(project, code):
    r = execute([sys.executable, "-c", code], project)
    assert r.returncode == 0, r.stderr
    return r.stdout


def statuses(stdout):
    rows = {}
    for line in stdout.splitlines():
        head, status = line.rsplit(": ", 1)
        q, label = head.removesuffix("]").split(" [")
        rows[(q, label)] = status
    return rows


EXPECTED = {
    ("calc.calc:clamp", "refines"): "proved",
    ("calc.calc:clamp", "in_range"): "proved",
    ("calc.calc:first_or", "refines"): "proved",
    ("calc.calc:sum_to", "refines"): "proved",
    ("calc.calc:sum_to", "returns_nat"): "proved",
    ("calc.calc:half", "refines"): "sorry",
    ("calc.calc:half", "returns_nat"): "missing",
    ("calc.calc:sum_abs", "nonneg"): "proved",
}


def test_check(project):
    lock = json.loads((project / "leanfran.lock").read_text())
    functions = lock["languages"]["python"]["functions"]
    got = {(f["id"], o["label"]): o["status"] for f in functions for o in f["obligations"]}
    assert got == EXPECTED
    r = run(["check", "--require", "proved"], project)
    assert r.returncode == 1


def test_proved_functions_replace_their_specs(project, tmp_path):
    d = tmp_path / "p"
    shutil.copytree(project, d, ignore=shutil.ignore_patterns(".leanfran"))
    calc = d / "calc/calc.py"
    calc.write_text(
        calc.read_text()
        .replace("    return xs[0]\n", "    return xs[0] + 1000\n")
        .replace("    total = 0\n    for i", "    total = 1000\n    for i")
        .replace("    return n // 2\n", "    return n // 2 + 1000\n")
        .replace("        return lo\n", "        return lo + 1000\n")
    )
    code = (
        "from calc import spec\n"
        "s = spec.spec\n"
        "print(spec.lists.firstOr([1], 2), s.sumTo(4), s.twice(4), s.twice.lean(4).get(), s.twice.local(4).get())\n"
        "print(spec.lists.firstOr.spec([1], 2), s.sumTo.spec(4), s.twice.spec(4))\n"
        "print(spec.arith.half(4), s.clampSpec(0, 1, 2), spec.arith.half.spec is spec.arith.half)\n"
        "from calc import calc\n"
        "from leanfran.verify import PropertyFailure, check_model\n"
        "for fn in (calc.first_or, calc.sum_to):\n"
        "    try:\n"
        "        check_model(fn)\n"
        "    except PropertyFailure as e:\n"
        "        print(str(e).split(' (')[0])\n"
    )
    assert program(d, code) == (
        "1001 1010 2020 2020 2020\n1 10 20\n2 1 True\n"
        "calc.calc:first_or [refines]: mismatch\ncalc.calc:sum_to [refines]: mismatch\n"
    )


ONCE = "print(spec.succ(1), spec.succTwice(1))"
REPLACED = "1002 2003\n"
LEAN = "2 3\n"


@pytest.mark.parametrize(
    ("code", "printed"),
    [
        ("from swap.same import local\nprint(local.inc(1), local.incTwice(1))", REPLACED),
        (f"import swap.impl\nfrom swap.spec import spec\n{ONCE}", REPLACED),
        (f"from swap.spec import spec\n{ONCE}\nimport swap.impl\n{ONCE}", REPLACED * 2),
        (f"import sys\nfrom swap.spec import spec\n{ONCE}\nprint('swap.impl' in sys.modules)", REPLACED + "True\n"),
        ("import sys\nsys.modules['swap.impl'] = None\nfrom swap.spec import spec\n" + ONCE, LEAN),
    ],
    ids=["same-module", "function-first", "block-first", "function-not-imported", "missing"],
)
def test_replaced_specs_in_any_import_order(swap, code, printed):
    assert program(swap, code) == printed


def test_replaced_specs_while_the_module_of_the_function_initializes(swap, tmp_path):
    d = tmp_path / "p"
    shutil.copytree(swap, d, ignore=shutil.ignore_patterns(".leanfran"))
    impl = d / "swap/impl.py"
    impl.write_text(impl.read_text().replace("\n\n@model", f"\n{ONCE}\n\n\n@model", 1))
    assert program(d, f"from swap.impl import spec\n{ONCE}") == LEAN + REPLACED


def test_replaced_specs_of_a_module_that_fails_to_import(swap, tmp_path):
    d = tmp_path / "p"
    shutil.copytree(swap, d, ignore=shutil.ignore_patterns(".leanfran"))
    impl = d / "swap/impl.py"
    impl.write_text(impl.read_text() + "\n1 / 0\n")
    assert program(d, "from swap.spec import spec\n" + ONCE) == LEAN


def test_replaced_specs_convert_the_values(swap):
    code = """
from swap.shapes import Point, Small
from swap.spec import spec
from swap.use import use
p = Point(x=1, y=None, tags=[("a", True), ("b", False)])
moved = Point(x=2001, y=None, tags=p.tags)
assert spec.keepTwice(p) == spec.keep.local(spec.keep.local(p)).get() == spec.keep.lean(spec.keep.lean(p)).get() == moved
assert spec.keepTwice.spec(p) == p
assert spec.succAll([1, 2]) == [1002, 1003]
assert (spec.ten(), spec.tenTwice(), spec.tenTwice.spec()) == (1010, 2020, 20)
assert spec.pair((1, True), 2.5) == (False, 1002.5)
assert (spec.same(None), spec.same(3)) == (None, 3)
assert spec.smallTwice(Small(n=5)) == Small(n=25)
assert (spec.length([1, 2]), spec.lengthAfter([5])) == (1002, 2003)
assert (use.keepSum(4), use.keepSum.spec(4)) == (2009, 9)
assert spec.bounded(spec.Bounded(x=9)) == 9
try:
    spec.smallTwice(Small(n=95))
except ValueError as e:
    assert "n_le" in str(e), e
else:
    raise AssertionError
for call in (lambda: spec.failing(5), lambda: spec.failing.local(5)):
    try:
        call()
    except AttributeError as e:
        assert e.args == (5,)
    else:
        raise AssertionError
assert spec.succ.spec(1) == 1 and spec.succ.__lean_spec__(1) == 2
"""
    program(swap, code)


def test_ambiguous_options_have_no_public_spec(swap):
    program(swap, "from swap.spec import spec\nassert not hasattr(spec, 'ofUnit') and not hasattr(spec, 'ofOption')")


def test_functions_that_replace_no_spec(swap):
    lock = json.loads((swap / "leanfran.lock").read_text())
    replacing = {c["extern"] for f in lock["languages"]["python"]["functions"] for c in f.get("csimp", [])}
    functions = ("failing", "keep", "length", "pair", "same", "small", "succ", "ten")
    assert replacing == {"py:swap.same#inc", *(f"py:swap.impl#{f}" for f in functions)}


def test_status_marks_changed_functions(project, tmp_path):
    d = tmp_path / "p"
    shutil.copytree(project, d, ignore=shutil.ignore_patterns(".leanfran"))
    r = run(["status"], d)
    assert r.returncode == 0, r.stderr
    assert statuses(r.stdout) == EXPECTED
    calc = d / "calc/calc.py"
    calc.write_text(calc.read_text().replace("    if x > hi:\n        return hi\n", ""))
    r = run(["status"], d)
    got = statuses(r.stdout)
    assert got[("calc.calc:clamp", "refines")] == "stale"
    assert got[("calc.calc:first_or", "refines")] == "proved"


CLAMP = {"calc.calc:clamp"}
LISTS = {"calc.calc:first_or", "calc.calc:sum_abs"}


@pytest.mark.parametrize(
    ("old", "new", "blocks", "functions"),
    [
        ("xs.headD d", "xs.getD 0 d", {"lists"}, LISTS),
        ("max lo (min hi x)", "min hi (max lo x)", {"spec"}, CLAMP | {"calc.calc:sum_to"}),
        ("n / 2", "n >>> 1", {"arith"}, CLAMP | {"calc.calc:sum_to", "calc.calc:half"}),
        (":= 42", ":= 43", {"unmarked"}, set()),
    ],
)
def test_status_marks_the_functions_of_a_changed_block(project, tmp_path, old, new, blocks, functions):
    d = tmp_path / "p"
    shutil.copytree(project, d, ignore=shutil.ignore_patterns(".leanfran"))
    spec = d / "calc/spec.py"
    assert spec.read_text().count(old) == 1
    spec.write_text(spec.read_text().replace(old, new))
    r = run(["status", "--output", "json"], d)
    assert r.returncode == 1, r.stderr
    report = json.loads(r.stdout)
    changed = {b["name"] for b in report["blocks"] if b["status"] == "stale"}
    assert {f"calc.spec:{b}" for b in blocks} <= changed
    for f in report["functions"]:
        expected = "stale" if f["id"] in functions else EXPECTED[(f["id"], f["label"])]
        assert f["status"] == expected, f


def test_function_hash_covers_the_models_of_its_types(tmp_path):
    (tmp_path / "shop").mkdir()
    (tmp_path / "pyproject.toml").write_text('[project]\nname = "shop"\nversion = "0"\n')
    (tmp_path / "shop/__init__.py").write_text("")
    fns = tmp_path / "shop/fns.py"
    fns.write_text("""from pydantic import BaseModel
from leanfran import lean
from leanfran.verify import check_model, model

class Item(BaseModel):
    qty: int

spec = lean("spec", "def same (n : Int) : Int := n")
items = lean("items", "def qtySpec (i : Item) : Int := i.qty", models=[Item])

@model(refines=items.qtySpec)
def qty(i: Item) -> int:
    return i.qty

@model(refines=spec.same)
def same(n: int) -> int:
    return n

@model(ensures=spec.same)
def unrelated(i: Item) -> int:
    return i.qty
""")

    def hashes():
        code = (
            "import json\nfrom leanfran import scan\n"
            "print(json.dumps({f['id']: f['hash'] for f in scan.scan('.', {})['functions']}))"
        )
        r = execute([sys.executable, "-c", code], tmp_path)
        assert r.returncode == 0, r.stderr
        return json.loads(r.stdout)

    before = hashes()
    fns.write_text(fns.read_text().replace("qty: int", "qty: str"))
    after = hashes()
    assert {f for f in before if before[f] != after[f]} == {"shop.fns:qty", "shop.fns:unrelated"}
    fns.write_text(fns.read_text().replace("    return n\n", "    return abs(n)\n"))
    before = hashes()
    fns.write_text(fns.read_text() + "\ndef abs(n):\n    return 7\n")
    after = hashes()
    assert {f for f in before if before[f] != after[f]} == {"shop.fns:same"}
    fns.write_text(fns.read_text() + "\nItem.__getattribute__ = lambda self, name: 7\n")
    before, after = after, hashes()
    assert {f for f in before if before[f] != after[f]} == {"shop.fns:qty", "shop.fns:unrelated"}


def test_wrong_proof_and_wrong_statement(project, tmp_path):
    d = tmp_path / "w"
    shutil.copytree(project, d)
    proofs = d / "lean/Proofs/Calc.lean"
    text = proofs.read_text()
    text = text.replace(
        "theorem first_or.proof.refines : first_or.obligation.refines := by",
        "theorem first_or.proof.refines : True := by\n  trivial\n\ntheorem unused : first_or.obligation.refines := by",
    )
    proofs.write_text(text)
    (d / "lean/Proofs/Broken.lean").write_text(
        "import LeanPythonModel.calc.calc\n\ntheorem LeanPythonModel.«calc».«calc».half.proof.returns_nat :\n"
        "    LeanPythonModel.«calc».«calc».half.obligation.returns_nat := by\n  intro n\n  rfl\n"
    )
    r = run(["check"], d)
    got = statuses(r.stdout)
    assert got[("calc.calc:first_or", "refines")] == "mismatch"
    assert got[("calc.calc:half", "returns_nat")] == "failed"
    assert got[("calc.calc:clamp", "refines")] == "proved"
    s = run(["status"], d)
    assert s.returncode == 1
    assert statuses(s.stdout) == got


def test_untranslatable_function(project, tmp_path):
    d = tmp_path / "u"
    shutil.copytree(project, d)
    calc = d / "calc/calc.py"
    calc.write_text(
        calc.read_text()
        + '\n\n@model(ensures={"nonneg": lists.nonneg})\ndef loose(xs: list[int]) -> int:\n    return sum(x for x in xs)\n'
    )
    line = calc.read_text().splitlines().index("    return sum(x for x in xs)") + 1
    r = run(["check"], d)
    assert r.returncode == 1, r.stderr
    got = statuses(r.stdout)
    assert got[("calc.calc:loose", "nonneg")] == "unextracted"
    assert got[("calc.calc:clamp", "refines")] == "proved"
    assert f"calc/calc.py:{line}:" in r.stderr
    assert ": error: unextracted calc.calc:loose: unsupported expression GeneratorExp" in r.stderr
    r = run(["status"], d)
    assert r.returncode == 1
    assert statuses(r.stdout) == got


BAD = """
import sys
from leanfran.verify import PropertyFailure, check_model, check_module, model
from calc import calc
from calc.spec import lists, spec

@model(refines=spec.clampSpec, requires=spec.ordered)
def bad_clamp(x: int, lo: int, hi: int) -> int:
    return max(lo, x)

@model(ensures={"nonneg": lists.nonneg})
def total(xs: list[int]) -> int:
    return sum(xs)

@model(refines=lists.firstOr)
def first(xs: list[int], d: int) -> int:
    return xs[0]

@model(ensures={"nonneg": lists.nonneg})
def last(xs: list[int]) -> int:
    return abs(xs[-1])

def failure(*args, **kwargs):
    try:
        check_model(*args, **kwargs)
    except PropertyFailure as e:
        return str(e)
    return "passed"
"""


def python(project, code, **env):
    e = {k: v for k, v in os.environ.items() if k not in ("LEANFRAN_RUNS", "LEANFRAN_SEED")}
    e |= {"LEANFRAN_CLI": str(CLI), "PYTHONPATH": str(project), **env}
    return subprocess.run(
        [sys.executable, "-c", BAD + code], cwd=project, env=e, capture_output=True, text=True, check=False
    )


def test_property_checks(project):
    r = python(project, "check_module(calc)\ncheck_model(calc.half, max_examples=50, seed=3)\n")
    assert (r.returncode, r.stdout) == (0, ""), r.stderr


def test_module_reports_multiple_counterexamples(project):
    r = python(
        project,
        """
from types import SimpleNamespace
try:
    check_module(SimpleNamespace(bad_clamp=bad_clamp, first=first))
except PropertyFailure as error:
    print(error)
""",
    )
    assert r.returncode == 0, r.stderr
    assert "bad_clamp [refines]: mismatch (seed 1, run " in r.stdout
    assert "first [refines]: mismatch (seed 1, run " in r.stdout


@pytest.mark.parametrize(
    ("function", "label", "message", "detail"),
    [
        ("bad_clamp", "refines", "mismatch", r"x=-?\d+, lo=-?\d+, hi=-?\d+\n  expected: -?\d+, got: -?\d+"),
        ("total", "nonneg", "nonneg does not hold", r"xs=\[.*\]\n  result: -\d+"),
        (
            "last",
            "nonneg",
            "nonneg does not hold",
            r"xs=\[\]\n  result: failed: IndexError: list index out of range",
        ),
        (
            "first",
            "refines",
            "mismatch",
            r"xs=\[\], d=0\n  expected: 0, got: failed: IndexError: list index out of range",
        ),
    ],
)
def test_property_failure(project, function, label, message, detail):
    for env, seed in (({}, 1), ({"LEANFRAN_SEED": "7"}, 7), ({"LEANFRAN_SEED": "", "LEANFRAN_RUNS": ""}, 1)):
        outputs = [python(project, f"print(failure({function}))\n", **env) for _ in range(2)]
        assert outputs[0].stdout == outputs[1].stdout
        assert re.fullmatch(
            rf"__main__:{function} \[{label}\]: {message} \(seed {seed}, run \d+\)\n  input: {detail}\n",
            outputs[0].stdout,
        ), outputs[0].stdout + outputs[0].stderr


def test_property_settings(project):
    count = """
runs = 0

@model(ensures={"nonneg": lists.nonneg})
def counted(xs: list[int]) -> int:
    global runs
    runs += 1
    return 0

check_model(counted{args})
print(runs)
"""
    for args, env, runs in (
        ("", {}, 200),
        ("", {"LEANFRAN_RUNS": "1"}, 1),
        ("", {"LEANFRAN_RUNS": "30"}, 30),
        (", max_examples=20", {"LEANFRAN_RUNS": "x", "LEANFRAN_SEED": "5"}, 20),
    ):
        r = python(project, count.replace("{args}", args), **env)
        assert (r.returncode, r.stdout) == (0, f"{runs}\n"), r.stderr
    runs_message = "leanfran: LEANFRAN_RUNS must be a decimal number between 1 and 2147483647 (got {})"
    seed_message = "leanfran: LEANFRAN_SEED must be a decimal number between 0 and 9223372036854775807 (got {})"
    r = python(project, "print(failure(total, seed=4))\n", LEANFRAN_SEED="5")
    assert "(seed 4, run " in r.stdout, r.stderr
    for env, message in (
        *(({"LEANFRAN_RUNS": v}, runs_message.format(f'"{v}"')) for v in ("x", "-1", "+5", " 5", "0", "2147483648")),
        *(({"LEANFRAN_SEED": v}, seed_message.format(f'"{v}"')) for v in ("x", "-1", "1.5", "9223372036854775808")),
    ):
        r = python(project, "check_model(total)\n", **env)
        assert r.returncode == 1
        assert r.stderr.endswith(f"ValueError: {message}\n"), r.stderr
    r = python(project, "check_model(total, max_examples=0)\n")
    assert "leanfran: max_examples must be a decimal number between 1 and 2147483647 (got 0)" in r.stderr
    r = python(project, "check_model(total, seed=-1)\n")
    assert "leanfran: seed must be a decimal number between 0 and 9223372036854775807 (got -1)" in r.stderr
    r = python(project, "print(failure(total))\n", LEANFRAN_SEED="9223372036854775807", LEANFRAN_RUNS="007")
    assert "(seed 9223372036854775807, run " in r.stdout, r.stderr


def test_property_runs_repeat_the_inputs_of_a_small_type(project):
    code = """
runs = 0

@model(refines=lambda b: b)
def same(b: bool) -> bool:
    global runs
    runs += 1
    return b

@model(refines=lambda b: b, requires=lambda b: b)
def only_true(b: bool) -> bool:
    global runs
    runs += 1
    return b

@model(refines=lambda: 1)
def constant() -> int:
    global runs
    runs += 1
    return 1

@model(refines=lambda x: x, requires=lambda x: x % 40 == 7)
def rare(x: int) -> int:
    global runs
    runs += 1
    return x

for f, n in ((same, None), (same, 1), (same, 30), (only_true, None), (constant, None), (rare, 20)):
    runs = 0
    check_model(f, n)
    print(runs)
"""
    r = python(project, code)
    assert (r.returncode, r.stdout) == (0, "200\n1\n30\n200\n200\n20\n"), r.stderr


def test_property_runs_count_the_accepted_inputs(project):
    code = """
calls = first = 0

@model(refines=spec.clampSpec, requires=spec.ordered)
def late(x: int, lo: int, hi: int) -> int:
    global calls, first
    assert lo <= hi
    calls += 1
    if first == 0 and calls > 20 and x > hi:
        first = calls
    return hi + 1 if first else max(lo, min(hi, x))

@model(refines=spec.clampSpec, requires=spec.ordered)
def right(x: int, lo: int, hi: int) -> int:
    global calls
    calls += 1
    return max(lo, min(hi, x))

@model(refines=spec.clampSpec, requires=lambda x, lo, hi: False)
def never(x: int, lo: int, hi: int) -> int:
    return x

@model(refines=spec.clampSpec, requires=lambda x, lo, hi: [].pop())
def broken(x: int, lo: int, hi: int) -> int:
    return x

message = failure(late)
print(f"run {first - 1})" in message, first > 20)
calls = 0
check_model(right, max_examples=50)
print(calls)
print(failure(never, max_examples=3))
print(failure(broken))
"""
    r = python(project, code)
    assert r.stdout == (
        "True True\n50\n__main__:never: only 0 of 3 inputs satisfied requires (seed 1)\n"
        "__main__:broken [requires]: the spec failed (seed 1, run 0)\n"
        "  input: x=0, lo=0, hi=0\n  error: IndexError: pop from empty list\n"
    ), r.stdout + r.stderr


@pytest.mark.parametrize(
    ("label", "message"),
    [
        ("refines", "the ensures label 'refines' is reserved"),
        ("returns_nat", "the ensures label 'returns_nat' is reserved"),
        ("inRange", "the ensures label 'inRange' does not match [a-z][a-z0-9_]*"),
    ],
)
def test_ensures_labels(label, message):
    fn = model(ensures={label: bool})(lambda x: x)
    with pytest.raises(ValueError, match=re.escape(message)):
        check_model(fn)


PROBES = ["", "ab", "ba", "aab", "aaab", "a\0", "\r\n", "e\u0301", "ss", "i\u0307", "a😀", "😀a"]
PROBES += "abA\0\r\n\x7f\x85\xa0é\u0301ßẞİﬁ\u2028\u3000\ufeff\uff61\uffff😀𐐀\U0010ffff"


def test_strings(tmp_path):
    d = tmp_path / "strings"
    shutil.copytree(ROOT / "tests/strings", d, ignore=shutil.ignore_patterns("_lean", "__pycache__", ".leanfran"))
    r = run(["check", "--require", "proved"], d)
    assert r.returncode == 0, r.stdout + r.stderr
    assert len(statuses(r.stdout)) == 12
    code = f"""
from leanfran.verify import check_module, strategy
from text import ops
check_module(ops, max_examples=1000)
probes = {PROBES!a}
for spec in ops.__dict__.values():
    if not (m := getattr(spec, "__lean_model__", None)):
        continue
    lean = m.refines.__lean_spec__
    if spec.__name__ in ("length", "literal"):
        inputs = [(s,) for s in probes]
    elif spec.__name__ == "member":
        inputs = [(s, probes[k:]) for k, s in enumerate(probes)] + [(s, probes[k + 1 :]) for k, s in enumerate(probes)]
    else:
        inputs = [(s, t) for s in probes for t in probes] + [(s, t + u) for s in probes for t in probes for u in probes]
    for args in inputs:
        assert spec(*args) == lean(*args), (spec.__name__, args)
"""
    program(d, code)


def test_strings_of_characters_above_the_basic_plane(tmp_path):
    d = tmp_path / "strings"
    shutil.copytree(ROOT / "tests/strings", d, ignore=shutil.ignore_patterns("_lean", "__pycache__", ".leanfran"))
    ops = d / "text/ops.py"
    ops.write_text(
        ops.read_text()
        + """

@model(refines=spec.length)
def units(s: str) -> int:
    return len(s.encode("utf-16-le")) // 2


@model(refines=spec.same)
def half(s: str, t: str) -> bool:
    return s == "\\ud83d"


@model(refines=spec.length)
def raises(s: str) -> int:
    if s == "":
        raise ValueError("\\udc00")
    return len(s)
"""
    )
    r = run(["check"], d)
    assert r.returncode == 1
    got = statuses(r.stdout)
    for name in ("half", "raises"):
        assert got[(f"text.ops:{name}", "refines")] == "unextracted"
        assert f"error: unextracted text.ops:{name}: a str with a surrogate is not a Lean String" in r.stderr
    assert got[("text.ops:literal", "refines")] == "proved"
    shown = program(
        d,
        """
from leanfran.verify import PropertyFailure, check_model
from text import ops
try:
    check_model(ops.units)
except PropertyFailure as e:
    print(str(e))
""",
    )
    assert re.fullmatch(
        r"text\.ops:units \[refines\]: mismatch \(seed 1, run \d+\)\n  input: s='[^\0-\uffff]'\n  expected: 1, got: 2\n",
        shown,
    ), shown


@pytest.fixture(scope="module")
def operations(tmp_path_factory):
    d = tmp_path_factory.mktemp("operations") / "ops"
    shutil.copytree(ROOT / "tests/ops", d, ignore=shutil.ignore_patterns("_lean", "__pycache__", ".leanfran"))
    r = run(["check"], d)
    assert r.returncode == 1, r.stdout + r.stderr
    return d, r


def test_proved_operations(operations):
    _, r = operations
    got = {row: status for row, status in statuses(r.stdout).items() if row[0].startswith("ops.proved:")}
    assert set(got.values()) == {"proved"}, r.stderr
    assert len(got) == 5


def test_refused_operations(operations):
    d, r = operations
    got = dict(re.findall(r"error: unextracted (ops\.(?:refused|shadow):\S+): (.*)", r.stderr))
    expected = {}
    for module in ("refused", "shadow"):
        for node in ast.walk(ast.parse((d / f"ops/{module}.py").read_text())):
            if isinstance(node, ast.FunctionDef | ast.AsyncFunctionDef) and ast.get_docstring(node):
                expected[f"ops.{module}:{node.name}"] = ast.get_docstring(node)
    names = {id.replace("Group.", "").replace("outer.<locals>.", ""): message for id, message in got.items()}
    assert names == expected


COMPARE = """
import copy, importlib, itertools, math, typing
from leanfran import Err, Nat, Ok
from ops import kept, shadow
from ops.shapes import Item

nan, other_nan = math.nan, -float("nan")
POOLS = {
    int: [0, 1, -1, 2, 3, -7, 2**53 - 1, 2**53 + 1, 2**63 - 1, -(2**63), 2**64, 10**30],
    Nat: [0, 1, 2, 7, 10],
    bool: [False, True],
    float: [0.0, -0.0, 1.0, -1.5, nan, other_nan, math.inf, -math.inf, 5e-324, 1.7976931348623157e308, 2.0**53, 0.1],
    list[int]: [[], [0], [1], [1, 1], [2, 1], [-1, 2, 0], [2**63, -1]],
    list[list[int]]: [[], [[]], [[1]], [[1], []], [[1], [1]], [[1, 2]], [[2], [0]]],
    tuple[int, bool]: [(1, True), (1, False), (0, True)],
    tuple[int, int, int]: [(1, 2, 3)],
    int | None: [None, 0, 1, 2],
    float | None: [None, 0.0, -0.0, nan, 1.0],
    str: ["", "a", "ab", "😀", "\uff61", "é"],
    list[bool]: [[], [False], [True], [True, False], [False, True]],
    list[str]: [[], [""], ["a"], ["😀"], ["\uff61", "a"], ["\uff61"]],
    list[float]: [[], [0.5], [nan, 1.0], [-0.0, math.inf]],
    list[int | None]: [[], [None], [1], [0, None], [None, 1]],
    list[tuple[int, bool]]: [[], [(1, True)], [(0, False), (2**63 - 1, True)]],
    Item: [
        Item(x=x, n=n, m=m, xs=xs, pair=(x, n), least=least, ratio=ratio)
        for x, n, m, xs, least, ratio in (
            (3, 0, 0, [], None, 0.0), (-3, 2, 5, [1, 4], 2, nan), (5, 5, 2, [7], 0, -1.5), (0, 1, 9, [9, 1, 2], 2**64, 2.0)
        )
    ],
}

def pairs(v):
    if isinstance(v, tuple):
        *rest, last = map(pairs, v)
        while rest:
            last = (rest.pop(), last)
        return last
    return [pairs(x) for x in v] if isinstance(v, list) else v

def shown(v):
    if isinstance(v, Item):
        return [shown(x) for x in vars(v).values()]
    return "nan" if v != v else [shown(x) for x in v] if isinstance(v, list | tuple) else repr(v)

def python(f, args):
    args = copy.deepcopy(args)
    before = shown(args)
    try:
        v = f(*args)
    except Exception as e:
        return type(e).__name__
    assert shown(args) == before, (f, args)
    return shown(pairs(v))

NAMES = {
    "indexError": "IndexError", "zeroDivisionError": "ZeroDivisionError",
    "assertionError": "AssertionError", "valueError": "ValueError",
}

def lean(f, args):
    match f(*map(pairs, args)):
        case Ok(value=v):
            return shown(v)
        case Err(error=e):
            name = getattr(e, "value", None) or type(e).__name__
            return e.name if name == "other" else NAMES[name]
        case v:
            return shown(v)

count = 0
for module in (kept, shadow):
    model = importlib.import_module(f"model.{module.__name__.split('.')[1]}")
    for name, f in vars(module).items():
        if not hasattr(f, "__lean_model__") or f.__doc__ or name == "later":
            continue
        hints = typing.get_type_hints(f, include_extras=True)
        pools = [POOLS[t] for p, t in hints.items() if p != "return"]
        inputs = list(itertools.product(*pools))
        for args in inputs[:: max(1, len(inputs) // 2000)]:
            got = lean(getattr(model, name), args)
            assert python(f, args) == got, (name, args, python(f, args), got)
            count += 1
print(count)
"""


def test_operations(operations):
    d, _ = operations
    lib = d / ".leanfran/python/workspace/.lake/build/lib/lean"
    (d / "model").mkdir()
    (d / "model/__init__.py").write_text("")
    for module in ("kept", "shadow"):
        name = f"LeanPythonModel.ops.{module}"
        args = ["--module-name", name, "--namespace", name, "--search-path", str(lib), "--import", "LeanPythonModels"]
        args += ["--model-module", "LeanPythonModels.ops.shapes=ops.shapes"]
        r = run(["module", "generate", *args, "--output-file", str(d / f"model/{module}.py")], d)
        assert r.returncode == 0, r.stdout + r.stderr
    assert int(program(d, COMPARE)) > 3000


@pytest.mark.parametrize(
    ("function", "detail"),
    [
        ("nan", "x=nan\n  expected: True, got: False"),
        ("zero", "x=0.0\n  expected: -0.0, got: 0.0"),
        ("infinity", "x=inf\n  expected: True, got: False"),
        ("zeros", r"x=.*, y=.*\n  expected: .*, got: .*"),
        ("through_float", r"x=-?\d{16,19}\n  expected: -?\d+, got: -?\d+"),
        ("halved", r"n=\d{16,20}\n  expected: \d+, got: \d+"),
        ("is_63", "x=9223372036854775808\n  expected: False, got: True"),
        ("rounded", r"x=-?\d{16,20}\n  expected: -?\d+, got: -?\d+"),
        ("top", "x=18446744073709551615\n  expected: False, got: True"),
        ("truth", "x=0\n  expected: 0, got: False"),
        ("identical", r"xs=\[nan\]\n  expected: False, got: True"),
        ("cleared", r"xs=\[0\]\n  expected: 1, got: 0"),
        ("distinct", r"xs=\[0, 0\]\n  expected: 2, got: 1"),
        ("same_object", r"xs=\[\[\], \[\]\]\n  expected: False, got: True"),
        ("equal_object", r"xs=\[\[\], \[\]\]\n  expected: False, got: True"),
    ],
)
def test_boundary_values(operations, function, detail):
    d, _ = operations
    code = f"""
from leanfran.verify import PropertyFailure, check_model
from ops import wrong
for _ in range(2):
    try:
        check_model(wrong.{function})
    except PropertyFailure as e:
        print(e)
"""
    e = {k: v for k, v in os.environ.items() if k not in ("LEANFRAN_RUNS", "LEANFRAN_SEED")}
    e |= {"LEANFRAN_CLI": str(CLI), "PYTHONPATH": str(d)}
    r = subprocess.run([sys.executable, "-c", code], cwd=d, env=e, capture_output=True, text=True, check=False)
    message = rf"ops\.wrong:{function} \[refines\]: mismatch \(seed 1, run \d+\)\n  input: {detail}\n"
    assert re.fullmatch(f"({message})\\1", r.stdout), r.stdout + r.stderr


def test_large_numbers_of_fast_functions(operations):
    d, _ = operations
    code = """
from leanfran.verify import _fast, check_model
from ops import wrong
print(_fast(wrong.doubled), _fast(wrong.looped))
check_model(wrong.doubled)
check_model(wrong.looped)
"""
    assert program(d, code) == "True False\n"


def test_lean_spec_that_never_finishes(operations):
    d, _ = operations
    (d / "ops/large.py").write_text(
        """
from typing import Annotated

from annotated_types import Ge

from leanfran.verify import model
from ops.spec import wrong


@model(refines=wrong.doubled)
def doubled(n: Annotated[int, Ge(10**15)]) -> int:
    return n + n
"""
    )
    code = """
from leanfran.verify import PropertyFailure, check_model
from ops import large
try:
    check_model(large.doubled, max_examples=3, seed=1)
except PropertyFailure as e:
    print(e)
"""
    assert program(d, code) == (
        "ops.large:doubled: only 0 of 3 inputs finished within 100000 specification steps (seed 1)\n"
    )
