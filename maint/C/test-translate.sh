#!/usr/bin/env bash
set -euo pipefail

backend="$(cd "$(dirname "$0")/../../langs/C" && pwd)"
compiler="$backend/../../.lake/build/bin/leanfran"
fixtures="$backend/tests/verify/translation"
mkdir -p "$backend/test-out"
scratch=$(mktemp -d "$backend/test-out/translate.XXXXXXXX")
trap 'rm -rf "$scratch"' EXIT

project="$scratch/project"
mkdir -p "$project/LeanCLib" "$project/LeanCModel"
cp "$backend/lean/LeanCLib/C.lean" "$project/LeanCLib/C.lean"
cp "$fixtures/FixtureTypes.lean" "$fixtures/Oracle.lean" "$project/"
cat >"$project/lakefile.toml" <<'LAKE'
name = "translation"
defaultTargets = ["oracle"]

[[lean_lib]]
name = "LeanCLib"
globs = ["LeanCLib.+"]

[[lean_lib]]
name = "FixtureTypes"

[[lean_lib]]
name = "LeanCModel"
globs = ["LeanCModel.+"]

[[lean_exe]]
name = "oracle"
root = "Oracle"
LAKE

cd "$project"
lake build FixtureTypes LeanCLib
lake env "$compiler" --lang c module generate --module-name FixtureTypes --roots Geo.norm1 Geo.paint Geo.shade --prefix shapes \
    --output-dir "$scratch/shapes"
grep -Fq 'struct LF_LEAN("Geo.Point") shapes_geo_point' "$scratch/shapes/shapes.h"
grep -Fq 'struct LF_LEAN("Geo.Shape") shapes_geo_shape' "$scratch/shapes/shapes.h"

clang_args=(-I "$scratch/shapes" -I "$fixtures" -ffp-contract=off)
"$compiler" --lang c translate --block fixture --import FixtureTypes \
    --out "$project/LeanCModel/Fixture.lean" "$fixtures/fixture.c" -- "${clang_args[@]}" \
    >"$scratch/translated.txt" 2>"$scratch/translate.err"
if grep -q unextracted "$scratch/translate.err"; then
    cat "$scratch/translate.err" >&2
    exit 1
fi
expected=$(grep -cE '^(static )?[a-z_0-9]+ [a-z_0-9]+\(' "$fixtures/fixture.c")
test "$(wc -l <"$scratch/translated.txt")" -eq "$expected"
lake build oracle

export NIX_HARDENING_ENABLE=""
export ASAN_OPTIONS=redzone=256
flags=(-std=c11 -Wall -Wextra -Werror -pedantic -ffp-contract=off
    -I "$backend/support" "${clang_args[@]}")
cc "${flags[@]}" "$fixtures/driver.c" -o "$scratch/inputs"
"$scratch/inputs" --inputs >"$scratch/inputs.txt"
"$project/.lake/build/bin/oracle" <"$scratch/inputs.txt" >"$scratch/lean.txt"
test "$(wc -l <"$scratch/lean.txt")" -eq "$(wc -l <"$scratch/inputs.txt")"
grep -v ' = !' "$scratch/lean.txt" >"$scratch/lean-ok.txt"
sed 's/ = .*//' "$scratch/lean-ok.txt" >"$scratch/ok-inputs.txt"
grep ' = !' "$scratch/lean.txt" | grep -vE '= !(indexOutOfRange|inactiveMember|missingReturn)$' >"$scratch/undefined.txt"
for exc in signedOverflow divByZero shiftOutOfRange floatToIntOutOfRange; do
    grep -q "= !$exc\$" "$scratch/undefined.txt"
done
grep -q '= !indexOutOfRange$' "$scratch/lean.txt"
grep -q '^circle_radius .* = !inactiveMember$' "$scratch/lean.txt"
grep -q '^sign_end .* = !missingReturn$' "$scratch/lean.txt"
if grep -E '= !missingReturn$' "$scratch/lean.txt" | grep -qv '^sign_end ' ||
    grep -qE '= !diverged$' "$scratch/lean.txt"; then
    exit 1
fi
awk '{ n[$1 " " $NF]++ } n[$1 " " $NF] <= 20' "$scratch/undefined.txt" | sed 's/ = .*//' \
    >"$scratch/undefined-inputs.txt"
grep '= !indexOutOfRange$' "$scratch/lean.txt" | sed 's/ = .*//' |
    awk '($1 == "at" && $NF >= -16 && $NF < $3 + 16) || $1 == "sum_prefix" || $1 == "flag_index"' \
    >"$scratch/out-of-range.txt"
grep -q '^at ' "$scratch/out-of-range.txt"
grep -q '^sum_prefix ' "$scratch/out-of-range.txt"
printf '%s\n' 'at Bi 0 0' 'at Bi 3 1 2 3 3' 'at Bi 3 1 2 3 -1' >"$scratch/edge-inputs.txt"
"$project/.lake/build/bin/oracle" <"$scratch/edge-inputs.txt" >"$scratch/edge.txt"
test "$(grep -c '= !indexOutOfRange$' "$scratch/edge.txt")" -eq 3

compilers=(clang)
if [[ $(uname -s) == Linux ]]; then
    compilers+=(gcc)
fi
for cc in "${compilers[@]}"; do
    for opt in -O0 -O2; do
        "$cc" "${flags[@]}" "$opt" "$fixtures/driver.c" -o "$scratch/native"
        "$scratch/native" <"$scratch/ok-inputs.txt" >"$scratch/native.txt"
        diff -u "$scratch/lean-ok.txt" "$scratch/native.txt"

        "$cc" "${flags[@]}" "$opt" -fsanitize=undefined,float-cast-overflow \
            -fno-sanitize-recover=all "$fixtures/driver.c" -o "$scratch/sanitized"
        "$scratch/sanitized" <"$scratch/ok-inputs.txt" >"$scratch/sanitized.txt"
        diff -u "$scratch/lean-ok.txt" "$scratch/sanitized.txt"
        while read -r line; do
            status=0
            "$scratch/sanitized" <<<"$line" >/dev/null 2>"$scratch/sanitized.log" || status=$?
            if [[ $status == 0 ]] || ! grep -q 'runtime error:' "$scratch/sanitized.log"; then
                echo "$cc $opt UBSan: expected undefined behavior for '$line'" >&2
                cat "$scratch/sanitized.log" >&2
                exit 1
            fi
        done <"$scratch/undefined-inputs.txt"
        echo "$cc $opt: $(wc -l <"$scratch/lean-ok.txt") translated results matched and $(wc -l <"$scratch/undefined-inputs.txt") UBSan cases trapped"

        "$cc" "${flags[@]}" "$opt" -g -fsanitize=address -fno-omit-frame-pointer \
            "$fixtures/driver.c" -o "$scratch/asan"
        "$scratch/asan" <"$scratch/ok-inputs.txt" >"$scratch/asan.txt"
        diff -u "$scratch/lean-ok.txt" "$scratch/asan.txt"
        while read -r line; do
            status=0
            "$scratch/asan" <<<"$line" >/dev/null 2>"$scratch/asan.log" || status=$?
            if [[ $status == 0 ]] || ! grep -q 'ERROR: AddressSanitizer' "$scratch/asan.log"; then
                echo "$cc $opt ASan: expected an out-of-range read for '$line'" >&2
                cat "$scratch/asan.log" >&2
                exit 1
            fi
        done <"$scratch/out-of-range.txt"
        while read -r line; do
            status=0
            "$scratch/asan" <<<"$line" >/dev/null 2>"$scratch/asan.log" || status=$?
            if [[ $status == 0 ]] || ! grep -q 'AddressSanitizer: heap-buffer-overflow' "$scratch/asan.log"; then
                echo "$cc $opt ASan: expected a heap-buffer-overflow for '$line'" >&2
                cat "$scratch/asan.log" >&2
                exit 1
            fi
        done <"$scratch/edge-inputs.txt"
        echo "$cc $opt: $(wc -l <"$scratch/asan.txt") results matched under ASan and $(($(wc -l <"$scratch/out-of-range.txt") + 3)) out-of-range reads within 16 elements trapped"
    done
done

cd "$fixtures"
"$compiler" --lang c translate --block unsupported --out "$scratch/Unsupported.lean" unsupported.c \
    -- "${clang_args[@]}" >"$scratch/unsupported.out" 2>"$scratch/unsupported.err"
test "$(grep -c ': error: unextracted ' "$scratch/unsupported.err")" -eq "$(wc -l <unsupported.txt)"
while read -r fn line reason; do
    if ! grep -Fxq "unsupported.c:$line: error: unextracted $fn: $reason" "$scratch/unsupported.err"; then
        echo "expected unsupported.c:$line: error: unextracted $fn: $reason" >&2
        cat "$scratch/unsupported.err" >&2
        exit 1
    fi
done <unsupported.txt
cat >"$scratch/names.c" <<'C'
#include <stdbool.h>
bool decide(bool x) { return !x; }
bool below(int a, int b) { return decide(a < b); }
int addS(int a, int b) { return a - b; }
int sum(int a, int b) { return addS(a, b) + a; }
C
for block in C Decidable Id; do
    "$compiler" --lang c translate --block "$block" --out "$scratch/Names.lean" "$scratch/names.c" >"$scratch/names.out"
    test "$(wc -l <"$scratch/names.out")" -eq 4
    printf '#eval (LeanCModel.%s.below 1 2, (LeanCModel.%s.sum 5 3 : C.M Int32))\n' "$block" "$block" >>"$scratch/Names.lean"
    (cd "$project" && lake env lean "$scratch/Names.lean") >"$scratch/names.txt"
    grep -Fxq '(false, Except.ok 7)' "$scratch/names.txt"
done

cat >"$scratch/flags.c" <<'C'
#include "leanfran.h"
enum plain { PLAIN_A, PLAIN_B };
uint32_t integers(uint32_t a, uint32_t b) { return a + b; }
double doubles(double a, double b, double c) { return a * b + c; }
uint32_t enums(uint32_t a) { enum plain p = a; return p; }
lf_status wide(const int32_t *xs LF_ARRAY(n), size_t n, int64_t *out) { *out = (int64_t)n; return LF_OK; }
int32_t abs(int32_t a) { return a + 7; }
C
flags_refuse() {
    local expected=$1
    shift
    "$compiler" --lang c translate --block flags --out "$scratch/Flags.lean" "$scratch/flags.c" -- "$@" \
        >"$scratch/flags.out" 2>"$scratch/flags.err"
    sed "s#^.*: error: unextracted ##" "$scratch/flags.err" >"$scratch/flags.txt"
    if ! diff -u <(printf '%s\n' "$expected" 'abs: the compiler may replace '\''abs'\'' by its function of the same name' | sed '/^$/d') \
        "$scratch/flags.txt"; then
        echo "flags: $*" >&2
        exit 1
    fi
}
flags_refuse '' -ffp-contract=off
flags_refuse 'enums: unsupported type '\''enum plain'\'': compiled with -fshort-enums, which changes the size of the type' \
    -ffp-contract=off -fshort-enums
wide_problem="wide: out parameter 'out' of type 'int64_t *' may point into LF_ARRAY parameter 'xs' of element type 'int32_t'; declare one of them restrict"
flags_refuse "$wide_problem" -ffp-contract=off -fno-strict-aliasing
flags_refuse '' -ffp-contract=off -fno-strict-aliasing -fstrict-aliasing
double_flags=(-ffp-model=fast -ffp-model=precise -fdenormal-fp-math=preserve-sign -fsingle-precision-constant
    -fassociative-math)
if [[ $(uname -m) == x86_64 ]]; then
    double_flags+=(-ffp-eval-method=extended -mrecip)
fi
for flag in "${double_flags[@]}"; do
    flags_refuse "doubles: compiled with $flag, which changes double results" -ffp-contract=off "$flag"
done
flags_refuse 'doubles: compiled with -menable-no-nans, which changes double results' -ffp-contract=off -Xclang -menable-no-nans
flags_refuse 'doubles: compiled with -mllvm, which changes double results' -ffp-contract=off -mllvm -enable-misched=false
flags_refuse 'doubles: compiled with -ffp-contract=on, which can contract double operations' -ffp-contract=on
if [[ $(uname -m) == x86_64 ]]; then
    flags_refuse ''
    flags_refuse 'doubles: the target has FMA instructions and the flags do not contain -ffp-contract=off' -mfma4
fi
every_function() {
    printf '%s: '"$1"'\n' integers doubles enums wide abs
}
every_refuse() {
    local reason=$1
    shift
    "$compiler" --lang c translate --block flags --out "$scratch/Flags.lean" "$scratch/flags.c" -- "$@" \
        >"$scratch/flags.out" 2>"$scratch/flags.err"
    diff -u <(every_function "$reason") <(sed "s#^.*: error: unextracted ##" "$scratch/flags.err")
}
every_refuse 'compiled with -fsanitize=unsigned-integer-overflow, which stops operations that the translation computes' \
    -fsanitize=unsigned-integer-overflow -fno-sanitize-recover=all
flags_refuse '' -ffp-contract=off -fsanitize=undefined -fno-sanitize-recover=all
printf 'const char *name = "\xe9";\nint same(int a) { return a; }\n' >"$scratch/latin.c"
"$compiler" --lang c translate --block flags --out "$scratch/Flags.lean" "$scratch/latin.c" | grep -Fxq 'translated same'
printf '#include <stdint.h>\nint32_t same(int32_t a) { return a; }\n' >"$scratch/cxx.c"
"$compiler" --lang c translate --block flags --out "$scratch/Flags.lean" "$scratch/cxx.c" -- -x c++ 2>"$scratch/flags.err"
grep -Eq ': error: unextracted same: compiled with -x c\+\+, the translation needs C$' "$scratch/flags.err"
cp "$scratch/flags.c" "$scratch/flags.saved"
printf 'typedef unsigned char byte __attribute__((hardbool));\n' | cat - "$scratch/flags.saved" >"$scratch/flags.c"
every_refuse "the attribute 'hardbool' changes a type for GCC" -ffp-contract=off
mv "$scratch/flags.saved" "$scratch/flags.c"
pragma_refuse() {
    local expected=$1
    cp "$scratch/flags.c" "$scratch/flags.saved"
    printf '%s\n' "$2" | cat - "$scratch/flags.saved" >"$scratch/flags.c"
    shift 2
    flags_refuse "$expected" -ffp-contract=off "$@"
    mv "$scratch/flags.saved" "$scratch/flags.c"
}
for pragma in 'STDC FP_CONTRACT ON' 'clang fp contract(fast)' 'clang fp reassociate(on)' 'float_control(precise, off)' \
    'GCC target("fma")'; do
    pragma_refuse "doubles: '#pragma $pragma' changes double results" "#pragma $pragma"
done
pragma_refuse '' '#pragma STDC FP_CONTRACT OFF'
pragma_refuse '' '#pragma clang fp contract(off)'
pragma_refuse "doubles: '#pragma GCC optimize(\"fast-math\")' changes double results
$wide_problem" '#pragma GCC optimize("fast-math")'
pragma_refuse "doubles: the attribute 'optimize' can change double results
$wide_problem" '__attribute__((optimize("fast-math"))) void unused(void);'
pragma_refuse "doubles: '#pragma STDC FP_CONTRACT ON' changes double results
$wide_problem" '#pragma STDC FP_CONTRACT ON
#pragma GCC optimize("O3")'
pragma_refuse "doubles: the attribute 'optimize' can change double results
$wide_problem" '[[gnu::__optimize__(2, "fast-math")]] void unused(void);'
pragma_refuse "doubles: the attribute 'target' can change double results" \
    '__attribute__((target("fpmath=387"))) void unused(void);'
pragma_refuse '' 'int optimize(int a); int target(const char *a);'
pragma_refuse "doubles: '#pragma float_control(precise, off)' changes double results" '_Pragma("float_control(precise, off)")'
status=0
printf 'int broken( {\n' >"$scratch/broken.c"
"$compiler" --lang c translate "$scratch/broken.c" --block broken --out "$scratch/Broken.lean" \
    >"$scratch/broken.out" 2>"$scratch/broken.err" || status=$?
test "$status" -eq 254
grep -Eq '^leanfran: .*/broken\.c: clang exited with 1$' "$scratch/broken.err"
grep -Eq '/broken\.c:1:[0-9]+: error: ' "$scratch/broken.err"
test ! -s "$scratch/broken.out"
test ! -e "$scratch/Broken.lean"
for fn in out_value byte_restrict union_restrict wide_out float_out bool_out wide_enum wide_struct; do
    grep -Fxq "translated $fn" "$scratch/unsupported.out"
done
echo "translate: $(wc -l <unsupported.txt) unsupported constructs reported with their positions"
