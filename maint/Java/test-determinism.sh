#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/test-common.sh"

lake build LeanJavaTest.Vectors LeanJavaTest.Unsupported
package=io.github.conao3.leanfran.test.vectors
for directory in first repeat reorder; do
    roots=(probe render)
    if [[ "$directory" == reorder ]]; then roots=(render probe); fi
    generate_java LeanJavaTest.Vectors "$package" "$out/$directory" "${roots[@]}" > "$out/$directory.json"
done
diff -ru "$out/first" "$out/repeat"
diff -ru "$out/first" "$out/reorder"
if LC_ALL=C grep -r -n '[^[:print:][:space:]]' "$out/first"; then
    echo 'generated Java source must be ASCII' >&2
    exit 1
fi

mkdir "$out/protected"
printf 'not generated\n' > "$out/protected/Api.java"
status=0
generate_java LeanJavaTest.Vectors "$package" "$out/protected" probe render \
    > "$out/protected.json" 2> "$out/protected.err" || status=$?
if [[ "$status" != 254 ]]; then
    cat "$out/protected.json" "$out/protected.err" >&2
    echo "expected exit 254 for a non-generated file, got $status" >&2
    exit 1
fi
printf 'not generated\n' | diff -u - "$out/protected/Api.java"

status=0
generate_java LeanJavaTest.Unsupported "$package" "$out/unsupported" run \
    > "$out/unsupported.json" 2> "$out/unsupported.err" || status=$?
if [[ "$status" != 254 ]]; then
    cat "$out/unsupported.json" "$out/unsupported.err" >&2
    echo "expected exit 254 for unknown externs, got $status" >&2
    exit 1
fi
for symbol in lean_java_missing_alpha lean_java_missing_beta; do
    grep -Fq "$symbol" "$out/unsupported.json" "$out/unsupported.err"
done
if [[ -d "$out/unsupported" ]] && [[ -n $(find "$out/unsupported" -type f -name '*.java' -print -quit) ]]; then
    echo 'unknown externs must fail before writing Java source' >&2
    exit 1
fi
echo 'determinism: repeated and reordered roots produce identical Java source; unsafe outputs rejected'
