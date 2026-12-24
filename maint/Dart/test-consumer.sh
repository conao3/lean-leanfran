#!/usr/bin/env bash
# Analyze generated code in projects with strict options, beside declarations that have the names of dart:core, and run it.
set -euo pipefail
source "$(dirname "$0")/env.sh"
fail() {
    printf 'test-consumer.sh: %s\n' "$*" >&2
    exit 1
}

out=$(mktemp -d "$package/test-out/consumer.XXXXXX")
trap 'rm -rf "$out"' EXIT
for project in strict open protected; do
    # Some lints only read the lib directory of a package.
    mkdir -p "$out/$project/lib" "$out/$project/.dart_tool"
    printf 'name: consumer\nenvironment:\n  sdk: ^3.14.3\n' >"$out/$project/pubspec.yaml"
    cat >"$out/$project/.dart_tool/package_config.json" <<JSON
{"configVersion": 2, "packages": [
  {"name": "leanfran", "rootUri": "file://$package", "packageUri": "lib/", "languageVersion": "3.14"},
  {"name": "consumer", "rootUri": "../", "packageUri": "lib/", "languageVersion": "3.14"}
]}
JSON
done
dart_library "$package/tests/boundaries/Boundaries.lean" "$out/boundaries.dart"
for project in strict open protected; do
    cp "$package"/tests/Consumer/{main,shadow}.dart "$out/boundaries.dart" "$out/$project/lib"
    cp "$package/tests/Consumer/analysis_options.yaml" "$out/$project"
done
# One project has the library without the comment that ignores the lints and the warnings.
sed '4{/^\/\/ ignore_for_file: type=lint, type=warning$/d}' "$out/boundaries.dart" >"$out/open/lib/boundaries.dart"
[[ $(wc -l <"$out/open/lib/boundaries.dart") == $(($(wc -l <"$out/boundaries.dart") - 1)) ]] || fail 'line 4 is another one'
# Another one has options that forbid the comment, and leaves the generated library out.
mv "$out/protected/analysis_options.yaml" "$out/protected/strict.yaml"
sed 's/include: analysis_options.yaml/include: strict.yaml/' "$package/tests/Consumer/protected.yaml" \
    >"$out/protected/analysis_options.yaml"

analyze() { dart --suppress-analytics analyze "$@"; }
analyze --fatal-infos "$out/strict" >"$out/strict.log" || fail "the strict project: $(head -c 4000 "$out/strict.log")"
analyze --fatal-infos "$out/protected" >"$out/protected.log" || fail "the protected project: $(head -c 4000 "$out/protected.log")"
grep -Fxq 'No issues found!' "$out/strict.log" && grep -Fxq 'No issues found!' "$out/protected.log" || fail 'no result of the analyzer'

# The options are in force: without the comment, the analyzer asks for documentation, and it reports nothing else.
analyze --format=machine "$out/open" >"$out/open.log" 2>&1 || true
grep -q '|PUBLIC_MEMBER_API_DOCS|.*/open/lib/boundaries.dart|' "$out/open.log" || fail "no lint of the library: $(head -c 4000 "$out/open.log")"
if grep -v '|PUBLIC_MEMBER_API_DOCS|' "$out/open.log" | grep '|'; then fail 'the library has a warning without the comment'; fi
sed -i '/^  exclude:/,$d' "$out/protected/analysis_options.yaml"
if analyze --fatal-infos "$out/protected" >"$out/protected.log"; then fail 'cannot-ignore has no effect'; fi

for program in strict protected; do
    (cd "$out/$program" && dart --enable-asserts --packages=.dart_tool/package_config.json lib/main.dart) | diff -u <(echo '1 green LeanPair(3, 9) LeanUnit.unit') -
done
echo 'test-consumer.sh: the strict projects have no issue and run'
