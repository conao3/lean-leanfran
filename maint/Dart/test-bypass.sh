#!/usr/bin/env bash
# Check that no way around a constructor gives an unchecked value.
set -euo pipefail
source "$(dirname "$0")/env.sh"
fail() {
    printf 'test-bypass.sh: %s\n' "$*" >&2
    exit 1
}

out=$(mktemp -d "$package/test-out/bypass.XXXXXX")
trap 'rm -rf "$out"' EXIT
dart_library "$package/tests/boundaries/Boundaries.lean" "$out/boundaries.dart"
cp "$package"/tests/Bypass/*.dart "$out"
dart --suppress-analytics analyze --fatal-infos "$out/main.dart" "$out/boundaries.dart" >"$out/log" || fail "$(<"$out/log")"
dart_both "$out/main.dart" &
run=$!

# The analyzer reports the code of the comment for each marked line, and nothing for the other lines.
dart --suppress-analytics analyze --format=machine "$out/rejected.dart" >"$out/log" 2>&1 || true
wait "$run" || fail 'the program failed'
grep -oEn '// [A-Z_]+$' "$out/rejected.dart" | sed 's|:// |:|' | sort >"$out/marks"
awk -F '|' '$1 == "ERROR" { print $5 ":" $3 }' "$out/log" | sort -u >"$out/errors"
missing=$(comm -23 "$out/marks" "$out/errors")
[[ -z $missing ]] || fail "no such errors: $missing; found $(<"$out/errors")"
diff -u <(cut -d : -f 1 "$out/marks") <(cut -d : -f 1 "$out/errors" | uniq) || fail 'an error in a line without a comment'
[[ $(cat "$out/main.jit" "$out/main.aot") == $'no way around the checks\nno way around the checks' ]] || fail 'another output'
echo "test-bypass.sh: $(wc -l <"$out/marks") lines do not compile, and the checks reject the rest"
