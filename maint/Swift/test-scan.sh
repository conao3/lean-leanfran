#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
export LEANFRAN_SWIFT_CLI="$root/langs/Swift/test-out/leanfran-swift"
export LEANFRAN_VERSION=$("$LEANFRAN_SWIFT_CLI" --version)
export LEANFRAN_GENERATOR_VERSION=$("$root/.lake/build/bin/leanfran" --lang swift --generator-version)
export LEANFRAN_LEAN_VERSION=$(sed 's/.*:v//' "$root/lean-toolchain")
python3 - "$LEANFRAN_SWIFT_CLI" "$root/.lake/build/bin/leanfran" <<'PY'
import hashlib, json, pathlib, re, subprocess, sys, tempfile

cli, leanfran = sys.argv[1], sys.argv[2]

with tempfile.TemporaryDirectory() as tmp, tempfile.TemporaryDirectory() as outside:
    root = pathlib.Path(tmp)
    file = root / "App.swift"
    def scan_full(code=0, config=None, pattern=r".+\.swift:\d+:\d+: error:"):
        payload = {"format": 1, "root": tmp}
        if config is not None:
            payload["config"] = config
        p = subprocess.run([cli, "scan"], input=json.dumps(payload),
                           text=True, capture_output=True)
        assert p.returncode == code, (code, p)
        if code:
            assert re.match(pattern, p.stderr), p.stderr
            return None
        return json.loads(p.stdout)

    def scan(code=0):
        out = scan_full(code)
        return None if code else out["blocks"]

    file.write_bytes(('/* /* nested */ Leanfran.lean(dynamic) */\n'
                      '// Leanfran.lean("fake", "bad")\n'
                      'let ignored = #"Leanfran.lean("x", "x")"#\n'
                      'Leanfran.lean("one", "a\\nb\\u{1F600}x")\n'
                      'Leanfran.lean("two", uses: ["one"], #"""'+'\n'
                      '\t😀e\u0301\\(raw)\n\n\t\tend\n\t"""#)\n'
                      'Leanfran.lean("three", #"\\(raw)"#)\n'
                      'Leanfran.lean("four", """\n  a\\\n  b\n  """)\n').replace('\n','\r\n').encode())
    one, two, three, four = scan()
    assert one["text"] == "a\nb😀x" and one["map"][-2] == [7, 4, 36], one
    assert two["text"] == "😀e\u0301\\(raw)\n\n\tend", two
    assert [7, 6, 5] in two["map"] and [15, 8, 2] in two["map"], two
    assert three["text"] == r"\(raw)" and four["text"] == "ab"
    assert two["uses"] == ["one"] and two["prelude"] == "import " + one["module"] + "\n"
    assert four["hash"] == hashlib.sha256(b"4:four2:ab").hexdigest()
    for bad in [b'Leanfran.lean(x, "s")', b'Leanfran.lean("x", s)', b'Leanfran.lean("x", "\\(s)")',
                b'Leanfran.lean("x", #"\\#(s)"#)', b'Leanfran.lean("x", uses: [x], "s")', b'//\n\xff',
                b'Leanfran.lean("x", "a")\nLeanfran.lean("x", "b")',
                b'Leanfran.lean("result", "def a := 1")',
                b'Leanfran.lean("error", "def a := 1")',
                b'Leanfran.lean("string", "def a := 1")',
                b'Leanfran.lean("int", "def a := 1")',
                b'Leanfran.lean("array", "def a := 1")']:
        file.write_bytes(bad)
        scan(254)
    (root / "sub").mkdir()
    file.write_text('Leanfran.lean("x", "def a := 2")')
    # Duplicate block stem across directories is rejected.
    (root / "sub" / "B.swift").write_text('Leanfran.lean("x", "def b := 3")')
    scan(254)
    (root / "sub" / "B.swift").write_text('Leanfran.lean("y", uses: ["../x"], "import LeanSwiftModels")')
    full = scan_full()
    a, b = full["blocks"]
    assert full["scope"] == ["."], full["scope"]
    assert re.fullmatch(r"[0-9a-f]{64}", full["proof_inputs"]), full["proof_inputs"]
    proof_inputs_before = full["proof_inputs"]
    assert b["uses"] == ["x"] and b["needs_models"] and b["functions"] == []
    assert b["output"] == {"file": "sub/_Lean/Y.swift"}

    # Changing an early block updates proof_inputs; changing a needs_models block does not.
    (root / "sub" / "B.swift").write_text('Leanfran.lean("y", uses: ["../x"], "import LeanSwiftModels\\ndef extra := 1")')
    assert scan_full()["proof_inputs"] == proof_inputs_before
    file.write_text('Leanfran.lean("x", "def a := 3")')
    assert scan_full()["proof_inputs"] != proof_inputs_before

    # Scope normalization and symlink / missing path rejection.
    (root / "sub" / "B.swift").write_text('Leanfran.lean("y", "def b := 1")')
    sub_scan = scan_full(config={"paths": ["./sub/", "sub"]})
    assert sub_scan["scope"] == ["sub"], sub_scan["scope"]
    (root / "sub" / "B.swift").write_text('Leanfran.lean("y", uses: ["../x"], "import LeanSwiftModels")')
    (pathlib.Path(outside) / "Out.swift").write_text('Leanfran.lean("out", "def z := 1")')
    (root / "escape").symlink_to(outside)
    (root / "sub" / "nested_escape").symlink_to(outside)
    for bad_cfg in [{"paths": ["escape"]}, {"paths": ["sub/nested_escape"]},
                    {"paths": ["../" + pathlib.Path(outside).name]}, {"paths": ["/tmp"]},
                    {"paths": ["missing_dir"]}]:
        scan_full(254, config=bad_cfg, pattern=r"leanfran\.toml:1:1: error:")
    (root / "escape").unlink()
    (root / "sub" / "nested_escape").unlink()

    # Stray generated files under _Lean are reported while handwritten files are left untouched.
    (root / "_Lean").mkdir()
    (root / "_Lean" / "Old.swift").write_text(
        "// Code generated by leanfran --lang swift (generator 2) from LeanSwiftEmbed.Old. DO NOT EDIT.\n"
    )
    (root / "_Lean" / "Helper.swift").write_text("// Handwritten helper.\nlet helper = 1\n")
    stray_scan = scan_full()
    assert stray_scan["stray"] == ["_Lean/Old.swift"], stray_scan["stray"]

    with tempfile.TemporaryDirectory() as alias_dir:
        link = pathlib.Path(alias_dir) / "alias"
        link.symlink_to(root)
        p = subprocess.run([cli, "scan"], input=json.dumps({"format": 1, "root": str(link)}),
                           text=True, capture_output=True)
        assert p.returncode == 0, p
        blocks = json.loads(p.stdout)["blocks"]
        assert [x["output"]["file"] for x in blocks] == ["_Lean/X.swift", "sub/_Lean/Y.swift"], blocks

# End-to-end sync stray cleanup and early-block proof_inputs staleness transition.
with tempfile.TemporaryDirectory() as proj_tmp:
    proj = pathlib.Path(proj_tmp)
    (proj / "Sources" / "_Lean").mkdir(parents=True)
    (proj / "lean" / "Proofs").mkdir(parents=True)
    (proj / "leanfran.toml").write_text('[embed.swift]\npaths = ["Sources"]\n')
    (proj / "Sources" / "_Lean" / "Orphan.swift").write_text(
        "// Code generated by leanfran --lang swift (generator 2) from LeanSwiftEmbed.Orphan. DO NOT EDIT.\n"
    )
    (proj / "Sources" / "_Lean" / "Handwritten.swift").write_text("let keepMe = 1\n")
    (proj / "Sources" / "App.swift").write_text(
        'Leanfran.lean("helper", "def bonus : Int := 0")\n'
        'Leanfran.lean("facts", "def same (x : Int) : Int := x")\n'
        '// leanfran:model refines=facts.same\n'
        'public func same(_ x: Int) -> Int { x }\n'
    )
    (proj / "lean" / "Proofs" / "Same.lean").write_text(
        'import LeanSwiftModels\n'
        'theorem LeanSwiftModel.same.proof.refines : LeanSwiftModel.same.obligation.refines := by\n'
        '  have _ : bonus = 0 := rfl\n'
        '  intro x; rfl\n'
    )
    r = subprocess.run([leanfran, "--lang", "swift", "check", "--require", "proved"],
                       cwd=proj, text=True, capture_output=True)
    assert r.returncode == 0, (r.stdout, r.stderr)
    assert not (proj / "Sources" / "_Lean" / "Orphan.swift").exists()
    assert (proj / "Sources" / "_Lean" / "Handwritten.swift").exists()
    assert (proj / "Sources" / "_Lean" / "Facts.swift").read_text().find("Swift.Result<Swift.Void, Swift.Error>") != -1

    # Editing the unreferenced early block `helper` changes proof_inputs and marks proofs stale.
    (proj / "Sources" / "App.swift").write_text(
        'Leanfran.lean("helper", "def bonus : Int := 1")\n'
        'Leanfran.lean("facts", "def same (x : Int) : Int := x")\n'
        '// leanfran:model refines=facts.same\n'
        'public func same(_ x: Int) -> Int { x }\n'
    )
    st = subprocess.run([leanfran, "--lang", "swift", "status"],
                        cwd=proj, text=True, capture_output=True)
    assert st.returncode == 1, (st.stdout, st.stderr)
    assert "same [refines]: stale" in st.stdout, st.stdout
PY
