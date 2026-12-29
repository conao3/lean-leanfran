#!/usr/bin/env bash
# Compare the output of the generated Kotlin on both language versions with the native program.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Kotlin"

compiler=${LEANFRAN_CLI:-../../.lake/build/bin/leanfran}
runtime=$PWD/test-out/leanfran-kotlin.jar:$PWD/test-out/leanfran-java.jar
mkdir -p test-out
out=$(mktemp -d "$PWD/test-out/diff.XXXXXX")
trap 'rm -rf "$out"' EXIT

fail() {
    printf 'test-diff.sh: %s\n' "$*" >&2
    exit 1
}

# generate <module> <directory> <function>...
generate() {
    local module=$1 directory=$2 name
    local -a roots=()
    shift 2
    for name in "$@"; do roots+=("LeanKotlinTest.$module.$name"); done
    "$compiler" --lang kotlin module generate --module-name "LeanKotlinTest.$module" \
        --search-path .lake/build/lib/lean ../../.lake/build/lib/lean --output-dir "$directory" --kotlin-package "leantest.${module,,}" \
        --roots "${roots[@]}" >"$out/$module.json"
    grep -Fq '"skipped":[]' "$out/$module.json" || fail "a function of $module was skipped"
}

# compile <language version> <classes> <sources...>
compile() {
    local version=$1 classes=$2
    shift 2
    local -a flags=()
    [[ $version != 2.5 ]] || flags=(-progressive)
    kotlinc -J-Xmx1024m -J-XX:TieredStopAtLevel=1 -jvm-target 21 -Xjdk-release=21 -language-version "$version" \
        -api-version "$version" "${flags[@]}" -Werror -Wextra -Xexplicit-api=strict "$@" -cp "$runtime" \
        -d "$classes" >"$classes.log" 2>&1
}

# finish <process> <log>
finish() {
    wait "$1" || {
        head -c 20000 "$2" >&2
        fail 'the generated source did not compile'
    }
}

stdlib=$(dirname "$(readlink -f "$(command -v kotlinc)")")/../lib/kotlin-stdlib.jar
[[ -f $stdlib ]] || fail "no kotlin-stdlib.jar beside kotlinc: $stdlib"

generate Vectors "$out/vectors" count size byte renderSize renderByte
grep -rFq ' * Treat /&#42; and *&#47; as text.' "$out/vectors"
generate Wide "$out/vectors" words wideCall wideClosure chain deep literalSize literalByte literalHash
generate Panics "$out/vectors" panics
generate Externs "$out/externs" count size byte
lake env lean --run LeanKotlinTest/ReplacedMain.lean >"$out/vectors/Replaced.kt"
cp tests/diff/Host.kt "$out/vectors/"
grep -q 'append(' "$out/vectors/Wide.kt" || fail 'a long string is one constant'
grep -q 'class Frame' "$out/vectors/Wide.kt" || fail 'a long function is one method'
if LC_ALL=C grep -n '[^[:print:][:space:]]' "$out"/{vectors,externs}/*.kt; then fail 'the generated source is not ASCII'; fi

# Every extern that Lean code can reach is compared, and a new one needs a case or an entry here.
python3 - LeanKotlin/RuntimeExterns.lean tests/diff/unreachable.txt "$out"/{Vectors,Externs}.json <<'PY'
import json, pathlib, re, sys

runtime, unreachable, *summaries = map(pathlib.Path, sys.argv[1:])
known = set(re.findall(r'"(\w+)"', runtime.read_text()))
skipped = {line for line in unreachable.read_text().splitlines() if line and not line.startswith("#")}
used = {extern for path in summaries for job in json.loads(path.read_text()) for extern in job["externs"]}
missing, stale = sorted(known - used - skipped), sorted(skipped & used | skipped - known)
if missing or stale:
    sys.exit(f"test-diff.sh: externs without a case: {missing}; stale entries of unreachable.txt: {stale}")
print(f"test-diff.sh: {len(used)} of {len(known)} externs have a case")
PY

declare -A jobs=()
for version in 2.3 2.5; do
    for name in vectors externs; do
        compile "$version" "$out/$name-$version" "$out/$name" "tests/diff/${name^}.kt" &
        jobs[$name-$version]=$!
    done
done
for job in "${!jobs[@]}"; do finish "${jobs[$job]}" "$out/$job.log"; done

export LEANFRAN_TEST_VALUE='é $x'
for name in vectors externs; do
    mkdir "$out/native-$name"
    (cd "$out/native-$name" && ../../../.lake/build/bin/kotlin-oracle "$name" >"$out/native-$name.out" 2>"$out/native-$name.err")
    for version in 2.3 2.5; do
        mkdir "$out/run-$name-$version"
        (cd "$out/run-$name-$version" && java -XX:-UsePerfData -Dfile.encoding=UTF-8 -cp "$out/$name-$version:$runtime:$stdlib" "${name^}Kt" \
            >"$out/$name-$version.out" 2>"$out/$name-$version.err") || {
            cat "$out/$name-$version.err" >&2
            fail "$name failed on language version $version"
        }
        diff -u "$out/native-$name.out" "$out/$name-$version.out"
        diff -u "$out/native-$name.err" "$out/$name-$version.err"
    done
done
echo "test-diff.sh: $(cat "$out"/native-*.out | wc -l) lines equal the native program on two language versions, 2048 of them from 8 threads"
