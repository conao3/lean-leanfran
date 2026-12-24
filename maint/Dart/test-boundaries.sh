#!/usr/bin/env bash
# Check the public types, JSON, the JSON Schemas and IO of generated code, on the VM and compiled ahead of time.
set -euo pipefail
source "$(dirname "$0")/env.sh"
fail() {
    printf 'test-boundaries.sh: %s\n' "$*" >&2
    exit 1
}

out=$(mktemp -d "$package/test-out/boundaries.XXXXXX")
trap 'rm -rf "$out"' EXIT
mkdir "$out/types" "$out/contract"
dart_library "$package/tests/boundaries/Boundaries.lean" "$out/types/boundaries.dart" &
types=$!
dart_library "$root/tests/generate/Contract.lean" "$out/contract/contract.dart"
wait "$types"
grep -Eq '"name":"Boundaries.unsupportedIO","reason":"[^"]*EIO' "$out/types/boundaries.json" || fail 'unsupportedIO was not skipped'
cp "$package/tests/boundaries/main.dart" "$out/types"
# The program of maint/test-generate.sh calls each function of Contract.lean that has public types.
cp "$root/tests/generate/dart/check.dart" "$out/contract/main.dart"
dart --suppress-analytics analyze --fatal-infos "$out/types" "$out/contract" >"$out/analysis" || fail "$(<"$out/analysis")"
export LEANFRAN_DART_TEST=works
dart_both "$out/types/main.dart" &
types=$!
dart_both "$out/contract/main.dart"
wait "$types"
cmp "$out/types/main.jit" "$out/types/main.aot"
cmp "$out/contract/main.jit" "$out/contract/main.aot"
python3 "$package/tests/boundaries/schema.py" "$out/types/main.jit"
echo "test-boundaries.sh: $(($(wc -l <"$out/types/main.jit") - 1)) schemas accept their values and reject the changed ones"
