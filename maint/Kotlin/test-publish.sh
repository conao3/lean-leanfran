#!/usr/bin/env bash
# Check the JAR to publish, the POM and bump-version.sh, without Maven and a network: test-publish.sh
# With --maven-dry-run, build the release bundle with Maven instead, which downloads plugins, and upload nothing.
# Both read the files of make jar-bundle.
set -euo pipefail
mode=${1-}
if [[ $# -gt 1 || ( -n $mode && $mode != --maven-dry-run ) ]]; then
    echo 'usage: maint/Kotlin/test-publish.sh [--maven-dry-run]' >&2
    exit 2
fi
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root/langs/Kotlin"
[[ -f test-out/bundle-javadoc/README ]] || { echo 'test-publish.sh: run make -C langs/Kotlin jar-bundle first' >&2; exit 1; }
work=$(mktemp -d "$PWD/test-out/publish.XXXXXX")
trap 'rm -rf "$work"' EXIT

if [[ $mode == --maven-dry-run ]]; then
    # An installed copy in ~/.m2 would be found by later runs of the compiler.
    mvn -B -f pom.xml -P release -Dgpg.skip -DskipTests -DskipUpload=true -Dmaven.install.skip=true clean deploy
fi

python3 - "$root" "$work" "$mode" <<'PY'
import hashlib, io, json, os, pathlib, re, shutil, subprocess, sys, zipfile
import xml.etree.ElementTree as ET

root, work = map(pathlib.Path, sys.argv[1:3])
API = "io.github.conao3.leanfran.kotlin"
EXTRACTOR = "META-INF/leanfran-kotlin/extractor.jar"
SERVICE = "META-INF/services/org.jetbrains.kotlin.compiler.plugin.CompilerPluginRegistrar"
MANIFEST = "META-INF/MANIFEST.MF"
NS = {"m": "http://maven.apache.org/POM/4.0.0"}
license = (root / "LICENSE").read_bytes()
out = pathlib.Path("test-out").resolve()


def tree(directory):
    return {p.relative_to(directory).as_posix(): p.read_bytes() for p in directory.rglob("*") if p.is_file()}


def entries(jar):
    with zipfile.ZipFile(jar) as z:
        names = [n for n in z.namelist() if not n.endswith("/")]
        assert len(names) == len(set(names)), jar
        return {n: z.read(n) for n in names}


def classes(jar):
    """The entries of the published JAR other than its manifest."""
    found = entries(jar)
    manifest = found.pop(MANIFEST).decode().splitlines()
    assert f"Automatic-Module-Name: {API}" in manifest, manifest
    return found


def one(pattern, path):
    found = re.findall(pattern, path.read_text(), re.M)
    assert len(found) == 1, (path, pattern, found)
    return found[0]


pom = ET.parse("pom.xml").getroot()
version = pom.findtext("m:version", namespaces=NS)
LEAN = "src/main/kotlin/io/github/conao3/leanfran/kotlin/Lean.kt"
assert version == one(r'^def version : String := "(.*)"$', root / "Leanfran/Version.lean")
assert version == one(r'^    public const val VERSION: String = "(.*)"$', pathlib.Path(LEAN))
assert [pom.findtext(f"m:{t}", namespaces=NS) for t in ("groupId", "artifactId")] == ["io.github.conao3", "leanfran-kotlin"]
dependencies = [{c.tag.split("}")[1]: c.text for c in d} for d in pom.findall(".//m:dependency", NS)]
STDLIB = {"groupId": "org.jetbrains.kotlin", "artifactId": "kotlin-stdlib", "version": "2.5.0"}
assert dependencies == [STDLIB, {"groupId": "io.github.conao3", "artifactId": "leanfran-java", "version": "${project.version}"}]

bundle = tree(out / "bundle-classes")
assert classes(out / "leanfran-kotlin.jar") == bundle
assert bundle["META-INF/LICENSE"] == license
for name in ("Lean", "LeanBlock", "Model", "cli/Main", "cli/translate/Translator", "cli/translate/Extract"):
    assert f"{API.replace('.', '/')}/{name}.class" in bundle, name
# A compiler that has the JAR on its class path would load a plugin named there.
assert not [n for n in bundle if n.startswith("META-INF/services/")]
with zipfile.ZipFile(io.BytesIO(bundle[EXTRACTOR])) as z:
    plugin = {n: z.read(n) for n in z.namelist()}
assert plugin == tree(out / "extractor-classes") and SERVICE in plugin
javadoc = tree(out / "bundle-javadoc")
assert javadoc == {"README": pathlib.Path("src/javadoc/README").read_bytes(), "META-INF/LICENSE": license}


def dry_run():
    name = f"leanfran-kotlin-{version}"
    target = pathlib.Path("target")
    published = {}
    with zipfile.ZipFile(target / "central-publishing/central-bundle.zip") as z:
        files = {n: z.read(n) for n in z.namelist() if not n.endswith("/")}
    for suffix in (".jar", "-sources.jar", "-javadoc.jar", ".pom"):
        path = f"io/github/conao3/leanfran-kotlin/{version}/{name}{suffix}"
        data = published[suffix] = files.pop(path)
        for algorithm in ("md5", "sha1", "sha256", "sha512"):
            assert files.pop(f"{path}.{algorithm}").decode().strip() == hashlib.new(algorithm, data).hexdigest(), path
    assert not files, sorted(files)
    assert published[".pom"] == pathlib.Path("pom.xml").read_bytes()
    assert classes(io.BytesIO(published[".jar"])) == bundle
    sources = {**tree(pathlib.Path("src/main/kotlin")), **tree(pathlib.Path("src/main/java")), "META-INF/LICENSE": license}
    sources |= {f"extractor/{n}": data for n, data in tree(pathlib.Path("src/extractor")).items()}
    for suffix, expected in (("-sources.jar", sources), ("-javadoc.jar", javadoc)):
        found = entries(io.BytesIO(published[suffix]))
        del found[MANIFEST]
        assert found == expected, (suffix, found.keys() ^ expected.keys())
    for suffix, data in published.items():
        print(f"{hashlib.sha256(data).hexdigest()}  {name}{suffix}")


def run(command, code=0, **options):
    p = subprocess.run(list(map(str, command)), text=True, capture_output=True, **options)
    assert p.returncode == code, f"{command}: {p.returncode}\n{p.stdout[-4000:]}\n{p.stderr[-4000:]}"
    return p


# A project that has the JARs as Maven names them, away from the build directories.
def consumer():
    libraries = work / "libraries"
    libraries.mkdir()
    jars = [libraries / f"leanfran-{name}-{version}.jar" for name in ("kotlin", "java")]
    for jar, name in zip(jars, ("leanfran-kotlin.jar", "leanfran-java.jar")):
        shutil.copy(out / name, jar)
    classpath = os.pathsep.join(map(str, jars))
    lib = pathlib.Path(shutil.which("kotlinc")).resolve().parent.parent / "lib"

    modules = run(["jar", "--describe-module", "--file", jars[0]]).stdout
    assert f"{API}@{version} automatic" in modules, modules
    # Only Extract, which runs beside a compiler, refers to classes outside the dependencies.
    missing = re.findall(r"^ +(\S+) +-> \S+ +not found$", run(["jdeps", "--multi-release", "21", "-verbose:class", "-cp",
                         f"{jars[1]}{os.pathsep}{lib / 'kotlin-stdlib.jar'}", jars[0]]).stdout, re.M)
    assert missing and all(re.fullmatch(rf"{re.escape(API)}\.cli\.translate\.Extract(\$.*)?", m) for m in missing), missing
    assert "public static final java.lang.String VERSION;" in run(["javap", "-cp", jars[0], f"{API}.Lean"]).stdout

    source = work / "project/src/main/kotlin/app/Main.kt"
    source.parent.mkdir(parents=True)
    source.write_text(f'''package app

import {API}.Lean
import {API}.LeanBlock
import {API}.Model

@LeanBlock("block", "def x := 1") private class Blocks

@Model(refines = "spec.next") fun next(x: Int): Int = x + 1

fun main() {{
    Lean.checkJavaVersion()
    val source = Blocks::class.java.getAnnotation(LeanBlock::class.java).source
    Lean.ensureFresh(Blocks::class.java, "app.Blocks", "block", "app.block", Lean.blockHash(source))
    println("${{Lean.VERSION}} ${{next(1)}}")
}}
''')
    run(["kotlinc", "-J-Xmx1024m", "-J-XX:TieredStopAtLevel=1", "-jvm-target", "21", "-Werror", "-cp", classpath,
         "-d", work / "classes", source])
    main = run(["java", "-XX:-UsePerfData", "-cp", os.pathsep.join([str(work / "classes"), classpath, str(lib / "kotlin-stdlib.jar")]), "app.MainKt"])
    assert main.stdout == f"{version} 2\n", main.stdout

    # The host commands, with the two JARs only: the extractor comes from the JAR.
    java = ["java", "-XX:TieredStopAtLevel=1", "-XX:-UsePerfData", "-cp", classpath]
    assert run([*java, f"{API}.cli.Main", "--version"]).stdout == f"{version}\n"
    lean = (root / "lean-toolchain").read_text().strip().split(":v")[1]
    env = os.environ | {"LEANFRAN_VERSION": version, "LEANFRAN_LEAN_VERSION": lean, "LEANFRAN_GENERATOR_VERSION":
                        one(r'^    public const val GENERATOR_VERSION: String = "(.*)"$', pathlib.Path(LEAN))}
    project = str(work / "project")
    scan = json.loads(run([*java, f"{API}.cli.Main", "scan"], input=json.dumps({"root": project, "config": {}}), env=env).stdout)
    assert [b["name"] for b in scan["blocks"]] == ["app.block"], scan
    data = {"root": project, "scan": scan, "blocks": {"spec": {"module": "Spec", "files": []}}}
    result = json.loads(run([*java, f"{API}.cli.Main", "translate"], input=json.dumps(data), env=env).stdout)
    assert [(f["id"], f.get("error")) for f in result["functions"]] == [("app.next", None)], result
    assert result["modules"], result


# The scripts find the files from their own path, so a copy of the tree is enough.
def bump():
    new = "987.65.4"
    maven = ("<dependency>\n  <groupId>io.github.conao3</groupId>\n  <artifactId>leanfran-kotlin</artifactId>\n"
             f"  <version>{version}</version>\n</dependency>\n")
    gradle = f'dependencies {{\n    implementation("io.github.conao3:leanfran-kotlin:{version}")\n}}\n'
    docs = ("langs/Kotlin/README.md", "docs/kotlin-guide.md")
    targets = (p.relative_to(root).as_posix() for p in (root / "maint/targets").glob("*.toml"))
    scripts = ("maint/Kotlin/bump-version.sh", "maint/version.py", *targets)

    def prepare(name, texts):
        copy = work / name
        files = {f"langs/Kotlin/{p}": pathlib.Path(p).read_text() for p in ("pom.xml", LEAN)} | texts
        for path, text in files.items():
            (copy / path).parent.mkdir(parents=True, exist_ok=True)
            (copy / path).write_text(text)
        (copy / "maint").mkdir()
        for path in scripts:
            (copy / path).parent.mkdir(exist_ok=True)
            shutil.copy(root / path, copy / path)
        return copy, files

    # The documents as they are, without them, and with both forms of the dependency.
    present = {d: (root / d).read_text() for d in docs if (root / d).exists()}
    for name, texts in (("current", present), ("absent", {}), ("written", {d: maven + gradle for d in docs})):
        copy, files = prepare(name, texts)
        run(["bash", copy / "maint/Kotlin/bump-version.sh", new])
        for path, text in files.items():
            changed = [(a, b) for a, b in zip(text.splitlines(), (copy / path).read_text().splitlines(), strict=True) if a != b]
            assert len(changed) == (2 if path in docs else 1), (path, changed)
            assert all(b == a.replace(version, new) for a, b in changed), (path, changed)
        assert {p.relative_to(copy).as_posix() for p in copy.rglob("*") if p.is_file()} == {*files, *scripts}
    copy, _ = prepare("incomplete", {docs[0]: gradle})
    assert "README.md" in run(["bash", copy / "maint/Kotlin/bump-version.sh", new], code=1).stderr
    run(["bash", copy / "maint/Kotlin/bump-version.sh", "1.2"], code=2)


if sys.argv[3]:
    dry_run()
else:
    consumer()
    bump()
PY
echo "test-publish.sh${mode:+ $mode}: passed"
