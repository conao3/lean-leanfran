"""`leanfran --lang python sync|status` on projects: exit codes, packages that share a root, old layouts."""

import json
import os
import shutil
import subprocess
import sys

import pytest
from conftest import CLI, ROOT

BLOCK = 'from leanfran import lean\n\n{name} = lean("{name}", r"""\ndef {fn} (n : Nat) : Nat := n + {k}\n""")\n'


def run(args, cwd, env=None):
    env = {**os.environ, "LEANFRAN_CLI": str(CLI), **(env or {})}
    return subprocess.run(
        [str(CLI), "--lang", "python", *args], cwd=cwd, env=env, capture_output=True, text=True, check=False
    )


def package(root, pkg, name="m", fn="f", k=1):
    (root / pkg).mkdir(parents=True, exist_ok=True)
    (root / pkg / "__init__.py").write_text("")
    (root / pkg / "m.py").write_text(BLOCK.format(name=name, fn=fn, k=k))


@pytest.fixture
def two(tmp_path):
    (tmp_path / "pyproject.toml").write_text('[project]\nname = "two"\nversion = "0"\n')
    package(tmp_path, "a", fn="fa")
    package(tmp_path, "b", fn="fb")
    for pkg in ("a", "b"):
        r = run(["sync", "--dir", pkg], tmp_path)
        assert r.returncode == 0, r.stderr
    return tmp_path


def manifest(root):
    return json.loads((root / "leanfran.manifest.json").read_text())["languages"]["python"]


def test_packages_share_the_manifest(two):
    m = manifest(two)
    assert [b["name"] for b in m["blocks"]] == ["a.m:m", "b.m:m"]
    assert m["files"] == ["a/_lean/__init__.py", "a/_lean/blocks.json", "b/_lean/__init__.py", "b/_lean/blocks.json"]
    assert (two / "a/_lean/a__m__m.py").exists()
    for pkg in ("a", "b"):
        r = run(["status", "--dir", pkg], two)
        assert (r.returncode, r.stdout) == (0, ""), r.stderr
    package(two, "a", fn="fa", k=2)
    r = run(["status", "--dir", "a"], two)
    assert (r.returncode, r.stdout) == (1, "a.m:m: stale\n")
    r = run(["sync", "--dir", "a"], two)
    assert r.returncode == 0, r.stderr
    assert manifest(two)["files"] == m["files"]
    assert [b["name"] for b in manifest(two)["blocks"]] == ["a.m:m", "b.m:m"]
    assert (two / "b/_lean/b__m__m.py").exists()
    r = run(["status", "--dir", "b"], two)
    assert (r.returncode, r.stdout) == (0, ""), r.stderr


def test_removed_block(two):
    (two / "a/m.py").write_text("")
    r = run(["status", "--dir", "a"], two)
    assert (r.returncode, r.stdout) == (1, "a.m:m: removed\n")
    r = run(["sync", "--dir", "a"], two)
    assert r.returncode == 0, r.stderr
    assert not (two / "a/_lean/a__m__m.py").exists()
    assert (two / "b/_lean/b__m__m.py").exists()
    assert [b["name"] for b in manifest(two)["blocks"]] == ["b.m:m"]


SPEC = 'from leanfran import lean\n\nspec = lean("spec", r"""\ndef firstOr (xs : List Int) (d : Int) : Int := xs.headD d\n""")\n'

CALC = (
    "from {pkg}.spec import spec\nfrom leanfran.verify import model\n\n\n@model(refines=spec.firstOr)\n"
    "def first_or(xs: list[int], d: int) -> int:\n    if len(xs) == 0:\n        return d\n    return xs[0]\n"
)

PROOF = """import LeanPythonModel.{pkg}.calc

open LeanPythonEmbed.{pkg}.spec.spec

namespace LeanPythonModel.«{pkg}».«calc»

theorem first_or.proof.refines : first_or.obligation.refines := by
  intro xs d
  cases xs with
  | nil => rfl
  | cons h t =>
    simp [first_or, Py.getItem, Py.len, firstOr]
    rfl

end LeanPythonModel.«{pkg}».«calc»
"""


def verified(root, pkg):
    (root / pkg).mkdir()
    (root / pkg / "__init__.py").write_text("")
    (root / pkg / "spec.py").write_text(SPEC)
    (root / pkg / "calc.py").write_text(CALC.format(pkg=pkg))
    (root / "lean/Proofs").mkdir(parents=True, exist_ok=True)
    (root / "lean/Proofs" / f"{pkg.upper()}.lean").write_text(PROOF.format(pkg=pkg))


def test_packages_share_the_lock(tmp_path):
    (tmp_path / "pyproject.toml").write_text('[project]\nname = "two"\nversion = "0"\n')
    env = {"PYTHONPATH": str(tmp_path)}
    for pkg in ("a", "b"):
        verified(tmp_path, pkg)
    for pkg in ("a", "b"):
        r = run(["check", "--dir", pkg, "--require", "proved"], tmp_path, env)
        assert (r.returncode, r.stdout) == (0, f"{pkg}.calc:first_or [refines]: proved\n"), r.stderr
        assert "error" not in r.stderr, r.stderr
    lock = json.loads((tmp_path / "leanfran.lock").read_text())["languages"]["python"]
    assert [(f["id"], f["source"]) for f in lock["functions"]] == [
        ("a.calc:first_or", "a/calc.py"),
        ("b.calc:first_or", "b/calc.py"),
    ]
    for pkg in ("a", "b"):
        r = run(["status", "--dir", pkg, "--require", "proved"], tmp_path, env)
        assert (r.returncode, r.stdout) == (0, f"{pkg}.calc:first_or [refines]: proved\n"), r.stderr
    r = run(["check", "--dir", "a", "--require", "proved"], tmp_path, env)
    assert r.returncode == 0, r.stderr
    r = run(["status", "--dir", "b", "--require", "proved"], tmp_path, env)
    assert (r.returncode, r.stdout) == (0, "b.calc:first_or [refines]: proved\n"), r.stderr
    (tmp_path / "a/calc.py").write_text("")
    r = run(["status", "--dir", "a"], tmp_path, env)
    assert (r.returncode, r.stdout) == (1, "a.calc:first_or: removed\n"), r.stderr
    r = run(["status", "--dir", "b"], tmp_path, env)
    assert (r.returncode, r.stdout) == (0, "b.calc:first_or [refines]: proved\n"), r.stderr


def test_old_layout(tmp_path):
    d = tmp_path / "p"
    shutil.copytree(ROOT / "tests/embed", d)
    (d / "leanfran.manifest.json").unlink()
    api = d / "pricing/api.py"
    api.write_text(api.read_text().replace("width {r.width}", "w={r.width}"))
    r = run(["sync", "--dir", "pricing"], d)
    assert r.returncode == 0, r.stderr
    r = run(["status", "--dir", "pricing"], d)
    assert (r.returncode, r.stdout) == (0, ""), r.stderr


def test_bad_parameters(tmp_path):
    for args in (["sync", "--dir"], ["sync", "--dir", "a", "--bogus"], ["status", "--dir", "a", "--verbose"]):
        r = run(args, tmp_path)
        assert r.returncode == 252, (args, r.stderr)
    r = run(["check", "--dir", "a", "--require", "maybe"], tmp_path)
    assert r.returncode == 252
    assert "expected '--require proved'" in r.stderr


def test_default_directory(tmp_path):
    (tmp_path / "pyproject.toml").write_text('[project]\nname = "p"\nversion = "0"\n')
    package(tmp_path, "p")
    r = run(["sync"], tmp_path)
    assert (r.returncode, r.stdout) == (254, "")
    assert r.stderr == (
        f"leanfran: {tmp_path} is a project, not a Python package; pass the package directory with --dir\n"
    )
    assert sorted(path.name for path in tmp_path.iterdir()) == ["p", "pyproject.toml"]
    r = run(["status"], tmp_path / "p")
    assert (r.returncode, r.stdout) == (1, "p.m:m: stale\n"), r.stderr


def test_import_failure(tmp_path):
    (tmp_path / "pyproject.toml").write_text('[project]\nname = "p"\nversion = "0"\n')
    package(tmp_path, "p")
    (tmp_path / "p/broken.py").write_text("import os\n\nraise RuntimeError('boom')\n")
    for command in ("sync", "status"):
        r = run([command, "--dir", "p"], tmp_path)
        assert r.returncode == 254, r.stderr
        assert r.stderr == "p/broken.py:3:1: error: RuntimeError: boom\n"
    assert not (tmp_path / "leanfran.manifest.json").exists()


@pytest.mark.parametrize(
    ("source", "error"),
    [
        ("x = 1\ny = (\n", "2:5: error: SyntaxError: '(' was never closed"),
        ("import sys\n\nif True:\n    sys.exit(3)\n", "4:5: error: SystemExit: 3"),
        (
            'from leanfran import lean\n\nm = lean("m", "def f := 1", uses=["gone"])\n',
            "3:5: error: lean block 'm' uses unknown block 'gone'",
        ),
        (
            'from leanfran import lean\n\na = lean("m", "def f := 1")\nbb = lean("m", "def g := 1")\n',
            "4:6: error: lean block 'm' is defined twice in p.broken",
        ),
    ],
)
def test_scan_errors(tmp_path, source, error):
    (tmp_path / "pyproject.toml").write_text('[project]\nname = "p"\nversion = "0"\n')
    package(tmp_path, "p")
    (tmp_path / "p/broken.py").write_text(source)
    r = run(["status", "--dir", "p"], tmp_path)
    assert (r.returncode, r.stdout, r.stderr) == (254, "", f"p/broken.py:{error}\n")


def test_repeated_use(tmp_path):
    (tmp_path / "pyproject.toml").write_text('[project]\nname = "p"\nversion = "0"\n')
    package(tmp_path, "p")
    source = 'n = lean("n", "def g (x : Nat) : Nat := f x", uses=["m", "p.m:m"])\n'
    (tmp_path / "p/m.py").write_text((tmp_path / "p/m.py").read_text() + source)
    r = run(["sync", "--dir", "p"], tmp_path)
    assert r.returncode == 0, r.stderr


def python_wrapper(tmp_path, body):
    bin_dir = tmp_path / "bin"
    bin_dir.mkdir()
    wrapper = bin_dir / "python3"
    wrapper.write_text(f"#!/bin/sh\n{body}\n")
    wrapper.chmod(0o755)
    return {"PATH": f"{bin_dir}{os.pathsep}{os.environ['PATH']}"}


def test_package_not_installed(tmp_path):
    (tmp_path / "pyproject.toml").write_text('[project]\nname = "p"\nversion = "0"\n')
    package(tmp_path, "p")
    env = python_wrapper(tmp_path, "exit 1")
    r = run(["status", "--dir", "p"], tmp_path, env)
    assert r.returncode == 255
    assert "cannot import the Python package `leanfran`" in r.stderr


@pytest.mark.parametrize("cli", ["", "import sys\n\nsys.exit(2)\n"])
def test_package_of_another_release(tmp_path, cli):
    (tmp_path / "pyproject.toml").write_text('[project]\nname = "p"\nversion = "0"\n')
    package(tmp_path, "p")
    site = tmp_path / "site"
    (site / "leanfran").mkdir(parents=True)
    (site / "leanfran/__init__.py").write_text("")
    if cli:
        (site / "leanfran/cli.py").write_text(cli)
    (site / "leanfran-0.0.0.dist-info").mkdir()
    (site / "leanfran-0.0.0.dist-info/METADATA").write_text("Metadata-Version: 2.1\nName: leanfran\nVersion: 0.0.0\n")
    release = run(["--version"], tmp_path).stdout.split()[1]
    r = run(["sync", "--dir", "p"], tmp_path, {"PYTHONPATH": str(site)})
    assert r.returncode == 255
    assert r.stderr == (
        f"leanfran: the Python package leanfran 0.0.0 is installed, but this compiler is {release}; "
        f"install the package of this compiler's release with `uv add leanfran=={release}`\n"
    )


@pytest.mark.parametrize(
    ("var", "name"),
    [
        ("LEANFRAN_VERSION", "release version"),
        ("LEANFRAN_GENERATOR_VERSION", "generator version"),
        ("LEANFRAN_LEAN_VERSION", "Lean version"),
    ],
)
def test_version_mismatch(tmp_path, var, name):
    (tmp_path / "pyproject.toml").write_text('[project]\nname = "p"\nversion = "0"\n')
    package(tmp_path, "p")
    env = python_wrapper(tmp_path, f'{var}=0.0.0 exec {sys.executable} "$@"')
    for command in ("sync", "status"):
        r = run([command, "--dir", "p"], tmp_path, env)
        assert r.returncode == 255, r.stderr
        assert f'compiler {name} "0.0.0"' in r.stderr
