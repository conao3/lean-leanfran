"""Static declarations and the Python extern boundary of generated modules."""

import ast
import shutil
import subprocess
import sys
from pathlib import Path
from types import ModuleType

import pytest
from conftest import CLI, ROOT, generate
from pydantic import ValidationError

from leanfran import marshal


@pytest.fixture(scope="module")
def typed(tmp_path_factory):
    return generate("LeanPythonTest.Typed", tmp_path_factory.mktemp("stubs") / "events.py")


def test_stub(typed):
    path = Path(typed.__file__)
    assert (path.parent / "py.typed").read_bytes() == b""
    assert (ROOT / "src/leanfran/py.typed").is_file()
    stub = path.with_suffix(".pyi").read_text()
    ast.parse(stub)
    assert stub.splitlines()[0] == path.read_text().splitlines()[0]
    assert "l_LeanPythonTest" not in stub
    assert "_pub_" not in stub
    assert "class Metadata(_m.LeanModel):\n    label: str" in stub
    assert typed.Metadata(label="a").label == "a"
    assert (
        """class Row(_m.LeanModel):
    key: str
    values: list[Nat | None]
    note: str | None = None
"""
        in stub
    )
    assert "    data: ClassVar[type[Event_data]]" in stub
    assert "    def get_q(event: Event) -> Row | None: ..." in stub
    assert (
        """class Batch:
    class Rows:
        @staticmethod
        def collect(xs: list[Event]) -> Ok[list[Row]] | Err[str]: ...
"""
        in stub
    )
    row = typed.Row(key="row", values=[None, 1])
    assert typed.Batch.Rows.collect([typed.Event.data(row=row)]).value == [row]


def test_public_stub(pub):
    stub = Path(pub.__file__).with_suffix(".pyi").read_text()
    ast.parse(stub)
    assert "def applyTwice" not in stub
    assert "def ioEcho(s: str) -> str: ..." in stub
    assert "def add(p: Point, q: Point) -> Point: ..." in stub
    assert "class Color(_m.LeanEnum):" in stub
    assert "class Tree_node(_m.LeanModel, Tree):" in stub
    assert (
        "def partitionResults(xs: list[Ok[Nat] | Err[str]]) -> Ok[tuple[list[Nat], list[str]]] | Err[None] | None: ..."
        in stub
    )


def test_output_modes(tmp_path):
    args = [
        str(CLI),
        "--lang",
        "python",
        "module",
        "generate",
        "--module-name",
        "LeanPythonTest.Typed",
        "--search-path",
        str(ROOT / ".lake/build/lib/lean"),
        "--output",
        "text",
    ]
    output = tmp_path / "internal.py"
    subprocess.run([*args, "--internal-only", "--output-file", output], check=True)
    assert list(tmp_path.iterdir()) == [output]
    marker = tmp_path / "py.typed"
    marker.write_text("partial\n")
    generate("LeanPythonTest.Typed", tmp_path / "events.py")
    assert marker.read_text() == "partial\n"
    handwritten = tmp_path / "mine.pyi"
    handwritten.write_text("def custom() -> int: ...\n")
    result = subprocess.run([*args, "--output-file", tmp_path / "mine.py"], capture_output=True, text=True, check=False)
    assert result.returncode == 254 and "refusing to overwrite" in result.stderr
    assert handwritten.read_text() == "def custom() -> int: ...\n"
    assert not (tmp_path / "mine.py").exists()


@pytest.mark.parametrize("tool", ["mypy", "pyright"])
def test_consumer(typed, tool):
    if not shutil.which(tool):
        pytest.skip(f"{tool} is not installed")
    directory = Path(typed.__file__).parent
    consumer = directory / "consumer.py"
    consumer.write_text("""
from typing import assert_type
from events import Batch, Event, Row, Ok, Err, run

row = Row(key="a", values=[None, 1])
event = Event.data(row=row)
assert_type(Event.get_q(event), Row | None)
assert_type(Batch.Rows.collect([event]), Ok[list[Row]] | Err[str])
assert_type(run([1]), list[tuple[int, bool] | None])
""")
    cmd = [tool, "--strict"] if tool == "mypy" else [tool, "--pythonpath", sys.executable]
    cmd.extend(["events.pyi", consumer.name])
    good = subprocess.run(cmd, check=False, cwd=directory, text=True, capture_output=True)
    assert good.returncode == 0, good.stdout + good.stderr
    consumer.write_text(consumer.read_text() + 'run(["wrong"])\n')
    bad = subprocess.run(cmd, check=False, cwd=directory, text=True, capture_output=True)
    assert bad.returncode == 1 and "consumer.py" in bad.stdout, bad.stdout + bad.stderr


def test_extern(typed, monkeypatch):
    hooks = ModuleType("typed_hooks")
    monkeypatch.setitem(sys.modules, hooks.__name__, hooks)
    with pytest.raises(AttributeError, match="no function transform"):
        typed.run([])
    hooks.transform = 3
    with pytest.raises(TypeError, match="py:typed_hooks#transform is not callable"):
        typed.run([])

    def transform(xs):
        assert xs == [None, 1]
        return [None, (xs[1], True)]

    hooks.transform = transform
    assert typed.run((None, 1)) == [None, (1, True)]
    for value, loc in [
        ((None,), ()),
        ([None, [1, True]], (1,)),
        ([(-1, True)], (0, 0)),
        ([(1, 0)], (0, 1)),
    ]:
        hooks.transform = lambda xs, value=value: value
        with pytest.raises(ValidationError) as exc:
            typed.run([])
        assert exc.value.errors()[0]["loc"] == ("py:typed_hooks#transform return", *loc)


def test_strict_descriptors():
    result = marshal.ExceptD(globals(), marshal.STRING, marshal.NAT, "str", "int", strict=True)
    with pytest.raises(ValidationError, match="expected Ok or Err"):
        marshal.to_lean(result, {"ok": 1}, "return")
    assert marshal.to_lean(result, marshal.Ok(value=1), "return").tag == 1
    model = marshal.ModelD("leanfran.marshal", "Ok", strict=True)
    with pytest.raises(ValidationError, match="expected an instance"):
        marshal.to_lean(model, {"ok": 1}, "return")
