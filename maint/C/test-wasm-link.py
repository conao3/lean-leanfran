"""Exercise the linker on small Lean C fragments before invoking Emscripten."""

import json
import tempfile
import unittest
from pathlib import Path

from link import BuildError, Closure


def module(declarations, assignments=""):
    return f"""{declarations}
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_Test(uint8_t builtin) {{
lean_object * res;
if (_G_initialized) return lean_io_result_mk_ok(lean_box(0));
_G_initialized = true;
lean_initialize_runtime_module();
{assignments}return lean_io_result_mk_ok(lean_box(0));
}}
"""


def constant(name, dependency):
    return (
        (
            f"LEAN_EXPORT lean_object* {name};\n"
            f"static lean_object* _init_{name}(void){{\nreturn {dependency};\n}}"
        ),
        f"{name} = _init_{name}();\nlean_mark_persistent({name});\n",
    )


class LinkTest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        (self.root / "stdlib").mkdir()
        (self.root / "index.json").write_text("{}")

    def source(self, name, code):
        path = self.root / name
        path.write_text(code)
        return path

    def closure(self, *paths):
        graph = Closure(paths, self.root)
        graph.collect([graph.resolve(None, "l_root")])
        return graph

    def test_lazy_stdlib(self):
        index = {"l_dep": ["Dep.c"], "l_unused": ["Absent.c"]}
        self.source("index.json", json.dumps(index))
        self.source("stdlib/Dep.c", module(*constant("l_dep", "lean_box(0)")))
        app = self.source("A.c", module(*constant("l_root", "l_dep")))
        graph = self.closure(app)
        self.assertEqual([k[1] for k in graph.startup_order()], ["l_dep", "l_root"])

    def test_static_scope_and_literals(self):
        root = self.source(
            "A.c",
            module(
                "static uint8_t local = 1;\nLEAN_EXPORT uint8_t l_root(void){\n"
                '/* } l_missing */\nconst char *s = "lean_io_print { ";\nreturn local;\n}'
            ),
        )
        other = self.source("B.c", module("static uint8_t local = 0;"))
        self.assertEqual([u.path for u in self.closure(root, other).used], [root])

    def test_ambiguous(self):
        code = module(*constant("l_root", "lean_box(0)"))
        with self.assertRaisesRegex(BuildError, "ambiguous"):
            self.closure(self.source("A.c", code), self.source("B.c", code))

    def test_bad_inputs(self):
        decl, init = constant("l_root", "l_missing")
        for code, error in [
            (module(decl, init), "no supported definition"),
            (module(decl, init.splitlines()[0] + "\n"), "persistence marker"),
            (module(decl), "no recognized pure initializer"),
            (module(decl, "unknown();\n"), "unsupported initializer statement"),
            (
                module(*constant("l_root", "lean_io_read()")),
                "unsupported Wasm dependency",
            ),
            (module(*constant("l_root", "l_root")), "cyclic eager initialization"),
        ]:
            with self.subTest(error=error), self.assertRaisesRegex(BuildError, error):
                self.closure(self.source("A.c", code)).startup_order()

    def test_deep_dependencies(self):
        names = ["l_root", *(f"l_z{i}" for i in range(1200))]
        decls, inits = zip(
            *(constant(n, d) for n, d in zip(names, names[1:] + ["lean_box(0)"]))
        )
        app = self.source("A.c", module("\n".join(decls), "".join(inits)))
        self.assertEqual([k[1] for k in self.closure(app).startup_order()], names[::-1])


if __name__ == "__main__":
    unittest.main()
