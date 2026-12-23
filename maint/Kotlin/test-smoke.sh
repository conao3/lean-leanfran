#!/usr/bin/env bash
# Generate UInt32 functions, compare them with Lean, and check the versions of the two runtime JARs.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Kotlin"

compiler=${LEANFRAN_CLI:-../../.lake/build/bin/leanfran}
runtime=test-out/leanfran-kotlin.jar:test-out/leanfran-java.jar
mkdir -p test-out
out=$(mktemp -d "$PWD/test-out/smoke.XXXXXX")
trap 'rm -rf "$out"' EXIT

fail() {
    printf 'test-smoke.sh: %s\n' "$*" >&2
    exit 1
}

generate() {
    local module=$1 package=$2 directory=$3
    shift 3
    "$compiler" --lang kotlin module generate --module-name "$module" --search-path .lake/build/lib/lean \
        --output-dir "$directory" --kotlin-package "$package" "$@"
}

# rejected <message> <generate arguments...>
rejected() {
    local message=$1 status=0
    shift
    generate "$@" >"$out/rejected.json" 2>&1 || status=$?
    if [[ $status != 254 ]] || ! grep -Fq "$message" "$out/rejected.json"; then
        cat "$out/rejected.json" >&2
        fail "expected exit 254 with '$message', got $status"
    fi
}

lake build LeanKotlinTest
generate LeanKotlinTest.Smoke demo.smoke "$out/src" >"$out/summary.json"
[[ $(find "$out/src" -type f) == "$out/src/Smoke.kt" ]] || fail 'expected the single file Smoke.kt'
grep -Fq '"name":"LeanKotlinTest.Smoke.natural"' "$out/summary.json" || fail 'natural was not skipped'
cp "$out/src/Smoke.kt" "$out/first.kt"
generate LeanKotlinTest.Smoke demo.smoke "$out/src" >/dev/null
diff -u "$out/first.kt" "$out/src/Smoke.kt"

for root in unknownExtern:lean_kotlin_missing recursion:'unsupported recursion' throughNat:'unsupported IR type'; do
    rejected "${root#*:}" LeanKotlinTest.Unsupported demo.smoke "$out/unsupported" \
        --roots "LeanKotlinTest.Unsupported.${root%%:*}"
done
[[ ! -e $out/unsupported ]] || fail 'a rejected function must not write a file'
mkdir "$out/protected"
echo 'not generated' >"$out/protected/Smoke.kt"
rejected 'refusing to overwrite' LeanKotlinTest.Smoke demo.smoke "$out/protected"
[[ $(<"$out/protected/Smoke.kt") == 'not generated' ]] || fail 'a handwritten file was overwritten'

# The oldest and the newest supported language version compile the same source without warnings.
compile() {
    local version=$1
    shift
    kotlinc -J-Xmx1024m -J-XX:TieredStopAtLevel=1 -jvm-target 21 -Xjdk-release=21 -language-version "$version" \
        -Werror -Wextra -Xexplicit-api=strict "$@" -cp "$runtime" -d "$out/$version" \
        "$out/src" tests/smoke >"$out/$version.log" 2>&1
}
compile 2.3 &
oldest=$!
compile 2.5 -progressive &
newest=$!
lake env lean --run LeanKotlinTest/SmokeOracle.lean >"$out/expected"
failed=0
wait "$oldest" || failed=1
wait "$newest" || failed=1
if [[ $failed != 0 ]]; then
    cat "$out"/2.*.log >&2
    fail 'the generated source did not compile'
fi

# The code runs on the kotlin-stdlib of the compiler that built it.
stdlib=$(dirname "$(readlink -f "$(command -v kotlinc)")")/../lib/kotlin-stdlib.jar
[[ -f $stdlib ]] || fail "no kotlin-stdlib.jar beside kotlinc: $stdlib"
for version in 2.3 2.5; do
    java -cp "$out/$version:$runtime:$stdlib" MainKt | diff -u "$out/expected" -
done

# A different leanfran-java must stop the program before any generated function runs.
mkdir -p "$out/other/io/github/conao3/leanfran" "$out/other-classes"
cat >"$out/other/io/github/conao3/leanfran/Lean.java" <<'JAVA'
package io.github.conao3.leanfran;

public final class Lean {
    public static final String VERSION = "0.0.0";
}
JAVA
javac --release 21 -d "$out/other-classes" "$out/other/io/github/conao3/leanfran/Lean.java"
status=0
java -cp "$out/other-classes:$out/2.5:$runtime:$stdlib" MainKt >"$out/other.out" 2>"$out/other.err" || status=$?
if [[ $status == 0 || -s $out/other.out ]] || ! grep -Eq 'requires leanfran-java [0-9.]+, found 0\.0\.0$' "$out/other.err"; then
    cat "$out/other.out" "$out/other.err" >&2
    fail 'another version of leanfran-java was accepted'
fi
echo "test-smoke.sh: $(wc -l <"$out/expected") lines equal Lean on two language versions; another leanfran-java is rejected"
