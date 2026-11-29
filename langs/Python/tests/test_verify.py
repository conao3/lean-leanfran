"""`@model`, `leanfran check` and `leanfran status`, and property tests against the Lean specs."""

import json
import os
import re
import shutil
import subprocess
import sys

import pytest
from conftest import CLI, ROOT

from leanfran.verify import model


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
    ("calc.calc:sum_to", "refines"): "sorry",
    ("calc.calc:sum_to", "returns_nat"): "missing",
    ("calc.calc:sum_abs", "nonneg"): "proved",
}


def test_check(project):
    lock = json.loads((project / "leanfran.lock").read_text())
    functions = lock["languages"]["python"]["functions"]
    got = {(f["id"], o["label"]): o["status"] for f in functions for o in f["obligations"]}
    assert got == EXPECTED
    r = run(["check", "--require", "proved"], project)
    assert r.returncode == 1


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
        "import LeanPythonModel.calc.calc\n\ntheorem LeanPythonModel.«calc».«calc».sum_to.proof.returns_nat :\n"
        "    LeanPythonModel.«calc».«calc».sum_to.obligation.returns_nat := by\n  intro n\n  rfl\n"
    )
    r = run(["check"], d)
    got = statuses(r.stdout)
    assert got[("calc.calc:first_or", "refines")] == "mismatch"
    assert got[("calc.calc:sum_to", "returns_nat")] == "failed"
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
        + '\n\n@model(ensures={"nonneg": spec.nonneg})\ndef loose(xs: list[int]) -> int:\n    return sum(x for x in xs)\n'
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
from calc.spec import spec

@model(refines=spec.clampSpec, requires=spec.ordered)
def bad_clamp(x: int, lo: int, hi: int) -> int:
    return max(lo, x)

@model(ensures={"nonneg": spec.nonneg})
def total(xs: list[int]) -> int:
    return sum(xs)

@model(refines=spec.firstOr)
def first(xs: list[int], d: int) -> int:
    return xs[0]

@model(ensures={"nonneg": spec.nonneg})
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
    r = python(project, "check_module(calc)\ncheck_model(calc.sum_to, max_examples=50, seed=3)\n")
    assert (r.returncode, r.stdout) == (0, ""), r.stderr


@pytest.mark.parametrize(
    ("function", "label", "message", "detail"),
    [
        ("bad_clamp", "refines", "mismatch", r"x=-?\d+, lo=-?\d+, hi=-?\d+\n  expected: -?\d+, got: -?\d+"),
        ("total", "nonneg", "LeanPythonEmbed.calc.spec.spec.nonneg does not hold", r"xs=\[.*\]\n  result: -\d+"),
        (
            "last",
            "nonneg",
            "LeanPythonEmbed.calc.spec.spec.nonneg does not hold",
            r"xs=\[\]\n  result: raised IndexError\('list index out of range'\)",
        ),
        (
            "first",
            "refines",
            "mismatch",
            r"xs=\[\], d=0\n  expected: 0, got: raised IndexError\('list index out of range'\)",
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

@model(ensures={"nonneg": spec.nonneg})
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
    r = python(project, "print(failure(total, seed=4))\n", LEANFRAN_SEED="5")
    assert "(seed 4, run " in r.stdout, r.stderr
    for env, message in (
        ({"LEANFRAN_RUNS": "x"}, "LEANFRAN_RUNS must be a decimal number, got 'x'"),
        ({"LEANFRAN_SEED": "-1"}, "LEANFRAN_SEED must be a decimal number, got '-1'"),
        ({"LEANFRAN_RUNS": "0"}, "the number of runs (max_examples or LEANFRAN_RUNS) must be positive"),
    ):
        r = python(project, "check_model(total)\n", **env)
        assert r.returncode == 1
        assert r.stderr.endswith(f"ValueError: {message}\n"), r.stderr


@pytest.mark.parametrize(
    ("label", "message"),
    [
        ("refines", "the ensures label 'refines' is reserved"),
        ("returns_nat", "the ensures label 'returns_nat' is reserved"),
        ("inRange", "the ensures label 'inRange' does not match [a-z][a-z0-9_]*"),
    ],
)
def test_ensures_labels(label, message):
    with pytest.raises(ValueError, match=re.escape(message)):
        model(ensures={label: bool})(lambda x: x)
