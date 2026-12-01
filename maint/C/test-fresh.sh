#!/usr/bin/env bash
set -euo pipefail

backend="$(cd "$(dirname "$0")/../../langs/C" && pwd)"
compiler="$(cd "$backend/../.." && pwd)/.lake/build/bin/leanfran"
mkdir -p "$backend/test-out"
scratch=$(mktemp -d "$backend/test-out/fresh.XXXXXXXX")
trap 'rm -rf "$scratch"' EXIT
app="$scratch/verified clamp"
cp -R "$backend/samples/verified-clamp" "$app"
rm -rf "$app/leanfran" "$app/.leanfran"
export NIX_HARDENING_ENABLE=""
unset LEANFRAN_AUTO_SYNC
printf '\nclean:\n\t@echo cleaned\n' >>"$app/Makefile"

run() {
    local expected=$1 status=0
    shift
    "$@" >"$scratch/out" 2>"$scratch/err" || status=$?
    if [[ $status -ne $expected ]]; then
        cat "$scratch/out" "$scratch/err" >&2
        echo "expected $* to exit $expected, got $status" >&2
        exit 1
    fi
}
app_make() { env LEANFRAN_CLI="$compiler" make --no-print-directory -s -C "$app" "$@"; }
stopped() {
    run 2 app_make "$@"
    grep -Fxq "leanfran: the Lean block clamp is out of date; run 'leanfran --lang c sync'" "$scratch/err"
    test ! -s "$scratch/out"
}

run 0 "$compiler" --lang c sync --dir "$app"
run 0 app_make run
run 0 app_make leanfran-model-test
grep -Fxq 'clamp.clamp: 200 inputs passed (seed 1)' "$scratch/out"
run 0 make --no-print-directory -s -C "$app" LEANFRAN_CLI="$compiler" run
run 2 make --no-print-directory -s -C "$app" LEANFRAN_CLI=/nonexistent run
# shellcheck disable=SC2016
grep -Fxq 'leanfran: comparing the Lean blocks needs the compiler `leanfran` on PATH (or set LEANFRAN_CLI)' "$scratch/err"
run 0 env PATH="$(dirname "$compiler"):$PATH" LEANFRAN_CLI= make --no-print-directory -s -C "$app" run

cat >"$scratch/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(consumer C)
find_package(leanfran REQUIRED CONFIG)
add_executable(consumer "${app}/src/main.c" "${app}/src/clamp.c")
target_link_libraries(consumer PRIVATE leanfran::leanfran)
CMAKE
export LEANFRAN_CLI="$compiler"
run 0 cmake -S "$scratch" -B "$scratch/build" -Dleanfran_DIR="$app/leanfran" -Dapp="$app"
run 0 cmake --build "$scratch/build"

clamp="$app/src/clamp.c"
cp "$clamp" "$scratch/clamp.c"
edit_block() { sed 's/^def spec .*$/& -- edited/' "$scratch/clamp.c" >"$clamp"; }
edit_block
stopped run
stopped leanfran-model-test
stopped LEANFRAN_AUTO_SYNC=0 run
run 0 app_make clean
run 2 cmake --build "$scratch/build"
cat "$scratch/out" "$scratch/err" | grep -Fxq "leanfran: the Lean block clamp is out of date; run 'leanfran --lang c sync'"

cat >"$app/src/more.c" <<'C'
/* leanfran:lean more
def double (x : UInt32) : UInt32 := 2 * x
*/
#include "leanfran.h"

LF_MODEL("refines=double")
uint32_t doubled(uint32_t x) { return x + x; }
C
run 0 app_make LEANFRAN_AUTO_SYNC=1 leanfran-model-test
grep -Fxq 'clamp.clamp: 200 inputs passed (seed 1)' "$scratch/out"
grep -Fxq 'more.doubled: 200 inputs passed (seed 1)' "$scratch/out"
grep -Fxq "leanfran: regenerated the Lean block clamp of $app" "$scratch/err"
run 0 cmake --build "$scratch/build"
run 0 app_make LEANFRAN_AUTO_SYNC=1 run
if grep -F leanfran: "$scratch/err"; then exit 1; fi

sed -i.bak 's/x + x/x + x + 0/' "$app/src/more.c"
run 0 app_make run
cp "$app/leanfran.toml" "$scratch/leanfran.toml"
printf 'cflags = ["-DUNUSED"]\n' >>"$app/leanfran.toml"
run 1 "$compiler" --lang c status --dir "$app" --output json
grep -Fq '{"name":"clamp","status":"stale"}' "$scratch/out"
run 0 app_make run
cp "$scratch/leanfran.toml" "$app/leanfran.toml"
printf 'int broken(void) { return }\n' >>"$app/src/more.c"
run 0 app_make run
mv "$app/src/more.c.bak" "$app/src/more.c"

rm "$app/leanfran/clamp.h"
stopped run
run 0 app_make LEANFRAN_AUTO_SYNC=1 run
test -f "$app/leanfran/clamp.h"

sed 's/^def spec .*$/& + missing/' "$scratch/clamp.c" >"$clamp"
run 2 app_make LEANFRAN_AUTO_SYNC=1 run
grep -Fxq "leanfran: \`leanfran --lang c sync --dir $app\` failed (exit 254)" "$scratch/err"
sed 's/leanfran:lean clamp/leanfran:lean 1clamp/' "$scratch/clamp.c" >"$clamp"
run 2 app_make run
grep -Fq "invalid Lean block name '1clamp'" "$scratch/err"
echo "fresh: builds compare the Lean blocks, stop when one is out of date, and sync with LEANFRAN_AUTO_SYNC=1"
