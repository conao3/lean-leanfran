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
# The codecs of a block in a project of its own, and the same program after a change of the block without a sync.
codecs() {
    local app=$out/app
    mkdir -p "$app/lib" "$app/bin" "$app/.dart_tool"
    printf 'name: app\nenvironment:\n  sdk: ^3.14.3\n' >"$app/pubspec.yaml"
    printf '[embed.dart]\n' >"$app/leanfran.toml"
    printf '{"configVersion": 2, "packages": [\n  {"name": "leanfran", "rootUri": "file://%s", "packageUri": "lib/", "languageVersion": "3.14"},\n  {"name": "app", "rootUri": "../", "packageUri": "lib/", "languageVersion": "3.14"}\n]}\n' \
        "$package" >"$app/.dart_tool/package_config.json"
    cp "$package/tests/Bypass/block.dart" "$app/lib/block.dart"
    cp "$package/tests/Bypass/codec.dart" "$app/bin/fresh.dart"
    LEANFRAN_DART_CLI=$package/bin/leanfran.dart "$cli" --lang dart sync --dir "$app" >&2
    dart --suppress-analytics analyze --fatal-infos "$app/lib" "$app/bin" >&2
    packages=$app/.dart_tool/package_config.json
    dart_both "$app/bin/fresh.dart"
    sed -i 's/^structure Interval/-- edited\n&/' "$app/lib/block.dart"
    cp "$app/bin/fresh.dart" "$app/bin/stale.dart"
    dart_both "$app/bin/stale.dart" stale
    cat "$app"/bin/{fresh,stale}.{jit,aot}
}
codecs >"$out/codecs" 2>"$out/codecs.log" &
codecs=$!

dart_library "$package/tests/boundaries/Boundaries.lean" "$out/boundaries.dart"
cp "$package"/tests/Bypass/{main,liar,rejected}.dart "$out"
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
wait "$codecs" || fail "the codecs: $(cat "$out/codecs.log" "$out/codecs")"
diff -u - "$out/codecs" <<'TEXT' || fail 'the output of the codecs'
the codecs check each value
the codecs check each value
the codecs of a stale block reject each value
the codecs of a stale block reject each value
TEXT
echo "test-bypass.sh: $(wc -l <"$out/marks") lines do not compile, and the checks reject the rest"
