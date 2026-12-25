#!/usr/bin/env bash
# Compare the Lean models of the functions in tests/model/accepted with their evaluation on the JVM, and check the
# reasons for which the functions in tests/model/rejected have none: test-model.sh <leanfran>
set -euo pipefail
leanfran=$(realpath "${1:?usage: maint/Kotlin/test-model.sh <path to leanfran>}")
cd "$(dirname "$0")/../../langs/Kotlin"

LEANFRAN_VERSION=$("$leanfran" --version | cut -d ' ' -f 2)
LEANFRAN_GENERATOR_VERSION=$("$leanfran" --lang kotlin --generator-version)
LEANFRAN_LEAN_VERSION=$(sed 's/.*:v//' ../../lean-toolchain)
export LEANFRAN_VERSION LEANFRAN_GENERATOR_VERSION LEANFRAN_LEAN_VERSION
unset LEANFRAN_KOTLIN_COMPILER KOTLIN_HOME
work=$(mktemp -d "$PWD/test-out/model.XXXXXX")
trap 'rm -rf "$work"' EXIT
python3 - "$work" <<'PY'
import concurrent.futures, itertools, json, os, pathlib, re, shutil, subprocess, sys

API = "io.github.conao3.leanfran.kotlin"
CLASSPATH = ":".join(str(pathlib.Path("test-out", name).resolve())
                     for name in ("leanfran-kotlin.jar", "leanfran-java.jar"))
work = pathlib.Path(sys.argv[1])
fixtures = pathlib.Path("tests/model").resolve()


def run(command, **options):
    p = subprocess.run(command, text=True, capture_output=True, **options)
    assert p.returncode == 0, f"{command}\n{p.stdout[-4000:]}\n{p.stderr[-4000:]}"
    return p


def translate(name, edit=lambda scan: None):
    root = work / name
    shutil.copytree(fixtures / name, root / "src/main/kotlin")
    java = ["java", "-XX:TieredStopAtLevel=1", "-XX:-UsePerfData", "-cp", CLASSPATH]
    scan = json.loads(run([*java, API + ".cli.Main", "scan"], input=json.dumps({"root": str(root), "config": {}})).stdout)
    edit(scan)
    p = run([*java, API + ".cli.Main", "translate"],
            input=json.dumps({"root": str(root), "scan": scan, "blocks": {"spec": {"module": "Spec", "files": []}}}))
    assert not p.stderr, p.stderr
    assert not list((root / ".leanfran/kotlin/tmp").iterdir())
    return json.loads(p.stdout)


# Class files refer to these names in the packages of the compiler distribution only.
def references():
    checked = 0
    for path in [*pathlib.Path("test-out/extractor-classes").rglob("*.class"),
                 *pathlib.Path("test-out/translate-classes").rglob("Extract*.class")]:
        assert b"com/intellij" not in path.read_bytes() and b"com.intellij" not in path.read_bytes(), path
        checked += 1
    assert checked >= 5
    return checked


def rejected():
    def edit(scan):
        next(f for f in scan["functions"] if f["id"] == "constructs.aliased")["data"]["refines"] = "spec.other"

    result = translate("rejected", edit)
    rows = {f["id"]: f for f in result["functions"]}
    expected = {}
    for path in fixtures.glob("rejected/**/*.kt"):
        text = path.read_text()
        package = re.match(r"package (\S+)", text)[1]
        for m in re.finditer(r"// (accepted|rejected: (.*))\n\s*@Model(?:.|\n)*?fun (\w+)", text):
            objects = re.findall(r"^object (\w+)|^}", text[:m.start()], re.M)
            owner = objects[-1] + "." if objects and objects[-1] else ""
            expected[f"{package}.{owner}{m[3]}"] = m[2]
    assert expected.keys() == rows.keys(), expected.keys() ^ rows.keys()
    for name, reason in expected.items():
        found = rows[name].get("error", {}).get("message")
        assert (found is None) == (reason is None) and (reason or "") in (found or ""), (name, reason, found)
    # A rejected function leaves no part, and a function with a helper has that of the helper.
    parts = [part for module in result["modules"] for part in module["parts"]]
    accepted = {name for name, reason in expected.items() if reason is None}
    assert {f for part in parts for f in part["functions"]} == accepted
    assert any("LeanKotlinModel.constructs.increase " in part["text"] and part["functions"] == ["constructs.fine"] for part in parts)
    assert any("fine.obligation.positive" in part["text"] for part in parts)
    assert rows["constructs.fine"]["csimp"] == [{"label": "refines", "spec": "spec.fine", "extern": "kotlin:constructs.fine"}]
    return len(expected)


# The values of each type, in Kotlin and in Lean.
def integers(bits, signed, kotlin, suffix, lean):
    low, high = (-(1 << bits - 1), (1 << bits - 1) - 1) if signed else (0, (1 << bits) - 1)
    values = [low, low + 1, -33, -2, -1, 0, 1, 2, 5, 31, 64, 65, high // 2 + 1, high - 1, high]
    def literal(v):
        if v == low and signed and bits >= 32:
            return kotlin + ".MIN_VALUE"
        return f"({v}{suffix}){'.to' + kotlin + '()' if bits < 32 else ''}"
    return [(literal(v), f"({v} : {lean})") for v in dict.fromkeys(values) if low <= v <= high]


def texts(values):
    escape = lambda s, nul: '"' + s.replace("\0", nul) + '"'
    return [(escape(s, "\\u0000"), escape(s, "\\x00")) for s in values]


def nullable(values):
    return [("null", "none"), *((k, f"(some {l})") for k, l in values)]


ints = lambda *values: [(str(v), f"({v} : Int32)") for v in values]
VALUES = {
    "Byte": integers(8, True, "Byte", "", "Int8"), "Short": integers(16, True, "Short", "", "Int16"),
    "Int": integers(32, True, "Int", "", "Int32"), "Long": integers(64, True, "Long", "L", "Int64"),
    "UByte": integers(8, False, "UByte", "u", "UInt8"), "UShort": integers(16, False, "UShort", "u", "UInt16"),
    "UInt": integers(32, False, "UInt", "u", "UInt32"), "ULong": integers(64, False, "ULong", "uL", "UInt64"),
    "Boolean": [("true", "true"), ("false", "false")],
    "String": texts(["", "abc", "a\U0001F600b", "\U0001F600", "\u00e9\0z", "null"]),
    "List<Int>": [("listOf<Int>()", "[]"), ("listOf(7)", "[7]"), ("listOf(3, -4, 5, 2147483647)", "[3, -4, 5, 2147483647]")],
}
VALUES |= {t + "?": nullable(VALUES[t]) for t in ("Boolean", "String")} | {"Int?": nullable(ints(-2147483648, -1, 0, 1, 9))}
# The arguments of the functions with a loop or a recursion, whose number of steps depends on them.
SMALL = {
    "closed": [ints(-2, 0, 2147483645, 2147483647), ints(-3, 3, 2147483646, 2147483647)],
    "lastElements": [ints(-2147483648, -1, 0, 5, 130, 2147483647)],
    "progressions": [ints(-3, 0, 4, 2147483640, -2147483648), ints(-2147483648, -1, 0, 1, 2, 3, 7, 8, 2147483647)],
    "nested": [ints(-1, 0, 1, 6, 9), ints(-1, 5, 20, 1000)], "whileLoop": [ints(-5, 0, 1, 7, 27, 1048576)],
    "doWhile": [ints(-1, 0, 4, 9)], "search": [ints(-1, 0, 15, 16, 10000)], "collect": [ints(-1, 0, 1, 5)],
    "recursion": [ints(-1, 0, 1, 100)], "element": [VALUES["List<Int>"], ints(-2147483648, -1, 0, 3, 4, 2147483647)],
    "lists": [VALUES["List<Int>"], ints(-1, 0, 3, 4, 7)], "slice": [VALUES["String"], ints(-1, 0, 1, 2, 3, 4, 5), ints(-1, 0, 1, 2, 3, 4, 5)],
    "tail": [VALUES["String"], ints(-1, 0, 1, 2, 3, 4, 5)],
}
LEAN = {"Byte": "Int8", "Short": "Int16", "Int": "Int32", "Long": "Int64", "UByte": "UInt8", "UShort": "UInt16",
        "UInt": "UInt32", "ULong": "UInt64", "Boolean": "Bool", "String": "String", "Unit": "Unit", "Int?": "(Option Int32)",
        "String?": "(Option String)", "Boolean?": "(Option Bool)", "List<Int>": "(List Int32)", "List<Int?>": "(List (Option Int32))",
        "Pair<Boolean, Int>": "(Bool × Int32)"}
SHOW = """
private fun text(value: Any?): String =
    when (value) {
        is String ->
            if (Regex("[\\\\ud800-\\\\udbff](?![\\\\udc00-\\\\udfff])|(?<![\\\\ud800-\\\\udbff])[\\\\udc00-\\\\udfff]").containsMatchIn(value)) "invalidString"
            else value.codePoints().toArray().joinToString(",", "\\"", "\\"")
        is Unit -> "()"
        else -> value.toString()
    }

private inline fun show(run: () -> Any?) =
    println(
        try {
            text(run())
        } catch (e: ArithmeticException) {
            "divisionByZero"
        } catch (e: IndexOutOfBoundsException) {
            "indexOutOfBounds"
        } catch (e: NullPointerException) {
            "nullPointer"
        } catch (e: NoSuchElementException) {
            "empty"
        } catch (e: IllegalArgumentException) {
            "thrown"
        } catch (e: IllegalStateException) {
            "thrown"
        }
    )
"""
ORACLE = """import LeanKotlinModels
open Kotlin

class Show (α : Type) where
  text : α → String

instance : Show String := ⟨fun s => "\\"" ++ ",".intercalate (s.toList.map fun c => toString c.toNat) ++ "\\""⟩
instance : Show Unit := ⟨fun _ => "()"⟩
instance : Show Bool := ⟨toString⟩
instance [Show α] : Show (Option α) := ⟨fun | some x => Show.text x | none => "null"⟩
instance [Show α] : Show (List α) := ⟨fun xs => "[" ++ ", ".intercalate (xs.map Show.text) ++ "]"⟩
instance [Show α] [Show β] : Show (α × β) := ⟨fun (x, y) => s!"({Show.text x}, {Show.text y})"⟩
instance [Show α] : Show (M α) := ⟨fun
  | .ok x => Show.text x
  | .error e => ((reprStr e).splitOn ".").getLast!⟩
""" + "".join(f"instance : Show {t} := ⟨toString⟩\n" for t in ("Int8", "Int16", "Int32", "Int64", "UInt8", "UInt16", "UInt32", "UInt64"))
PROOFS = """import LeanKotlinModels
open Kotlin LeanKotlinModel.model

example : Calculator.clamp.obligation.refines := by
  intro low high x _
  simp only [Calculator.clamp, Calculator.twice, spec.clamp, decide_eq_true_eq,
    I32.div_of_ne_zero (show (2 : Int32) ≠ 0 by decide)]
  split
  next => rfl
  next => split <;> rfl

example : intDiv.obligation.refines → False := by
  intro h
  simpa [intDiv] using h 1 0

example (y : Int32) (h : y ≠ 0) : intDiv Int32.minValue y = .ok (Int32.minValue / y) := by
  simp [intDiv, I32.div_of_ne_zero h]

example : intDiv Int32.minValue (-1) = .ok Int32.minValue := by
  simp [intDiv, I32.div_min_neg_one]

example : safeCall none = none := rfl

example (xs : List Int32) : Ensures (firstElement xs) (fun _ => true) ↔ xs ≠ [] := by
  cases xs <;> simp [firstElement, Kotlin.first]

example (n r : Int32) (h : search n = .ok r) : r * r > n := by
  simp only [search] at h
  generalize hc : loop _ _ _ = c at h
  cases c with
  | error e => simp at h
  | ok v =>
    have := loop_invariant _ (fun _ => True) (fun v => match v with | .inl _ => False | .inr r => r * r > n)
      (fun _ _ _ _ => trivial) (by
        intro s v _ hv
        simp at hv
        split at hv <;> cases hv
        assumption) _ _ _ trivial hc
    cases v <;> simp_all
"""


def accepted():
    functions = []
    for path in sorted(fixtures.glob("accepted/**/*.kt")):
        for m in re.finditer(r'@Model\(refines = "spec\.(\w+)"(?:, requires = "spec\.\w+")?\)\s+(?:private )?fun (\w+)\(([^)]*)\)(?:: ([^={]+?))? [={]', path.read_text()):
            types = [p.split(": ")[1] for p in m[3].split(", ")]
            functions.append((m[1], ("Calculator." if m[2] == "clamp" else "") + m[2], types, m[4] or "Unit"))
    assert len(functions) == len({f[0] for f in functions})
    kotlin = ["package model", SHOW]
    lean = [ORACLE, "def main : IO Unit := do"]
    spec = ["def spec.ordered3 (low high _ : Int32) : Bool := low ≤ high",
            "def spec.clamp (low high x : Int32) : Int32 := if x < low then low else if high < x then high else x * 2 / 2"]
    calls = []
    count = 0
    for index, (specification, name, types, returns) in enumerate(functions):
        values = SMALL.get(name) or [VALUES[t] for t in types]
        count += len(list(itertools.product(*values)))
        names = [f"x{i}" for i in range(len(types))]
        loops = "".join(f"for ({x} in listOf({', '.join(k for k, _ in v)})) " for x, v in zip(names, values))
        kotlin.append(f"private fun run{index}() {{ println(\"{name}\"); {loops}show {{ {name}({', '.join(names)}) }} }}")
        calls.append(f"run{index}()")
        lean.append(f'  IO.println "{name}"')
        for i, (x, t, v) in enumerate(zip(names, types, values)):
            lean.append("  " * (i + 1) + f"for {x} in ([{', '.join(l for _, l in v)}] : List {LEAN[t]}) do")
        lean.append("  " * (len(names) + 1) + f"IO.println (Show.text (LeanKotlinModel.model.{name} {' '.join(names)}))")
        if specification != "clamp":
            spec.append(f"def spec.{specification} : {' → '.join(LEAN[t] for t in [*types, returns])} := default")
    kotlin.append("fun main() {\n" + "\n".join(calls) + "\n}\n")
    (work / "Main.kt").write_text("\n".join(kotlin))
    (work / "Spec.lean").write_text("\n".join(spec) + "\n")
    (work / "Oracle.lean").write_text("\n".join(lean) + "\n")
    (work / "Proofs.lean").write_text(PROOFS)

    def jvm():
        run(["kotlinc", "-J-Xmx1024m", "-J-XX:TieredStopAtLevel=1", "-jvm-target", "21", "-nowarn", "-cp", CLASSPATH, "-d", str(work / "classes"),
             str(work / "Main.kt"), str(fixtures / "accepted")])
        lib = pathlib.Path(shutil.which("kotlinc")).resolve().parent.parent / "lib"
        return run(["java", "-XX:-UsePerfData", "-Dstdout.encoding=UTF-8", "-cp", f"{work / 'classes'}:{lib / 'kotlin-stdlib.jar'}", "model.MainKt"]).stdout

    def model():
        result = translate("accepted")
        assert not [f for f in result["functions"] if "error" in f], result
        assert {f["id"] for f in result["functions"]} == {"model." + f[1] for f in functions}
        env = os.environ | {"LEAN_PATH": f"{pathlib.Path('.lake/build/lib/lean').resolve()}:{work}"}
        def compile(module, text):
            path = work / (module.replace(".", "/") + ".lean")
            path.parent.mkdir(exist_ok=True)
            path.write_text(text)
            p = run(["lean", "-R", str(work), "-o", str(path.with_suffix(".olean")), str(path)], env=env)
            assert "error" not in p.stdout, p.stdout
        compile("Spec", (work / "Spec.lean").read_text())
        for module in result["modules"] + result["aggregates"]:
            compile(module["module"], module["text"] + "".join(p["text"] for p in module.get("parts", [])) + module.get("tail", ""))
        with concurrent.futures.ThreadPoolExecutor() as both:
            proofs = both.submit(run, ["lean", "-DwarningAsError=true", str(work / "Proofs.lean")], env=env)
            output = run(["lean", "--run", str(work / "Oracle.lean")], env=env).stdout
            proofs.result()
        return output

    with concurrent.futures.ThreadPoolExecutor() as both:
        expected = both.submit(jvm)
        found = both.submit(model)
        expected, found = expected.result().splitlines(), found.result().splitlines()
    group = None
    for i, (a, b) in enumerate(itertools.zip_longest(expected, found)):
        if a == b and a in {f[1] for f in functions}:
            group, start = a, i
        assert a == b, f"case {i - start} of {group}: the JVM has {a}, the model has {b}"
    assert len(expected) == count + len(functions)
    # The comparison has each exception that the fragment can throw.
    assert {"divisionByZero", "indexOutOfBounds", "nullPointer", "invalidString", "empty", "thrown"} <= set(expected)
    return len(functions), count


with concurrent.futures.ThreadPoolExecutor() as pool:
    other = pool.submit(rejected)
    names, cases = accepted()
    print(f"test-model.sh: {cases} evaluations of {names} models, the reasons of {other.result()} functions and "
          f"{references()} class files passed")
PY
