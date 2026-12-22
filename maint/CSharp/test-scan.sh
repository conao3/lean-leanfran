#!/usr/bin/env bash
# Check the blocks, positions and errors of the scan command.
set -euo pipefail
source "$(dirname "$0")/env.sh"
root=$(cd ../.. && pwd)
export LEANFRAN_VERSION=$(dotnet test-out/cli/Leanfran.Cli.dll --version)
export LEANFRAN_GENERATOR_VERSION=$("$root/.lake/build/bin/leanfran" --lang csharp --generator-version)
export LEANFRAN_LEAN_VERSION=$(sed 's/.*:v//' "$root/lean-toolchain")
python3 - "$PWD/test-out/cli/Leanfran.Cli.dll" <<'PY'
import hashlib, json, pathlib, re, subprocess, sys, tempfile

Q = '"""'

with tempfile.TemporaryDirectory() as tmp:
    root = pathlib.Path(tmp)
    file = root / "App.cs"

    def scan(code=0, config={}, at=root):
        p = subprocess.run(["dotnet", sys.argv[1], "scan"], input=json.dumps({"format": 1, "root": str(at), "config": config}),
                           text=True, capture_output=True)
        assert p.returncode == code, (code, p)
        return p.stderr if code else json.loads(p.stdout)["blocks"]

    def write(text, path="App.cs"):
        target = root / path
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(text if isinstance(text, bytes) else text.encode())

    def rejects(text, where, message):
        write(text)
        error = scan(254)
        assert error.startswith(f"App.cs:{where}: error: ") and message in error, (text, error)

    def locate(block, needle):
        """The source position of a character of the text, as Leanfran.Embed.Diagnostics.locate finds it."""
        offset = len(block["text"][:block["text"].index(needle)].encode())
        base, line, column = [e for e in block["map"] if e[0] <= offset][-1]
        return line, column + len(block["text"].encode()[base:offset].decode())

    # Every kind of literal, with LF and CRLF. The blocks are the same.
    text = ('using Leanfran;\n'
            '/* Lean.Block("comment", "bad") */ // Lean.Block("line", "bad")\n'
            'var quoted = @"Lean.Block(""x"", ""x"")";\n'
            '#if DEBUG\nLean.Block("debug", "bad");\n#elif NET10_0_OR_GREATER && !NET11_0_OR_GREATER\nLean.Block("active", "a");\n#else\n'
            'Lean.Block("inactive", "bad");\n#endif\n'
            'Lean.Block("escaped", "a\\n\\tb\\U0001F600x\\"\\x41;\\u0042\\e");\n'
            'Lean.Block("verbatim", @"one ""two"" \\n\n\n\t😀e\u0301z");\n'
            f'Lean.Block(name: "raw", source: {Q}"\n'
            '    first\n\n    \t😀e\u0301z {n} """ \\n\n      \n    last\n'
            f'    {Q}", uses: ["escaped", "./verbatim", "escaped"]);\n'
            f'Lean.Block("line", {Q}😀 "one" \\n{Q}, new[] {{ "raw" }});\n'
            'Lean.Block("empty", "", null);\n')
    write(text)
    blocks = scan()
    write(b"\xef\xbb\xbf" + text.replace("\n", "\r\n").encode())
    assert scan() == blocks
    active, escaped, verbatim, raw, line, empty = blocks
    assert active["name"] == "active" and active["origin"] == {"file": "App.cs", "line": 7, "column": 1}
    assert escaped["text"] == 'a\n\tb😀x"A;B\x1b', escaped
    assert [locate(escaped, c) for c in "ab😀x\"A;B"] == [(11, c) for c in (24, 29, 30, 40, 41, 43, 47, 48)], escaped["map"]
    assert verbatim["text"] == 'one "two" \\n\n\n\t😀e\u0301z', verbatim
    assert [locate(verbatim, c) for c in ("t", "w", "\\", "😀", "z")] == [(12, 32), (12, 33), (12, 38), (14, 2), (14, 5)], verbatim["map"]
    assert raw["text"] == 'first\n\n\t😀e\u0301z {n} """ \\n\n  \nlast', raw
    assert [locate(raw, c) for c in ("f", "\n\t", "😀", "z", "last")] == [(16, 5), (17, 1), (18, 6), (18, 9), (20, 5)], raw["map"]
    assert raw["map"][-1] == [len(raw["text"].encode()), 21, 5], raw["map"]
    assert raw["uses"] == ["escaped", "verbatim"]
    assert raw["prelude"] == "".join(f"import {b['module']}\n" for b in (escaped, verbatim))
    assert line["text"] == '😀 "one" \\n' and locate(line, "o") == (22, 26) and line["uses"] == ["raw"], line
    assert empty["text"] == "" and empty["uses"] == []
    parts = ["", "raw", "escaped", "./verbatim", "escaped", raw["text"]]
    assert raw["hash"] == hashlib.sha256("".join(f"{len(p.encode())}:{p}" for p in parts).encode()).hexdigest()

    # The names of the class, and its namespace.
    write('global using static Leanfran.Lean;\nglobal using Alias = Leanfran.Lean;\nglobal using Package = Leanfran;\n', "Usings.cs")
    write('namespace A.B { namespace @C { class X {\n string a = Block("one_two", ""), b = Alias.Block("b", ""), c = Package.Lean.Block("c", ""),\n'
          'd = global::Leanfran.Lean.Block("d", ""), e = Leanfran.Lean.Block("e", ""); } } }')
    blocks = scan()
    assert [b["name"] for b in blocks] == ["one_two", "b", "c", "d", "e"]
    assert blocks[0]["job"]["as"] == "OneTwo" and blocks[0]["output"] == {"file": "_Lean/OneTwo.g.cs"}
    assert all(b["job"]["path"] == "A.B.C" for b in blocks)
    (root / "Usings.cs").unlink()
    # A project file can have the `using`. Methods of other types are not blocks.
    write('namespace N;\nclass X { static string Block(string a, string b) => a; string a = Lean.Block("a", ""), b = Block("b", a), c = Other.Block("c", ""); }')
    assert [b["name"] for b in scan()] == ["a"]
    write('namespace N;\nstatic class Lean { public static string Block(string a, string b) => a; }\nclass X { string a = Lean.Block("a", ""); }')
    assert scan() == []

    for argument, column, message in [
            ('name, "s"', 12, "string literal"), ('"x", s', 17, "string literal"), ('"x", $"{s}"', 17, "interpolated"),
            ('"x", $"s"', 17, "interpolated"), ('"x", "a" + "b"', 17, "string literal"), ('"x", "s"u8', 17, "string literal"),
            ('"x", ("s")', 17, "string literal"), ('"x", "s", [u]', 23, "string literal"), ('"x", "s", [.. u]', 22, "array"),
            ('"x", "s", u', 22, "array"), ('source: "s", name: "x"', 12, "order"), ('"x"', 1, "name and a source"),
            ('"1x", "s"', 12, "letters"), ('"x-y", "s"', 12, "letters"), ('"x", "a\\uD800"', 19, "surrogate"),
            ('"x", "s", ["../../y"]', 23, "invalid reference"), ('"x", "s", ["y"]', 23, "unknown Lean block y")]:
        rejects(f"Lean.Block({argument});", f"1:{column}", message)
    rejects('Lean.Block("a_b", "");\nLean.Block("aB", "");', "2:1", "duplicate Lean block aB")
    rejects('using Leanfran;\nvar s = Lean.Block("facts", "");\nclass Facts;', "2:9", "the class Facts")
    rejects('Lean.Block("system", "");', "1:1", "cannot generate the class System")
    for space in ("System.X", "Leanfran", "A.@class", "Ünicode"):
        rejects(f'namespace {space};\nclass X {{ string a = global::Leanfran.Lean.Block("a", ""); }}', "2:22", "cannot generate the class")
    rejects('namespace N;\nclass Lean;\nclass X { string a = Lean.Block("a", ""); }', "3:22", "can refer to N.Lean")
    rejects('using Leanfran;\nusing M;\nLean.Block("a", "");\nnamespace M { class Lean; }', "3:1", "can refer to M.Lean")
    rejects('Lean.Block("a", "b);', "1:17", "CS1010")
    rejects(b"//\xf0\x9f\x98\x80\n//\xf0\x9f\x98\x80 \xff", "2:5", "invalid UTF-8")

    # Directories: build outputs, generated code and links are not read.
    write('Lean.Block("x", "def a := 2");')
    write('Lean.Block("x", "", ["../x"]);', "sub/B.cs")
    for skipped in ("bin", "obj", "_Lean", ".hidden", "sub/obj"):
        write('Lean.Block("skipped", "");', f"{skipped}/C.cs")
    (root / "link").symlink_to(root / "sub")
    a, b = scan()
    assert b["name"] == "sub/x" and b["uses"] == ["x"] and b["output"] == {"file": "sub/_Lean/X.g.cs"}
    assert [x["name"] for x in scan(config={"paths": [".", "./sub/"]})] == ["x", "sub/x"]
    assert "not a directory: missing" in scan(254, {"paths": ["missing"]})
    with tempfile.TemporaryDirectory() as other:
        link = pathlib.Path(other) / "alias"
        link.symlink_to(root)
        assert scan(at=link) == [a, b]
PY
echo "test-scan.sh: passed"
