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
run 0 make --no-print-directory -s -C "$app" LEANFRAN_CLI=/nonexistent run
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

mkdir "$scratch/bin"
while IFS= read -r -d : dir; do
    ln -s "$dir"/* "$scratch/bin" 2>/dev/null || true
done <<<"$PATH:"
(cd "$scratch/bin" && rm -f leanfran* lean* lake* elan* clang*)
bare() {
    env -u LEANFRAN_CLI -u LEAN_SYSROOT -u LEAN_CC PATH="$scratch/bin" CC=cc LAKE=/nonexistent "$@"
}
bare_make() { bare LEANFRAN_CLI=/nonexistent make --no-print-directory -s -C "$app" "$@"; }
refused() {
    run 2 bare_make run
    grep -Fxq "leanfran: the text of the Lean blocks is not that of the last sync, and comparing the blocks needs the compiler \`leanfran\` on PATH (or set LEANFRAN_CLI); run 'leanfran --lang c sync'" "$scratch/err"
    test ! -s "$scratch/out"
}
without_compiler() {
    run 0 bare_make run
    run 0 bare_make leanfran-model-test
    run 0 bare make --no-print-directory -s -C "$app" run
    rm -rf "$scratch/bare"
    run 0 bare cmake -S "$scratch" -B "$scratch/bare" -Dleanfran_DIR="$app/leanfran" -Dapp="$app"
    run 0 bare cmake --build "$scratch/bare"
}
without_compiler
run 0 env PATH="$scratch/bin" CC=cc make --no-print-directory -s -C "$app" run

clamp="$app/src/clamp.c"
cp "$clamp" "$scratch/clamp.c"
sed 's/    if (x < lo)/\n\/* moved *\/\n&/' "$scratch/clamp.c" >"$clamp"
without_compiler
run 0 bare_make LEANFRAN_AUTO_SYNC=1 run
cp "$scratch/clamp.c" "$clamp"
mv "$app/leanfran/clamp.h" "$scratch/clamp.h"
run 2 bare_make run
grep -Fxq "leanfran: leanfran/clamp.h is missing; run 'leanfran --lang c sync'" "$scratch/err"
mv "$scratch/clamp.h" "$app/leanfran/clamp.h"
printf '/* leanfran:lean added\n*/\n' >"$app/src/added.c"
refused
rm "$app/src/added.c"
mkdir -p "$app/.lake/src" "$app/sub"
printf '/* leanfran:lean added\n*/\n' | tee "$app/.lake/src/added.c" >"$app/sub/added.c"
run 0 bare_make run
rm -r "$app/.lake" "$app/sub"
sed 's/^def spec .*$/& -- edited/' "$scratch/clamp.c" >"$clamp"
refused
run 2 bare_make LEANFRAN_AUTO_SYNC=1 run
run 2 bare cmake --build "$scratch/bare"
run 2 env PATH="$scratch/bin" CC=cc make --no-print-directory -s -C "$app" run
grep -Fq 'and comparing the blocks needs clang on PATH;' "$scratch/err"
run 0 bare_make clean
cp "$scratch/clamp.c" "$clamp"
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
cp "$scratch/clamp.c" "$clamp"

structs="$scratch/structs"
mkdir -p "$structs/src/deep/er" "$structs/lean blocks"
printf '[embed.c]\nsources = ["src/**/*.[ch]", "src/[!x]?in.c"]\nlean-files = ["lean blocks/*.lean"]\noutput-dir = "build/out"\n' >"$structs/leanfran.toml"
printf 'def base (x : UInt32) : UInt32 := x * 3 + 1\n' >"$structs/lean blocks/base.lean"
cat >"$structs/src/deep/er/models.h" <<'C'
#ifndef MODELS_H
#define MODELS_H
#include "../../kinds.h"
#include "leanfran.h"
typedef struct LF_STRUCT(shop) item {
    QTY qty LF_FIELD("ge=1");
} item;
#endif
C
printf '#define QTY uint32_t\n' >"$structs/src/kinds.h"
printf '/* leanfran:lean shop\r\ndef total (i : item) : UInt32 := i.qty\r\n*/ /* leanfran:lean shop2\nuses: shop, base\ndef more (i : item) : UInt32 := base (total i) */\nconst char *s = "leanfran:lean";\n' >"$structs/src/deep/shop.c"
printf '#include "shop.h"\n#include "shop2.h"\nint main(void) { return 0; }\n' >"$structs/src/main.c"
# shellcheck disable=SC2016
printf 'include build/out/leanfran.mk\nrun:\n\t@$(CC) $(LEANFRAN_CFLAGS) src/main.c $(LEANFRAN_LDLIBS) -o run\n' >"$structs/Makefile"
run 0 "$compiler" --lang c sync --dir "$structs"
structs_make() { bare LEANFRAN_CLI=/nonexistent make --no-print-directory -s -C "$structs" run; }
run 0 structs_make
run 0 env LEANFRAN_CLI="$compiler" make --no-print-directory -s -C "$structs" run
for file in "lean blocks/base.lean" src/deep/er/models.h src/kinds.h src/deep/shop.c; do
    cp "$structs/$file" "$scratch/saved"
    printf -- '-- */ /* x */ /* leanfran:lean x */\n' >>"$structs/$file"
    run 2 structs_make
    cp "$scratch/saved" "$structs/$file"
    run 0 structs_make
done
printf '\n/* not a block */\n' >>"$structs/src/deep/shop.c"
run 0 structs_make
printf '#define Y LF_STRUCT(shop)\n' >"$structs/src/deep/new.h"
run 2 structs_make
echo "fresh: builds compare the Lean blocks with and without the compiler, stop when one is out of date, and sync with LEANFRAN_AUTO_SYNC=1"
