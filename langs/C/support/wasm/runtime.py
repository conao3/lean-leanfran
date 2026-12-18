"""Prepare the same wasm32 runtime in a Nix derivation or a private build directory."""

import hashlib
import json
import os
import shutil
import subprocess
import sys
import tarfile
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from lean_c import ARCHIVE, SHA256, URL, VERSION, BuildError, Unit

FLAGS = [
    "-Oz",
    "-fwasm-exceptions",
    "-DLEAN_EMSCRIPTEN",
    "-DNDEBUG",
    "-fvisibility=hidden",
    "-ffunction-sections",
    "-fdata-sections",
]


def run(*args):
    subprocess.run(args, check=True)


def replace_one(text, old, new, where):
    if text.count(old) != 1:
        raise BuildError(f"{where}: expected exactly one occurrence of {old!r}")
    return text.replace(old, new, 1)


def verified(path):
    with path.open("rb") as stream:
        digest = hashlib.file_digest(stream, "sha256").hexdigest()
    if digest != SHA256:
        raise BuildError(
            f"{path}: SHA-256 {digest}, expected {SHA256} for Lean {VERSION}"
        )


def archive_path():
    supplied = os.environ.get("LEANFRAN_WASM_LEAN_TARBALL")
    if supplied:
        path = Path(supplied)
        verified(path)
        return path
    cache = (
        Path(os.environ.get("XDG_CACHE_HOME", Path.home() / ".cache")) / "leanfran-wasm"
    )
    cache.mkdir(parents=True, exist_ok=True)
    path = cache / f"{ARCHIVE}-{SHA256[:12]}.tar.gz"
    if not path.exists():
        with tempfile.TemporaryDirectory(prefix="download-", dir=cache) as tmp:
            pending = Path(tmp) / path.name
            run("curl", "-fsSL", "--retry", "2", URL, "-o", pending)
            verified(pending)
            os.replace(pending, path)
    verified(path)
    return path


def prepare(work, native_include, uv):
    parts = (
        "src/runtime",
        "src/include",
        "src/util",
        "src/initialize",
        "stage0/stdlib/Init",
        "stage0/stdlib/Std",
        "stage0/stdlib/Lean/Data",
    )
    wanted = tuple(f"{ARCHIVE}/{part}/" for part in parts)
    with tarfile.open(archive_path(), "r:gz") as tar:
        tar.extractall(
            work, members=(m for m in tar if m.name.startswith(wanted)), filter="data"
        )
    src = work / ARCHIVE / "src"
    include = work / "include"
    shutil.copytree(src / "include" / "lean", include / "lean")
    shutil.copyfile(
        native_include / "lean" / "version.h", include / "lean" / "version.h"
    )
    (include / "lean" / "config.h").write_text(
        "#pragma once\n#include <lean/version.h>\n#define LEAN_IS_STAGE0 0\n",
        encoding="utf-8",
    )
    (include / "githash.h").write_text(
        f'#define LEAN_GITHASH "v{VERSION}"\n', encoding="utf-8"
    )

    # These adjustments are only valid for the pinned wasm32 runtime.
    # UInt32 is heap boxed on wasm32, but List.nil must be the scalar tag 0.
    obj = src / "runtime" / "object.cpp"
    obj.write_text(
        replace_one(
            obj.read_text(),
            "obj_res  r = lean_box_uint32(0);",
            "obj_res  r = lean_box(0);",
            obj,
        )
    )
    io = src / "runtime" / "io.cpp"
    code = io.read_text()
    for name in ("lean_io_create_tempfile", "lean_io_create_tempdir"):
        code = replace_one(code, f"{name}(lean_object * /* w */)", f"{name}()", io)
    io.write_text(code)
    objects = work / "objects"
    objects.mkdir()

    def compile_one(path):
        run(
            "em++",
            *FLAGS,
            "-std=c++20",
            "-I",
            include,
            "-I",
            src,
            "-I",
            uv,
            "-c",
            path,
            "-o",
            objects / (path.name + ".o"),
        )

    with ThreadPoolExecutor(max_workers=min(os.cpu_count() or 1, 4)) as pool:
        list(
            pool.map(
                compile_one,
                sorted(
                    path
                    for path in (src / "runtime").glob("*.cpp")
                    if path.name != "mimalloc.cpp"
                ),
            )
        )
    stdlib = work / "stdlib"
    (work / ARCHIVE / "stage0" / "stdlib").rename(stdlib)
    # Only the headers, objects and indexed stdlib are needed by the linker.
    shutil.rmtree(work / ARCHIVE)
    providers = {}
    for path in sorted(stdlib.rglob("*.c")):
        unit = Unit(path)
        relative = str(path.relative_to(stdlib))
        for name in unit.public_names():
            providers.setdefault(name, []).append(relative)
    (work / "index.json").write_text(json.dumps(providers), encoding="utf-8")
    (work / "version").write_text(SHA256, encoding="ascii")


def runtime(work, native_include):
    # Explicit archives (including offline builds) always undergo verification.
    prepared = os.environ.get("LEANFRAN_WASM_RUNTIME")
    if prepared and not os.environ.get("LEANFRAN_WASM_LEAN_TARBALL"):
        root = Path(prepared)
        if (root / "version").read_text(encoding="ascii") != SHA256:
            raise BuildError(f"{root}: expected the Lean {VERSION} Wasm runtime")
        return root
    uv = os.environ.get("UV_INCLUDE")
    if not uv or not (Path(uv) / "uv.h").is_file():
        raise BuildError(
            "UV_INCLUDE must name the directory containing uv.h (see nix develop .#wasm)"
        )
    root = work / "runtime"
    root.mkdir()
    prepare(root, native_include, uv)
    return root


if __name__ == "__main__":
    prepare(Path(sys.argv[1]), Path(sys.argv[2]), Path(os.environ["UV_INCLUDE"]))
