#!/usr/bin/env bash
# Compare the scan command with the class files of kotlinc, and check its errors and Lean.ensureFresh: test-scan.sh <leanfran>
set -euo pipefail
leanfran=$(realpath "${1:?usage: maint/Kotlin/test-scan.sh <path to leanfran>}")
cd "$(dirname "$0")/../../langs/Kotlin"

LEANFRAN_VERSION=$("$leanfran" --version | cut -d ' ' -f 2)
LEANFRAN_GENERATOR_VERSION=$("$leanfran" --lang kotlin --generator-version)
LEANFRAN_LEAN_VERSION=$(sed 's/.*:v//' ../../lean-toolchain)
KOTLIN_STDLIB=$(dirname "$(realpath "$(command -v kotlinc)")")/../lib/kotlin-stdlib.jar
export LEANFRAN_VERSION LEANFRAN_GENERATOR_VERSION LEANFRAN_LEAN_VERSION KOTLIN_STDLIB
mkdir -p test-out
work=$(mktemp -d "$PWD/test-out/scan.XXXXXX")
trap 'rm -rf "$work"' EXIT
python3 - "$work" <<'PY'
import concurrent.futures, hashlib, itertools, json, os, pathlib, re, struct, subprocess, sys, zipfile

Q = '"""'
API = "io.github.conao3.leanfran.kotlin"
HEAD = f"package app\n\nimport {API}.LeanBlock\n\n"
work = pathlib.Path(sys.argv[1])
jars = [str(pathlib.Path("test-out", name).resolve()) for name in ("leanfran-kotlin.jar", "leanfran-java.jar")]
stdlib = os.environ["KOTLIN_STDLIB"]
numbers = itertools.count()
pool = concurrent.futures.ThreadPoolExecutor(min(4, os.cpu_count()))


def host(command, data, code=0):
    p = subprocess.run(["java", "-XX:TieredStopAtLevel=1", "-XX:-UsePerfData", "-cp", ":".join(jars), f"{API}.cli.Main", command],
                       input=json.dumps(data), text=True, capture_output=True, env=os.environ | {"LC_ALL": "C.UTF-8"})
    assert p.returncode == code, (code, p)
    assert not (p.stdout if code else p.stderr), p
    return p.stderr if code else json.loads(p.stdout)


def project(files):
    root = work / f"project{next(numbers)}"
    for path, text in files.items():
        target = root / "src/main/kotlin" / path
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(text if isinstance(text, bytes) else text.encode())
    return root


def scan(root, code=0, **config):
    return host("scan", {"format": 1, "root": str(root), "config": config, "require": [{"name": "x"}]}, code)


def locate(block, needle):
    """The source position of the text, as Leanfran.Embed.Diagnostics.locate finds it."""
    text = block["text"]
    offset = len(text[:text.index(needle)].encode())
    base, line, column = [e for e in block["map"] if e[0] <= offset][-1]
    return line, column + len(text.encode()[base:offset].decode())


def blocks_of(result):
    return {b["name"]: b for b in result["blocks"]}


# The four literals, and text that is not code. kotlinc compiles each file, in its own package.
FORMS = (
    HEAD
    + '/* outer /* @LeanBlock("comment", "bad") */ @LeanBlock("comment", "bad") */ // @LeanBlock("line", "bad")\n'
    + 'val quote = \'"\'\nval text = "@LeanBlock(${ "}" + listOf("{", "\\"") /* } */ } $quote \\" \\$x"\n'
    + f'val raw = {Q}@LeanBlock("raw", "bad") ${{ run {{ {Q}}}{Q} }} }} ""{Q}\nval two = $$"$x $${{quote}}"\n'
    + 'fun `odd "name`(): Any = object : Any() {}\n\n'
    + '@LeanBlock("escaped", "a\\n\\tb\\uD83D\\uDE00x\\"\\$c\\\\\\\'\\bd\\r\\ne\\rf\\u0000g $ 5$")\n'
    + f'@LeanBlock(\n    name = "raw",\n    source = {Q}\n        first\n\n      \t\U0001F600e\u0301z \\n $5 "" $\n   \n        last\n    {Q},\n'
    + '    uses = ["escaped", "other.name.forms_two"],\n)\n'
    + '@LeanBlock("dollar", $$"$a $b \\n $$ {n}")\n'
    + f'@LeanBlock(source = $${Q}def s := "$x ${{x}}" -- "{Q}, name = "dollar_raw", uses = arrayOf("raw"))\n'
    + '@LeanBlock("empty", "")\n'
    + 'private class Blocks { val label = run { this@Blocks } }\n')
ODD = ('package app.odd\n\n@file_\nannotation class file_\n\n'
       f'@{API}.LeanBlock("on_object", "a")\ninternal data object Holder\n\n'
       f'@[Deprecated("x") {API}.LeanBlock("on_interface", "b")]\nfun interface Call {{ fun call(): Int }}\n')
INDENTED = (HEAD + f'@LeanBlock("formatted", {Q}\n  def x := 1\n    -- y\n{Q},uses=[])\nprivate class   Owner\n')
LONGEST = "\u3042" * 21000 + "\U0001F600" * 422  # 65,532 bytes; NUL and one more reach the limit.
LONG = HEAD + f'@LeanBlock("long", "{LONGEST}\\u0000a")\nprivate class Blocks\n'


def package(text, name):
    return text.replace("package app\n", f"package {name}\n", 1)


main = {
    "forms/Forms.kt": package(FORMS, "forms"),
    "crlf/Forms.kt": package(FORMS, "crlf").replace("\n", "\r\n"),
    "cr/Forms.kt": package(FORMS, "cr").replace("\n", "\r"),
    "bom/Forms.kt": b"\xef\xbb\xbf" + package(FORMS, "bom").encode(),
    "odd/Odd.kt": ODD,
    "before/Formatted.kt": package(INDENTED, "before"),
    "after/Formatted.kt": package(INDENTED, "after"),
    "other/Two.kt": 'package other.name\n\nimport ' + API + '.LeanBlock\n\n@LeanBlock("forms_two", "")\nobject Two\n',
    "long/Long.kt": package(LONG, "long"),
}
root = project(main)
kotlin = root / "src/main/kotlin"
subprocess.run(["ktfmt", "--kotlinlang-style", kotlin / "after/Formatted.kt"], check=True, capture_output=True)
assert (kotlin / "after/Formatted.kt").read_text() != main["after/Formatted.kt"]

# Runs Lean.ensureFresh in the compiled classes. The owner of a block must stay uninitialized.
(kotlin / "fresh").mkdir()
(kotlin / "fresh/Fresh.kt").write_text(f"""package fresh

import {API}.Lean
import {API}.LeanBlock

@LeanBlock("one", "def x := 1")
@LeanBlock("two", "a\\r\\nb\\rc")
private class Blocks {{
    companion object {{
        init {{
            error("the owner was initialized")
        }}
    }}
}}

object First

object Second

object Third

fun attempt(facade: Class<*>, owner: String, name: String, source: String) {{
    try {{
        Lean.ensureFresh(facade, owner, name, "fresh.$name", Lean.blockHash(source))
        println("fresh")
    }} catch (e: IllegalStateException) {{
        println(e.javaClass.simpleName + " " + e.message?.trim()?.replace("\\n", "|"))
    }}
}}

fun main(args: Array<String>) {{
    if (args.isEmpty()) {{
        repeat(2) {{ attempt(First::class.java, "fresh.Blocks", "one", "def x := 1") }}
        attempt(Second::class.java, "fresh.Blocks", "two", "a\\nb\\nc")
        attempt(First::class.java, "fresh.Blocks", "one", "def x := 2")
    }}
    repeat(2) {{ attempt(Second::class.java, "fresh.Blocks", "one", "edited") }}
    attempt(Third::class.java, "fresh.Blocks", "missing", "")
    attempt(Third::class.java, "fresh.Missing", "one", "")
}}
""")
(work / "Read.java").write_text(f"""import {API}.LeanBlock;

public class Read {{
    public static void main(String[] owners) throws Exception {{
        for (String owner : owners)
            for (var block : Class.forName(owner, false, Read.class.getClassLoader()).getAnnotationsByType(LeanBlock.class))
                System.out.println(owner.substring(0, owner.lastIndexOf('.') + 1) + block.name() + " "
                        + java.util.HexFormat.of().formatHex(block.source().getBytes("UTF-8")));
    }}
}}
""")
compiled = pool.submit(subprocess.run, ["kotlinc", "-J-Xmx1024m", "-J-XX:TieredStopAtLevel=1", "-jvm-target", "21",
                                        "-cp", ":".join(jars), "-d", str(work / "classes"), str(kotlin)],
                       text=True, capture_output=True)

result = scan(root)
assert "require" not in result and result["scope"] == ["src/main/kotlin"] and result["stray"] == []
found = blocks_of(result)
assert len(found) == 5 * 4 + 2 + 2 + 1 + 1 + 2, list(found)
for name, block in found.items():
    pkg, _, last = name.rpartition(".")
    job = block["job"]
    assert block["module"] == "LeanKotlinEmbed." + name and block["path"] == block["module"].replace(".", "/") + ".lean"
    assert job["path"] == pkg and job["block"] == name and job["block_hash"] == block["hash"], block
    assert block["output"]["dir"] == block["origin"]["file"].rpartition("/")[0] + "/_lean"
    assert job["facade"] == "".join(part.capitalize() for part in last.split("_"))
for pkg in ("crlf", "cr", "bom"):
    for name in ("escaped", "raw", "dollar", "dollar_raw", "empty"):
        same, first = found[f"{pkg}.{name}"], found[f"forms.{name}"]
        assert all(same[key] == first[key] for key in ("text", "map", "hash")), (pkg, name)
lines = FORMS.split("\n")


def position(needle, inside=0):
    row = next(i for i, line in enumerate(lines) if needle in line)
    return row + 1, lines[row].index(needle) + 1 + inside


escaped, raw, dollar, dollar_raw, empty = (found["forms." + n] for n in ("escaped", "raw", "dollar", "dollar_raw", "empty"))
assert escaped["text"] == "a\n\tb\U0001F600x\"$c\\'\bd\ne\nf\0g $ 5$", escaped
assert [escaped["origin"][key] for key in ("line", "column")] == list(position('@LeanBlock("escaped"'))
for text, written in {"b\U0001F600": "b\\uD83D", "\U0001F600": "\\uD83D", "x": "x\\\"", "$c": "\\$c", "e\nf": "e\\r", "f": "f\\u", "g": "g $ 5"}.items():
    assert locate(escaped, text) == position(written), (text, locate(escaped, text), position(written))
assert raw["text"] == " first\n\n\U0001F600e\u0301z \\n $5 \"\" $\n\n last", raw
for text in ("first", "\U0001F600", "z", "last"):
    assert locate(raw, text) == position(text + ("e" if text == "\U0001F600" else " \\n" if text == "z" else "")), (text, raw["map"])
assert raw["uses"] == ["forms.escaped", "other.name.forms_two"]
assert raw["prelude"] == "import LeanKotlinEmbed.forms.escaped\nimport LeanKotlinEmbed.other.name.forms_two\n"
assert dollar["text"] == "$a $b \n $$ {n}" and dollar_raw["text"] == 'def s := "$x ${x}" -- "', (dollar, dollar_raw)
assert locate(dollar_raw, "def") == position(Q + "def", 3) and empty["text"] == "" and empty["map"] == [[0, *position('"empty", ""', 10)]]
assert found["before.formatted"]["text"] == found["after.formatted"]["text"] == "def x := 1\n  -- y"
assert host("translate", {"root": str(root), "scan": result, "blocks": {}})["functions"] == []

p = compiled.result()
assert p.returncode == 0, p.stderr
classpath = ":".join([str(work / "classes"), *jars, stdlib])
owners = [b["job"]["owner_class"] for b in result["blocks"]] + ["fresh.Blocks"]
p = subprocess.run(["java", "-XX:-UsePerfData", "-cp", classpath, work / "Read.java", *dict.fromkeys(owners)], text=True, capture_output=True)
assert p.returncode == 0, p.stderr
values = {name: bytes.fromhex("".join(value)).decode() for name, *value in (line.split(" ") for line in p.stdout.splitlines())}
assert values.keys() == set(found), values.keys()
for name, block in found.items():
    value = values[name]
    normal = value.replace("\r\n", "\n").replace("\r", "\n")
    assert block["hash"] == hashlib.sha256(normal.encode()).hexdigest(), (name, value[:200])
    if not name.endswith(("raw", "formatted")):
        assert block["text"] == normal, name

# The classes without their sources, as in a JAR of a dependency.
subprocess.run(["jar", "--create", "--file", work / "app.jar", "-C", work / "classes", "."], check=True)
empty_dir = work / "empty"
empty_dir.mkdir()


def fresh(*args, cwd=empty_dir, **env):
    p = subprocess.run(["java", "-XX:-UsePerfData", "-cp", ":".join([str(work / "app.jar"), *jars, stdlib]), "fresh.FreshKt", *args],
                       text=True, capture_output=True, cwd=cwd, env=os.environ | env)
    assert p.returncode == 0, p
    return p.stdout.splitlines()


def stale(name):
    return f"StaleException leanfran: the Lean block fresh.{name} is out of date; run 'leanfran --lang kotlin sync'"


sync = work / "synced/sub"
sync.mkdir(parents=True)
(work / "synced/build.gradle.kts").touch()
(work / "sync.sh").write_text('#!/bin/sh\necho "$LEANFRAN_AUTO_SYNC $LEANFRAN_SYNC_MODELS $*" >>"$LOG"\necho output\nexit "$STATUS"\n')
(work / "sync.sh").chmod(0o755)
automatic = {"LEANFRAN_AUTO_SYNC": "1", "LEANFRAN_CLI": str(work / "sync.sh")}
runs = [pool.submit(fresh, LEANFRAN_AUTO_SYNC="0"),
        pool.submit(fresh, "stale", cwd=sync, LOG=str(work / "good"), STATUS="0", **automatic),
        pool.submit(fresh, "stale", cwd=sync, LOG=str(work / "bad"), STATUS="3", **automatic)]
checked, good, bad = [run.result() for run in runs]
assert checked == ["fresh"] * 3 + [stale("one")] * 3 + [stale("missing"), stale("one")], checked
command = f"--lang kotlin sync --dir {work}/synced"
assert good == ["fresh"] * 4 and (work / "good").read_text() == f"0 0 {command}\n", good
assert bad == [f"IllegalStateException leanfran {command} failed (exit 3): output"] * 4, bad
assert (work / "bad").read_text() == f"0 0 {command}\n" * 4

# Errors of a block, with its line and column in App.kt.
J = "io.github.conao3.leanfran"
rejected = []


def rejects(text, where, message, head=HEAD):
    rejected.append((project({"App.kt": head + text}), where, message))


def argument(source, column, message):
    rejects(f'@LeanBlock("a", {source})\nprivate class Blocks', f"5:{column}", message)


argument(f'{Q}\n  x\n{Q}.trimIndent()', 0, "")
rejected[-1] = (rejected[-1][0], "7:4", "leanfran removes the common indentation")
argument(f'{Q}|x{Q}.trimMargin()', 25, ".trimMargin()")
argument('"x$y"', 19, "template")
argument('"x${"y"}"', 19, "template")
argument(f'$${Q}\U0001F600$$y{Q}', 23, "template")
argument('"x" + "y"', 21, "single string literal")
argument("SOURCE", 17, "not a constant")
argument('("x")', 17, "string literal")
argument('$$$"x"', 17, "'$$'")
argument('"\\uD83Dx"', 18, "surrogate")
argument('"x\\q"', 19, "escape")
argument('"x", uses = ["y"]', 30, "unknown Lean block app.y")
argument('"x", uses = ["a"]', 30, "uses itself")
argument('"x", ["a", B]', 28, "string literal")
argument('"x", uses = USES', 29, "array")
argument('"x', 17, "not closed")
argument(f'"{LONGEST}\\u0000ab"', 17, "65536 bytes")
rejects(f'@LeanBlock("a", "")\nprivate class B', "3:1", "alias", f"package app\n\nimport {API}.LeanBlock as LeanBlock2\n\n")
rejects('@LeanBlock("a", "")\nprivate class B', "3:1", "instead of '*'", f"package app\n\nimport {API}.*\n\n")
rejects('@LeanBlock("a", "")\nprivate class B', "3:1", "for Java", f"package app\n\nimport {J}.*\n\n")
rejects('@LeanBlock("a", "")\nprivate class B', "3:1", f"import {API}.LeanBlock", "package app\n\n")
for name in ("LeanBlock", "Model", "Ensure"):
    rejects("", "3:1", "for Java", f"package app\n\nimport {J}.{name}\n\n")
rejects(f'@{J}.LeanBlock("a")\nclass B', "5:1", "for Java")
rejects('class A {\n    @LeanBlock("a", "") class B\n}', "6:5", "top-level")
rejects('fun f() {\n    @LeanBlock("a", "") class B\n}', "6:5", "top-level")
rejects('object A {\n    @LeanBlock("a", "") object B\n}', "6:5", "top-level")
rejects('@LeanBlock("a", "")\nval x = 1', "5:1", "top-level")
rejects('@get:LeanBlock("a", "")\nclass B', "5:1", "use-site")
rejects('@LeanBlock("a", "")\nclass B', "1:1", "use-site", f'@file:{API}.LeanBlock("a", "")\npackage app\n\nimport {API}.LeanBlock\n')
rejects("typealias B = LeanBlock", "5:1", "typealias")
rejects('@LeanBlock("a")\nclass B', "5:1", "name and a source")
rejects('@LeanBlock("a", "", text = "")\nclass B', "5:1", "expected the arguments")
for name in ("A", "1a", "_a", "a-b", ""):
    rejects(f'@LeanBlock("{name}", "")\nclass B', "5:12", "lowercase")
rejects('@LeanBlock("a", "")\n@LeanBlock("a", "")\nclass B', "6:1", "duplicate Lean block app.a")
rejects('@LeanBlock("a_b", "")\n@LeanBlock("ab", "")\nclass B', "6:1", "another object")
rejects('@LeanBlock("facts", "")\nclass B\ninterface Facts', "7:1", "the type Facts")
rejects('@LeanBlock("a", "")\nclass B', "3:1", "named package", f"import {API}.LeanBlock\n\n")
rejects('@LeanBlock("a", "")\nclass B', "5:1", "named package", HEAD.replace("app", "app.`in`"))
rejects("/* /* */", "5:1", "comment")
rejects("fun f() {", "5:9", "not closed")
rejects("class C {\n    @Model fun f() = 1\n}", "7:5", "top-level function", HEAD + f"import {API}.Model\n")
invalid = project({"App.kt": HEAD.encode() + b"// \xf0\x9f\x98\x80 \xff"})
rejected.append((invalid, "5:6", "invalid UTF-8"))
# The other annotation wins over the star, and an own annotation is not of leanfran.
other = project({"App.kt": f"package app\n\nimport {API}.*\nimport other.LeanBlock\n\n@LeanBlock class B\n"
                           "@Model class C\n".replace("@Model", "")})

for (at, where, message), error in zip(rejected, pool.map(lambda r: scan(r[0], 254), rejected)):
    file = "src/main/kotlin/App.kt"
    assert error.startswith(f"{file}:{where}: error: ") and message in error, (where, message, error, (at / file).read_bytes()[:300])
assert scan(other)["blocks"] == []

# The files of a project, and the marked functions.
MODELS = f"""package app

import {API}.*
import {API}.Ensure
import {API}.LeanBlock
import {API}.Model

@LeanBlock("spec", "import LeanKotlinModels")
private class Blocks

/** A model. */
@Model(refines = "app.spec.f")
@Ensure("z_last", "Spec.z") @Ensure(label = "first", pred = "Spec.a")
public fun <T : Comparable<T>> f(x: Int): Int = if (x > 0) x else -x

@Ensure("small", "p") internal fun Int.g() = object : Any() {{}}

val type = Int::class

object Holder : Base(1), Other {{
    val x = 1
    @Model("s", "r") fun h() {{}}
}}

@Model fun empty() = 1

@Model(NAME) fun constant() = 1
"""
files = project({"app/Models.kt": MODELS, "b/B.kt": "package b\n", "build/C.kt": "(", "Skip.java": "(",
                 "app/_lean/Spec.kt": "// Code generated by leanfran --lang kotlin (generator 1) from LeanKotlinEmbed.app.spec. DO NOT EDIT.\n(",
                 "Other.kt": "// Code generated by leanfran --lang java (generator 1). DO NOT EDIT.\n("})
for skipped in (".git", ".gradle", ".leanfran", "target"):
    (files / "src/main/kotlin" / skipped).mkdir()
    (files / "src/main/kotlin" / skipped / "D.kt").write_text("(")
outside = project({"Out.kt": "("})
(files / "src/main/kotlin/link").symlink_to(outside)
(files / "src/main/kotlin/Link.kt").symlink_to(outside / "src/main/kotlin/Out.kt")
(files / "outside").symlink_to(outside)
(files / "a.jar").write_bytes(b"1")
result = scan(files)
assert result["data"] == {"sources": ["src/main/kotlin/app/Models.kt", "src/main/kotlin/b/B.kt"],
                          "tests": {"app": "src/main/kotlin/app/_lean"}}
assert result["stray"] == ["src/main/kotlin/app/_lean/Spec.kt"] and result["blocks"][0]["needs_models"] is True
functions = {f["id"]: f for f in result["functions"]}
rows = MODELS.split("\n")
assert {i: f["labels"] for i, f in functions.items()} == {
    "app.Holder.h": ["refines"], "app.constant": ["model"], "app.empty": ["model"],
    "app.f": ["refines", "z_last", "first"], "app.g": ["small"]}, functions
assert functions["app.f"]["data"] == {"refines": "app.spec.f", "requires": "", "ensures": [
    {"label": "z_last", "pred": "Spec.z"}, {"label": "first", "pred": "Spec.a"}],
    "host": {"package": "app", "error": "a generic function"}}
INT = {"type": "kotlin.Int"}
assert functions["app.g"]["data"]["host"] == {"package": "app", "receiver": INT, "params": []}
assert functions["app.constant"]["data"]["host"] == {"package": "app", "params": []}
for name, marker in {"app.f": "fun <T", "app.g": "fun Int", "app.Holder.h": "fun h", "app.empty": "fun empty"}.items():
    line = next(i for i, row in enumerate(rows) if marker in row)
    assert functions[name]["origin"] == {"file": "src/main/kotlin/app/Models.kt", "line": line + 1, "column": rows[line].index(marker) + 1}
assert "not a constant" in functions["app.constant"]["data"]["error"]
translated = host("translate", {"root": str(files), "scan": result, "blocks": {}})
assert [f["error"]["line"] for f in translated["functions"]] == [f["origin"]["line"] for f in result["functions"]]

# The types of the parameters, resolved with the imports, the typealiases and the types of the package.
TYPES = f"""package app

import {API}.*
import {API}.LeanBlock
import {API}.Model
import java.math.BigInteger as Big
import kotlin.collections.List as Items
import other.Shared

@LeanBlock("facts", "") private class Blocks
typealias Natural = @Nat Int
typealias Table = Items<Pair<String, Natural?>>
class Float

@Model("s") fun f(@Suppress("a", "b") a: Map<Int, String> = mapOf<Int, String>(1 to "x"), noinline: @Nat() Long, c: Big?): Int = 1
@Model("s") fun Table.g(x: Shared, y: Facts.Point, z: LeanChar, `in`: Float,) {{}}
@Model("s") fun h(x: java.math.BigInteger, y: () -> Int) = 1
@Model("s") fun vararg(vararg xs: Int) = 1
@Model("s") private fun hidden(x: Int) = 1
@Model("s") suspend fun later(x: Int) = 1
context(x: Int) @Model("s") fun scoped(y: Int) = 1
private object Holder {{
    @Model("s") fun inner(x: Int) = 1
}}
object Shown {{
    private val x = 1
    @Model("s") fun inner(vararg: List<*>) = 1
}}
"""
typed = scan(project({"Types.kt": TYPES}))
hosts = {f["id"]: f["data"]["host"] for f in typed["functions"]}
param = lambda name, type, **rest: {"name": name, "type": {"type": type, **rest}}
assert hosts["app.f"]["params"] == [param("a", "Map", args=[INT, {"type": "kotlin.String"}]), param("noinline", "kotlin.Long", nat=True),
                                    param("c", "java.math.BigInteger", nullable=True)], hosts["app.f"]
assert hosts["app.g"]["receiver"] == {"type": "kotlin.collections.List", "args": [{"type": "kotlin.Pair", "args": [
    {"type": "kotlin.String"}, {"type": "kotlin.Int", "nat": True, "nullable": True}]}]}, hosts["app.g"]
assert hosts["app.g"]["params"] == [param("x", "other.Shared"), param("y", "app.Facts.Point"), param("z", API + ".LeanChar"),
                                    param("in", "app.Float")], hosts["app.g"]
assert {name: host["error"] for name, host in hosts.items() if "error" in host} == {
    "app.h": "a function type", "app.vararg": "a vararg parameter", "app.hidden": "a private function",
    "app.later": "a suspend function", "app.scoped": "a function with context parameters",
    "app.Holder.inner": "a private function", "app.Shown.inner": "a type projection"}, hosts
assert typed["blocks"][0]["job"]["narrow"] == ["app.f:1:Long"]
MARKED = f"import {API}.Model\n@Model(\"s\") fun f(x: Int) = 1\n"
two = scan(project({"A.kt": "package a\n" + MARKED, "B.kt": "package b\n" + MARKED}), 254)
assert "the packages a and b need sources in different directories" in two, two
named = scan(project({"A.kt": "package a\n" + MARKED + "class LeanfranModelTests\n"}), 254)
assert named.startswith("src/main/kotlin/A.kt:4:1: error: the type LeanfranModelTests"), named

hashes = lambda r: {f["id"]: f["hash"] for f in r["functions"]}
variants = [scan(files, paths=["src/main/kotlin", "src/main/kotlin/app"]), scan(files, **{"language-version": "2.4"}),
            scan(files, libraries=["a.jar"])]
(files / "a.jar").write_bytes(b"2")
variants.append(scan(files, libraries=["a.jar"]))
(files / "src/main/kotlin/b/B.kt").write_bytes(b"package b\r\n")
assert hashes(scan(files)) == hashes(result) == hashes(variants[0])
(files / "src/main/kotlin/b/B.kt").write_text("package b\n\nval y = 1\n")
variants.append(scan(files))
for a, b in itertools.combinations(variants, 2):
    assert not set(hashes(a).values()) & set(hashes(b).values())
for config, message in [({"paths": ["missing"]}, "not a directory: missing"), ({"paths": ["outside"]}, "of the project: outside"),
                        ({"paths": [".."]}, "of the project: .."), ({"libraries": ["b.jar"]}, "not a file: b.jar"),
                        ({"language-version": "2.2"}, "2.3, 2.4 or 2.5")]:
    error = scan(files, 254, **config)
    assert error.startswith("leanfran: ") and message in error, error


def references(data):
    """The names of classes and the descriptors in the constant pool of a class file."""
    count, at, texts, classes = struct.unpack(">H", data[8:10])[0], 10, {}, []
    index = 1
    while index < count:
        tag = data[at]
        if tag == 1:
            size = struct.unpack(">H", data[at + 1:at + 3])[0]
            texts[index] = data[at + 3:at + 3 + size].decode("utf-8", "replace")
            at += 3 + size
        else:
            if tag == 7:
                classes.append(struct.unpack(">H", data[at + 1:at + 3])[0])
            at += {3: 5, 4: 5, 5: 9, 6: 9, 7: 3, 8: 3, 9: 5, 10: 5, 11: 5, 12: 5, 15: 4, 16: 3, 17: 5, 18: 5, 19: 3, 20: 3}[tag]
        index += 2 if tag in (5, 6) else 1
    return [texts[c] for c in classes] + [t for t in texts.values() if re.search(r"L[\w/$]+;", t)]


directory = API.replace(".", "/") + "/"
with zipfile.ZipFile(jars[0]) as jar:
    counts = [0, 0]
    for name in jar.namelist():
        if not name.endswith(".class"):
            continue
        command = name.startswith(directory + "cli/")
        if command and "/" in name.removeprefix(directory + "cli/"):
            continue  # The translator runs beside a compiler.
        counts[command] += 1
        bad = r"(^|[^/\w])kotlin/|com/intellij|org/jetbrains" if command else rf"{directory}cli/|(^|[^/\w])kotlin/reflect/|com/intellij|org/jetbrains/kotlin"
        for text in references(jar.read(name)):
            assert not re.search(bad, text), (name, text)
    assert all(counts), counts
print(f"test-scan.sh: {len(found)} blocks equal kotlinc, {len(rejected)} rejected files, freshness and class references passed")
PY
