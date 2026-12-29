"""Private linker for Lean 4.37.1's emitted C. No project C files are globbed."""

import ctypes
import graphlib
import hashlib
import json
import os
import re
import shutil
import stat
import subprocess
import sys
import tarfile
import tempfile
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from lean_c import FORBIDDEN, IDENT, LITERAL, TOKEN, BuildError, Unit
from runtime import FLAGS, run, runtime

SUPPORT_ROOTS = (
    "lean_io_error_to_string",
    "lean_io_eprintln",
    "lean_stream_of_handle",
    "lean_list_to_array",
    "lean_array_to_list_impl",
)


class Closure:
    """Keep local symbols scoped to their C file and load stdlib units on demand."""

    def __init__(self, paths, prepared):
        self.stdlib = prepared / "stdlib"
        self.index = json.loads((prepared / "index.json").read_text(encoding="utf-8"))
        self.units = {}
        self.public = defaultdict(list)
        for path in dict.fromkeys(paths):
            unit = self.load(path)
            for name in unit.public_names():
                self.public[name].append(path)
        self.used = set()
        self.graph = {}
        self.eager = {}
        self.seen = set()

    def load(self, path):
        if path not in self.units:
            self.units[path] = Unit(path)
        return self.units[path]

    def resolve(self, unit, name):
        if unit is not None and name in unit.defs and unit.defs[name].scope == "static":
            return unit, name
        paths = self.public.get(name, [])
        if name in self.index:
            paths = paths + [self.stdlib / path for path in self.index[name]]
        if len(paths) > 1:
            raise BuildError(
                f"ambiguous reachable symbol {name}: {', '.join(map(str, paths))}"
            )
        if not paths:
            return None
        provider = self.load(paths[0])
        if name not in provider.defs or provider.defs[name].scope == "static":
            raise BuildError(f"{paths[0]}: stale index for {name}")
        return provider, name

    def collect(self, seeds, *, support=False):
        todo = list(seeds)
        while todo:
            key = todo.pop()
            if (key, support) in self.seen:
                continue
            self.seen.add((key, support))
            unit, name = key
            self.used.add(unit)
            unit.load_startup()
            definition = unit.defs[name]
            ident = f"{unit.path}: {name}"
            if name in unit.effectful:
                raise BuildError(f"{ident}: reachable IO initializer is not supported")
            if not support and name.startswith(FORBIDDEN):
                raise BuildError(f"{ident}: unsupported Wasm runtime function")
            edges = set()
            body = LITERAL.sub(" ", definition.body)
            for dep in dict.fromkeys(TOKEN.findall(body)):
                if dep == name:
                    continue
                if not support and dep.startswith(FORBIDDEN):
                    raise BuildError(f"{ident}: unsupported Wasm dependency {dep}")
                target = self.resolve(unit, dep)
                if target is None:
                    # Runtime and inline header symbols are checked by wasm-ld.
                    if dep.startswith(("l_", "lp_", "_init_", "lf_")) or (
                        dep in unit.externs and not dep.startswith("lean_")
                    ):
                        raise BuildError(f"{ident}: no supported definition for {dep}")
                    continue
                edges.add(target)
                if target[0].lazy(dep):
                    once = rf"\blean_{IDENT}_once\(&{dep}, &{dep}_once, _init_{dep}\)"
                    if re.search(rf"\b{dep}\b", re.sub(once, "", body)):
                        raise BuildError(f"{ident}: unguarded read of lazy value {dep}")
            if name in unit.values:
                init, assignment, marked = unit.values[name]
                if definition.kind != "zero" or marked != definition.ctype.endswith(
                    "*"
                ):
                    raise BuildError(f"{ident}: invalid value or persistence marker")
                key_init = (unit, init)
                if init not in unit.defs or unit.defs[init].kind != "fn":
                    raise BuildError(f"{ident}: missing initializer {init}")
                self.eager[key] = (key_init, assignment)
                todo.append(key_init)
            elif definition.kind == "zero" and not unit.lazy(name):
                raise BuildError(f"{ident}: no recognized pure initializer")
            self.graph[key] = edges
            todo.extend(edges)

    def eager_dependencies(self, init):
        # Calls may recurse. Only cycles between eager values are an error.
        pending = [init]
        seen = set()
        while pending:
            node = pending.pop()
            if node in seen:
                continue
            seen.add(node)
            if node in self.eager:
                yield node
            else:
                pending.extend(self.graph[node])

    def startup_order(self):
        def order_key(key):
            unit, name = key
            return str(unit.path), name

        order = graphlib.TopologicalSorter()
        for key in sorted(self.eager, key=order_key):
            init, _ = self.eager[key]
            order.add(key, *sorted(self.eager_dependencies(init), key=order_key))
        try:
            return list(order.static_order())
        except graphlib.CycleError as error:
            cycle = " -> ".join(name for _, name in error.args[1])
            raise BuildError(f"cyclic eager initialization: {cycle}") from error

    def emit(self, work):
        lines = ["void lfw_start_values(void) {"]
        extras = defaultdict(list)
        for i, key in enumerate(self.startup_order()):
            function = f"lfw_value_{i}"
            extras[key[0]].append(
                f"void {function}(void) {{\n{self.eager[key][1]}\n}}\n"
            )
            lines.extend((f"    extern void {function}(void);", f"    {function}();"))
        startup_c = work / "startup.c"
        startup_c.write_text("\n".join([*lines, "}", ""]), encoding="utf-8")
        paths = [startup_c]
        for i, unit in enumerate(
            sorted(self.used, key=lambda selected: str(selected.path))
        ):
            path = work / f"unit-{i}.c"
            path.write_text(unit.code + "\n".join(extras[unit]), encoding="utf-8")
            paths.append(path)
        return paths


def declarations(signatures):
    types = {
        "Unit": "void",
        "String": "string",
        "Char": "string",
        "Bool": "boolean",
        "Nat": "bigint",
        "Int": "bigint",
        "UInt64": "bigint",
        "Int64": "bigint",
        "ByteArray": "Uint8Array",
        "FloatArray": "Float64Array",
    }

    def js_type(name):
        if name in {
            "UInt8",
            "UInt16",
            "UInt32",
            "Int8",
            "Int16",
            "Int32",
            "USize",
            "Float",
            "Float32",
        }:
            return "number"
        if name not in types:
            raise BuildError(f"unsupported Wasm type {name}")
        return types[name]

    lines = ["export interface Exports {"]
    for name, args, result in signatures:
        params = ", ".join(f"a{i}: {js_type(t)}" for i, t in enumerate(args))
        lines.append(f"  readonly {json.dumps(name)}: ({params}) => {js_type(result)};")
    lines.extend(
        [
            "}",
            "export interface Engine {",
            f"  readonly run: Exports[{json.dumps(signatures[0][0])}];",
            "  readonly exports: Exports;",
            "}",
            "export default function createEngine(): Promise<Engine>;",
            "",
        ]
    )
    return "\n".join(lines)


ARTIFACTS = ("runtime.wasm", "runtime.mjs", "engine.mjs", "engine.d.mts")
SIGNATURE = b"// leanfran wasm sha256: "


def signature(directory, declarations_body):
    # Bind the four files together without adding a fifth deployment file.
    digest = hashlib.sha256()
    for name in ARTIFACTS[:-1]:
        with (directory / name).open("rb") as file:
            digest.update(hashlib.file_digest(file, "sha256").digest())
    digest.update(declarations_body)
    return SIGNATURE + digest.hexdigest().encode() + b"\n"


def owned(directory):
    if not stat.S_ISDIR(directory.lstat().st_mode):
        return False
    if {path.name for path in directory.iterdir()} != set(ARTIFACTS):
        return False
    for name in ARTIFACTS:
        info = (directory / name).lstat()
        if not stat.S_ISREG(info.st_mode) or not info.st_size:
            return False
    data = (directory / "engine.d.mts").read_bytes()
    body, marker, checksum = data.rpartition(SIGNATURE)
    return (
        body.startswith(b"// Code generated by leanfran --lang wasm (generator ")
        and marker + checksum == signature(directory, body)
    )


def check_output(output):
    if not os.path.lexists(output):
        return False
    if not owned(output):
        raise BuildError(
            f"output directory already exists and is not an intact Wasm build: {output}"
        )
    return True


def publish(stage, output):
    for name in ARTIFACTS:
        if not (stage / name).stat().st_size:
            raise BuildError(f"missing or empty linker output {name}")
    declarations_path = stage / "engine.d.mts"
    stamp = signature(stage, declarations_path.read_bytes())
    with declarations_path.open("ab") as file:
        file.write(stamp)
    if not owned(stage):
        raise BuildError("unexpected Wasm linker output")

    # Never move the old directory aside first. On success the temporary
    # workspace owns the old tree and cleans it up with the other build files.
    if not check_output(output):
        stage.rename(output)
        return
    libc = ctypes.CDLL(None, use_errno=True)
    src, dst = os.fsencode(stage), os.fsencode(output)
    if sys.platform.startswith("linux") and hasattr(libc, "renameat2"):
        result = libc.renameat2(-100, src, -100, dst, 2)  # AT_FDCWD, RENAME_EXCHANGE
    elif sys.platform == "darwin" and hasattr(libc, "renamex_np"):
        result = libc.renamex_np(src, dst, 2)  # RENAME_SWAP
    else:
        raise BuildError("atomic directory exchange is unavailable on this platform")
    if result:
        error = ctypes.get_errno()
        raise OSError(error, os.strerror(error), output)


def link(work, output, native_include, tools_dir):
    for tool in ("emcc", "em++"):
        if not shutil.which(tool):
            raise BuildError(f"{tool} is required (see nix develop .#wasm)")
    if sys.version_info < (3, 12):
        raise BuildError("Python 3.12 or later is required")
    prepared = runtime(work, native_include)
    plan = json.loads((tools_dir / "inputs.json").read_text(encoding="utf-8"))
    closure = Closure(map(Path, plan["sources"]), prepared)
    roots = []
    signatures = []
    for name, symbol, arguments, result in plan["exports"]:
        signatures.append((name, arguments, result))
        entry = closure.resolve(None, "lf_" + symbol)
        if entry is None or entry[0].path != tools_dir / "export.c":
            raise BuildError(f"{name}: missing generated export lf_{symbol}")
        roots.append(entry)
    # The C converters call Lean directly for results wider than 64 bits.
    for kind in ("Nat", "Int"):
        if any(result == kind for _, _, result in signatures):
            decimal = closure.resolve(
                None, "lf_wasm_export_" + kind.lower() + "_decimal"
            )
            if decimal is None or decimal[0].path != tools_dir / "export.c":
                raise BuildError(f"missing {kind} decimal converter")
            roots.append(decimal)
    closure.collect(roots)
    support = [closure.resolve(None, name) for name in SUPPORT_ROOTS]
    if any(item is None for item in support):
        raise BuildError("mismatched Lean stage0 C: missing runtime support symbols")
    closure.collect(support, support=True)
    emitted = closure.emit(work)
    print(
        f"Wasm: {len(closure.used)} C modules, {len(closure.graph)} symbols, "
        f"{len(closure.eager)} eager values",
        flush=True,
    )

    def compile_one(path):
        obj = work / (path.name + ".o")
        run(
            "emcc",
            *FLAGS,
            "-I",
            prepared / "include",
            "-I",
            tools_dir,
            "-c",
            path,
            "-o",
            obj,
        )
        return obj

    units = [*emitted, tools_dir / "leanfran.c", tools_dir / "bridge.c"]
    objs = sorted((prepared / "objects").glob("*.o"))
    with ThreadPoolExecutor(max_workers=min(os.cpu_count() or 1, 4)) as pool:
        objs.extend(pool.map(compile_one, units))
    stage = work / "dist"
    stage.mkdir()
    exports = [
        "_lfw_new",
        "_lfw_delete",
        "_lfw_init",
        "_lfw_run",
        "_lfw_err_ptr",
    ]
    run(
        "em++",
        "-Oz",
        "-fwasm-exceptions",
        "--no-entry",
        "-sMODULARIZE=1",
        "-sEXPORT_ES6=1",
        "-sENVIRONMENT=web,worker,node",
        "-sFILESYSTEM=0",
        "-sALLOW_MEMORY_GROWTH=1",
        "-sABORTING_MALLOC=0",
        "-sSTACK_SIZE=4194304",
        "-sINITIAL_MEMORY=16777216",
        "-sMAXIMUM_MEMORY=268435456",
        "-sERROR_ON_UNDEFINED_SYMBOLS=1",
        "-sEXPORTED_FUNCTIONS=" + ",".join(exports),
        "-sEXPORTED_RUNTIME_METHODS=HEAPU8",
        *objs,
        "-o",
        stage / "runtime.mjs",
    )
    header = "// " + plan["header"] + "\n"
    (stage / "engine.d.mts").write_text(
        header + declarations(signatures), encoding="utf-8"
    )
    engine = (tools_dir / "engine.mjs").read_text(encoding="utf-8")
    (stage / "engine.mjs").write_text(
        header + f"const signatures = {json.dumps(signatures)};\n{engine}",
        encoding="utf-8",
    )
    publish(stage, output)


def main():
    out_arg, include = sys.argv[1:]
    output = Path(out_arg).absolute()
    check_output(output)
    if not output.parent.is_dir():
        raise BuildError(f"output parent is not a directory: {output.parent}")
    with tempfile.TemporaryDirectory(
        prefix=".leanfran-wasm-", dir=output.parent
    ) as tmp:
        link(Path(tmp), output, Path(include), Path(__file__).parent)


if __name__ == "__main__":
    try:
        main()
    except (
        BuildError,
        OSError,
        json.JSONDecodeError,
        subprocess.CalledProcessError,
        tarfile.TarError,
    ) as error:
        sys.exit(f"leanfran --lang wasm: {error}")
