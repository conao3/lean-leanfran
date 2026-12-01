#!/usr/bin/env bash
set -euo pipefail

backend="$(cd "$(dirname "$0")/../../langs/C" && pwd)"
compiler="$backend/../../.lake/build/bin/leanfran"
export LEANFRAN_CLI="$compiler"
mkdir -p "$backend/test-out"
scratch=$(mktemp -d "$backend/test-out/embed.XXXXXXXX")
trap 'rm -rf "$scratch"' EXIT
cp -R "$backend/tests/embed/." "$scratch"
app="$scratch/app"
out="$app/generated bindings"

expect_status() {
    local expected=$1 status=0
    shift
    (cd "$app" && "$compiler" --lang c "$@" --dir "$app") >"$scratch/diagnostics" 2>&1 || status=$?
    cat "$scratch/diagnostics"
    test "$status" -eq "$expected"
}

mv "$app/leanfran.toml" "$scratch/leanfran.toml.saved"
expect_status 254 status
grep -Fx "leanfran: no leanfran.toml in $app or a directory above it; create one with an [embed.c] table" "$scratch/diagnostics"
printf 'sources = ["src/*.c"]\n' >"$app/leanfran.toml"
expect_status 254 status
grep -Fx "leanfran.toml:1:1: error: move the leanfran settings to leanfran.toml ([embed.c]): 'sources' is 'sources' of [embed.c]" \
    "$scratch/diagnostics"
test ! -e "$app/.leanfran"
defaults="$scratch/defaults"
mkdir -p "$defaults/nested" "$defaults/leanfran" "$defaults/.lake" "$defaults/.git"
for file in main.c nested/lib.h other.txt leanfran/out.c .lake/build.c .git/hook.c; do
    name=${file##*/}
    printf '/* leanfran:lean %s\ndef x : Nat := 1\n*/\n' "${name%.*}" >"$defaults/$file"
done
for table in '' '[embed.c]\n' '[embed.c]\ncflags = []\n'; do
    printf "$table" >"$defaults/leanfran.toml"
    app="$defaults" expect_status 1 status
    test "$(cat "$scratch/diagnostics")" = $'lib: stale\nmain: stale'
done
test ! -e "$defaults/.leanfran"
mv "$scratch/leanfran.toml.saved" "$app/leanfran.toml"
expect_status 1 status
status=0
(cd "$app/src" && "$compiler" status) >"$scratch/all" 2>&1 || status=$?
test "$status" -eq 1
cmp "$scratch/all" "$scratch/diagnostics"
toolchain="$scratch/toolchain"
mkdir -p "$toolchain/bin"
sysroot=$(lean --print-prefix)
for file in "$sysroot"/*; do
    [[ ${file##*/} == bin ]] || ln -s "$file" "$toolchain/"
done
for file in "$sysroot"/bin/*; do
    [[ ${file##*/} == lean ]] || ln -s "$file" "$toolchain/bin/"
done
printf '#!/bin/sh\necho "Lean (version 4.0.0, Release)"\n' >"$toolchain/bin/lean"
chmod +x "$toolchain/bin/lean"
for command in sync check; do
    LEAN_SYSROOT="$toolchain" expect_status 255 "$command"
    grep -Ex 'leanfran: the compiler was built with Lean [0-9.]+, found Lean 4\.0\.0' "$scratch/diagnostics"
done
"$compiler" --lang c check --dir "$app"
expect_status 0 status
mkdir "$scratch/status-path"
if [[ $(uname -s) == Darwin ]]; then
    ln -s "$(command -v shasum)" "$scratch/status-path/shasum"
else
    ln -s "$(command -v sha256sum)" "$scratch/status-path/sha256sum"
fi
ln -s "$(command -v clang)" "$scratch/status-path/clang"
PATH="$scratch/status-path" "$compiler" --lang c status --dir "$app"
test -f "$app/.leanfran/c/workspace/LeanfranBlocks/invoice.lean"
test -f "$app/leanfran.manifest.json"
test "$(ar t "$out/libleanfran.a" | grep -c '^EmbedDependency\.c\.o\.export$')" -eq 1
test ! -e "$out/libleanfran.a.rsp"

expected='{"express":true,"orders":[{"price_cents":250,"qty":3,"sku":"A7"},{"price_cents":1000,"qty":1,"sku":"A7"}]}
Invalid order.qty_ge
Invalid order.sku_min_len
Invalid cart.orders_max_len
16 46 14'
flags=$(PKG_CONFIG_PATH="$out" pkg-config --cflags --libs leanfran)
eval 'cc -std=c11 -Wall -Wextra -Werror "$app/src/main.c" -o "$scratch/pc-consumer" '"$flags"
test "$("$scratch/pc-consumer")" = "$expected"
test "$(make --no-print-directory -s -C "$app" check)" = "$expected"
cmake -S "$app" -B "$scratch/cmake" "-Dleanfran_DIR=$out"
cmake --build "$scratch/cmake"
test "$("$scratch/cmake/consumer")" = "$expected"

cp -R "$out" "$scratch/previous"
header="$app/src/nested/catalog.h"
cp "$header" "$scratch/catalog.h"
sed 's/basePrice = 16/basePrice = 17/' "$scratch/catalog.h" >"$header"
expect_status 1 status
grep -Fx 'catalog: stale' "$scratch/diagnostics"
expect_status 254 sync
grep -E '^src/nested/catalog\.h:5:50: error:' "$scratch/diagnostics"
diff -r "$scratch/previous" "$out"

sed 's/by decide/by sorry/' "$scratch/catalog.h" >"$header"
expect_status 0 sync
grep -Ei '^src/nested/catalog\.h:5:[0-9]+: warning:.*sorry' "$scratch/diagnostics"
if [[ $(grep -ic 'declaration uses .sorry' "$scratch/diagnostics") != 1 ]]; then
    cat "$scratch/diagnostics" >&2
    exit 1
fi
expect_status 1 check --require proved
grep -Fx 'catalog [basePrice_checked]: sorry' "$scratch/diagnostics"
cp "$scratch/catalog.h" "$header"
expect_status 0 check --require proved
diff -r "$scratch/previous" "$out"

printf '/* leanfran:lean catalog\ndef broken : String := "before */ after"\n' >"$header"
expect_status 254 sync
grep -E '^src/nested/catalog\.h:2:[0-9]+: error:' "$scratch/diagnostics"
diff -r "$scratch/previous" "$out"
cp "$scratch/catalog.h" "$header"

printf '/* leanfran:lean catalog\n*/\n' >"$app/src/duplicate.h"
expect_status 254 sync
grep -F "duplicate Lean block 'catalog'" "$scratch/diagnostics"
diff -r "$scratch/previous" "$out"
rm "$app/src/duplicate.h"

manifest="$app/leanfran.manifest.json"
lean_version=$(lean --version | sed -E 's/^Lean \(version ([0-9.]+).*/\1/')
compiler_key="$("$compiler" --lang c --generator-version)/$lean_version"
grep -F "\"compiler\": \"$compiler_key\"" "$manifest"
sed -E 's/("compiler": ")[^"]+/\1different/' "$manifest" >"$scratch/manifest.json"
cp "$scratch/manifest.json" "$manifest"
expect_status 1 status
grep -Fx 'catalog: stale' "$scratch/diagnostics"

printf '/* leanfran:lean twin\ndef basePrice : UInt32 := 1\n*/\n' >"$app/src/twin.h"
expect_status 254 sync
grep -F "src/twin.h:1:1: error: Lean blocks 'catalog' (src/nested/catalog.h:1) and 'twin' both define 'basePrice'" \
    "$scratch/diagnostics"
rm "$app/src/twin.h"

printf '/* leanfran:lean extra\ndef extraPrice : UInt32 := 0\n*/\n' >"$app/src/extra.h"
"$compiler" --lang c check --dir "$app"
test -f "$out/extra.h"
rm "$app/src/extra.h"
expect_status 1 status
grep -Fx 'extra: removed' "$scratch/diagnostics"
"$compiler" --lang c sync --dir "$app"
test ! -e "$out/extra.h"
expect_status 0 status

models="$app/src/models.h"
cp "$models" "$scratch/models.h"
grep -F '#include "../src/models.h"' "$out/pricing.h"
grep -Fx 'typedef struct order pricing_order;' "$out/pricing.h"
if grep -E '^(typedef )?struct (order|cart) \{' "$out/pricing.h"; then exit 1; fi

sed 's/"ge=1", "le=1000"/"ge=1", "le=999"/' "$scratch/models.h" >"$models"
expect_status 1 status
grep -Fx 'pricing: stale' "$scratch/diagnostics"
cp "$models" "$scratch/models-changed.h"
cp -R "$out" "$scratch/models-previous"
sed 's/"ge=1", "le=999"/"min_len=1"/' "$scratch/models-changed.h" >"$models"
expect_status 254 sync
grep -E "^src/models\.h:7:14: error: 'min_len' requires a string or array field" "$scratch/diagnostics"
diff -r "$scratch/models-previous" "$out"
sed 's/= 250 := by decide/= 251 := by decide/' "$scratch/models.h" >"$models"
expect_status 254 sync
grep -E '^src/models\.h:35:[0-9]+: error:' "$scratch/diagnostics"
diff -r "$scratch/models-previous" "$out"
sed 's/LF_STRUCT(pricing) {/LF_STRUCT(missing) {/' "$scratch/models.h" >"$models"
expect_status 254 sync
grep -E "^src/models\.h:17:9: error: LF_STRUCT refers to unknown Lean block 'missing'" "$scratch/diagnostics"
perl -pe 's/^    bool express;/    char *note;\n    bool express;/' "$scratch/models.h" >"$models"
expect_status 254 sync
grep -E "^src/models\.h:19:11: error: unsupported LF_STRUCT field type 'char \*'" "$scratch/diagnostics"
perl -pe 's/^#include "leanfran.h"/#include "leanfran.h"\n#undef bool\ntypedef int bool;/' "$scratch/models.h" >"$models"
expect_status 254 sync
grep -E "^src/models\.h:[0-9]+:[0-9]+: error: unsupported LF_STRUCT field type 'bool'" "$scratch/diagnostics"
diff -r "$scratch/models-previous" "$out"

mkdir -p "$app/src/config"
printf '#define APP_MAX_ORDERS "max_len=4"\n' >"$app/src/config/app_config.h"
perl -pe 's/^#include "leanfran.h"/#include "leanfran.h"\n#include "app_config.h"/; s/LF_FIELD\("max_len=4"\)/LF_FIELD(APP_MAX_ORDERS)/' "$scratch/models.h" >"$models"
expect_status 254 sync
grep -F "'app_config.h' file not found" "$scratch/diagnostics"
cat >"$app/compile_commands.json" <<JSON
[{"directory": "$app", "file": "src/main.c", "command": "cc -std=c11 -Isrc/config '-Igenerated bindings' -c src/main.c -o main.o"}]
JSON
"$compiler" --lang c check --dir "$app"
rm "$app/compile_commands.json"
expect_status 254 sync
cp "$app/leanfran.toml" "$scratch/leanfran.toml"
{ cat "$scratch/leanfran.toml"; printf 'cflags = ["-Isrc/config"]\n'; } >"$app/leanfran.toml"
"$compiler" --lang c check --dir "$app"
cp "$scratch/leanfran.toml" "$app/leanfran.toml"
cp "$scratch/models.h" "$models"
rm -r "$app/src/config"
"$compiler" --lang c check --dir "$app"
test "$(make --no-print-directory -s -C "$app" check)" = "$expected"

nested="$scratch/nested"
native="$nested/native/clamp"
mkdir -p "$native"
cp -R "$backend/samples/verified-clamp/src" "$native/src"
cp -R "$backend/samples/verified-clamp/lean" "$nested/lean"
cat >"$nested/leanfran.toml" <<'TOML'
[embed.c]
sources = ["native/**/*.c", "native/**/*.h"]
output-dir = "native/clamp/generated"
TOML
cat >"$native/src/label.c" <<'C'
/* leanfran:lean label
uses: clamp
def floorSpec (x : Int32) : Int32 := spec 0 10 x
def floorOk (x r : Int32) : Bool := r == floorSpec x
*/
#include "leanfran.h"

LF_MODEL("refines=floorSpec", "ensures=in_range_0:floorOk")
int32_t floor_at(int32_t x) {
    return x < 0 ? 0 : x > 10 ? 10 : x;
}
C
nested_run() {
    local expected=$1 dir=$2 status=0
    shift 2
    (cd "$dir" && "$compiler" --lang c "$@") >"$scratch/diagnostics" 2>&1 || status=$?
    cat "$scratch/diagnostics"
    test "$status" -eq "$expected"
}
nested_run 0 "$native/src" sync
nested_run 0 "$native" check
grep -Fx 'clamp.clamp [refines]: proved' "$scratch/diagnostics"
grep -Fx 'label.floor_at [in_range_0]: missing' "$scratch/diagnostics"
nested_run 0 "$native/src" status
nested_run 0 "$scratch" status --dir "$native/src"
grep -Fx 'clamp.clamp [refines]: proved' "$scratch/diagnostics"
test "$(find "$nested" -name .leanfran)" = "$nested/.leanfran"
test "$(find "$nested" -name 'leanfran.manifest.json' -o -name 'leanfran.lock' | sort)" = \
    "$nested/leanfran.lock
$nested/leanfran.manifest.json"
grep -F '"source": "native/clamp/src/clamp.c"' "$nested/leanfran.lock"
grep -F '"files": ["native/clamp/generated/clamp.h"]' "$nested/leanfran.manifest.json"
make --no-print-directory -s -f "$native/generated/leanfran.mk" leanfran-model-test
eval 'cc -std=c11 -Wall -Wextra -Werror "$native/src/main.c" "$native/src/clamp.c" -o "$scratch/nested-consumer" '"$(
    PKG_CONFIG_PATH="$native/generated" pkg-config --cflags --libs leanfran)"
rm -rf "$native/generated/leanfran_model_test" "$native/generated/leanfran_model_test.dSYM"
"$scratch/nested-consumer" | grep -Fx 'clamp(0, 10, 12) = 10, spec 10'

generator=$("$compiler" --lang c --generator-version)
first_line() {
    local line=$1 file=$2
    test "$(head -n 1 "$file")" = "$line" || {
        echo "unexpected first line of $file: $(head -n 1 "$file")" >&2
        exit 1
    }
}
marker="Code generated by leanfran --lang c (generator $generator)"
for block in clamp label; do
    first_line "/* $marker from LeanfranBlocks.$block. DO NOT EDIT. */" "$native/generated/$block.h"
done
for file in leanfran.h leanfran_model_test.h leanfran_model_test.c; do
    first_line "/* $marker. DO NOT EDIT. */" "$native/generated/$file"
done
for file in leanfran.mk leanfran-check.sh leanfran.pc leanfran-spec.pc leanfran-config.cmake; do
    first_line "# $marker. DO NOT EDIT." "$native/generated/$file"
done
cp -R "$native/generated" "$scratch/nested-generated"
rm "$nested/leanfran.manifest.json" "$native/generated/"libleanfran*.a
for file in "$native/generated"/*; do printf '\n' >>"$file"; done
nested_run 0 "$native" sync
diff -r --exclude="libleanfran*.a" "$scratch/nested-generated" "$native/generated"
for file in clamp.h leanfran.pc; do
    rm "$nested/leanfran.manifest.json" "$native/generated/"libleanfran*.a
    printf 'handwritten\n' >"$native/generated/$file"
    nested_run 254 "$native" sync
    grep -F "refusing to overwrite native/clamp/generated/$file, which leanfran did not generate" "$scratch/diagnostics"
    test "$(cat "$native/generated/$file")" = handwritten
    rm "$native/generated/$file"
    nested_run 0 "$native" sync
done

cp "$native/src/label.c" "$scratch/label.c"
sed 's/uses: clamp/uses: missing/' "$scratch/label.c" >"$native/src/label.c"
nested_run 254 "$native" sync
grep -Fx "src/label.c:2:1: error: Lean block 'label' uses unknown block 'missing'" "$scratch/diagnostics"
sed 's/uses: clamp/uses: 1st/' "$scratch/label.c" >"$native/src/label.c"
nested_run 254 "$native" sync
grep -Fx "src/label.c:2:1: error: invalid Lean block name '1st' in uses" "$scratch/diagnostics"
sed 's/uses: clamp/imports: clamp/' "$scratch/label.c" >"$native/src/label.c"
nested_run 254 "$native" sync
grep -E '^src/label\.c:2:[0-9]+: error:' "$scratch/diagnostics"
for edit in 's/in_range_0/inRange/' 's/in_range_0/_range/' 's/"refines=floorSpec", "ensures=in_range_0:/"ensures=refines:/'; do
    sed "$edit" "$scratch/label.c" >"$native/src/label.c"
    nested_run 1 "$native" check
    grep -E "^src/label\.c:9:9: error: unextracted (label\.)?floor_at: (invalid ensures label '[a-zA-Z_]+'; expected|the ensures label 'refines' is reserved)" \
        "$scratch/diagnostics"
done

cp "$scratch/label.c" "$native/src/label.c"
printf 'int broken(void) { return }\n' >>"$native/src/label.c"
nested_run 1 "$native" status
grep -Fx 'leanfran: src/label.c: clang exited with 1' "$scratch/diagnostics"
printf '#include "leanfran.h"\ntypedef struct LF_STRUCT(missing) point { int x; } point;\n' >"$native/src/point.h"
nested_run 254 "$native" sync
grep -E "^src/point\.h:2:[0-9]+: error: LF_STRUCT refers to unknown Lean block 'missing'" "$scratch/diagnostics"
rm "$native/src/point.h"

noclang="$scratch/noclang-path"
lean_cc=$(command -v clang)
mkdir "$noclang"
IFS=: read -r -a path_dirs <<<"$PATH"
for dir in "${path_dirs[@]}"; do
    [[ -d $dir ]] || continue
    for tool in "$dir"/*; do
        name=$(basename "$tool")
        [[ $name == clang ]] && continue
        [[ -x $tool && ! -e $noclang/$name ]] && ln -s "$tool" "$noclang/$name"
    done
done
LEAN_CC="$lean_cc" PATH="$noclang" expect_status 255 sync
grep -E '^src/models\.h:[0-9]+:1: error: LF_STRUCT requires clang on PATH' "$scratch/diagnostics"
mv "$models" "$scratch/models-saved.h"
LEAN_CC="$lean_cc" PATH="$noclang" "$compiler" --lang c check --dir "$app"
test ! -e "$out/pricing.h"
mv "$scratch/models-saved.h" "$models"
cp -R "$backend/samples/verified-clamp" "$scratch/clamp"
for command in status sync check; do
    status=0
    (cd "$scratch/clamp" && LEAN_CC="$lean_cc" PATH="$noclang" "$compiler" --lang c "$command") \
        >"$scratch/diagnostics" 2>&1 || status=$?
    cat "$scratch/diagnostics"
    test "$status" -eq 255
    grep -Fx 'src/clamp.c: error: LF_MODEL requires clang on PATH' "$scratch/diagnostics"
done
