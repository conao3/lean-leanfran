#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../../langs/Go"

root=$PWD
cli="$root/../../.lake/build/bin/leanfran"
mkdir -p test-out
out=$(mktemp -d "$root/test-out/random.XXXXXX")
trap 'rm -rf "$out"' EXIT
export LEANFRAN_RUNS='' LEANFRAN_SEED='' LEANFRAN_AUTO_SYNC='' LEANFRAN_CLI=''
cp -R testdata/verify/properties "$out/project"
cd "$out/project"
go mod edit -replace "github.com/conao3/leanfran-go=$root"
"$cli" --lang go check
test -z "$(gofmt -l .)"

fixture=fixture.test/properties.v1
failure() {
    local name=$1 runs
    shift
    for runs in 1 2; do
        if LEANFRAN_SEED=1 go test -count=1 -run "^TestLeanfranModels/$name\$" . > "$out/result.txt" 2>&1; then
            exit 1
        fi
        sed -n 's/^ *//; s/^leanfran_model_test.go:[0-9]*: //; \,^'"$fixture"'\.,,/^FAIL/p' "$out/result.txt" | sed '/^FAIL/d' > "$out/failure$runs.txt"
    done
    cmp "$out/failure1.txt" "$out/failure2.txt"
    printf '%s\n' "$@" | diff -u - "$out/failure1.txt"
}
failure Wrong "$fixture.Wrong [refines]: mismatch (seed 1, run 3)" 'input: x=102' 'expected: 103, got: 102'
failure Panics "$fixture.Panics [refines]: mismatch (seed 1, run 4)" 'input: x=101' 'expected: 102, got: failed: panic: too big'
failure Two "$fixture.Two [negated]: negated does not hold (seed 1, run 0)" 'input: x=0' 'result: -1'
failure BadSpec "$fixture.BadSpec [refines]: the spec failed (seed 1, run 4)" 'input: x=101' 'error: panic: spec too big'
failure BadEnsures "$fixture.BadEnsures [small]: the spec failed (seed 1, run 4)" 'input: x=101' 'error: panic: ensures too big'
failure NoteSize "$fixture.NoteSize [refines]: mismatch (seed 1, run 5)" 'input: a=Amount{Value=0, Note="🙂"}' 'expected: 4, got: 3'
failure Bytes "$fixture.Bytes [refines]: mismatch (seed 1, run 5)" 'input: s="🙂"' 'expected: 3, got: 4'
failure Ordered "$fixture.Ordered [refines]: mismatch (seed 1, run 24)" 'input: x=NaN' 'expected: true, got: false'
failure SameNumber "$fixture.SameNumber [refines]: mismatch (seed 1, run 1)" 'input: x=-0' 'expected: -0, got: 0'
failure Finite "$fixture.Finite [refines]: mismatch (seed 1, run 23)" 'input: x=+Inf' 'expected: false, got: true'
failure Magnitude "$fixture.Magnitude [refines]: mismatch (seed 1, run 3)" 'input: x=-9223372036854775808' \
    'expected: 9223372036854775807, got: -9223372036854775808'
failure Shifted "$fixture.Shifted [refines]: mismatch (seed 1, run 2)" 'input: x=1, s=8' 'expected: 1, got: 0'
failure Exact "$fixture.Exact [refines]: mismatch (seed 1, run 68)" 'input: x=9007199254740993' \
    'expected: 9007199254740992, got: 9007199254740993'
failure Distinct "$fixture.Distinct [refines]: mismatch (seed 1, run 6)" 'input: xs=[32767, 32767]' 'expected: 2, got: 1'
failure Keyed "$fixture.Keyed [refines]: mismatch (seed 1, run 4)" \
    'input: a=Amount{Value=9223372036854775807, Note="界"}, b=Amount{Value=9223372036854775807, Note="界"}' \
    'expected: false, got: true'
go test -count=1 -v -run '^TestLeanfranModels/Flip$' . > "$out/result.txt"
grep -Fq "$fixture.Flip: 200 inputs passed (seed 1)" "$out/result.txt"
go test -count=1 ./host

status() {
    code=0
    "$cli" --lang go status > "$out/status.txt" 2> "$out/status.err" || code=$?
}
only_stale() {
    status
    test "$code" = 1
    sed -n 's/: stale$//p' "$out/status.txt" | sort | diff -u <(printf '%s\n' "$@" | sort) -
}
edit() {
    local file=$1
    cp "$file" "$out/original"
    sed -i "$2" "$file"
    if cmp -s "$file" "$out/original"; then
        exit 1
    fi
    shift 2
    only_stale "$@"
    mv "$out/original" "$file"
}
edit properties.go 's/return x - 1/return x - 2/' "$fixture.Two [negated]" "$fixture.Two [at_least]"
edit properties.go 's/Note  string/Note  string \/\/ text/; s/^import /\/\/ text\nimport /' "$fixture.NoteSize [refines]" "$fixture.Keyed [refines]"
edit host/host.go 's/return x + limits.One/return limits.One + x/' "$fixture/host.Far [refines]"
edit host/host.go 's/return x + near/return near + x/' "$fixture/host.Near [refines]" "$fixture/host.Calls [refines]"
edit host/near.go 's/near = 1/near = 2/' "$fixture/host.Near [refines]" "$fixture/host.Calls [refines]"
edit limits/limits.go 's/Zero = iota/Zero = iota + 1/' "$fixture/host.Far [refines]"
edit properties.go 's/:= x + 1$/:= 1 + x/' "$fixture" "$fixture.Wrong [refines]" "$fixture.Panics [refines]" \
    "$fixture.Two [negated]" "$fixture.Two [at_least]" "$fixture.Flip [refines]" "$fixture.BadSpec [refines]" "$fixture.BadEnsures [small]" \
    "$fixture.NoteSize [refines]" "$fixture.Bytes [refines]" "$fixture.Ordered [refines]" "$fixture.SameNumber [refines]" \
    "$fixture.Finite [refines]" "$fixture.Magnitude [refines]" "$fixture.Shifted [refines]" "$fixture.Exact [refines]" \
    "$fixture.Distinct [refines]" "$fixture.Keyed [refines]" "$fixture/host.Far [refines]" "$fixture/host.Near [refines]" "$fixture/host.Calls [refines]"
sed -i '1s/$/ \/\/ text/' limits/limits.go
status
test "$code" = 0
"$cli" --lang go sync

stale="leanfran: the Lean block $fixture is out of date; run 'leanfran --lang go sync'"
rebuilt="leanfran: the generated package of the Lean block $fixture takes effect when the program is built again"
stops() {
    if go test -count=1 -run '^TestLeanfranModels/(Flip|Near)$' "$1" > "$out/result.txt" 2>&1; then
        exit 1
    fi
    grep -Fxq "panic: $stale" "$out/result.txt"
}
sed -i 's/:= !b$/:= b/' properties.go
go build ./...
go vet ./...
stops .
stops ./host
sed -i 's/:= b$/:= !b/' properties.go
go test -count=1 -run '^TestLeanfranModels/Flip$' .
sed -i 's/ge=0/ge=1/' properties.go
stops .
sed -i 's/ge=1/ge=0/' properties.go
LEANFRAN_AUTO_SYNC=1 LEANFRAN_CLI=./missing go test -count=1 -run '^TestLeanfranModels/Flip$' .
sed -i 's/:= !b$/:= b/' properties.go
if LEANFRAN_AUTO_SYNC=1 LEANFRAN_CLI=./missing go test -count=1 -run '^TestLeanfranModels/Flip$' . > "$out/result.txt" 2>&1; then
    exit 1
fi
grep -Fq "panic: leanfran: \`leanfran --lang go sync --dir $PWD\` failed" "$out/result.txt"
export LEANFRAN_AUTO_SYNC=1 LEANFRAN_CLI="$cli"
if go test -trimpath -count=1 -run '^TestLeanfranModels/Flip$' . > "$out/result.txt" 2>&1; then
    exit 1
fi
grep -Fxq 'panic: leanfran: LEANFRAN_AUTO_SYNC=1 needs a program built without -trimpath' "$out/result.txt"
cp leanfran_lean_gen.go "$out/previous"
if go test -count=1 -run '^TestLeanfranModels/Flip$' . > "$out/result.txt" 2>&1; then
    exit 1
fi
grep -Fxq "leanfran: regenerated the Lean block $fixture of $PWD; the generated package takes effect when the program is built again" "$out/result.txt"
grep -Fq "leanfran_model_test.go:" "$out/result.txt"
grep -Fq "$rebuilt" "$out/result.txt"
if cmp -s leanfran_lean_gen.go "$out/previous"; then
    exit 1
fi
failure Flip "$fixture.Flip [refines]: mismatch (seed 1, run 0)" 'input: b=false' 'expected: false, got: true'
sed -i 's/return !b/return b/' properties.go
go test -count=1 -run '^TestLeanfranModels/Flip$' .
printf 'random tests pass: failures and shrinking, order of postconditions, Lean panics, stale functions, blocks out of date, and automatic sync\n'
