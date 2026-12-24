"""test_cli.py <leanfran-zig> <directory for temporary files>: the tests of maint/Zig/test-scan.sh."""

import hashlib
import json
import os
import pathlib
import re
import shutil
import subprocess
import sys
import traceback

CLI, WORK = sys.argv[1], pathlib.Path(sys.argv[2])
HERE = pathlib.Path(__file__).parent
HEAD = 'const lf = @import("leanfran");\npub const spec = lf.lean(@import("_lean/spec.zig"), "def same (x : UInt32) : UInt32 := x\\ndef text (s : String) : String := s");\n'
checks = 0


def check(condition, *context):
    global checks
    checks += 1
    assert condition, context


def equal(found, expected):
    check(found == expected, "found", found, "expected", expected)


def run(*args, input="", env=None, unset=(), cwd=None):
    environment = {
        k: v for k, v in {**os.environ, **(env or {})}.items() if k not in unset
    }
    return subprocess.run(
        [CLI, *args],
        input=input,
        text=True,
        check=False,
        capture_output=True,
        env=environment,
        cwd=cwd,
    )


def outcome(result, code, stderr):
    equal((result.returncode, result.stdout, result.stderr), (code, "", stderr))


def ask(command, root, **request):
    result = run(command, input=json.dumps({"format": 1, "root": str(root), **request}))
    equal((result.returncode, result.stderr), (0, ""))
    return json.loads(result.stdout)


def rejects(root, message, **request):
    for command in "scan", "translate":
        outcome(
            run(command, input=json.dumps({"format": 1, "root": str(root), **request})),
            254,
            message + "\n",
        )


def project(name, files):
    root = WORK / name
    for path, text in files.items():
        (root / path).parent.mkdir(parents=True, exist_ok=True)
        (root / path).write_bytes(text if isinstance(text, bytes) else text.encode())
    return root


def tree(root):
    return {
        str(p.relative_to(root)): p.read_bytes() for p in root.rglob("*") if p.is_file()
    }


def key(file, name, uses, text):
    parts = [s.encode() for s in [file, name, *uses, text]]
    return hashlib.sha256(b"".join(b"%d:%s" % (len(s), s) for s in parts)).hexdigest()


def elaborate(scan, translation, out):
    """Reads the outputs with the types of the compiler, and checks the model with Lean."""
    out.mkdir()
    (out / "scan.json").write_text(json.dumps(scan))
    (out / "translation.json").write_text(json.dumps(translation))

    def lean(*args):
        return subprocess.run(
            ["lean", *map(str, args)], text=True, check=False, capture_output=True
        )

    result = lean(
        "--run",
        HERE / "Schema.lean",
        out / "scan.json",
        out / "translation.json",
        out / "Model.lean",
    )
    equal((result.returncode, result.stdout + result.stderr), (0, ""))
    late = {b["name"] for b in scan["blocks"] if b.get("needs_models")}
    pending = [b for b in scan["blocks"] if b["name"] not in late]
    while pending:
        block = next(
            b for b in pending if not {p["name"] for p in pending} & set(b["uses"])
        )
        pending.remove(block)
        file = out / "Block.lean"
        file.write_text(block["prelude"] + block["text"])
        olean = WORK / "lib" / block["path"].replace(".lean", ".olean")
        olean.parent.mkdir(parents=True, exist_ok=True)
        result = lean("-R", out, file, "-o", olean)
        equal((result.returncode, result.stdout + result.stderr), (0, ""))
    result = lean("-R", out, out / "Model.lean")
    equal((result.returncode, result.stdout + result.stderr), (0, ""))


def definitions(block):
    return re.findall(r"^(?:@\[.*?\] *)?def (\S+)", block["text"], re.MULTILINE)


def summaries(scan):
    """What the compiler says about the blocks."""
    return {
        b["name"]: {
            "module": b["module"],
            "files": [],
            "summary": {"defs": definitions(b)},
        }
        for b in scan["blocks"]
        if not b.get("needs_models")
    }


def test_usage():
    version = os.environ["LEANFRAN_VERSION"]
    equal(run("--version").stdout, version + "\n")
    usage = "usage: leanfran-zig <command>\n"
    outcome(run(), 252, usage)
    outcome(run("build"), 252, "leanfran: unknown command 'build'\n")
    for flag in "--help", "-h":
        for args, text in (
            ([], usage),
            (["scan"], "usage: leanfran-zig scan\n"),
            (["translate"], "usage: leanfran-zig translate\n"),
            (["guard"], "usage: leanfran-zig guard --root <dir>\n"),
        ):
            result = run(*args, flag, unset=["LEANFRAN_VERSION"])
            equal((result.returncode, result.stdout, result.stderr), (0, text, ""))
    for command in "sync", "check", "status":
        outcome(
            run(command),
            255,
            "leanfran: the leanfran compiler that ran this module tool is older than "
            f"leanfran-zig {version}; upgrade leanfran\n",
        )
    for args in (
        ["guard"],
        ["guard", "--root"],
        ["guard", "--dir", "."],
        ["guard", "--root", ".", "x"],
    ):
        outcome(run(*args), 252, "usage: leanfran-zig guard --root <dir>\n")
    for command in "scan", "translate":
        outcome(run(command, "x"), 252, f"leanfran: unknown option 'x' for {command}\n")
        for text in "", "{", '{"root": "."} x', "nope":
            result = run(command, input=text)
            check(result.returncode == 252 and result.stdout == "", result)
            check(
                result.stderr.startswith(
                    f"leanfran: the input of {command} is not JSON: "
                ),
                result,
            )
        for text in "[]", "{}", '{"root": 1}', '"x"', "null":
            outcome(
                run(command, input=text),
                252,
                f'leanfran: the input of {command} must be an object with the string "root"\n',
            )
        outcome(
            run(command, input=json.dumps({"root": "/missing"})),
            254,
            "leanfran: not a directory: /missing\n",
        )
        for name, label in (
            ("VERSION", "release"),
            ("GENERATOR_VERSION", "generator"),
            ("LEAN_VERSION", "Lean"),
        ):
            variable = f"LEANFRAN_{name}"
            # The versions count before the options.
            for args in [], ["--root", "."]:
                outcome(
                    run(command, *args, input='{"root": "."}', env={variable: "0.0"}),
                    255,
                    f'leanfran: compiler {label} version "0.0", expected {os.environ[variable]}; '
                    f"install leanfran {version} and the Zig package leanfran {version}\n",
                )
                outcome(
                    run(command, *args, input='{"root": "."}', unset=[variable]),
                    255,
                    "leanfran: run leanfran --lang zig sync, check or status in the Zig project\n",
                )


def test_scan():
    root = WORK / "scan"
    shutil.copytree(HERE / "project", root)
    source = (root / "src/app.zig").read_text()
    # Files that the scan must not read, and code that must not run.
    invalid = "this is not Zig"
    for path in (
        "build.zig",
        "src/zig-pkg/a.zig",
        "src/.zig-cache/a.zig",
        "src/zig-out/a.zig",
        "src/.leanfran/a.zig",
        "src/.git/a.zig",
        "src/.lake/a.zig",
        "src/note.txt",
        "src/_lean/old.zig",
        "src/sub/_lean/deep.zig",
        "src/other/_lean/gone.zig",
    ):
        project("scan", {path: invalid})
    before = tree(root)
    scan = ask("scan", root, require=[{"name": "x"}])
    equal(ask("scan", root, require=[{"name": "x"}]), scan)
    equal(scan["scope"], ["src"])
    equal(scan["require"], [{"name": "x"}])
    equal(scan["stray"], ["src/_lean/old.zig", "src/other/_lean/gone.zig"])
    equal(
        [b["name"] for b in scan["blocks"]],
        ["src/myFacts", "src/one", "src/two", "src/tuple", "src/sub/deep"],
    )
    facts, one, two, late, deep = scan["blocks"]

    lines = [
        "def same (x : Int32) : Int32 := x",
        r"-- é😀 then \n stays",
        "",
        "def positive (x r : Int32) : Bool := x ≤ r",
    ]
    equal(facts["text"], "\n".join(lines))
    equal(
        facts["map"],
        [
            [0, 9, 7],
            [34, 10, 7],
            [34 + len(lines[1].encode()) + 1, 11, 11],
            [34 + len(lines[1].encode()) + 2, 12, 7],
        ],
    )
    # Each offset of the text is the byte of the source that the map gives.
    rows = source.encode().split(b"\n")
    for (offset, row, column), line in zip(facts["map"], lines):
        equal(
            facts["text"].encode()[offset:].split(b"\n")[0], rows[row - 1][column - 1 :]
        )
        equal(rows[row - 1][column - 1 :].decode(), line)
    equal(facts["hash"], key("app.zig", "myFacts", [], facts["text"]))
    equal(facts["module"], "LeanZigEmbed.src.myFacts")
    equal(facts["path"], "LeanZigEmbed/src/myFacts.lean")
    equal(facts["origin"], {"file": "src/app.zig", "line": 8, "column": 1})
    equal(facts["output"], {"file": "src/_lean/my_facts.zig"})
    equal(
        facts["job"],
        {
            "block": "src/myFacts",
            "block_hash": facts["hash"],
            "block_source": facts["text"],
            "uses": [],
            "source_file": "src/app.zig",
            "host_rel": "../app.zig",
            "output_rel": "src/_lean/my_facts.zig",
            "ident": "myFacts",
        },
    )
    equal(one["text"], 'def one := "é\\n😀"\ndef two := 2')
    equal(one["map"], [[0, 15, 51], [len('def one := "é\\n😀"\n'.encode()), 15, 51]])
    equal(
        (two["uses"], two["prelude"]),
        (
            ["src/one", "src/sub/deep"],
            "import LeanZigEmbed.src.one\nimport LeanZigEmbed.src.sub.deep\n",
        ),
    )
    # The names as the source writes them, which `leanWith` compares.
    equal(two["job"]["uses"], ["one", "./sub/deep"])
    equal(deep["job"]["host_rel"], "../b-c.zig")
    equal(two["hash"], key("app.zig", "two", ["one", "./sub/deep"], "def three := two"))
    equal(
        (late["text"], late["uses"], late["needs_models"]),
        ("import LeanZigModels\n", ["src/one"], True),
    )
    check("functions" not in late and two["functions"] == [], late, two)
    equal((deep["uses"], deep["output"]["file"]), ([], "src/sub/_lean/deep.zig"))

    same, counted, zero = scan["functions"]
    equal(
        (same["id"], same["labels"], same["origin"]),
        (
            "src/app.zig#same",
            ["refines", "low"],
            {"file": "src/app.zig", "line": 27, "column": 1},
        ),
    )
    equal(same["data"]["params"], [{"name": "x", "type": "i32"}])
    equal(same["data"]["refines"], {"block": "src/myFacts", "spec": "same"})
    equal(
        same["data"]["ensures"],
        [{"label": "low", "block": "src/myFacts", "spec": "positive"}],
    )
    equal(
        (counted["id"], counted["data"]["testable"], counted["data"]["result"]),
        ("src/app.zig#counted", True, "i32"),
    )
    equal(zero["id"], "src/sub/b-c.zig#zero")
    equal(
        scan["data"],
        {
            "translator_version": "1",
            "functions": {f["id"]: f["hash"] for f in scan["functions"]},
        },
    )

    translation = ask("translate", root, scan=scan, blocks=summaries(scan))
    equal(tree(root), before)
    same, counted, zero = translation["functions"]
    equal((same["model"], same["dependencies"]), ("LeanZigModel.src.app.same", []))
    equal(
        same["csimp"],
        [{"label": "refines", "spec": "same", "extern": "zig:src/app.zig#same"}],
    )
    equal(
        counted["error"],
        {
            "file": "src/app.zig",
            "line": 38,
            "column": 5,
            "message": "unsupported assignment to count",
        },
    )
    check("csimp" not in zero and "error" not in zero, zero)
    equal(zero["model"], "LeanZigModel.src.sub.X_622d63.zero")
    check(
        "LeanZigEmbed.src.tuple" not in translation["modules"][0]["text"], translation
    )
    equal(translation["aggregates"][0]["module"], "LeanZigModels")
    elaborate(scan, translation, WORK / "scan-lean")


def test_hashes():
    app = (HERE / "project/src/app.zig").read_text()
    deep = (HERE / "project/src/sub/b-c.zig").read_text()

    def hashes(name, old, new):
        check(old in app, old)
        scan = ask(
            "scan",
            project(
                f"hash-{name}",
                {"src/app.zig": app.replace(old, new, 1), "src/sub/b-c.zig": deep},
            ),
        )
        return {
            **{b["name"]: b["hash"] for b in scan["blocks"]},
            **{f["id"]: f["hash"] for f in scan["functions"]},
        }

    base = hashes("base", "", "")
    same, counted, zero = (
        "src/app.zig#same",
        "src/app.zig#counted",
        "src/sub/b-c.zig#zero",
    )
    for name, old, new, expected in [
        ("comment", "const text", "// a comment\nconst  text", []),
        ("crlf", "\n", "\r\n", []),
        ("helper", "return x;\n}\n\n// A", "return x + 0;\n}\n\n// A", [same]),
        ("body", "helper(x);", "helper((x));", [same]),
        ("global", "count: u32 = 0", "count: u32 = 1", [counted]),
        ("contract", " ensures=low:", " ensures=lower:", [same]),
        ("block", "x ≤ r", "x ≥ r", ["src/myFacts", same, counted]),
        ("uses", '"./sub/deep"', '"sub/deep"', ["src/two"]),
        ("two", "def three", "def four", ["src/two"]),
    ]:
        if name == "crlf":
            scan = ask(
                "scan",
                project(
                    "hash-crlf",
                    {
                        "src/app.zig": app.replace(old, new),
                        "src/sub/b-c.zig": deep.replace(old, new),
                    },
                ),
            )
            found = {
                **{b["name"]: b["hash"] for b in scan["blocks"]},
                **{f["id"]: f["hash"] for f in scan["functions"]},
            }
        else:
            found = hashes(name, old, new)
        equal(
            (name, sorted(k for k in base if found[k] != base[k])),
            (name, sorted(expected)),
        )
    check(zero in base, base)


def test_paths():
    root = project(
        "paths",
        {
            "lib/a.zig": HEAD,
            "lib/b/c.zig": HEAD,
            "single.zig": HEAD,
            "src/d.zig": HEAD,
            "x.zig": "bad",
        },
    )

    def names(**config):
        return [b["name"] for b in ask("scan", root, config=config)["blocks"]]

    equal(names(), ["src/spec"])
    equal(
        names(paths=["single.zig", "lib", "./lib/b/../b"]),
        ["lib/spec", "lib/b/spec", "spec"],
    )
    rejects(
        root,
        "leanfran: the path ../x of [embed.zig] is outside the project",
        config={"paths": ["../x"]},
    )
    rejects(
        root,
        "leanfran: the path no of [embed.zig] does not exist",
        config={"paths": ["no"]},
    )
    rejects(
        root,
        "leanfran: paths of [embed.zig] must be an array of strings",
        config={"paths": "src"},
    )
    equal(ask("scan", project("empty", {"a.txt": ""}))["blocks"], [])

    # The generated code of a removed block, next to a file that the paths name.
    root = project(
        "stray",
        {
            "main.zig": HEAD,
            "src/main.zig": HEAD,
            "_lean/spec.zig": "",
            "_lean/old.zig": "",
            "_lean/note.txt": "",
            "src/_lean/spec.zig": "",
            "src/_lean/old.zig": "",
            "src/_lean/dir.zig/a.zig": "",
            "src/sub/_lean/old.zig": "",
            "more/_lean/old.zig": "",
        },
    )
    project("outside", {"c.zig": "bad"})
    (root / "src/_lean/link.zig").symlink_to("old.zig")
    (root / "src/_lean/out.zig").symlink_to("../../../outside/c.zig")
    (root / "src/_lean/broken.zig").symlink_to("none.zig")
    (root / "src/more").symlink_to("../more")
    (root / "src/loop").symlink_to(".")
    in_root = ["_lean/old.zig"]
    in_src = ["src/_lean/link.zig", "src/_lean/old.zig"]
    below = ["src/more/_lean/old.zig", "src/sub/_lean/old.zig"]
    for paths, expected in [
        (["main.zig"], in_root),
        (["src/main.zig"], in_src),
        (["src/main.zig", "main.zig"], in_root + in_src),
        (["src"], in_src + below),
        (["src/sub"], below[1:]),
        (["."], in_root + ["more/_lean/old.zig"] + in_src + below),
    ]:
        found = ask("scan", root, config={"paths": paths})["stray"]
        equal((paths, sorted(found)), (paths, sorted(expected)))
    for path in ("_lean/link.zig", "_lean/out.zig", "_lean/broken.zig", "more", "loop"):
        (root / "src" / path).unlink()

    root = project(
        "links", {"src/a.zig": HEAD, "more/b.zig": HEAD, "src/_lean/spec.zig": "bad"}
    )
    project("outside", {"c.zig": "bad", "d/e.zig": "bad"})
    links = {
        "src/out.zig": "../../outside/c.zig",
        "src/outdir": "../../outside/d",
        "src/loop": "..",
        "src/generated.zig": "_lean/spec.zig",
        "src/broken.zig": "none.zig",
    }
    for path, target in links.items():
        (root / path).symlink_to(target)
    equal(
        [b["name"] for b in ask("scan", root)["blocks"]],
        ["src/spec", "src/loop/more/spec"],
    )
    for path in links:
        (root / path).unlink()
    alias = WORK / "alias"
    alias.symlink_to(root)
    equal(
        [b["output"]["file"] for b in ask("scan", alias)["blocks"]],
        ["src/_lean/spec.zig"],
    )
    alias.unlink()


def test_rejected_sources():
    lf = 'const lf = @import("leanfran");\n'
    model = "// leanfran:model refines=spec.same\n"
    for index, (text, message) in enumerate(
        [
            ("pub fn f( {", "1:11: error: expected type expression, found '{'"),
            (
                "// é\nconst x = é;",
                "2:11: error: expected expression, found 'invalid token'",
            ),
            (b"// \xc3\xa9\n// a\xff", "2:5: error: the source is not UTF-8"),
            (
                lf + 'const x = lf.lean(@import("_lean/x.zig"), "");',
                "2:1: error: a Lean block must be a 'pub const'",
            ),
            (
                lf
                + 'const lf2 = lf;\npub const x = lf2.lean(@import("_lean/x.zig"), "");',
                "2:13: error: lf2 is a second name for leanfran; import it with 'const lf2 = @import(\"leanfran\");'",
            ),
            (
                lf + 'pub var x = lf.lean(@import("_lean/x.zig"), "");',
                "2:1: error: a Lean block must be a 'pub const'",
            ),
            (
                lf + 'pub const aB = lf.lean(@import("_lean/aB.zig"), "");',
                '2:24: error: the Lean block aB must import its generated code with @import("_lean/a_b.zig")',
            ),
            (
                lf + 'pub const x = lf.lean(y, "");',
                '2:23: error: the Lean block x must import its generated code with @import("_lean/x.zig")',
            ),
            (lf + "/* é */", "1:32: error: expected type expression, found '/'"),
            (
                lf + "const é = 1;",
                "2:7: error: expected 'an identifier', found invalid bytes",
            ),
            (
                lf + 'pub const x = lf.lean(@import("_lean/x.zig"), y);',
                "2:47: error: the text of a Lean block must be a string literal",
            ),
            (
                lf + 'pub const x = lf.lean(@import("_lean/x.zig"), "a" ++ "b");',
                "2:47: error: the text of a Lean block must be a string literal",
            ),
            (
                lf + 'pub const x = lf.lean(@import("_lean/x.zig"), "\\xff");',
                "2:47: error: the text of the literal is not UTF-8",
            ),
            (
                lf + 'pub const x = lf.lean(@import("_lean/x.zig"));',
                "2:15: error: lean takes 2 arguments",
            ),
            (
                lf
                + 'fn f() void {\n    _ = "é"; _ = lf.lean(@import("_lean/x.zig"), "");\n}',
                "3:19: error: a Lean block must be a file-level 'pub const <name> = leanfran.lean(...)'",
            ),
            (
                lf
                + 'const S = struct {\n    pub const x = lf.lean(@import("_lean/x.zig"), "");\n};',
                "3:19: error: a Lean block must be a file-level 'pub const <name> = leanfran.lean(...)'",
            ),
            (
                lf
                + 'pub const x = lf.leanWith(@import("_lean/x.zig"), .{ .uses = &.{"no"} }, "");',
                "2:1: error: unknown Lean block no in uses",
            ),
            (
                lf
                + 'pub const x = lf.leanWith(@import("_lean/x.zig"), .{ .uses = names }, "");',
                '2:62: error: expected .{ .uses = &.{"<block>"} } with string literals',
            ),
            (
                lf
                + 'pub const x = lf.leanWith(@import("_lean/x.zig"), .{ .other = &.{} }, "");',
                '2:55: error: expected .{ .uses = &.{"<block>"} } with string literals',
            ),
            (
                lf
                + 'pub const aB = lf.lean(@import("_lean/a_b.zig"), "");\npub const a_b = lf.lean(@import("_lean/a_b.zig"), "");',
                "3:1: error: the Lean blocks src/aB and src/a_b have the same generated file src/_lean/a_b.zig",
            ),
            (
                lf
                + 'pub const x = lf.lean(@import("_lean/x.zig"), "/- a -/ import\\n  LeanZigEmbed.src.y");',
                "2:1: error: import another Lean block with leanWith(..., .{ .uses = &.{...} }, ...) instead of 'import LeanZigEmbed...'",
            ),
            (
                HEAD + "/// leanfran:model refines=spec.same\npub fn f() void {}",
                "3:1: error: write '// leanfran:model' with two slashes",
            ),
            (
                HEAD + model + model + "pub fn f(x: u32) u32 { return x; }",
                "4:1: error: duplicate leanfran:model of f",
            ),
            (
                HEAD + "// leanfran:verify\npub fn f(x: u32) u32 { return x; }",
                "3:1: error: unknown directive leanfran:verify",
            ),
            (
                HEAD
                + "// leanfran:model refine=spec.same\npub fn f(x: u32) u32 { return x; }",
                "3:1: error: unknown word 'refine=spec.same' in leanfran:model; expected refines=, requires= or ensures=",
            ),
            (
                HEAD
                + "// leanfran:model refines=spec.same refines=spec.same\npub fn f(x: u32) u32 { return x; }",
                "3:1: error: duplicate refines in leanfran:model",
            ),
            (
                HEAD + model + "fn f(x: u32) u32 { return x; }",
                "3:1: error: leanfran:model must be directly before a file-level 'pub fn'",
            ),
            (
                HEAD + model + "const x = 1;\npub fn f(x: u32) u32 { return x; }",
                "3:1: error: leanfran:model must be directly before a file-level 'pub fn'",
            ),
            (
                HEAD
                + "const S = struct {\n    "
                + model
                + "    pub fn f(x: u32) u32 { return x; }\n};",
                "4:5: error: leanfran:model must be directly before a file-level 'pub fn'",
            ),
        ]
    ):
        rejects(project(f"bad-{index}", {"src/a.zig": text}), "src/a.zig:" + message)
    rejects(
        project(
            "nested",
            {"src/a.zig": "const x = " + "(" * 100000 + "1" + ")" * 100000 + ";"},
        ),
        "src/a.zig:1:4011: error: the source is nested too deeply",
    )


def test_isolation():
    text = HEAD + "const LIMIT: u32 = 3;\n"
    expected = {}

    def define(
        name,
        body,
        error=None,
        line=0,
        contract="refines=spec.same",
        public=True,
        params="x: u32",
    ):
        nonlocal text
        if contract:
            text += f"// leanfran:model {contract}\n"
            expected[name] = error
        text += (
            f"{'pub ' if public else ''}fn {name}({params}) u32 {{\n    {body}\n}}\n"
        )

    def sum(count):
        return "return " + "x +% " * (count - 1) + "x;"

    define("good", "return x;")
    define("deepest", sum(256))
    define("deep", sum(3000), "expression too deep")
    define(
        "after_deep", "return deep(x);", "calls src/a.zig#deep, which is unextracted"
    )
    define(
        "after_after",
        "return after_deep(x) + good(x);",
        "calls src/a.zig#after_deep, which is unextracted",
    )
    define(
        "nested_ifs",
        "if (x == 1) { " * 300 + "return x;" + " }" * 300 + " return x;",
        "expression too deep",
    )
    define(
        "elses",
        "".join(f"if (x == {i}) {{ return {i}; }} else " for i in range(200))
        + "return x;",
    )
    define(
        "too_many_elses",
        "".join(f"if (x == {i}) {{ return {i}; }} else " for i in range(300))
        + "return x;",
        "expression too deep",
    )
    define("defers", "defer {}\n    return x;", "unsupported syntax: defer")
    define("global", "return x + LIMIT;", "unsupported name LIMIT")
    define("itself", "return itself(x);", "unsupported recursion of src/a.zig#itself")
    define("left", "return right(x);", "unsupported recursion of src/a.zig#left")
    define(
        "right",
        "return left(x);",
        "unsupported recursion of src/a.zig#right",
        contract=None,
    )
    define("hidden", "return x catch 0;", contract=None, public=False)
    define(
        "calls_hidden",
        "return hidden(x);",
        "calls src/a.zig#hidden, which is unextracted",
    )
    define(
        "label",
        "return x;",
        "invalid label 'Bad': a label is an identifier that starts with a lowercase letter",
        contract="ensures=Bad:spec.same",
    )
    define(
        "reserved",
        "return x;",
        "invalid label 'refines': a label is an identifier that starts with a lowercase letter",
        contract="ensures=refines:spec.same",
    )
    define(
        "reference",
        "return x;",
        "invalid refines=same: expected <block>.<name>",
        contract="refines=same",
    )
    define(
        "unknown",
        "return x;",
        "unknown Lean block src/nope",
        contract="refines=nope.same",
    )
    define(
        "only_requires",
        "return x;",
        "leanfran:model needs refines= or ensures=",
        contract="requires=spec.same",
    )
    define(
        "wide",
        "return @intCast(x);",
        "unsupported type usize of the parameter x",
        params="x: usize",
    )
    define(
        "generic",
        "return x;",
        "unsupported type anytype of the parameter x",
        params="x: anytype",
    )
    define(
        "known",
        "return x;",
        "unsupported comptime parameter x",
        params="comptime x: u32",
    )
    define("last", "return good(x);")
    text += "// leanfran:model refines=spec.same\npub fn fallible(x: u32) !u32 {\n    return x;\n}\n"
    expected["fallible"] = "unsupported result type !u32"
    root = project("isolation", {"src/a.zig": text})
    scan = ask("scan", root)
    equal(
        [f["id"] for f in scan["functions"]], [f"src/a.zig#{name}" for name in expected]
    )
    labels = {f["data"]["ident"]: f["labels"] for f in scan["functions"]}
    equal(
        (labels["label"], labels["only_requires"], labels["good"]),
        (["model"], ["model"], ["refines"]),
    )
    translation = ask("translate", root, scan=scan, blocks=summaries(scan))
    equal(
        {
            f["id"][len("src/a.zig#") :]: f.get("error", {}).get("message")
            for f in translation["functions"]
        },
        expected,
    )
    rows = {f["id"][len("src/a.zig#") :]: f for f in translation["functions"]}
    equal(rows["last"]["dependencies"], ["src/a.zig#good"])
    check(all("csimp" not in f for f in translation["functions"] if "error" in f), rows)
    parts = [p["functions"] for p in translation["modules"][0]["parts"]]
    equal(
        parts,
        [
            ["src/a.zig#good", "src/a.zig#last"],
            ["src/a.zig#deepest"],
            ["src/a.zig#elses"],
            ["src/a.zig#last"],
        ],
    )
    elaborate(scan, translation, WORK / "isolation-lean")
    # A block that waits for the translation cannot be the spec.
    waiting = ask("translate", root, scan=scan, blocks={})["functions"][0]
    equal(
        waiting["error"]["message"],
        "the Lean block src/spec depends on the translation of the functions",
    )
    equal(ask("translate", project("none", {"src/a.zig": HEAD}))["modules"], [])


def test_missing_definitions():
    root = project(
        "missing",
        {
            "src/a.zig": 'const lf = @import("leanfran");\n'
            'pub const facts = lf.lean(@import("_lean/facts.zig"), "def other (x : UInt32) := x");\n'
            'pub const actual = lf.lean(@import("_lean/actual.zig"), "def same (x : UInt32) := x\\ndef ok (_x r : UInt32) := r == r\\ndef any (_ : UInt32) := true");\n'
            + "".join(
                f"// leanfran:model {words}\npub fn f{i}(x: u32) u32 {{\n    return x;\n}}\n"
                for i, words in enumerate(
                    [
                        "refines=actual.same requires=actual.any ensures=ok:actual.ok",
                        "refines=facts.same",
                        "refines=actual.same requires=facts.any",
                        "refines=actual.same ensures=ok:actual.ok ensures=wrong:facts.ok",
                        "refines=actual.sam",
                        "refines=actual.a.same",
                    ]
                )
            )
        },
    )
    scan = ask("scan", root)
    expected = [
        None,
        "the Lean block src/facts has no definition same",
        "the Lean block src/facts has no definition any",
        "the Lean block src/facts has no definition ok",
        "the Lean block src/actual has no definition sam",
        "the Lean block src/actual has no definition a.same",
    ]

    def errors(blocks):
        found = ask("translate", root, scan=scan, blocks=blocks)["functions"]
        return [f.get("error", {}).get("message") for f in found]

    blocks = summaries(scan)
    equal(errors(blocks), expected)
    # A result without the list of all definitions.
    for block in blocks.values():
        names = [{"lean": n, "name": n} for n in block["summary"].pop("defs")]
        block["summary"] = {"public": names[:1], "raw": names[1:]}
    equal(errors(blocks), expected)
    blocks["src/actual"]["summary"] = {}
    equal(errors(blocks)[0], "the Lean block src/actual has no definition same")


def test_names():
    """Names that Lean has too: keywords, and what the translation uses."""
    names = [
        "none",
        "some",
        "decide",
        "pure",
        "end",
        "where",
        "add",
        "loop",
        "rec",
        "obligation",
        "v_x",
    ]
    body = "var i: u32 = x;\n    while (i < 9 or (i > 9 and i / i == 2)) : (i += 1) {\n        if (i == 5) return i;\n    }\n    if (x == 1) {}\n    return i;"
    text = HEAD + "".join(
        f"// leanfran:model refines=spec.same ensures={name}:spec.low\npub fn {name}(x: u32) u32 {{\n    {body}\n}}\n"
        for name in names
    )
    text = text.replace(
        '"def same', '"def low (x r : UInt32) : Bool := x ≤ r\\ndef same'
    )
    root = project("names", {"src/end.zig": text})
    scan = ask("scan", root)
    translation = ask("translate", root, scan=scan, blocks=summaries(scan))
    equal([f for f in translation["functions"] if "error" in f], [])
    elaborate(scan, translation, WORK / "names-lean")


def test_guard():
    root = project(
        "guard", {"src/a.zig": HEAD, "src/b.zig": HEAD.replace("spec", "other")}
    )
    hashes = {b["output"]["file"]: b["hash"] for b in ask("scan", root)["blocks"]}

    def generated(k):
        return f"// Code generated by leanfran. DO NOT EDIT.\n// Lean\n// leanfran:key {k}\n"

    def stale(*names):
        return "".join(
            f"leanfran: the Lean block {n} is out of date; run 'leanfran --lang zig sync'\n"
            for n in names
        )

    def guard(**options):
        return run(
            "guard",
            "--root",
            str(root),
            unset=["LEANFRAN_AUTO_SYNC", "LEANFRAN_CLI"],
            **options,
        )

    def run_with(**env):
        return subprocess.run(
            [CLI, "guard", "--root", str(root)],
            text=True,
            check=False,
            capture_output=True,
            env={**os.environ, **env},
        )

    def write():
        for path, k in hashes.items():
            project("guard", {path: generated(k)})

    outcome(guard(), 1, stale("src/spec", "src/other"))
    write()
    outcome(guard(), 0, "")
    # The versions of the compiler are not a part of the key.
    outcome(
        run(
            "guard",
            "--root",
            str(root),
            unset=[
                "LEANFRAN_VERSION",
                "LEANFRAN_GENERATOR_VERSION",
                "LEANFRAN_LEAN_VERSION",
            ],
        ),
        0,
        "",
    )
    outcome(run("guard", "--root", ".", cwd=root), 0, "")
    for text in (
        "",
        generated("0" * 64),
        generated(hashes["src/_lean/spec.zig"]).replace("// Lean\n", ""),
        generated(hashes["src/_lean/spec.zig"] + "0"),
    ):
        project("guard", {"src/_lean/spec.zig": text})
        outcome(guard(), 1, stale("src/spec"))
    outcome(
        run_with(LEANFRAN_AUTO_SYNC="0", LEANFRAN_CLI="/bin/false"),
        1,
        stale("src/spec"),
    )
    write()
    project("guard", {"src/a.zig": HEAD.replace("def same", "def  same")})
    outcome(guard(), 1, stale("src/spec"))
    project("guard", {"src/a.zig": HEAD})

    log = WORK / "sync.log"
    files = "".join(
        f"printf '{generated(k)}' >'{root / path}'\n".replace("\n//", "\\n//").replace(
            "\n'", "\\n'"
        )
        for path, k in hashes.items()
    )
    environment = (
        'printf "%s\\n" "$*" "$LEANFRAN_AUTO_SYNC $LEANFRAN_SYNC_MODELS $LEANFRAN_ZIG_CLI" >>'
        + f"'{log}'\n"
    )

    def compiler(body):
        path = WORK / "leanfran"
        path.write_text("#!/bin/sh\n" + environment + body)
        path.chmod(0o755)
        log.write_text("")
        return str(path)

    called = f"--lang zig sync --dir {root}\n0 0 {os.path.realpath(CLI)}\n"
    sync = compiler(files + "echo synced\n")
    outcome(run_with(LEANFRAN_AUTO_SYNC="1", LEANFRAN_CLI=sync), 0, "")
    equal(log.read_text(), "")
    for path, text in (
        ("src/_lean/spec.zig", generated("1")),
        ("src/_lean/other.zig", ""),
    ):
        project("guard", {path: text})
        log.write_text("")
        outcome(run_with(LEANFRAN_AUTO_SYNC="1", LEANFRAN_CLI=sync), 0, "synced\n")
        equal(log.read_text(), called)
    shutil.rmtree(root / "src/_lean")
    (root / "src/_lean").mkdir()
    # Without LEANFRAN_CLI, the compiler is the one on PATH.
    log.write_text("")
    outcome(
        run_with(
            LEANFRAN_AUTO_SYNC="1", LEANFRAN_CLI="", PATH=f"{WORK}:{os.environ['PATH']}"
        ),
        0,
        "synced\n",
    )
    equal(log.read_text(), called)
    project("guard", {"src/_lean/spec.zig": ""})
    failed = f"leanfran: leanfran --lang zig sync --dir {root} failed (exit %d)\n"
    outcome(
        run_with(
            LEANFRAN_AUTO_SYNC="1", LEANFRAN_CLI=compiler("echo broken >&2\nexit 7\n")
        ),
        1,
        "broken\n" + failed % 7,
    )
    equal(log.read_text(), called)
    outcome(
        run_with(LEANFRAN_AUTO_SYNC="1", LEANFRAN_CLI=compiler("kill -9 $$\n")),
        1,
        failed % 137,
    )
    outcome(
        run_with(LEANFRAN_AUTO_SYNC="1", LEANFRAN_CLI="/missing"),
        1,
        "leanfran: could not run /missing (FileNotFound); set LEANFRAN_CLI\n"
        + failed % 127,
    )
    outcome(
        run_with(LEANFRAN_AUTO_SYNC="1", LEANFRAN_CLI=compiler("exit 0\n")),
        1,
        stale("src/spec"),
    )

    write()
    project(
        "guard",
        {
            "leanfran.toml": '[embed.go]\npaths = ["x"]\n[embed.zig]\npaths = ["lib"]\n',
            "lib/c.zig": HEAD,
        },
    )
    outcome(guard(), 1, stale("lib/spec"))
    project("guard", {"leanfran.toml": "[embed.zig\n"})
    outcome(guard(), 254, "leanfran: leanfran.toml is not TOML\n")
    project("guard", {"leanfran.toml": "", "src/a.zig": "pub fn f( {"})
    outcome(
        guard(), 254, "src/a.zig:1:11: error: expected type expression, found '{'\n"
    )
    outcome(
        run("guard", "--root", "/missing"), 254, "leanfran: not a directory: /missing\n"
    )


tests = [
    test_usage,
    test_scan,
    test_hashes,
    test_paths,
    test_rejected_sources,
    test_isolation,
    test_missing_definitions,
    test_names,
    test_guard,
]
failures = 0
for test in tests:
    try:
        test()
    except AssertionError:
        failures += 1
        traceback.print_exc()
if failures:
    sys.exit(f"{failures} of {len(tests)} groups failed")
print(f"{checks} checks of leanfran-zig passed")
