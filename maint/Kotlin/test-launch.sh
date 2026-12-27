#!/usr/bin/env bash
# Check where the translation finds the Kotlin compiler, and how it runs it: test-launch.sh <leanfran>
set -euo pipefail
leanfran=$(realpath "${1:?usage: maint/Kotlin/test-launch.sh <path to leanfran>}")
cd "$(dirname "$0")/../../langs/Kotlin"

LEANFRAN_VERSION=$("$leanfran" --version | cut -d ' ' -f 2)
LEANFRAN_GENERATOR_VERSION=$("$leanfran" --lang kotlin --generator-version)
LEANFRAN_LEAN_VERSION=$(sed 's/.*:v//' ../../lean-toolchain)
export LEANFRAN_VERSION LEANFRAN_GENERATOR_VERSION LEANFRAN_LEAN_VERSION
work=$(mktemp -d "$PWD/test-out/launch.XXXXXX")
trap 'rm -rf "$work"' EXIT
python3 - "$work" <<'PY'
import concurrent.futures, hashlib, json, os, pathlib, re, shutil, subprocess, sys, zipfile

API = "io.github.conao3.leanfran.kotlin"
CLASSPATH = ":".join(str(pathlib.Path("test-out", name).resolve())
                     for name in ("leanfran-kotlin.jar", "leanfran-java.jar"))
work = pathlib.Path(sys.argv[1])
java = shutil.which("java")
lib = pathlib.Path(shutil.which("kotlinc")).resolve().parent.parent / "lib"
feature = int(re.search(r'version "(\d+)', subprocess.run([java, "-version"], capture_output=True, text=True).stderr)[1])
root = work / "project"
source = root / "src/main/kotlin/app/Calc.kt"
source.parent.mkdir(parents=True)
source.write_text(f'package app\n\nimport {API}.Model\n\n@Model(refines = "spec.same") fun same(x: Int): Int = x\n')
nowhere = work / "nowhere"
nowhere.mkdir()
CLEAN = {k: v for k, v in os.environ.items() if k not in ("LEANFRAN_KOTLIN_COMPILER", "KOTLIN_HOME", "JAVA_TOOL_OPTIONS")}
CLEAN |= {"PATH": str(nowhere), "HOME": str(nowhere)}


def run(main, data, env):
    return subprocess.run([java, "-XX:TieredStopAtLevel=1", "-XX:-UsePerfData", "-cp", CLASSPATH, f"{API}.cli.{main[0]}", *main[1:]],
                          input=json.dumps(data), text=True, capture_output=True, env=env)


scan = json.loads(run(["Main", "scan"], {"root": str(root), "config": {}}, CLEAN).stdout)


def translate(compiler=None, scan=scan, **env):
    config = {} if compiler is None else {"compiler": compiler}
    return run(["Main", "translate"], {"root": str(root), "scan": scan, "blocks": {}, "config": config}, CLEAN | env)


def fails(expected, *args, **env):
    p = translate(*args, **env)
    assert p.returncode == 255 and not p.stdout and p.stderr.startswith("leanfran: "), p
    assert all(text in p.stderr for text in expected), (expected, p.stderr)
    # Each message tells how to get a compiler.
    assert "org.jetbrains.kotlin:kotlin-compiler-embeddable:2.5.0" in p.stderr and "LEANFRAN_KOTLIN_COMPILER" in p.stderr, p


def works(*args, **env):
    p = translate(*args, **env)
    assert p.returncode == 0 and p.stderr == "", p
    result = json.loads(p.stdout)
    assert [f.get("error") for f in result["functions"]] == [None], result
    assert "def LeanKotlinModel.app.same (" in result["modules"][0]["parts"][0]["text"], result


def jar(path, version=None):
    path.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(path, "w") as z:
        z.writestr("META-INF/MANIFEST.MF", "Manifest-Version: 1.0\n")
        if version:
            z.writestr("META-INF/compiler.version", version)
            z.writestr("org/jetbrains/kotlin/cli/jvm/K2JVMCompiler.class", b"")
    return path


def distribution(name, version):
    home = work / name
    jar(home / "lib/kotlin-compiler.jar", version)
    jar(home / "lib/kotlin-stdlib.jar")
    (home / "bin").mkdir()
    (home / "bin/kotlinc").write_text("#!/bin/sh\nexit 99\n")
    (home / "bin/kotlinc").chmod(0o755)
    return home


def artifact(home, group, name, version, dependencies=(), content=None, compiler=None):
    directory = home / ".m2/repository" / group.replace(".", "/") / name / version
    directory.mkdir(parents=True)
    target = directory / f"{name}-{version}.jar"
    target.symlink_to(content) if content else jar(target, compiler)
    items = "".join(f"<dependency><groupId>{g}</groupId><artifactId>{a}</artifactId><version>{v}</version>"
                    f"<scope>{scope}</scope></dependency>" for g, a, v, scope in dependencies)
    (directory / f"{name}-{version}.pom").write_text(f"<project><dependencies>\n{items}\n</dependencies></project>\n")


KOTLIN = "org.jetbrains.kotlin"
EMBEDDABLE = "kotlin-compiler-embeddable"
checks = []
check = lambda function, *args, **env: checks.append((function, args, env))

# Every place has another version that is not supported, so that the message tells which one was used.
places = {n: distribution(f"kotlin-2.3.{n}", f"2.3.{n}") for n in (1, 2, 3, 4)}
links = work / "links"
links.mkdir()
(links / "kotlinc").symlink_to(places[4] / "bin/kotlinc")
old = work / "old"
artifact(old, KOTLIN, EMBEDDABLE, "2.3.5", compiler="2.3.5")
every = {"LEANFRAN_KOTLIN_COMPILER": str(places[1]), "KOTLIN_HOME": str(places[3]), "PATH": f"{nowhere}:{links}", "HOME": str(old)}
unsupported = lambda n: [f"2.3.{n}", "is not supported, expected 2.5 or 2.4"]
check(fails, unsupported(1), str(places[2]), **every)
every["LEANFRAN_KOTLIN_COMPILER"] = ""
check(fails, unsupported(2), "../kotlin-2.3.2/lib", **every)
check(fails, unsupported(3), **every)
del every["KOTLIN_HOME"]
check(fails, unsupported(4), **every)
del every["PATH"]
check(fails, unsupported(5), **every)
check(fails, ["could not find a Kotlin compiler"])
check(fails, ["2.6.0", "is not supported"], LEANFRAN_KOTLIN_COMPILER=str(distribution("kotlin-2.6.0", "2.6.0")))

# A setting without a compiler does not fall back to another place.
real = {"PATH": str(lib.parent / "bin")}
check(fails, ["LEANFRAN_KOTLIN_COMPILER has no compiler", "no-such"], LEANFRAN_KOTLIN_COMPILER="no-such", **real)
check(fails, ["[embed.kotlin] compiler has no compiler"], "no-such", **real)
check(fails, ["KOTLIN_HOME has no Kotlin compiler"], KOTLIN_HOME=str(nowhere), **real)
check(fails, ["has no kotlin-stdlib JAR"], LEANFRAN_KOTLIN_COMPILER=str(lib / "kotlin-compiler.jar"))

# The newest supported version of the Maven repository, with the dependencies at run time.
partial = work / "partial"
for version in ("2.4.21", "2.5.0", "2.5.10", "2.5.9", "2.6.0"):
    artifact(partial, KOTLIN, EMBEDDABLE, version, [(KOTLIN, "kotlin-stdlib", version, "compile")], compiler=version)
check(fails, ["needs org.jetbrains.kotlin:kotlin-stdlib:2.5.10"], HOME=str(partial))
maven = work / "maven"
artifact(maven, KOTLIN, EMBEDDABLE, "2.5.0", [(KOTLIN, "kotlin-stdlib", "2.5.0", "compile"), (KOTLIN, "kotlin-reflect", "1.6.10", "runtime"),
                                             (KOTLIN, "kotlin-script-runtime", "2.5.0", "runtime"), (KOTLIN, "no-such", "1", "test"),
                                             ("org.jetbrains.kotlinx", "kotlinx-coroutines-core-jvm", "1.8.0", "runtime")],
         lib / "kotlin-compiler.jar")
artifact(maven, KOTLIN, "kotlin-stdlib", "2.5.0", [("org.jetbrains", "annotations", "13.0", "compile")], lib / "kotlin-stdlib.jar")
artifact(maven, KOTLIN, "kotlin-reflect", "1.6.10", [], lib / "kotlin-reflect.jar")
artifact(maven, KOTLIN, "kotlin-script-runtime", "2.5.0", [], lib / "kotlin-script-runtime.jar")
artifact(maven, "org.jetbrains", "annotations", "13.0", [], lib / "annotations-13.0.jar")
artifact(maven, "org.jetbrains.kotlinx", "kotlinx-coroutines-core-jvm", "1.8.0", [(KOTLIN, "kotlin-stdlib", "1.9.21", "compile")],
         lib / "kotlinx-coroutines-core-jvm.jar")
check(works, HOME=str(maven))
check(works, **real)
check(works, os.path.relpath(lib, root))
check(works, LEANFRAN_KOTLIN_COMPILER=":".join(str(lib / name) for name in (
    "kotlin-compiler.jar", "kotlin-stdlib.jar", "kotlin-reflect.jar", "kotlin-script-runtime.jar", "kotlinx-coroutines-core-jvm.jar",
    "annotations-13.0.jar")))


def without_functions():
    p = translate(scan={**scan, "functions": []})
    assert p.returncode == 0 and p.stderr == "" and json.loads(p.stdout) == {"format": 1, "modules": [], "aggregates": [], "functions": []}, p


def broken():
    # The classes of the compiler are missing, so that its process fails.
    p = translate(LEANFRAN_KOTLIN_COMPILER=str(distribution("kotlin-2.5.0", "2.5.0")))
    assert p.returncode == 255 and "the Kotlin compiler failed with status" in p.stderr and not p.stdout, p


def flag():
    # The versions that have no such flag do not start with it.
    p = subprocess.run([java, "--sun-misc-unsafe-memory-access=allow", "-version"], capture_output=True)
    assert (p.returncode == 0) == (feature >= 23), (feature, p)


for function in (without_functions, broken, flag):
    check(function)
# The extractor stays below .leanfran/kotlin. A damaged file is replaced, also by runs at the same time.
with zipfile.ZipFile("test-out/leanfran-kotlin.jar") as z:
    extractor = z.read("META-INF/leanfran-kotlin/extractor.jar")
cached = root / f".leanfran/kotlin/extractor-{hashlib.sha256(extractor).hexdigest()}.jar"
cached.parent.mkdir(parents=True, exist_ok=True)
cached.write_bytes(extractor[:100])
with concurrent.futures.ThreadPoolExecutor(min(4, os.cpu_count())) as pool:
    for future in [pool.submit(function, *args, **env) for function, args, env in checks]:
        future.result()
assert not list((root / ".leanfran/kotlin/tmp").iterdir())
assert list(cached.parent.glob("*.jar")) == [cached] and cached.read_bytes() == extractor
print(f"test-launch.sh: {len(checks)} runs with JDK {feature} passed")
PY
