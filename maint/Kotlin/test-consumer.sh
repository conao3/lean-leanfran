#!/usr/bin/env bash
# Compile generated code without warnings beside declarations that have the names of the standard library.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Kotlin"

compiler=$(realpath "${LEANFRAN_CLI:-../../.lake/build/bin/leanfran}")
runtime=$PWD/test-out/leanfran-kotlin.jar:$PWD/test-out/leanfran-java.jar
mkdir -p test-out
out=$(mktemp -d "$PWD/test-out/consumer.XXXXXX")
trap 'rm -rf "$out"' EXIT

fail() {
    printf 'test-consumer.sh: %s\n' "$*" >&2
    exit 1
}

# compile <language version> <JVM target> <classes> <arguments...>
compile() {
    local version=$1 target=$2 classes=$3
    shift 3
    kotlinc -J-Xmx1024m -J-XX:TieredStopAtLevel=1 -J-XX:-UsePerfData -jvm-target "$target" -Xjdk-release="$target" -language-version "$version" \
        -Werror -Wextra -cp "$runtime" -d "$classes" "$@" >"$classes.log" 2>&1
}

stdlib=$(dirname "$(readlink -f "$(command -v kotlinc)")")/../lib/kotlin-stdlib.jar
[[ -f $stdlib ]] || fail "no kotlin-stdlib.jar beside kotlinc: $stdlib"

lean -o "$out/Boundaries.olean" -i "$out/Boundaries.ilean" tests/boundaries/Boundaries.lean
"$compiler" --lang kotlin module generate --module-name Boundaries --search-path "$out" --output-dir "$out/src" \
    --kotlin-package boundary >"$out/summary.json"
declare -A jobs=()
for version in 2.3 2.5; do
    flags=()
    [[ $version != 2.5 ]] || flags=(-progressive)
    compile "$version" 21 "$out/$version" -Xexplicit-api=strict "${flags[@]}" "$out/src" tests/consumer &
    jobs[$version]=$!
done
for version in "${!jobs[@]}"; do
    wait "${jobs[$version]}" || {
        head -c 20000 "$out/$version.log" >&2
        fail "language version $version did not compile"
    }
    [[ ! -s $out/$version.log ]] || fail "language version $version printed $(<"$out/$version.log")"
    java -XX:-UsePerfData -Dfile.encoding=UTF-8 -cp "$out/$version:$runtime:$stdlib" MainKt | diff -u <(echo '1 green (3, 9) kotlin.Unit') -
done
echo 'test-consumer.sh: two language versions compile and run without warnings'
