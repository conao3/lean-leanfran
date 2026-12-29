"""``lean(name, source)``: Lean code in a Python module.

``leanfran sync`` checks the proofs of every block of a package with Lake and writes the Python it
generates to ``<package>/_lean/``. At run time ``lean(...)`` only imports that module, after
checking that it was generated from the same source; Lean is not needed to run the package.
"""

import hashlib
import importlib
import importlib.util
import json
import os
import shutil
import subprocess
import sys
import typing
from collections.abc import Iterable
from dataclasses import dataclass, field

GENERATOR_VERSION = "10"
LEAN_VERSION = "4.37.1"


class LeanBlockStale(RuntimeError):
    """The generated module of a block is missing or was generated from a different source."""


@dataclass
class Block:
    module: str
    name: str
    source: str
    imports: tuple
    uses: tuple
    models: tuple
    file: str
    line: int
    key: str = field(default="")

    @property
    def qualname(self):
        return f"{self.module}:{self.name}"

    @property
    def stem(self):
        return "__".join([*self.module.split("."), self.name])

    @property
    def lean_module(self):
        return ["LeanPythonEmbed", *self.module.split("."), self.name]

    @property
    def top_package(self):
        return self.module.split(".")[0]


def block_key(block):
    from leanfran import models

    model_sources = models.modules_source(list(block.models)) if block.models else {}
    data = {
        "module": block.module,
        "name": block.name,
        "source": block.source,
        "imports": list(block.imports),
        "uses": list(block.uses),
        "models": model_sources,
    }
    return hashlib.sha256(json.dumps(data, sort_keys=True).encode()).hexdigest()


_recording = None
_recorded_packages = frozenset()
_registries = {}


class _Name(typing.Any):
    """A name of a recorded block: like `Any` in annotations, with the block in `__lean_block__`."""

    def __new__(cls, *args, **kwargs):
        if _Name in cls.__bases__:
            raise TypeError(f"{cls.__name__} of a lean(...) block cannot be called while leanfran reads the package")
        return super().__new__(cls)

    @classmethod
    def __get_pydantic_core_schema__(cls, source, handler):
        from pydantic_core import core_schema

        return core_schema.any_schema() if _Name in cls.__bases__ else handler(source)


class _Placeholder:
    """What `lean(...)` returns while `leanfran sync` records the blocks: names are like `Any`."""

    def __init__(self, block):
        self.__block = block

    def __getattr__(self, name):
        if name.startswith("__"):
            return typing.Any
        value = type(name, (_Name,), {"__lean_block__": self.__block})
        setattr(self, name, value)
        return value


def find_cli():
    """The executable ``leanfran``: ``$LEANFRAN_CLI``, then ``leanfran`` on PATH."""
    return os.environ.get("LEANFRAN_CLI") or shutil.which("leanfran")


def _registry(pkg):
    reg = _registries.get(pkg)
    if reg is None:
        try:
            base = sys.modules[pkg].__path__[0]
        except (KeyError, AttributeError, IndexError):
            raise LeanBlockStale(f"lean(...) must be called from a module of a package (got {pkg!r})") from None
        path = os.path.join(base, "_lean", "blocks.json")
        try:
            with open(path, encoding="utf-8") as f:
                reg = json.load(f)
        except FileNotFoundError:
            reg = {}
        _registries[pkg] = reg
    return reg


def _fresh(pkg, block):
    if _registry(pkg).get(block.qualname) != block.key:
        return False
    return importlib.util.find_spec(f"{pkg}._lean.{block.stem}") is not None


def lean(
    name: str,
    source: str,
    *,
    imports: Iterable[str] = (),
    uses: Iterable[str] = (),
    models: Iterable[type] = (),
) -> typing.Any:
    """Defines the Lean block ``name`` of the calling module; returns its generated module."""
    frame = sys._getframe(1)
    block = Block(
        module=frame.f_globals["__name__"],
        name=name,
        source=source,
        imports=tuple(imports),
        uses=tuple(uses),
        models=tuple(models),
        file=frame.f_code.co_filename,
        line=frame.f_lineno,
    )
    if _recording is not None and block.top_package in _recorded_packages:
        _recording.append(block)
        return _Placeholder(block.qualname)
    block.key = block_key(block)
    pkg = block.top_package
    if not _fresh(pkg, block):
        if os.environ.get("LEANFRAN_AUTO_SYNC") == "1":
            cli = find_cli()
            if cli is None:
                raise LeanBlockStale(
                    "leanfran: LEANFRAN_AUTO_SYNC=1 needs the compiler `leanfran` on PATH (or set LEANFRAN_CLI)"
                )
            directory = sys.modules[pkg].__path__[0]
            r = subprocess.run(
                [cli, "--lang", "python", "sync", "--dir", directory],
                check=False,
                env={**os.environ, "LEANFRAN_AUTO_SYNC": "0"},
            )
            if r.returncode != 0:
                raise LeanBlockStale(
                    f"leanfran: `leanfran --lang python sync --dir {directory}` failed (exit {r.returncode})"
                )
            _registries.pop(pkg, None)
            importlib.invalidate_caches()
        if not _fresh(pkg, block):
            raise LeanBlockStale(
                f"leanfran: the Lean block {block.qualname} is out of date; run 'leanfran --lang python sync'"
            )
    return importlib.import_module(f"{pkg}._lean.{block.stem}")
