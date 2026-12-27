#!/usr/bin/env bash
# Checks the states of the obligations of tests/verify/states, what makes a proof stale, and the errors of the
# project. Run it after `make build`. JOBS sets the number of cases that run at a time (3 by default).
set -euo pipefail

backend=$(cd "$(dirname "$0")/../../langs/Cpp" && pwd)
leanfran=$(cd "$backend/../.." && pwd)/.lake/build/bin/leanfran
unset LEANFRAN_AUTO_SYNC
workers=${JOBS:-3}
[[ $workers =~ ^[1-9][0-9]*$ ]] || { echo "test-verify.sh: JOBS must be a positive integer, found '$workers'" >&2; exit 2; }
work=$(cd "$(mktemp -d)" && pwd -P)
# A failure outside the cases waits for those that still run in the directory.
trap 'wait; chmod -R u+w "$work"; rm -rf "$work"' EXIT

# shellcheck source=maint/Cpp/no-gcc.sh
source "$backend/../../maint/Cpp/no-gcc.sh"
no_gcc "$work/no-gcc"

log=$work/app-log

fail() {
    printf 'test-verify.sh: %s\n' "$*" >&2
    cat "$log.out" "$log.err" >&2
    exit 1
}
run() { # <exit code> <command>...
    local expected=$1 status=0
    shift
    "$leanfran" --lang cpp "$@" >"$log.out" 2>"$log.err" || status=$?
    [[ $status == "$expected" ]] || fail "$*: expected status $expected, found $status"
}
# edit <file> <sed script>
edit() {
    sed "$2" "$1" >"$1.new"
    if cmp -s "$1" "$1.new"; then fail "nothing to edit in $1: $2"; fi
    mv "$1.new" "$1"
}
rows() { # <rows> <message>
    [[ $(grep '^calc::' "$log.out" || true) == "$1" ]] || fail "$2"
}
# The names of the stale functions after the edits of a copy of the checked project.
stale() { # <names> <message>
    run 1 status
    [[ $(sed -n 's/^calc::\([a-z]*\) \[.*\]: stale$/\1/p' "$log.out" | sort -u | tr '\n' ' ') == "$1" ]] || fail "$2"
}
# Each case has a copy of the checked project and starts when fewer than <workers> cases run.
pids=()
cases=0
finish() {
    local failed=0 pid
    for pid in ${pids[@]+"${pids[@]}"}; do wait "$pid" || failed=1; done
    pids=()
    [[ $failed == 0 ]] || exit 1
}
start() { # <function> <argument>...
    while (($(jobs -rp | wc -l) >= workers)); do sleep 0.05; done
    cases=$((cases + 1))
    (
        trap - EXIT
        log=$work/case-$cases
        cp -R "$work/app" "$log.app"
        cd "$log.app"
        "$@"
    ) &
    pids+=($!)
}
edited() { # <names of the stale functions> <message> <file> <sed script>
    edit "$3" "$4"
    stale "$1" "$2"
}

cp -R "$backend/tests/verify/states" "$work/app"
cd "$work/app"
printf 'cxxflags = ["-I%s"]\n' "$backend/include" >>leanfran.toml
run 0 sync
run 1 check
states='calc::assumed [refines]: axioms
calc::caller [refines]: missing
calc::capped [refines]: proved
calc::declared [refines]: proved
calc::elsewhere [refines]: unextracted
calc::failed [refines]: failed
calc::mismatch [refines]: mismatch
calc::missing [again]: proved
calc::missing [refines]: missing
calc::mode [refines]: proved
calc::proved [refines]: proved
calc::shared [refines]: proved
calc::sorried [refines]: sorry
calc::unextracted [refines]: unextracted'
rows "$states" 'the states of check'
grep -Eq '^src/calc\.cpp:[0-9]+:[0-9]+: error: unextracted calc::unextracted: pointer dereference' "$log.err" ||
    fail 'the reason of a function without a translation'
grep -Fq 'unextracted calc::elsewhere: calls calc::declared, which another source defines' "$log.err" ||
    fail 'the reason of a call of a function of another source'
grep -Fq 'lean/Proofs/Calc.lean:' "$log.err" || fail 'the place of a rejected proof'
run 1 status
rows "$states" 'the states of status'
run 1 check --require proved
for text in "$work" mangledName 'long long' '"line": 0'; do
    if grep -Fq -- "$text" leanfran.lock; then fail "the lock has $text"; fi
done
cp leanfran.lock "$work/lock"
run 1 check
cmp leanfran.lock "$work/lock" || fail 'a second check changed the lock'

# The space and the comments of a function, and the lines before it, are not in its hash.
start edited '' 'spaces and comments' src/calc.cpp 's/^std::int32_t proved(std::int32_t x) noexcept { return x; }/\
\
\/* text *\/ std::int32_t  proved( std::int32_t x )\
    noexcept {\
    return x; \/\/ text\
}/'
# A body makes its function and the callers stale.
start edited 'caller proved ' 'a body' src/calc.cpp 's/\(int32_t proved(.*{ return \)x;/\1x + 0;/'
start edited 'declared ' 'a function that a header declares' src/calc.cpp 's/\(int32_t declared(.*{ return \)x;/\1x + 0;/'
start edited 'capped ' 'a constant' src/api.hpp 's/limit = 40/limit = 41/'
start edited 'mode ' 'an enumeration' src/api.hpp 's/on = 1/on = 2/'
start edited 'caller proved ' 'noexcept' src/calc.cpp 's/proved(std::int32_t x) noexcept/proved(std::int32_t x)/'
start edited 'caller proved ' 'the linkage' src/calc.cpp 's/^std::int32_t proved/static std::int32_t proved/'
start edited 'caller proved ' 'the written types' src/calc.cpp 's/^std::int32_t proved(std::int32_t x)/int proved(int x)/'
start edited 'caller ' 'an argument of LEANFRAN_MODEL' src/calc.cpp 's/"requires=small"/"requires=smaller"/'
# The specs of all functions are in this block, and no function uses the other one.
start edited 'assumed caller capped declared elsewhere failed mismatch missing mode proved shared sorried unextracted ' 'the block of the specs' src/other.cpp 's/x < 100/x < 101/'
start edited '' 'another block' src/calc.cpp 's/^def unrelated .*/&\
def more : Int32 := 1/'

# Errors of the sources stop the command and keep the lock.
error() { # <pattern> <message> <file> <sed script>
    edit "$3" "$4"
    run 254 check
    grep -Eq "$1" "$log.err" || fail "$2"
    cmp leanfran.lock "$work/lock" || fail "$2 changed the lock"
}
start error "^src/other\.cpp:[0-9]+:[0-9]+: error: use of undeclared identifier 'nothing'" 'an error of clang' src/other.cpp 's/return declared(x);/return nothing(x);/'
start error "error: 'leanfran/.*' file not found; add the include directory of leanfran-cpp to 'cxxflags'" 'the runtime headers' leanfran.toml '/^cxxflags/d'
missing_clang() {
    printf 'clang = "no-such-clang"\n' >>leanfran.toml
    if "$leanfran" --lang cpp check >"$log.out" 2>"$log.err"; then fail 'a missing clang passes'; fi
    grep -Fq "LEANFRAN_MODEL needs no-such-clang, which does not run; set 'clang' of [embed.cpp]" "$log.err" ||
        fail 'the message for a missing clang'
    cmp leanfran.lock "$work/lock" || fail 'a missing clang changed the lock'
}
start missing_clang

# The arguments of LEANFRAN_MODEL.
reject() { # <arguments> <message>
    awk -v arguments="$1" '{ line[NR] = $0 } END { for (i = 1; i <= NR; i++) print (line[i + 1] ~ /int32_t proved\(/ ? "LEANFRAN_MODEL(" arguments ")" : line[i]) }' \
        src/calc.cpp >src/calc.new
    mv src/calc.new src/calc.cpp
    run 1 check
    grep -Fxq 'calc::proved [model]: unextracted' "$log.out" || fail "the state with $1"
    grep -F 'unextracted calc::proved: ' "$log.err" | grep -Fq -- "$2" || fail "the message for $1"
}
start reject '' 'LEANFRAN_MODEL requires refines= or ensures='
start reject '"spec=nothing", "refines=same"' "LEANFRAN_MODEL refers to unknown Lean block 'nothing'"
start reject '"spec=calc", "refines=a b"' "invalid Lean name 'a b' in refines="
start reject '"spec=calc", "refines=same", "refines=same"' "duplicate LEANFRAN_MODEL obligation 'refines'"
start reject '"spec=calc", "other=same"' "unknown LEANFRAN_MODEL key 'other'"
start reject '"spec=calc", "ensures=same"' "expected ensures=<label>:<name>, got 'ensures=same'"

# Clang and another compiler read other branches of a conditional group, so no such function can replace its spec.
replaced() { grep -Fq '"cpp:calc::declared"' leanfran.lock; }
replaced || fail 'calc::declared replaces no spec'
selected() { # <unextracted|proved> <source|header> <constant|callee> <alias|using>
    local state=$1 file=$2 kind=$3 form=$4 first='#ifdef __clang__' middle='#else' last='#endif' a b
    if [[ $state == proved ]]; then first='' middle='' last=''; fi
    case $form in
        alias) a='namespace chosen = first;' b='namespace chosen = second;' ;;
        using) a='namespace chosen { using first::flag; using first::same; }' b='namespace chosen { using second::flag; using second::same; }' ;;
    esac
    if [[ $state == proved ]]; then b=''; fi
    {
        printf '%s\n' '#ifndef SELECTED_HPP' '#define SELECTED_HPP' '#include <cstdint>' 'namespace calc {' \
            'namespace first { constexpr bool flag = true; constexpr std::int32_t same(std::int32_t x) { return x; } }' \
            'namespace second { constexpr bool flag = false; constexpr std::int32_t same(std::int32_t) { return 0; } }'
        if [[ $file == header ]]; then printf '%s\n' "$first" "$a" "$middle" "$b" "$last"; fi
        printf '%s\n' '} // namespace calc' '#endif'
    } >src/selected.hpp
    awk -v file="$file" -v group="$first|$a|$middle|$b|$last" '
        { print }
        /^#include "api.hpp"/ { print "#include \"selected.hpp\"" }
        /^namespace calc \{/ && file == "source" { n = split(group, line, "|"); for (i = 1; i <= n; i++) print line[i] }' \
        src/calc.cpp >src/calc.new
    mv src/calc.new src/calc.cpp
    case $kind in
        constant) edit src/calc.cpp 's/\(int32_t declared(.*{ return \)x;/\1chosen::flag ? x : 0;/' ;;
        callee) edit src/calc.cpp 's/\(int32_t declared(.*{ return \)x;/\1chosen::same(x);/' ;;
    esac
    run 1 check
    grep -Fxq "calc::declared [refines]: $state" "$log.out" || fail "a conditional $form of a $kind in the $file: not $state"
    if [[ $state == proved ]]; then
        replaced || fail "the $form of a $kind in the $file replaces no spec"
    else
        grep -Eq "unextracted calc::declared: uses '(chosen|flag|same)': declaration inside #ifdef of line [0-9]+; only an include guard" "$log.err" ||
            fail "the reason of a conditional $form of a $kind in the $file"
        if replaced; then fail "a conditional $form of a $kind in the $file replaces the spec"; fi
    fi
    run 0 sync
}
for file in source header; do
    for kind in constant callee; do
        for form in alias using; do start selected unextracted "$file" "$kind" "$form"; done
    done
done
start selected proved source constant alias
start selected proved header callee using

# A block that imports the models is generated after them, and is stale after a change of a function.
late() {
    cat >src/late.cpp <<'CPP'
#include <late.hpp>

LEANFRAN_BLOCK(late, R"lean(
/- The models of the functions. -/
import LeanCppModel.calc

def viaModel (x : Int32) : Int32 := LeanCppModel.calc.proved x
theorem viaModel_same (x : Int32) : viaModel x = same x := rfl
)lean", calc);
CPP
    rm -r leanfran-cpp leanfran.manifest.json
    run 0 sync
    [[ -f leanfran-cpp/late.hpp ]] || fail 'the header of a block that imports the models'
    grep -Fq 'via_model' leanfran-cpp/late.hpp || fail 'the functions of a block that imports the models'
    run 1 status
    if grep -Eq '^(late|calc|calc_block): ' "$log.out"; then fail 'a block is stale after a clean sync'; fi
    edit src/calc.cpp 's/\(int32_t proved(.*{ return \)x;/\1x + 0;/'
    run 1 status
    grep -Fxq 'late: stale' "$log.out" || fail 'a block that imports the models of a changed function is not stale'
    if grep -Fxq 'calc: stale' "$log.out"; then fail 'a block without the models is stale after a change of a function'; fi
    edit src/calc.cpp 's/return x + 0;/return 5;/'
    run 254 sync
    grep -Eq '^src/late\.cpp:[0-9]+:[0-9]+: error: \(lean block late' "$log.err" || fail 'the place of an error in a block that imports the models'
}
start late

# With LEANFRAN_AUTO_SYNC=1, a changed function that replaces a spec is a change of the generated code.
auto_sync() {
    script() { LEANFRAN_AUTO_SYNC=1 LEANFRAN_CLI=$leanfran sh leanfran-cpp/leanfran-sync.sh >"$log.out" 2>"$log.err" || fail "leanfran-sync.sh: $1"; }
    synced() { grep -Fq 'blocks checked and generated' "$log.err"; }
    run 0 sync
    script 'without a change'
    if synced; then fail 'a sync without a change'; fi
    cp leanfran.manifest.json manifest.json
    sed 's|\("compiler": "\)[^/"]*/[^"]*|\1none/none|' manifest.json >leanfran.manifest.json
    script 'another version'
    if synced; then fail 'a sync for another version of the compiler'; fi
    cp manifest.json leanfran.manifest.json
    edit src/calc.cpp 's/\(int32_t declared(.*{ return \)x;/\1x + 0;/'
    run 1 status
    grep -Fxq 'calc: stale' "$log.out" || fail 'the block of a replaced spec is not stale'
    script 'a changed function'
    synced || fail 'no sync for a changed function that replaces its spec'
    script 'a second time'
    if synced; then fail 'a second sync for a changed function'; fi
    # A removed block.
    edit src/calc.cpp '/calc_block.hpp/d; /^LEANFRAN_BLOCK(calc_block/,/^)lean/d'
    script 'a removed block'
    synced || fail 'no sync for a removed block'
    [[ ! -e leanfran-cpp/calc_block.hpp ]] || fail 'the header of a removed block'
}
start auto_sync
finish
if no_gcc_started; then exit 1; fi
echo 'test-verify.sh: 8 states, 11 edits, 3 errors, 6 arguments, 10 conditions, a block with the models and the automatic sync passed'
