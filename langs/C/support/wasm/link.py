"""Private linker for Lean 4.35.0's emitted C. No project C files are globbed."""

import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import tarfile
import tempfile
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
from pathlib import Path

VERSION = "4.35.0"
ARCHIVE = f"lean4-{VERSION}"
SHA256 = "6747b099d03d3675f2716e7cf5924a16bfbf75822b13a3d36f51f933ffcc307b"
URL = f"https://codeload.github.com/leanprover/lean4/tar.gz/refs/tags/v{VERSION}"
IDENT = r"[A-Za-z_][A-Za-z_0-9]*"
TOKEN = re.compile(rf"\b{IDENT}\b")
LITERAL = re.compile(
    r"""//[^\n]*|/\*.*?\*/|"(?:[^"\\]|\\.)*"|'(?:[^'\\]|\\.)*'""", re.DOTALL
)
BRACE = re.compile(LITERAL.pattern + r"|[{}]", re.DOTALL)
DECL = re.compile(
    rf"^(?:(static|extern|LEAN_EXPORT)[ \t]+)?"
    rf"((?:const[ \t]+)?{IDENT}(?:[ \t]*\*)*)[ \t]+({IDENT})([^\n]*)$",
    re.MULTILINE,
)
INIT_GATE = re.compile(
    r"^static bool (_G_(?:runtime_|meta_)?initialized) = false;$", re.MULTILINE
)
INIT_HEADER = re.compile(
    rf"LEAN_EXPORT lean_object\*\s+({IDENT})\(uint8_t builtin\) \{{"
)
VALUE = re.compile(rf"({IDENT}) = (_init_\1)\(\);")
FORBIDDEN = (
    "lean_io_",
    "lean_get_",
    "lean_set_",
    "lean_task_",
    "lean_init_task",
    "lean_finalize_task",
    "lean_promise_",
    "lean_uv_",
    "lean_libuv_",
    "lean_dbg_",
    "lean_initialize",
    "lean_run_main",
    "lean_setup_args",
    "lean_eval",
    "lean_elab",
    "lean_sorry",
    "lean_runtime_forget",
)
FLAGS = [
    "-Oz",
    "-fwasm-exceptions",
    "-DLEAN_EMSCRIPTEN",
    "-DNDEBUG",
    "-fvisibility=hidden",
    "-ffunction-sections",
    "-fdata-sections",
]
SUPPORT_ROOTS = (
    "lean_io_error_to_string",
    "lean_io_eprintln",
    "lean_stream_of_handle",
    "lean_list_to_array",
    "lean_array_to_list_impl",
)


class BuildError(Exception):
    pass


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


def runtime_tree(work, native_include):
    parts = (
        "src/runtime",
        "src/include",
        "src/util",
        "src/initialize",
        "stage0/stdlib",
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
    return src, include, work / ARCHIVE / "stage0" / "stdlib"


@dataclass
class Definition:
    scope: str
    kind: str
    ctype: str
    body: str


def startup(path, code, gate):
    """Read the flat runtime initializer; do not run its IO calls or imports."""
    block = code[gate.end() :].lstrip("\n").split("\n}\n", 1)
    lines = block[0].splitlines()
    guard = gate[1]
    if len(block) != 2 or not lines or not INIT_HEADER.fullmatch(lines[0]):
        raise BuildError(f"{path}: unexpected Lean {VERSION} initializer header")
    if lines[1:4] != [
        "lean_object * res;",
        f"if ({guard}) return lean_io_result_mk_ok(lean_box(0));",
        f"{guard} = true;",
    ] or lines[-1:] != ["return lean_io_result_mk_ok(lean_box(0));"]:
        raise BuildError(f"{path}: unexpected Lean {VERSION} initializer layout")
    body = lines[4:-1]
    values = {}
    effectful = set()
    i = 0
    while i < len(body):
        line = body[i]
        value = VALUE.fullmatch(line)
        if value:
            name, init = value.groups()
            mark = f"lean_mark_persistent({name});"
            marked = body[i + 1 : i + 2] == [mark]
            if name in values or name in effectful:
                raise BuildError(f"{path}: duplicate initializer for {name}")
            values[name] = (init, line + ("\n" + mark if marked else ""), marked)
            i += 2 if marked else 1
        elif line in ("lean_initialize_runtime_module();", "lean_initialize();"):
            i += 1
        elif re.fullmatch(rf"res = {IDENT}\((?:builtin)?\);", line):
            if body[i + 1 : i + 2] != ["if (lean_io_result_is_error(res)) return res;"]:
                raise BuildError(f"{path}: unexpected result check after {line}")
            i += 2
            if i < len(body) and (
                assign := re.fullmatch(rf"({IDENT}) = .*res.*;", body[i])
            ):
                effectful.add(assign[1])
                i += 1
                if body[i : i + 1] == [f"lean_mark_persistent({assign[1]});"]:
                    i += 1
            if body[i : i + 1] != ["lean_dec_ref(res);"]:
                raise BuildError(f"{path}: unsupported initializer around {line}")
            i += 1
        else:
            raise BuildError(f"{path}: unsupported initializer statement: {line}")
    return values, effectful


class Unit:
    def __init__(self, path):
        self.path = path
        code = path.read_text(encoding="utf-8")
        gates = list(INIT_GATE.finditer(code))
        if not gates or gates[0][1] not in ("_G_initialized", "_G_runtime_initialized"):
            raise BuildError(
                f"{path}: no recognized Lean {VERSION} runtime initializer"
            )
        self.code = code[: gates[0].start()]
        self.initializer = code[gates[0].start() :]
        self.values = None
        self.effectful = None
        self.defs = {}
        self.externs = set()
        cursor = 0
        while decl := DECL.search(self.code, cursor):
            cursor = decl.end()
            scope, ty, name, tail = decl.groups()
            tail = tail.strip()
            if tail.startswith("("):
                if tail.endswith(";"):
                    self.externs.add(name)
                    continue
                if tail.endswith("{"):
                    end = self.body_end(cursor, name)
                    self.add(name, Definition(scope, "fn", ty, self.code[cursor:end]))
                    cursor = end + 1
                    continue
            elif tail == ";" and scope == "extern":
                self.externs.add(name)
                continue
            elif tail == ";" and scope in ("static", "LEAN_EXPORT"):
                self.add(name, Definition(scope, "zero", ty, ""))
                continue
            elif (
                tail.startswith("=")
                and tail.endswith(";")
                and scope in ("static", "LEAN_EXPORT")
            ):
                self.add(name, Definition(scope, "data", ty, tail))
                continue
            raise BuildError(f"{path}: unexpected emitted declaration: {decl[0]}")

    def body_end(self, cursor, name):
        depth = 1
        for item in BRACE.finditer(self.code, cursor):
            if item[0] == "{":
                depth += 1
            elif item[0] == "}":
                depth -= 1
                if depth == 0:
                    return item.start()
        raise BuildError(f"{self.path}: no closing brace for {name}")

    def add(self, name, definition):
        if name in self.defs:
            raise BuildError(f"{self.path}: duplicate definition of {name}")
        self.defs[name] = definition

    def load_startup(self):
        if self.values is None:
            self.values, self.effectful = startup(
                self.path, self.initializer, INIT_GATE.match(self.initializer)
            )

    def lazy(self, name):
        return (
            (item := self.defs.get(f"{name}_once")) is not None
            and item.scope == "static"
            and item.kind == "data"
            and item.body == "= LEAN_ONCE_CELL_INITIALIZER;"
            and (init := self.defs.get(f"_init_{name}")) is not None
            and init.scope == "static"
            and init.kind == "fn"
        )


class Closure:
    def __init__(self, paths):
        self.units = [Unit(path) for path in paths]
        self.public = defaultdict(list)
        for unit in self.units:
            for name, definition in unit.defs.items():
                if definition.scope != "static":
                    self.public[name].append(unit)
        self.used = set()
        self.graph = {}
        self.eager = {}
        self.seen = set()

    def resolve(self, unit, name):
        if unit is not None and name in unit.defs:
            return unit, name
        choices = self.public.get(name, ())
        if len(choices) > 1:
            paths = ", ".join(str(candidate.path) for candidate in choices)
            raise BuildError(f"ambiguous reachable symbol {name}: {paths}")
        return (choices[0], name) if choices else None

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
            for dep in set(TOKEN.findall(body)):
                if dep == name:
                    continue
                if not support and dep.startswith(FORBIDDEN):
                    raise BuildError(f"{ident}: unsupported Wasm dependency {dep}")
                target = self.resolve(unit, dep)
                if target is not None:
                    edges.add(target)
                elif dep.startswith(("l_", "lp_", "_init_", "lf_")) or (
                    dep in unit.externs and not dep.startswith("lean_")
                ):
                    raise BuildError(f"{ident}: no supported definition for {dep}")
                if target is not None:
                    unit_dep, name_dep = target
                    if unit_dep.lazy(name_dep):
                        once = rf"\blean_{IDENT}_once\(&{name_dep}, &{name_dep}_once, _init_{name_dep}\)"
                        without = re.sub(once, "", body)
                        if re.search(rf"\b{name_dep}\b", without):
                            raise BuildError(
                                f"{ident}: unguarded read of lazy value {name_dep}"
                            )
                # Other lean_* symbols belong to the runtime or its inline header.
                # The final wasm-ld invocation reports any unresolved symbols.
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

    def startup_order(self):
        order = []
        visiting = set()
        done = set()

        def order_key(key):
            unit, name = key
            return str(unit.path), name

        def visit(key):
            if key in done:
                return
            if key in visiting:
                raise BuildError(
                    f"{key[0].path}: cyclic eager initialization of {key[1]}"
                )
            visiting.add(key)
            init = self.eager[key][0]
            pending = [init]
            seen = set()
            while pending:
                node = pending.pop()
                if node in seen:
                    continue
                seen.add(node)
                if node in self.eager:
                    visit(node)
                else:
                    pending.extend(
                        sorted(self.graph[node], key=order_key, reverse=True)
                    )
            visiting.remove(key)
            done.add(key)
            order.append(key)

        for key in sorted(self.eager, key=order_key):
            visit(key)
        return order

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


def link(work, output, api, native_include, root, init, tools_dir):
    if not all(re.fullmatch(IDENT, name) for name in (root, init)):
        raise BuildError("invalid generated C symbol")
    uv = os.environ.get("UV_INCLUDE")
    if not uv or not (Path(uv) / "uv.h").is_file():
        raise BuildError(
            "UV_INCLUDE must name the directory containing uv.h (see nix develop .#wasm)"
        )
    for tool in ("emcc", "em++"):
        if not shutil.which(tool):
            raise BuildError(f"{tool} is required (see nix develop .#wasm)")
    src, include, stdlib = runtime_tree(work, native_include)
    inputs = json.loads((tools_dir / "inputs.json").read_text(encoding="utf-8"))
    sources = [Path(path) for path in inputs]
    for subtree in ("Init", "Std", "Lean/Data"):
        sources.extend(sorted((stdlib / subtree).rglob("*.c")))
    closure = Closure(dict.fromkeys(sources))
    root_key = closure.resolve(None, "lf_" + root)
    if root_key is None:
        raise BuildError(f"C export lf_{root} not found")
    if not re.search(
        rf"^LEAN_EXPORT lean_object\*\s+{re.escape(init)}\(uint8_t builtin\) \{{",
        root_key[0].initializer,
        re.MULTILINE,
    ):
        raise BuildError(f"C export module does not define {init}")
    closure.collect([root_key])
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
    c_support = work / "leanfran-support.c"
    c_support.write_text(
        replace_one(
            (api / "leanfran.c").read_text(),
            "        lean_init_task_manager();\n",
            "",
            api / "leanfran.c",
        ),
        encoding="utf-8",
    )
    runtime = sorted(
        path for path in (src / "runtime").glob("*.cpp") if path.name != "mimalloc.cpp"
    )
    objects = work / "objects"
    objects.mkdir()

    def compile_one(pair):
        i, path = pair
        obj = objects / f"{i}.o"
        if path.suffix == ".cpp":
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
                obj,
            )
        else:
            run(
                "emcc",
                *FLAGS,
                "-I",
                include,
                "-I",
                api,
                f"-DLFW_ROOT={root}",
                f"-DLFW_INIT={init}",
                "-c",
                path,
                "-o",
                obj,
            )
        return obj

    units = [
        *runtime,
        *emitted,
        api / "wasm_export.c",
        c_support,
        tools_dir / "bridge.c",
    ]
    with ThreadPoolExecutor(max_workers=min(os.cpu_count() or 1, 4)) as pool:
        objs = list(pool.map(compile_one, enumerate(units)))
    stage = work / "dist"
    stage.mkdir()
    exports = [
        "_malloc",
        "_free",
        "_lfw_new",
        "_lfw_delete",
        "_lfw_init",
        "_lfw_run",
        "_lfw_out_ptr",
        "_lfw_out_len",
        "_lfw_err_ptr",
        "_lfw_err_len",
    ]
    run(
        "em++",
        "-Oz",
        "-fwasm-exceptions",
        "--no-entry",
        "-sMODULARIZE=1",
        "-sEXPORT_ES6=1",
        "-sENVIRONMENT=worker,node",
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
    shutil.copyfile(tools_dir / "engine.mjs", stage / "engine.mjs")
    for name in ("runtime.wasm", "runtime.mjs", "engine.mjs"):
        if not (stage / name).stat().st_size:
            raise BuildError(f"missing or empty linker output {name}")
    if os.path.lexists(output):
        raise BuildError(f"output directory already exists: {output}")
    stage.rename(output)


def main():
    out_arg, api, include, root, init = sys.argv[1:]
    output = Path(out_arg).absolute()
    if os.path.lexists(output):
        raise BuildError(f"output directory already exists: {output}")
    if not output.parent.is_dir():
        raise BuildError(f"output parent is not a directory: {output.parent}")
    with tempfile.TemporaryDirectory(
        prefix=".leanfran-wasm-", dir=output.parent
    ) as tmp:
        link(
            Path(tmp),
            output,
            Path(api),
            Path(include),
            root,
            init,
            Path(__file__).parent,
        )


if __name__ == "__main__":
    try:
        main()
    except (
        BuildError,
        OSError,
        subprocess.CalledProcessError,
        tarfile.TarError,
    ) as error:
        sys.exit(f"leanfran --lang wasm: {error}")
