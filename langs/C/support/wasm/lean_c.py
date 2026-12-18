"""Read declarations and initializers in Lean 4.35.0 compiler output."""

import re
from dataclasses import dataclass

VERSION = "4.35.0"
ARCHIVE = f"lean4-{VERSION}"
SHA256 = "6747b099d03d3675f2716e7cf5924a16bfbf75822b13a3d36f51f933ffcc307b"
URL = f"https://codeload.github.com/leanprover/lean4/tar.gz/refs/tags/v{VERSION}"


class BuildError(Exception):
    pass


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
        gate = INIT_GATE.search(code)
        if not gate or gate[1] not in ("_G_initialized", "_G_runtime_initialized"):
            raise BuildError(
                f"{path}: no recognized Lean {VERSION} runtime initializer"
            )
        self.code = code[: gate.start()]
        self.initializer = code[gate.start() :]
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

    def public_names(self):
        return (
            name
            for name, definition in self.defs.items()
            if definition.scope != "static"
        )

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
