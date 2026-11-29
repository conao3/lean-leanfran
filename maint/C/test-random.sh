#!/usr/bin/env bash
set -euo pipefail

backend="$(cd "$(dirname "$0")/../../langs/C" && pwd)"
compiler="$backend/../../.lake/build/bin/leanfran"
mkdir -p "$backend/test-out"
scratch=$(mktemp -d "$backend/test-out/random.XXXXXXXX")
trap 'rm -rf "$scratch"' EXIT
cp -R "$backend/tests/verify/random" "$scratch/random"
app="$scratch/random"
source="$app/src/random.c"
kinds="$app/src/kinds.c"
mk="$app/leanfran/leanfran.mk"
export NIX_HARDENING_ENABLE=""

compilers=(clang)
if [[ $(uname -s) == Linux ]]; then
    compilers+=(gcc)
fi

model_test() {
    local expected=$1 cc=$2 status=0
    shift 2
    env "$@" make -s -f "$mk" CC="$cc" leanfran-model-test >"$scratch/out" 2>"$scratch/err" || status=$?
    if [[ $status -ne $expected ]]; then
        cat "$scratch/out" "$scratch/err" >&2
        echo "expected leanfran-model-test to exit $expected with $cc, got $status" >&2
        exit 1
    fi
}

check() {
    local expected=$1 status=0
    "$compiler" --lang c check --dir "$app" >"$scratch/check" 2>"$scratch/check.err" || status=$?
    if [[ $status -ne $expected ]]; then
        cat "$scratch/check" "$scratch/check.err" >&2
        echo "expected check to exit $expected, got $status" >&2
        exit 1
    fi
}

check 0
grep -Fxq 'random.add [refines]: proved' "$scratch/check"
for cc in "${compilers[@]}"; do
    model_test 0 "$cc"
    for fn in clamp at_most add sum midpoint; do
        grep -Fxq "random.$fn: 200 inputs passed (seed 1)" "$scratch/out"
    done
    grep -Fxq 'random.hidden: skipped: static functions are not visible to the model test' "$scratch/out"
    for fn in level_of weight wide bigger; do
        grep -Fxq "kinds.$fn: 200 inputs passed (seed 1)" "$scratch/out"
    done
    grep -Fxq "kinds.proven_value: skipped: every constructor of «Proven» of 'p' has proof fields" "$scratch/out"
done

model_test 0 clang LEANFRAN_RUNS=6 LEANFRAN_SEED=7
grep -Fxq 'random.at_most: 6 inputs passed (seed 7)' "$scratch/out"
model_test 0 clang LEANFRAN_RUNS=007 LEANFRAN_SEED=9223372036854775807
grep -Fxq 'random.at_most: 7 inputs passed (seed 9223372036854775807)' "$scratch/out"
model_test 0 clang LEANFRAN_RUNS= LEANFRAN_SEED=
grep -Fxq 'random.at_most: 200 inputs passed (seed 1)' "$scratch/out"
for value in -1 +5 ' 5' x 0 2147483648 99999999999999999999; do
    model_test 2 clang LEANFRAN_RUNS="$value"
    grep -Fxq "leanfran: LEANFRAN_RUNS must be a decimal number between 1 and 2147483647 (got \"$value\")" "$scratch/err"
done
for value in -1 x 1.5 9223372036854775808; do
    model_test 2 clang LEANFRAN_SEED="$value"
    grep -Fxq "leanfran: LEANFRAN_SEED must be a decimal number between 0 and 9223372036854775807 (got \"$value\")" "$scratch/err"
done

cat >"$app/Makefile" <<'MAKE'
include leanfran/leanfran.mk

default:
	@echo default goal
MAKE
test "$(make -s -C "$app")" = "default goal"

cp "$source" "$scratch/random.c"
cat >>"$source" <<'C'

LF_MODEL("refines=addSpec")
lf_status checked(int32_t a, int32_t b, int32_t *out) {
    *out = a + b;
    return LF_OK;
}
C
"$compiler" --lang c sync --dir "$app" >/dev/null
model_test 0 clang
grep -Fxq 'random.checked: skipped: lf_status results are not generated' "$scratch/out"

sed 's/return x <= 10;/return x < 10;/' "$scratch/random.c" >"$source"
check 0
for cc in "${compilers[@]}"; do
    model_test 2 "$cc"
    grep -Fxq 'random.at_most [refines]: mismatch (seed 1, run 105)' "$scratch/err"
    grep -Fxq '  input: x=10' "$scratch/err"
    grep -Fxq '  expected: true, got: false' "$scratch/err"
    grep -Fxq 'random.clamp: 200 inputs passed (seed 1)' "$scratch/out"
    if grep -q 'runtime error' "$scratch/err"; then
        echo "an off-by-one implementation must not stop in UBSan" >&2
        exit 1
    fi
done

cp "$scratch/random.c" "$source"
cp "$kinds" "$scratch/kinds.c"
kinds_mismatch() {
    local edit=$1 fn=$2 run=$3 input=$4 results=$5
    sed "$edit" "$scratch/kinds.c" >"$kinds"
    if cmp -s "$kinds" "$scratch/kinds.c"; then
        echo "the edit '$edit' did not change kinds.c" >&2
        exit 1
    fi
    "$compiler" --lang c sync --dir "$app" >/dev/null
    for cc in "${compilers[@]}"; do
        model_test 2 "$cc"
        grep -Fxq "kinds.$fn [refines]: mismatch (seed 1, run $run)" "$scratch/err"
        grep -Fxq "  input: $input" "$scratch/err"
        grep -Fxq "  $results" "$scratch/err"
        if grep -q 'runtime error' "$scratch/err"; then
            echo "an off-by-one implementation must not stop in UBSan" >&2
            exit 1
        fi
    done
}
kinds_mismatch 's/if (x < 10)/if (x <= 10)/' level_of 172 'x=10' \
    'expected: kinds_level_mid, got: kinds_level_low'
kinds_mismatch 's/    case kinds_level_mid:/    case kinds_level_high:/' weight 1 'l=kinds_level_mid' \
    'expected: 5, got: 9'
kinds_mismatch 's/s.as.rect.w > s.as.rect.h/s.as.rect.w >= s.as.rect.h/' wide 9 \
    's=kinds_shape_rect{w=0, h=0, level=kinds_level_low}' 'expected: false, got: true'
kinds_mismatch 's/shape_size(b) > shape_size(a)/shape_size(b) >= shape_size(a)/' bigger 9 \
    'a=kinds_shape_rect{w=0, h=0, level=kinds_level_low}, b=kinds_shape_circle{r=0}' \
    'expected: kinds_shape_rect{w=0, h=0, level=kinds_level_low}, got: kinds_shape_circle{r=0}'
kinds_mismatch 's/        return b;/        return a;/' bigger 2 \
    'a=kinds_shape_circle{r=-1}, b=kinds_shape_circle{r=0}' \
    'expected: kinds_shape_circle{r=0}, got: kinds_shape_circle{r=-1}'
cp "$scratch/kinds.c" "$kinds"

sed 's/"refines=addSpec", "requires=small"/"refines=addSpec"/' "$scratch/random.c" >"$source"
check 1
grep -Fxq 'random.add [refines]: failed' "$scratch/check"
for cc in "${compilers[@]}"; do
    model_test 2 "$cc"
    grep -Eq 'random\.c:[0-9]+:[0-9]+: runtime error: signed integer overflow' "$scratch/err"
    if grep -q 'mismatch' "$scratch/err"; then
        echo "a signed overflow must stop in UBSan before the comparison" >&2
        exit 1
    fi
done
sed 's/^def negate (b : Bool) : Bool := !b$/&\ndef never (_x : Int32) : Bool := false\ndef same (x : Int32) : Int32 := x/' \
    "$scratch/random.c" >"$source"
cat >>"$source" <<'C'

LF_MODEL("refines=same", "requires=never")
int32_t vacuous(int32_t x) {
    return x + 1;
}
C
"$compiler" --lang c sync --dir "$app" >/dev/null
for cc in "${compilers[@]}"; do
    model_test 2 "$cc"
    grep -Fxq 'random.vacuous: only 0 of 200 inputs satisfied requires (seed 1)' "$scratch/err"
done
sed 's/{ return a + b; }/{ return a >= 10 \&\& b > 0 ? a : a + b; }/' \
    "$scratch/random.c" >"$source"
"$compiler" --lang c sync --dir "$app" >/dev/null
for cc in "${compilers[@]}"; do
    model_test 2 "$cc"
    grep 'random.add \[refines\]: mismatch' "$scratch/err" >"$scratch/first"
    run=$(sed 's/.*run \([0-9]*\)).*/\1/' "$scratch/first")
    model_test 2 "$cc"
    grep -Fxq "$(cat "$scratch/first")" "$scratch/err"
    model_test 2 "$cc" LEANFRAN_RUNS=200 LEANFRAN_SEED=1
    grep -Fxq "$(cat "$scratch/first")" "$scratch/err"
    ((run < 200)) || { echo "the run $run is not the number of an accepted input" >&2; exit 1; }
done
cp "$scratch/random.c" "$source"

if [[ $(uname -s) == Linux ]]; then
    cp "$app/leanfran.toml" "$scratch/leanfran.toml"
    printf '[embed.c]\nsources = ["src/*.c"]\n' >"$app/leanfran.toml"
    sed 's/^def negate (b : Bool) : Bool := !b$/&\ndef muladdSpec (a b c : Float) : Float := a * b + c/' \
        "$scratch/random.c" >"$source"
    cat >>"$source" <<'C'

LF_MODEL("refines=muladdSpec")
double muladd(double a, double b, double c) {
    return a * b + c;
}
C
    "$compiler" --lang c sync --dir "$app" >/dev/null
    model_test 2 clang CFLAGS="-O2 -mfma"
    grep -Eq '^random\.muladd \[refines\]: mismatch \(seed 1, run [0-9]+\)$' "$scratch/err"
    model_test 0 clang CFLAGS="-O2 -mfma -ffp-contract=off"
    grep -Eq '^random\.muladd: [0-9]+ inputs passed \(seed 1\)$' "$scratch/out"
    cp "$scratch/leanfran.toml" "$app/leanfran.toml"
    cp "$scratch/random.c" "$source"
fi
echo "random: model tests passed, off-by-one implementations, a signed overflow, an unsatisfiable requires and a contracted multiply-add failed"
