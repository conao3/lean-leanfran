import io
import json

import pytest
from conftest import ROOT

from leanfran import cli, embed

SCAN = '{"format": 1, "root": ".", "config": {}, "require": []}'


@pytest.fixture
def compiler(monkeypatch):
    monkeypatch.setenv("LEANFRAN_VERSION", cli.package_version())
    monkeypatch.setenv("LEANFRAN_GENERATOR_VERSION", embed.GENERATOR_VERSION)
    monkeypatch.setenv("LEANFRAN_LEAN_VERSION", embed.LEAN_VERSION)


def test_invalid_parameters(compiler, capsys):
    for args, place, text in (
        (["frobnicate"], "", "unknown command 'frobnicate'"),
        (["scan", "--root", "."], " scan", "unknown option '--root' for scan"),
        (["translate", "extra"], " translate", "unknown option 'extra' for translate"),
    ):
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


PATHS = 'must have an array of strings as "paths" of "config"'
SCANNED = 'must be an object with the result of scan as "scan"'


@pytest.mark.parametrize(
    ("command", "text", "error"),
    [
        ("scan", "", "is not JSON: Expecting value: line 1 column 1 (char 0)"),
        ("scan", "[]", 'must be an object with the string "root"'),
        ("scan", '{"root": "."}', 'must be an object with the object "config"'),
        ("scan", '{"root": ".", "config": {"paths": []}}', PATHS),
        ("scan", '{"root": ".", "config": {"paths": [1]}}', PATHS),
        ("translate", '{"root": ".", "config": {"paths": "a"}}', PATHS),
        ("translate", "{", "is not JSON: Expecting property name enclosed in double quotes: line 1 column 2 (char 1)"),
        ("translate", "[]", 'must be an object with the string "root"'),
        ("translate", '{"root": 1}', 'must be an object with the string "root"'),
        ("translate", '{"root": "."}', 'must be an object with the object "config"'),
        ("translate", '{"root": ".", "config": {}}', SCANNED),
        ("translate", '{"root": ".", "config": {}, "scan": {"functions": [{}]}}', SCANNED),
    ],
)
def test_invalid_input(command, text, error, compiler, monkeypatch, capsys):
    monkeypatch.setattr("sys.stdin", io.StringIO(text))
    assert cli.main([command]) == 252
    output = capsys.readouterr()
    assert (output.out, output.err) == ("", f"leanfran: the input of {command} {error}\n")


def test_unexpected_error(compiler, monkeypatch, capsys):
    def fail(root, config):
        raise RuntimeError("boom")

    monkeypatch.setattr("leanfran.scan.scan", fail)
    monkeypatch.setattr("sys.stdin", io.StringIO(SCAN))
    assert cli.main(["scan"]) == 255
    output = capsys.readouterr()
    assert (output.out, output.err) == ("", "leanfran: RuntimeError: boom\n")


def test_result(compiler, monkeypatch, capsys):
    def found(root, config):
        print("printed by the package")
        return {"root": root}

    monkeypatch.setattr("leanfran.scan.scan", found)
    monkeypatch.setattr("sys.stdin", io.StringIO(SCAN))
    assert cli.main(["scan"]) == 0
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
    assert cli.main(["scan"]) == 255
    assert "run leanfran --lang python sync, check or status" in capsys.readouterr().err


def test_lean_version_matches_the_toolchain():
    toolchain = (ROOT.parent.parent / "lean-toolchain").read_text().strip()
    assert toolchain == f"leanprover/lean4:v{embed.LEAN_VERSION}"
