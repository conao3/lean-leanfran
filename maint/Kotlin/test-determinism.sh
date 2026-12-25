#!/usr/bin/env bash
# Generate twice and compare the bytes, and check that a rejected module writes nothing.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Kotlin"

compiler=${LEANFRAN_CLI:-../../.lake/build/bin/leanfran}
runtime=$PWD/test-out/leanfran-kotlin.jar:$PWD/test-out/leanfran-java.jar
mkdir -p test-out
out=$(mktemp -d "$PWD/test-out/determinism.XXXXXX")
trap 'rm -rf "$out"' EXIT

fail() {
    printf 'test-determinism.sh: %s\n' "$*" >&2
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

for directory in first repeat; do
    generate Vectors "$out/$directory" count size byte renderSize renderByte
    generate Depth "$out/$directory" self mutualCount cps chain
done
generate Vectors "$out/reorder" renderByte byte count renderSize size
generate Depth "$out/reorder" chain self cps mutualCount
diff -r "$out/first" "$out/repeat"
diff -r "$out/first" "$out/reorder"

status=0
"$compiler" --lang kotlin module generate --module-name LeanKotlinTest.Unsupported --search-path .lake/build/lib/lean ../../.lake/build/lib/lean \
    --output-dir "$out/unsupported" --kotlin-package leantest --roots LeanKotlinTest.Unsupported.unknownExtern \
    >"$out/unsupported.json" 2>&1 || status=$?
[[ $status == 254 ]] || fail "expected exit 254 for an unknown extern, got $status"
grep -Fq lean_kotlin_missing "$out/unsupported.json" || fail 'the error does not name the extern'
[[ ! -e $out/unsupported ]] || fail 'a rejected module wrote a file'
echo 'test-determinism.sh: repeated and reordered roots give the same bytes'
