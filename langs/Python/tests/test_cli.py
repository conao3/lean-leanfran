import io
import json

import pytest
from conftest import ROOT

from leanfran import cli, embed

SCAN = ["scan", "--root", ".", "--dir", "."]


@pytest.fixture
def compiler(monkeypatch):
    monkeypatch.setenv("LEANFRAN_VERSION", cli.package_version())
    monkeypatch.setenv("LEANFRAN_GENERATOR_VERSION", embed.GENERATOR_VERSION)
    monkeypatch.setenv("LEANFRAN_LEAN_VERSION", embed.LEAN_VERSION)


@pytest.mark.parametrize(
    ("args", "place", "text"),
    [
        (["frobnicate"], "", "unknown command 'frobnicate'"),
        (["scan"], " scan", "--root is required"),
        (["scan", "--root", "."], " scan", "--dir is required"),
        (["scan", "--root", ".", "--dir"], " scan", "missing value for '--dir'"),
        (["scan", "--root", "--dir", "."], " scan", "missing value for '--root'"),
        (["scan", "--root", ".", "--root", "."], " scan", "duplicate option '--root'"),
        (["translate"], " translate", "--root is required"),
        (["translate", "--root", ".", "--dir", "."], " translate", "unknown option '--dir' for translate"),
    ],
)
def test_invalid_parameters(args, place, text, capsys):
    assert cli.main(args) == 252
    output = capsys.readouterr()
    assert not output.out
    assert output.err == f"leanfran: {text}\nleanfran: see 'python3 -m leanfran.cli{place} --help'\n"


def test_usage(capsys):
    assert cli.main([]) == 252
    usage = capsys.readouterr()
    assert not usage.out
    for flag in ("--help", "-h"):
        assert cli.main([flag]) == 0
        output = capsys.readouterr()
        assert (output.out, output.err) == (usage.err, "")


@pytest.mark.parametrize(
    ("text", "error"),
    [
        ("{", "Expecting property name enclosed in double quotes: line 1 column 2 (char 1)"),
        ("[]", "expected an object"),
        ("{}", "'scan' must be an object"),
        ('{"scan": {}}', "'scan.scope' must be a non-empty array of strings"),
        ('{"scan": {"scope": ["p"]}}', "'scan.functions' must be an array of objects with a string 'id'"),
        (
            '{"scan": {"scope": ["p"], "functions": [{}]}}',
            "'scan.functions' must be an array of objects with a string 'id'",
        ),
    ],
)
def test_invalid_request(text, error, compiler, monkeypatch, capsys):
    monkeypatch.setattr("sys.stdin", io.StringIO(text))
    assert cli.main(["translate", "--root", "."]) == 252
    output = capsys.readouterr()
    assert (output.out, output.err) == ("", f"leanfran: standard input: {error}\n")


def test_unexpected_error(compiler, monkeypatch, capsys):
    def fail(root, pkg_dir):
        raise RuntimeError("boom")

    monkeypatch.setattr("leanfran.scan.scan", fail)
    assert cli.main(SCAN) == 255
    output = capsys.readouterr()
    assert (output.out, output.err) == ("", "leanfran: RuntimeError: boom\n")


def test_result(compiler, monkeypatch, capsys):
    def found(root, pkg_dir):
        print("printed by the package")
        return {"root": root}

    monkeypatch.setattr("leanfran.scan.scan", found)
    assert cli.main(SCAN) == 0
    output = capsys.readouterr()
    assert (json.loads(output.out), output.err) == ({"root": "."}, "printed by the package\n")


@pytest.mark.parametrize("command", ["sync", "check", "status"])
def test_commands_of_an_older_compiler(command, capsys):
    assert cli.main([command, "--package", "p"]) == 255
    output = capsys.readouterr()
    assert not output.out
    release = cli.package_version()
    assert output.err == (
        f"leanfran: the leanfran compiler that ran this package is older than the Python package leanfran {release}; "
        f"install the compiler of this release with nix profile install 'github:conao3/lean-leanfran/v{release}#leanfran'\n"
    )


def test_versions_come_from_the_compiler(monkeypatch, capsys):
    for var in ("LEANFRAN_VERSION", "LEANFRAN_GENERATOR_VERSION", "LEANFRAN_LEAN_VERSION"):
        monkeypatch.delenv(var, raising=False)
    assert cli.main(SCAN) == 255
    assert "run leanfran --lang python sync, check or status" in capsys.readouterr().err


def test_lean_version_matches_the_toolchain():
    toolchain = (ROOT.parent.parent / "lean-toolchain").read_text().strip()
    assert toolchain == f"leanprover/lean4:v{embed.LEAN_VERSION}"
