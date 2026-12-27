#!/usr/bin/env bash
# Check the public types, JSON, the JSON Schemas and IO of generated code.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Kotlin"

compiler=$(realpath "${LEANFRAN_CLI:-../../.lake/build/bin/leanfran}")
runtime=$PWD/test-out/leanfran-kotlin.jar:$PWD/test-out/leanfran-java.jar
mkdir -p test-out
out=$(mktemp -d "$PWD/test-out/boundaries.XXXXXX")
trap 'rm -rf "$out"' EXIT

fail() {
    printf 'test-boundaries.sh: %s\n' "$*" >&2
    exit 1
}

# compile <language version> <JVM target> <classes> <arguments...>
compile() {
    local version=$1 target=$2 classes=$3
    shift 3
    kotlinc -J-Xmx1024m -J-XX:TieredStopAtLevel=1 -jvm-target "$target" -Xjdk-release="$target" -language-version "$version" \
        -Werror -Wextra -cp "$runtime" -d "$classes" "$@" >"$classes.log" 2>&1
}

stdlib=$(dirname "$(readlink -f "$(command -v kotlinc)")")/../lib/kotlin-stdlib.jar
[[ -f $stdlib ]] || fail "no kotlin-stdlib.jar beside kotlinc: $stdlib"

lean -o "$out/Boundaries.olean" -i "$out/Boundaries.ilean" tests/boundaries/Boundaries.lean
"$compiler" --lang kotlin module generate --module-name Boundaries --search-path "$out" --output-dir "$out/src" \
    --kotlin-package boundary >"$out/summary.json"
grep -Eq '"name":"Boundaries.unsupportedIO","reason":"[^"]*IO' "$out/summary.json" || fail 'unsupportedIO was not skipped'
grep -Eq '"name":"Boundaries.TooFull","reason":"[^"]*slot limit' "$out/summary.json" || fail 'TooFull was not skipped'
compile 2.5 21 "$out/classes" "$out/src" tests/boundaries || {
    head -c 20000 "$out/classes.log" >&2
    fail 'the generated source did not compile'
}
mkdir "$out/files"
LEANFRAN_KOTLIN_TEST=works java -XX:-UsePerfData -Dfile.encoding=UTF-8 -Dstdout.encoding=UTF-8 -cp "$out/classes:$runtime:$stdlib" MainKt \
    "$out/files" >"$out/values"
python3 tests/boundaries/schema.py "$out/values"
echo "test-boundaries.sh: $(($(wc -l <"$out/values") - 1)) schemas accept their values and reject the changed ones"
