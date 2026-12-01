#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../../langs/Go"

root=$PWD
cli="$root/../../.lake/build/bin/leanfran"
mkdir -p test-out
out=$(mktemp -d "$root/test-out/verify.XXXXXX")
trap 'rm -rf "$out"' EXIT
mkdir "$out/tools"
for tool in go sha256sum shasum; do
    if command -v "$tool" > /dev/null; then
        ln -s "$(command -v "$tool")" "$out/tools/$tool"
    fi
done

for fixture in states translation; do
    cp -R "testdata/verify/$fixture" "$out/$fixture"
    go mod edit -modfile "$out/$fixture/go.mod" -replace "github.com/conao3/leanfran-go=$root"
done

(
    cd "$out/states"
    if "$cli" --lang go check --require proved > "$out/states.txt" 2> "$out/states.err"; then
        exit 1
    fi
    for row in 'Proved proved' 'Sorry sorry' 'Axioms axioms' 'Missing missing'         'Mismatch mismatch' 'Failed failed' 'Unsupported unextracted' 'BadMessage unextracted'; do
        read -r fn state <<< "$row"
        grep -Fx "fixture.test/states.$fn [refines]: $state" "$out/states.txt"
    done
    grep -E 'states.go:[0-9]+:[0-9]+: error: unextracted fixture.test/states.Unsupported: unsupported' "$out/states.err"
    grep -E 'states.go:[0-9]+:[0-9]+: error: unextracted fixture.test/states.BadMessage: invalid UTF-8 string constant' "$out/states.err"
    code=0
    PATH="$out/tools" "$cli" --lang go status > "$out/fresh.txt" || code=$?
    test "$code" = 1
    grep -Fx "fixture.test/states.Failed [refines]: failed" "$out/fresh.txt"
    if grep -E ': (stale|removed)$' "$out/fresh.txt"; then
        exit 1
    fi
    grep -Fx "fixture.test/states.Proved [refines]: proved" "$out/fresh.txt"
    sed -i 's/func Proved(n int64) int64 { return n + 1 }/func Proved(n int64) int64 { return n + 2 }/' states.go
    if PATH="$out/tools" "$cli" --lang go status > "$out/stale.txt"; then
        exit 1
    fi
    test "$(grep ': stale$' "$out/stale.txt")" = "fixture.test/states: stale
fixture.test/states.Proved [refines]: stale"
)
(
    cd "$out/translation"
    "$cli" --lang go check > "$out/translation.txt"
    test "$(grep -c ': missing$' "$out/translation.txt")" = 23
    go test -count=1 -run '^TestLeanfranModels/(ReadTagged|FlavorOk|FlavorRoundTrip)$' .
    go test -count=1 ./helper
    go run . > "$out/go.txt"
    workspace=.leanfran/go/workspace
    cp VerifyOracle.lean "$workspace/"
    cat >> "$workspace/lakefile.toml" <<'LAKE'

[[lean_exe]]
name = "verify-oracle"
root = "VerifyOracle"
LAKE
    (cd "$workspace" && lake build verify-oracle)
    "$workspace/.lake/build/bin/verify-oracle" > "$out/lean.txt"
    diff -u "$out/go.txt" "$out/lean.txt"
    printf 'translation matches Lean C for %s lines\n' "$(wc -l < "$out/go.txt")"
)

(
    cd "$out/translation"
    workspace=$PWD/.leanfran/go/workspace
    cp "$root/testdata/verify/model/ModelOps.lean" "$workspace/"
    (
        cd "$workspace"
        lake env lean -o .lake/build/lib/lean/ModelOps.olean ModelOps.lean
        lake env "$cli" --lang go module generate --module-name ModelOps --go-package models             --output-dir "$out/translation/models" --output text
    )
    cp "$root/testdata/verify/model/model_test.go" .
    go test -count=1 -run '^TestGoOperations$' .
)
