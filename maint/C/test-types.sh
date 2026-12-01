#!/usr/bin/env bash
# The functions of other types than their specs, and the typedefs of the types of functions.
set -euo pipefail

backend="$(cd "$(dirname "$0")/../../langs/C" && pwd)"
compiler="$(cd "$backend/../.." && pwd)/.lake/build/bin/leanfran"
fixture="$backend/tests/verify/types"
mkdir -p "$backend/test-out"
scratch=$(mktemp -d "$backend/test-out/types.XXXXXXXX")
trap 'rm -rf "$scratch"' EXIT
export NIX_HARDENING_ENABLE=""
export LEANFRAN_CLI="$compiler"
unset LEANFRAN_AUTO_SYNC
app="$scratch/app"
cp -R "$fixture" "$app"
cd "$app"

fail() {
    cat "$scratch/out" "$scratch/err" >&2
    echo "test-types.sh: $*" >&2
    exit 1
}

run() {
    local expected=$1 status=0
    shift
    "$@" >"$scratch/out" 2>"$scratch/err" </dev/null || status=$?
    [[ $status -eq $expected ]] || fail "expected $* to exit $expected, got $status"
}

leanfran() {
    local expected=$1
    shift
    run "$expected" "$compiler" --lang c "$@" --dir .
}

program() { # <compiler> <defines> <expected output>
    run 0 make -s -f "$scratch/app.mk" CC="$1" DEFINES="$2" OUT="$scratch/program"
    run 0 "$scratch/program"
    [[ $(cat "$scratch/out") == "$3" ]] || fail "the program of $1 $2"
}

cat >"$scratch/app.mk" <<'MAKE'
include leanfran/leanfran.mk
app:
	$(CC) -std=c11 -Wall -Wextra -Wno-unused-parameter -Werror $(DEFINES) $(LEANFRAN_CFLAGS) program.c src/types.c $(LEANFRAN_LDLIBS) -o $(OUT)
MAKE

compilers=(clang)
if [[ $(uname -s) == Linux ]]; then
    compilers+=(gcc)
fi

leanfran 0 sync
leanfran 1 check
diff "$fixture/status.txt" "$scratch/out" || fail 'the states of check'
grep -Fxq "src/types.c:$(grep -n '^ids pointer' src/types.c | cut -d: -f1):5: error: unextracted types.pointer: unsupported result type 'ids'" "$scratch/err" ||
    fail 'the pointer of a typedef'
test "$(grep -c ': error: unextracted .*: could not elaborate the translated definition or its obligations$' "$scratch/err")" == 8 ||
    fail 'the functions whose types Lean does not convert'
leanfran 1 status
diff "$fixture/status.txt" "$scratch/out" || fail 'the states of status'
found=$(sed -n '/"csimp"/,/\]/p' leanfran.lock | tr -d ' \n' | grep -o '"spec":"[^"]*"' | cut -d'"' -f4 | LC_ALL=C sort | tr '\n' ' ')
[[ $found == 'again count counted firstOr lengthOf negate next plain same twice ' ]] || fail "the lock replaces $found"

others='false false 5 5'
for cc in "${compilers[@]}"; do
    program "$cc" '' "6 7 6 6 3.000000 false
3 low 5
$others"
    program "$cc" -DMOVES "1006 1007 1006 1006 1003.000000 true
1003 high 5
$others"
    run 2 make -s -f leanfran/leanfran.mk CC="$cc" leanfran-model-test
    diff "$fixture/passed.txt" "$scratch/out" || fail "the random tests that pass ($cc)"
    grep -E '^(types\.|  )' "$scratch/err" | diff "$fixture/failed.txt" - || fail "the random tests that fail ($cc)"
done

# The size of a typedef is USize, and that of its definition UInt64.
leanfran 1 check
sed -i.bak 's/^typedef size_t length;/typedef uint64_t length;/' src/types.c
leanfran 1 status
grep -Fxq 'types.count [refines]: stale' "$scratch/out" || fail 'another definition of a typedef'
grep -Fxq 'types.counted [refines]: stale' "$scratch/out" || fail 'another definition of the typedef of a typedef'
grep -Fxq 'types.plain [refines]: proved' "$scratch/out" || fail 'a function without the typedef'
leanfran 1 check
grep -Fxq 'types.count [refines]: unextracted' "$scratch/out" || fail 'a UInt64 for the USize of a spec'
run 2 make -s -f leanfran/leanfran.mk CC=clang leanfran-model-test
grep -Fxq '  error: argument 1 has type uint64_t, the spec expects size_t' "$scratch/err" || fail 'the random test of a UInt64 for a USize'
echo "types: typedefs are their definitions, and a function of other types than its spec fails its random test only"
