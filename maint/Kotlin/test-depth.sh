#!/usr/bin/env bash
# Run a million tail calls on a stack of 256 KB.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Kotlin"

compiler=${LEANFRAN_CLI:-../../.lake/build/bin/leanfran}
runtime=$PWD/test-out/leanfran-kotlin.jar:$PWD/test-out/leanfran-java.jar
mkdir -p test-out
out=$(mktemp -d "$PWD/test-out/depth.XXXXXX")
trap 'rm -rf "$out"' EXIT

fail() {
    printf 'test-depth.sh: %s\n' "$*" >&2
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

modes=(self mutualCount cps chain excessive loop release)
generate Depth "$out/src" "${modes[@]}"
compile 2.3 "$out/2.3" "$out/src" tests/depth &
oldest=$!
compile 2.5 "$out/2.5" "$out/src" tests/depth &
newest=$!
finish "$oldest" "$out/2.3.log"
finish "$newest" "$out/2.5.log"
for mode in "${modes[@]}"; do
    for n in 0 101 1000000; do
        .lake/build/bin/kotlin-oracle "$mode" "$n" >"$out/expected"
        java -Xss256k -cp "$out/2.5:$runtime:$stdlib" MainKt "$mode" "$n" | diff -u "$out/expected" -
    done
    echo "test-depth.sh: $mode 1000000 = $(<"$out/expected")"
done
