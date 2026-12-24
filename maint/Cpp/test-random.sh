#!/usr/bin/env bash
# Runs the random tests of tests/verify/random: the passing functions in child processes and in one process with
# AddressSanitizer and LeakSanitizer, and the reports of the failing functions. Run it after `make build`.
set -euo pipefail

backend=$(cd "$(dirname "$0")/../../langs/Cpp" && pwd)
leanfran=$(cd "$backend/../.." && pwd)/.lake/build/bin/leanfran
unset LEANFRAN_AUTO_SYNC LEANFRAN_RUNS LEANFRAN_SEED LEANFRAN_MODEL_ISOLATE MAKEFLAGS MAKELEVEL
# The compilers of Nix define the overflow of signed integers by default, and the sanitizers do not report it then.
export NIX_HARDENING_ENABLE=""
work=$(cd "$(mktemp -d)" && pwd -P)
trap 'chmod -R u+w "$work"; rm -rf "$work"' EXIT
compilers=(clang++)
if [[ $(uname -s) == Linux ]]; then compilers+=(g++); fi
expected=$backend/tests/verify/random/failing/expected.txt

fail() { # <message> <log>...
    printf 'test-random.sh: %s\n' "$1" >&2
    shift
    cat "$@" >&2
    exit 1
}
pids=()
start() { "$@" & pids+=($!); }
finish() {
    local failed=0 pid
    for pid in "${pids[@]}"; do wait "$pid" || failed=1; done
    pids=()
    [[ $failed == 0 ]] || exit 1
}

runtime() { # <name> <compiler> <flag>...
    local out=$work/runtime-$1 compiler=$2
    shift 2
    mkdir "$out"
    (cd "$out" && printf '%s\0' "$backend"/src/*.cpp |
        xargs -0 -n 1 -P 2 "$compiler" -std=c++20 -O1 -I "$backend/include" "$@" -c)
    ar rcs "$out/libleanfran_cpp.a" "$out"/*.o
}
sync() { # <project>
    cp -R "$backend/tests/verify/random/$1" "$work/$1"
    cd "$work/$1"
    printf 'cxxflags = ["-I%s"]\n' "$backend/include" >>leanfran.toml
    "$leanfran" --lang cpp sync >"$work/sync-$1.log" 2>&1 || fail "sync of $1" "$work/sync-$1.log"
}
# Builds and runs the tests of a project with `make leanfran-model-test`. The logs are $work/<name>.{out,err}.
tests() { # <exit code> <name> <project> <compiler> <runtime> <flags>
    local status=0
    make -s -C "$work/$3" -f leanfran-cpp/leanfran.mk CXX="$4" CXXFLAGS="-Wno-exceptions $6" \
        LDLIBS="$work/runtime-$5/libleanfran_cpp.a" LEANFRAN_CPP_MODEL_TEST="$work/$2" leanfran-model-test \
        >"$work/$2.out" 2>"$work/$2.err" || status=$?
    # Make exits with 2 when a command fails.
    [[ $((status != 0)) == "$1" ]] || fail "$2: unexpected status $status" "$work/$2.out" "$work/$2.err"
}
again() { # <exit code> <name> <log>: runs a program again
    local status=0
    "$work/$2" >"$work/$3.out" 2>"$work/$3.err" || status=$?
    [[ $status == "$1" ]] || fail "$3: expected status $1, found $status" "$work/$3.out" "$work/$3.err"
}
# The report without what depends on the compiler and the C++ library.
report() {
    cat "$work/$1.out" "$work/$1.err" | grep -E '^(bad::|  [a-z]+: )' |
        sed -E 's/failed: .*bad\.cpp:[0-9]+:[0-9]+: (runtime error: )/failed: \1/; s/(SIGABRT): .*/\1/' >"$work/$1.report"
}

passing() { # <compiler>
    tests 0 "passing-$1" passing "$1" "$1" ''
    [[ ! -s $work/passing-$1.err ]] || fail "$1: output to stderr" "$work/passing-$1.err"
    [[ $(grep -c ': 200 inputs passed (seed 1)$' "$work/passing-$1.out") == 19 ]] ||
        fail "$1: the functions that pass" "$work/passing-$1.out"
    [[ $(grep -v ': 200 inputs passed (seed 1)$' "$work/passing-$1.out") == "$skipped" ]] ||
        fail "$1: the functions without a test" "$work/passing-$1.out"
    LEANFRAN_RUNS=1000 LEANFRAN_SEED=9 again 0 "passing-$1" "passing-$1-seed"
    [[ $(grep -c ': 1000 inputs passed (seed 9)$' "$work/passing-$1-seed.out") == 19 ]] ||
        fail "$1: LEANFRAN_RUNS and LEANFRAN_SEED" "$work/passing-$1-seed.out"
    LEANFRAN_RUNS=0 again 2 "passing-$1" "passing-$1-runs"
    grep -Fxq 'leanfran: LEANFRAN_RUNS must be a decimal number between 1 and 2147483647 (got "0")' \
        "$work/passing-$1-runs.err" || fail "$1: LEANFRAN_RUNS=0" "$work/passing-$1-runs.err"
}
skipped='(anonymous namespace)::hidden: skipped: put the function in a named namespace
internal: skipped: put the function in a named namespace'

# One process that exits normally, so that LeakSanitizer looks for leaks.
in_process() {
    export LEANFRAN_MODEL_ISOLATE=0
    if [[ $(uname -s) == Linux ]]; then export ASAN_OPTIONS=detect_leaks=1; fi
    tests 0 asan passing clang++ asan -fsanitize=address
    [[ ! -s $work/asan.err ]] || fail 'a report of a sanitizer' "$work/asan.err"
    [[ $(grep -c ': 200 inputs passed (seed 1)$' "$work/asan.out") == 19 ]] || fail 'the tests in one process' "$work/asan.out"
}
# The same check of a function that leaks finds the leak.
leaks() {
    [[ $(uname -s) == Linux ]] || return 0
    export LEANFRAN_MODEL_ISOLATE=0 ASAN_OPTIONS=detect_leaks=1
    cp -R "$work/passing" "$work/leaking"
    sed 's/^std::int8_t s8(std::int8_t x) noexcept {/& static int *volatile kept; kept = new int(x); kept = nullptr;/' \
        "$work/passing/src/api.cpp" >"$work/leaking/src/api.cpp"
    tests 1 leak leaking clang++ asan -fsanitize=address
    grep -Fq 'ERROR: LeakSanitizer: detected memory leaks' "$work/leak.err" || fail 'a leak without a report' "$work/leak.err"
}

failing() { # <compiler>
    tests 1 "failing-$1" failing "$1" "$1" ''
    report "failing-$1"
    if [[ ${update:-} == 1 && $1 == clang++ ]]; then cp "$work/failing-$1.report" "$expected"; fi
    diff -u "$expected" "$work/failing-$1.report" >&2 || fail "$1: the reports of the failing functions" "$work/failing-$1.err"
}

if [[ ${1:-} == --update ]]; then update=1; fi
for compiler in "${compilers[@]}"; do start runtime "$compiler" "$compiler"; done
start sync passing
start sync failing
finish
start runtime asan clang++ -fsanitize=address,undefined -fno-sanitize-recover=all
for compiler in "${compilers[@]}"; do start passing "$compiler"; done
finish
for compiler in "${compilers[@]}"; do start failing "$compiler"; done
start in_process
start leaks
finish
echo "test-random.sh: ${compilers[*]}: 19 functions in child processes and in one process without leaks, and the reports of 15 functions passed"
