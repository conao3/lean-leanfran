#!/usr/bin/env bash
# Check the obligations of the projects of tests/verify: test-verify.sh [<project>]
# Without an argument, all projects run at the same time, JOBS of them (4 by default). `make check-verify` runs each
# project as a command of its own queue. The steps of a project edit its files and run in order.
set -euo pipefail

backend="$(cd "$(dirname "$0")/../../langs/C" && pwd)"
compiler="$backend/../../.lake/build/bin/leanfran"
projects=(states records trust header files dead)

if [[ $# -eq 0 ]]; then
    commands=()
    for project in "${projects[@]}"; do commands+=("$(printf '%q %q' "$0" "$project")"); done
    "$(dirname "$0")/../run-parallel.sh" --jobs "${JOBS:-4}" "${commands[@]}"
    exit
fi
project=$1
if [[ $# -ne 1 || " ${projects[*]} " != *" $project "* ]]; then
    echo "usage: maint/C/test-verify.sh [$(IFS='|'; echo "${projects[*]}")]" >&2
    exit 2
fi

mkdir -p "$backend/test-out"
scratch=$(mktemp -d "$backend/test-out/verify-$project.XXXXXXXX")
trap 'rm -rf "$scratch"' EXIT
app="$scratch/$project"

run() {
    local expected=$1 status=0
    shift
    (cd "$app" && "$compiler" --lang c "$@" --dir "$app") >"$scratch/out" 2>"$scratch/err" || status=$?
    cat "$scratch/out"
    if [[ $status -ne $expected ]]; then
        cat "$scratch/err" >&2
        echo "expected exit $expected, got $status: $*" >&2
        exit 1
    fi
}

run_unmet_status() {
    run 1 status
    if grep -Eq ': (stale|removed)$|: missing ' "$scratch/out"; then
        echo "expected status to fail on unmet obligations without out-of-date rows" >&2
        exit 1
    fi
    grep -Eq ': (failed|unextracted)$' "$scratch/out"
    test ! -s "$scratch/err"
}

expect_state() {
    grep -Fxq "states.$1 [$2]: $3" "$scratch/out" || {
        echo "expected states.$1 [$2]: $3" >&2
        exit 1
    }
}

expect_model() {
    grep -Fxq "$1: $2" "$scratch/out" || {
        echo "expected $1: $2" >&2
        exit 1
    }
}

check_states() {
    cp -R "$backend/tests/verify/states" "$app"
    source="$app/src/states.c"

    run 1 check --require proved
    for row in 'proved refines proved' 'proved changes proved' 'clamp refines proved' \
        'sorry_case refines sorry' 'axioms_case refines axioms' 'missing_case refines missing' \
        'mismatch_case refines mismatch' 'failed_case refines failed' 'unsupported refines unextracted'; do
        read -r fn label state <<<"$row"
        expect_state "$fn" "$label" "$state"
    done
    test "$(grep -c '^states\.' "$scratch/out")" -eq 9
    grep -Fxq "src/states.c:39:57: error: unextracted states.unsupported: global variable 'counter'" "$scratch/err"
    grep -Eq '^lean/Proofs/Failed\.lean:7:[0-9]+: error: Type mismatch' "$scratch/err"
    grep -Eq '^lean/Proofs/States\.lean:[0-9]+:0: error: LeanCModel\.states\.mismatch_case\.proof\.refines : ' "$scratch/err"
    grep -F '"status": "proved"' "$app/leanfran.lock"

    run 1 check
    expect_state sorry_case refines sorry

    run_unmet_status
    expect_state proved refines proved
    expect_state sorry_case refines sorry

    cp "$source" "$scratch/states.c"
    perl -pe 's/^uint32_t proved\(uint32_t n\) \{ return n \+ 1; \}/uint32_t proved(uint32_t n) {\n    return n + 2;\n}/' \
        "$scratch/states.c" >"$source"
    run 1 status
    expect_state proved refines stale
    expect_state proved changes stale
    expect_state clamp refines proved
    expect_state sorry_case refines sorry
    run 1 check
    expect_state proved refines failed
    expect_state clamp refines proved
    grep -Eq '^lean/Proofs/States\.lean:[0-9]+:[0-9]+: error: ' "$scratch/err"
    cp "$scratch/states.c" "$source"

    run 1 check
    sed 's/^uint32_t proved(uint32_t n) { return n + 1; }/uint32_t proved(uint32_t n)   {  return n + 1;  }/' \
        "$scratch/states.c" >"$source"
    run_unmet_status
    expect_state proved refines proved
    cp "$scratch/states.c" "$source"

    cp "$app/lean/Proofs/States.lean" "$scratch/States.lean"
    printf '\n-- edited\n' >>"$app/lean/Proofs/States.lean"
    run 1 status
    expect_state clamp refines stale
    cp "$scratch/States.lean" "$app/lean/Proofs/States.lean"

    sed 's/"refines=clampSpec", "requires=ordered"/"refines=clampSpec", "requires=nothing"/' \
        "$scratch/states.c" >"$source"
    run 1 check
    expect_state clamp refines unextracted
    grep -Fq 'src/states.c:15:9: error: unextracted states.clamp: Lean rejects the translation: ' \
        "$scratch/err"
    expect_state missing_case refines missing
    sed 's/"refines=clampSpec", "requires=ordered"/"refines=clampSpec", "spec=missing"/' \
        "$scratch/states.c" >"$source"
    run 1 check
    grep -Fq "src/states.c:15:9: error: unextracted clamp: LF_MODEL refers to unknown Lean block 'missing'" \
        "$scratch/err"

    perl -0pe 's/LF_MODEL\("refines=incSpec"\)\nuint32_t (sorry|axioms|missing|mismatch|failed)_case\(uint32_t n\) \{ return n \+ 1; \}\n\n//g; s/LF_MODEL\("refines=incSpec"\)\nuint32_t unsupported[^\n]*\n//' \
        "$scratch/states.c" >"$source"
    perl -0pe 's/theorem sorry_case.*?(?=end LeanCModel)//s' "$scratch/States.lean" >"$app/lean/Proofs/States.lean"
    rm "$app/lean/Proofs/Failed.lean"
    run 0 check --require proved
    test "$(grep -c ': proved$' "$scratch/out")" -eq 3
    test "$(grep -c '^states\.' "$scratch/out")" -eq 3
    run 0 status

    rm "$source"
    printf '/* leanfran:lean states\ndef unused : Nat := 0\n*/\n' >"$source"
    run 1 status
    run 0 check
    test "$(grep -c '^states\.' "$scratch/out")" -eq 0
    run 0 status
    echo "verify: states: obligation states, unknown names and stale results checked"
}

check_dead() {
    mkdir -p "$app/src" "$app/lean/Proofs"
    printf '[embed.c]\nsources = ["src/*.c"]\n' >"$app/leanfran.toml"
    cat >"$app/src/dead.c" <<'C'
/* leanfran:lean dead
def incSpec (n : UInt32) : UInt32 := n + 1
*/
#include "leanfran.h"

static int counter;

LF_MODEL("refines=incSpec")
uint32_t unsupported(uint32_t n) { return n + (uint32_t)counter; }
C
    cat >"$app/lean/Proofs/Dead.lean" <<'LEAN'
import LeanCModel.dead

namespace LeanCModel.dead

theorem unsupported.proof.refines : unsupported.obligation.refines := by
  intro n
  rfl

end LeanCModel.dead
LEAN
    printf 'import Proofs.Dead\n' >"$app/lean/Proofs/Uses.lean"
    expect_dead() {
        run 1 check
        grep -Fxq "$1: unextracted" "$scratch/out"
        test "$(grep -c '\]: ' "$scratch/out")" -eq 1
        if grep -E 'no such file or directory|bad import' "$scratch/out" "$scratch/err"; then
            echo "expected no module errors for a block without translated functions" >&2
            exit 1
        fi
        run_unmet_status
        grep -Fxq "$1: unextracted" "$scratch/out"
        test "$(grep -c '\]: ' "$scratch/out")" -eq 1
        if grep -E 'no such file or directory|bad import' "$scratch/out" "$scratch/err"; then
            echo "expected no module errors in status" >&2
            exit 1
        fi
    }
    expect_dead 'dead.unsupported [refines]'
    sed 's/"refines=incSpec")/"refines=incSpec", "bogus=1")/' "$app/src/dead.c" >"$scratch/dead.c"
    cp "$scratch/dead.c" "$app/src/dead.c"
    expect_dead 'unsupported [model]'
    echo "verify: dead: blocks without translated functions checked"
}

check_header() {
    mkdir -p "$app/src" "$app/include"
    printf '[embed.c]\nsources = ["src/*.c", "include/*.h"]\n' >"$app/leanfran.toml"
    cat >"$app/include/header.h" <<'C'
/* leanfran:lean header
def incSpec (n : UInt32) : UInt32 := n + 1
def addSpec (a b : Int32) : Int32 := a + b
def addOk (a b r : Int32) : Bool := r == a + b
def small (a b : Int32) : Bool := a < 100 && b < 100 && a > -100 && b > -100
*/
#include "leanfran.h"

LF_MODEL("refines=incSpec")
uint32_t inc(uint32_t n);

LF_MODEL("refines=incSpec")
uint32_t lost(uint32_t n);
C
    cat >"$app/src/impl.c" <<'C'
#include "../include/header.h"

uint32_t inc(uint32_t n) { return n + 1; }

LF_MODEL("refines=addSpec", "ensures=sum:addOk", "requires=small", "spec=header")
int32_t add(int32_t a, int32_t b) { return a + b; }
C
    run 1 check --require proved
    for row in 'inc refines missing' 'lost refines unextracted' 'add refines missing' 'add sum missing'; do
        read -r fn label state <<<"$row"
        grep -Fxq "header.$fn [$label]: $state" "$scratch/out"
    done
    grep -Fxq 'include/header.h:13:10: error: unextracted header.lost: LF_MODEL function has no definition in the configured sources' \
        "$scratch/err"
    model="$app/.leanfran/c/workspace/LeanCModel/header/File_src_simpl_dc/Fn_add.lean"
    grep -Fq '= true → «add» «a» «b» = _root_.Except.ok (_root_.«addSpec» «a» «b»)' "$model"
    grep -Fq '= true → ∃ r, «add» «a» «b» = _root_.Except.ok r ∧ _root_.«addOk» «a» «b» r = true' "$model"
    echo "verify: header: models on header prototypes checked"
}

check_records() {
    cp -R "$backend/tests/verify/records" "$app"
    run 0 check --require proved
    expect_model 'shop.line_total [refines]' proved
    expect_model 'shop.point_sum [refines]' proved
    expect_model 'div.safe_div [refines]' proved
    expect_model 'shop.size_weight [refines]' proved
    expect_model 'shop.parcel_size [refines]' proved
    for model in level_of first_or first_level level_at level_at_or first_at first_pos byte_one sign_one \
        low_level level_one tone_low; do
        expect_model "grade.$model [refines]" proved
    done
    for model in keep_point point_one keep_parcel parcel_one; do
        expect_model "shop.$model [refines]" proved
    done
    grep -Fq '∀ («xs» : Array Int32) («d» : Int32), «xs».size < 2 ^ 64 → «first_or» «xs» «d» = _root_.Except.ok' \
        "$app/.leanfran/c/workspace/LeanCModel/grade/File_src_sgrade_dc/Fn_first_or.lean"
    run 0 status

    ubsan=(-std=c11 -fno-wrapv -fsanitize=undefined -fno-sanitize-recover=all)
    cc "${ubsan[@]}" -I"$app/src" -I"$app/leanfran" -c "$app/src/shop.c" -o "$scratch/shop.o"
    contract_flags=$(PKG_CONFIG_PATH="$app/leanfran" pkg-config --cflags --libs leanfran)
    eval 'cc "${ubsan[@]}" -Wall -Wextra -Werror -I"$app/src" "$app/contract.c" "$scratch/shop.o" -o "$scratch/contract" '"$contract_flags"
    expected='large order: Invalid order.qty_le
small order: valid
line_total = 3600
level 7: Invalid grade_level tag'
    test "$("$scratch/contract")" = "$expected"

    db="$app/compile_commands.json"
    cp "$db" "$scratch/compile_commands.json"
    cat >"$db" <<'JSON'
[
  {"directory": ".", "file": "src/shop.c", "arguments": ["cc", "-c", "src/shop.c"]},
  {"directory": ".", "file": "src/shop.c", "arguments": ["cc", "-DSHOP_FIRST", "-c", "src/shop.c"]}
]
JSON
    run 1 status
    expect_model 'shop.point_sum [refines]' stale
    expect_model 'div.safe_div [refines]' proved
    run 1 check
    expect_model 'shop.point_sum [refines]' failed
    expect_model 'div.safe_div [refines]' proved
    cp "$scratch/compile_commands.json" "$db"
    run 0 check --require proved

    only_stale() {
        local prefix=$1
        run 1 status
        if ! grep -Eq "^$prefix\..*: stale$" "$scratch/out" ||
            grep -E "^$prefix\.[a-z_]+ \[" "$scratch/out" | grep -v ': stale$' ||
            grep -E '\[refines\]: stale$' "$scratch/out" | grep -Ev "^$prefix\."; then
            echo "expected exactly the functions of $prefix to be stale" >&2
            exit 1
        fi
    }
    cp "$app/src/models.h" "$scratch/models.h"
    sed 's/le=1000"/le=999"/' "$scratch/models.h" >"$app/src/models.h"
    only_stale shop
    sed 's/^def sumSpec.*/& -- edited/' "$scratch/models.h" >"$app/src/models.h"
    only_stale shop
    cp "$scratch/models.h" "$app/src/models.h"
    cp "$app/src/grade.c" "$scratch/grade.c"
    sed 's/^def levelOf.*/& -- edited/' "$scratch/grade.c" >"$app/src/grade.c"
    only_stale grade
    cp "$scratch/grade.c" "$app/src/grade.c"
    run 0 status

    cp "$app/src/shop.c" "$scratch/shop.c"
    cp "$app/leanfran.lock" "$scratch/records.lock"
    cp "$app/leanfran/shop.h" "$scratch/shop.h"
    printf 'int broken(void) { return }\n' >>"$app/src/shop.c"
    run 1 status
    for model in 'shop.line_total' 'shop.point_sum' 'shop.size_weight' 'shop.parcel_size' 'div.safe_div' \
        'grade.level_of' 'grade.first_or' 'grade.first_level' 'grade.level_at' 'grade.level_at_or' 'grade.first_at' \
        'grade.first_pos' 'grade.byte_one' 'grade.sign_one' 'grade.low_level' 'grade.level_one' 'grade.tone_low' \
        'shop.keep_point' 'shop.point_one' 'shop.keep_parcel' 'shop.parcel_one'; do
        expect_model "$model [refines]" stale
    done
    grep -Fxq "leanfran: src/shop.c: clang exited with 1" "$scratch/err"
    grep -Eq '^src/shop\.c:[0-9]+:[0-9]+: error: expected expression' "$scratch/err"
    run 254 check
    grep -Fxq "leanfran: src/shop.c: clang exited with 1" "$scratch/err"
    cmp "$scratch/records.lock" "$app/leanfran.lock"
    cmp "$scratch/shop.h" "$app/leanfran/shop.h"
    cp "$scratch/shop.c" "$app/src/shop.c"
    run 0 status
    echo "verify: records: records, enums, arrays, compile commands and stale results checked"
}

check_files() {
    cp -R "$backend/tests/verify/files" "$app"
    run 0 check --require proved
    for model in fa fb File_src_sa_dc.twin File_src_sb_dc.twin; do
        expect_model "dup.$model [refines]" proved
    done
    test "$(grep -c '^dup\.' "$scratch/out")" -eq 4
    workspace="$app/.leanfran/c/workspace/LeanCModel/dup"
    grep -Fq '(«x» + (1 : UInt32))' "$workspace/File_src_sa_dc/Fn_helper.lean"
    grep -Fq '(«x» + (2 : UInt32))' "$workspace/File_src_sb_dc/Fn_helper.lean"
    grep -Fxq 'namespace LeanCModel.«dup».File_src_sb_dc' "$workspace/File_src_sb_dc/Fn_twin.lean"
    grep -Fxq 'open LeanCModel.«dup».File_src_sb_dc' "$workspace/File_src_sb_dc/Fn_fb.lean"
    run 0 status
    for model in fa fb File_src_sa_dc.twin File_src_sb_dc.twin; do
        expect_model "dup.$model [refines]" proved
    done
    perl -pi -e 's/^def bSpec \(x : UInt32\) : UInt32 := x \+ 2$/def bSpec (x : UInt32) : UInt32 := x + 1/' "$app/src/a.c"
    run 1 status
    expect_model 'dup.fb [refines]' stale
    run 1 check --require proved
    expect_model 'dup.fb [refines]' failed
    grep -Fq "lean/Proofs/Dup.lean:11:2: error: Tactic \`rfl\` failed" "$scratch/err"
    echo "verify: files: same-named functions in two files checked"
}

check_trust() {
    cp -R "$backend/tests/verify/trust" "$app"
    run 1 check
    expect_model 'ch.inc [refines]' failed
    grep -Fq "lean/Proofs/Ch.lean:13:0: error: the kernel rejected LeanCModel.ch.inc.proof.refines or a declaration it uses: while replaying declaration 'LeanCModel.ch.unchecked'" \
        "$scratch/err"
    expect_model 'inst.bump [refines]' unextracted
    grep -Fq 'lean/Proofs/Inst.lean:5:0: error: the translated definition uses the instance instHAddUInt32_leanfranBlocks from LeanfranBlocks.inst on standard types' \
        "$scratch/err"
    for model in fp.muladd fp.widen lim.below; do
        expect_model "$model [refines]" proved
    done
    run_unmet_status

    cp "$app/src/lim.c" "$scratch/lim.c"
    sed 's/LIMIT = 10/LIMIT = 11/' "$scratch/lim.c" >"$app/src/lim.c"
    run 1 status
    expect_model 'lim.below [refines]' stale
    expect_model 'fp.muladd [refines]' proved
    run 1 check
    expect_model 'lim.below [refines]' failed
    cp "$scratch/lim.c" "$app/src/lim.c"
    run 1 check
    run_unmet_status

    flags_case() {
        local flags=$1
        printf '[{"directory": ".", "file": "src/fp.c", "arguments": ["cc", %s"-c", "src/fp.c"]}]\n' "$flags" \
            >"$app/compile_commands.json"
        run 1 status
    }
    flags_case '"-ffast-math", '
    expect_model 'fp.muladd [refines]' stale
    expect_model 'fp.widen [refines]' proved
    run 1 check
    expect_model 'fp.muladd [refines]' unextracted
    grep -Fq 'src/fp.c:8:8: error: unextracted fp.muladd: compiled with -ffast-math, which changes double results' "$scratch/err"
    flags_case '"-ffp-contract=fast", '
    run 1 check
    grep -Fq 'src/fp.c:8:8: error: unextracted fp.muladd: compiled with -ffp-contract=fast, which can contract double operations' \
        "$scratch/err"
    if [[ $(uname -s) == Linux ]]; then
        flags_case '"-mfma", '
    else
        flags_case ''
    fi
    run 1 check
    grep -Fq 'src/fp.c:8:8: error: unextracted fp.muladd: the target has FMA instructions and the flags do not contain -ffp-contract=off' \
        "$scratch/err"
    if [[ $(uname -s) == Linux ]]; then
        flags_case '"-m32", "-ffreestanding", "-ffp-contract=off", '
        expect_model 'fp.widen [refines]' stale
        run 1 check
        grep -Fq 'src/fp.c:11:15: error: unextracted fp.widen: the target is not LP64: long has 4 bytes, the translation needs 8' \
            "$scratch/err"
        expect_model 'fp.widen [refines]' unextracted
    fi
    rm "$app/compile_commands.json"
    run 1 check
    expect_model 'fp.muladd [refines]' proved
    expect_model 'fp.widen [refines]' proved
    echo "verify: trust: kernel replay, instances, target and floating-point flags checked"
}

# Not in a condition, where `set -e` does not stop at a failed step.
"check_$project"
