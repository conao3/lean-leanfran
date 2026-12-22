#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
export LEANFRAN_VERSION=$("$root/langs/Swift/test-out/leanfran-swift" --version)
export LEANFRAN_GENERATOR_VERSION=$("$root/.lake/build/bin/leanfran" --lang swift --generator-version)
export LEANFRAN_LEAN_VERSION=$(sed 's/.*:v//' "$root/lean-toolchain")
python3 - "$root/langs/Swift/test-out/leanfran-swift" <<'PY'
import hashlib, json, pathlib, re, subprocess, sys, tempfile

with tempfile.TemporaryDirectory() as tmp:
    root = pathlib.Path(tmp)
    file = root / "App.swift"
    def scan(code=0):
        p = subprocess.run([sys.argv[1], "scan"], input=json.dumps({"format":1,"root":tmp}),
                           text=True, capture_output=True)
        assert p.returncode == code, (code,p)
        if code:
            assert re.match(r".+\.swift:\d+:\d+: error:", p.stderr), p.stderr
        else:
            return json.loads(p.stdout)["blocks"]

    file.write_bytes(('/* /* nested */ Leanfran.lean(dynamic) */\n'
                      '// Leanfran.lean("fake", "bad")\n'
                      'let ignored = #"Leanfran.lean("x", "x")"#\n'
                      'Leanfran.lean("one", "a\\nb\\u{1F600}x")\n'
                      'Leanfran.lean("two", uses: ["one"], #"""'+'\n'
                      '\t😀e\u0301\\(raw)\n\n\t\tend\n\t"""#)\n'
                      'Leanfran.lean("three", #"\\(raw)"#)\n'
                      'Leanfran.lean("four", """\n  a\\\n  b\n  """)\n').replace('\n','\r\n').encode())
    one,two,three,four = scan()
    assert one["text"] == "a\nb😀x" and one["map"][-2] == [7,4,36], one
    assert two["text"] == "😀e\u0301\\(raw)\n\n\tend", two
    assert [7,6,5] in two["map"] and [15,8,2] in two["map"], two
    assert three["text"] == r"\(raw)" and four["text"] == "ab"
    assert two["uses"] == ["one"] and two["prelude"] == "import "+one["module"]+"\n"
    assert four["hash"] == hashlib.sha256(b"4:four2:ab").hexdigest()
    for bad in [b'Leanfran.lean(x, "s")',b'Leanfran.lean("x", s)',b'Leanfran.lean("x", "\\(s)")',
                b'Leanfran.lean("x", #"\\#(s)"#)',b'Leanfran.lean("x", uses: [x], "s")',b'//\n\xff',
                b'Leanfran.lean("x", "a")\nLeanfran.lean("x", "b")']:
        file.write_bytes(bad)
        scan(254)
    (root/"sub").mkdir()
    file.write_text('Leanfran.lean("x", "def a := 2")')
    (root/"sub"/"B.swift").write_text('Leanfran.lean("x", uses: ["../x"], "import LeanSwiftModels")')
    a,b = scan()
    assert b["uses"] == ["x"] and b["needs_models"] and b["functions"] == []
    assert b["output"] == {"file":"sub/_Lean/X.swift"}
    with tempfile.TemporaryDirectory() as alias_dir:
        link = pathlib.Path(alias_dir) / "alias"
        link.symlink_to(root)
        p = subprocess.run([sys.argv[1], "scan"], input=json.dumps({"format":1,"root":str(link)}),
                           text=True, capture_output=True)
        assert p.returncode == 0, p
        blocks = json.loads(p.stdout)["blocks"]
        assert [x["output"]["file"] for x in blocks] == ["_Lean/X.swift", "sub/_Lean/X.swift"], blocks
PY
