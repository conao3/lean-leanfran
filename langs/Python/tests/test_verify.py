"""`@model`, `leanfran check` and `leanfran status`, and property tests against the Lean specs."""

import json
import os
import shutil
import subprocess
import sys

import pytest
from conftest import CLI, ROOT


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
    r = run(["check", "--package", "calc"], d)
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
    r = run(["check", "--package", "calc", "--require", "proved"], project)
    assert r.returncode == 1


def test_status_marks_changed_functions(project, tmp_path):
    d = tmp_path / "p"
    shutil.copytree(project, d, ignore=shutil.ignore_patterns(".leanfran"))
    r = run(["status", "--package", "calc"], d)
    assert r.returncode == 0, r.stderr
    assert statuses(r.stdout) == EXPECTED
    calc = d / "calc/calc.py"
    calc.write_text(calc.read_text().replace("    if x > hi:\n        return hi\n", ""))
    r = run(["status", "--package", "calc"], d)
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
    r = run(["check", "--package", "calc"], d)
    got = statuses(r.stdout)
    assert got[("calc.calc:first_or", "refines")] == "mismatch"
    assert got[("calc.calc:sum_to", "returns_nat")] == "failed"
    assert got[("calc.calc:clamp", "refines")] == "proved"
    s = run(["status", "--package", "calc"], d)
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
    r = run(["check", "--package", "calc"], d)
    assert r.returncode == 1, r.stderr
    got = statuses(r.stdout)
    assert got[("calc.calc:loose", "nonneg")] == "unextracted"
    assert got[("calc.calc:clamp", "refines")] == "proved"
    assert f"calc/calc.py:{line}:" in r.stderr
    assert "unextracted calc.calc:loose: unsupported expression GeneratorExp" in r.stderr
    r = run(["status", "--package", "calc"], d)
    assert r.returncode == 1
    assert statuses(r.stdout) == got


def test_property_checks(project):
    code = """
from leanfran.verify import check_model, model, PropertyFailure
from calc import calc
from calc.spec import spec
check_model(calc.clamp)
check_model(calc.first_or)
check_model(calc.sum_to, max_examples=50)

@model(refines=spec.clampSpec, requires=spec.ordered)
def bad_clamp(x: int, lo: int, hi: int) -> int:
    return max(lo, x)

try:
    check_model(bad_clamp)
except PropertyFailure as e:
    print("counterexample", "the spec gives" in str(e))
"""
    r = execute([sys.executable, "-c", code], project)
    assert r.returncode == 0, r.stderr
    assert r.stdout.strip() == "counterexample True"
