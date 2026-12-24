#!/usr/bin/env bash
# Translates the fixtures of tests/translation and compares the models with the programs of GCC and Clang.
# `test-translate.sh --update` writes the expected diagnostics.
set -euo pipefail

backend="$(cd "$(dirname "$0")/../../langs/Cpp" && pwd)"
mkdir -p "$backend/test-out"
scratch=$(mktemp -d "$backend/test-out/translate.XXXXXXXX")
trap 'rm -rf "$scratch"' EXIT

cd "$backend"
lake build LeanCppTest.Verify.Main
translate() { lake env lean --run LeanCppTest/Verify/Main.lean "$@"; }
fixtures="$backend/tests/translation"
include='{"cxxflags": ["-Iinclude"]}'
update=${1:-}

# Runs a case in the background and records its failure. `set -e` has no effect in a case. At most two run at a time. The comparison with the native programs uses the other processors.
failures="$scratch/failures"
: >"$failures"
case_pids=()
run_case() {
    while (($(jobs -rp | wc -l) >= 2)); do sleep 0.05; done
    ("$@" >"$scratch/$1-$BASHPID.log" 2>&1 || { echo "$*" && cat "$scratch/$1-$BASHPID.log"; } >>"$failures") &
    case_pids+=("$!")
}

# The unextracted functions of a file with their positions and reasons, and the translated functions.
unsupported() {
    translate "$fixtures/unsupported" "src/$1.cpp" --config "$include" >"$scratch/$1.out" 2>"$scratch/$1.err" || { cat "$scratch/$1.err" && return 1; }
    cat "$scratch/$1.err" "$scratch/$1.out" >"$scratch/$1.txt"
    if [[ $update == --update ]]; then cp "$scratch/$1.txt" "$fixtures/unsupported/$1.txt"; fi
    diff -u "$fixtures/unsupported/$1.txt" "$scratch/$1.txt"
}
run_case unsupported syntax
run_case unsupported rules

# The project `flags` in a directory of its own, with the compile commands of $2 when there are any.
flags_project() {
    mkdir -p "$1"
    cp -r "$fixtures/flags/src" "$1/src"
    if [[ -n ${2:-} ]]; then printf '%s\n' "$2" >"$1/compile_commands.json"; fi
}
same_line=$(grep -n 'LEANFRAN_MODEL std::int32_t same(' "$fixtures/flags/src/flags.cpp" | cut -d: -f1)
rejected_line=$(grep -n 'LEANFRAN_MODEL std::int32_t rejected(' "$fixtures/flags/src/flags.cpp" | cut -d: -f1)
supported_result="src/flags.cpp:$((rejected_line + 1)):21: error: unextracted flags::rejected: unsupported conversion IntegralToFloating
translated flags::same"

# accepts <name> <compile commands> [options]: the usual result.
accepts() {
    local dir="$scratch/accepts-$1" commands=$2
    flags_project "$dir" "$commands"
    shift 2
    diff -u <(echo "$supported_result") <(translate "$dir" src/flags.cpp "$@" 2>&1)
}
# refuses <name> <compile commands> <reason> [options]: both functions with the reason.
refuses() {
    local dir="$scratch/refuses-$1" commands=$2 reason=$3
    flags_project "$dir" "$commands"
    shift 3
    diff -u <(printf 'src/flags.cpp:%s:29: error: unextracted flags::%s: %s\n' "$same_line" same "$reason" "$rejected_line" rejected "$reason") \
        <(translate "$dir" src/flags.cpp "$@" 2>&1)
}
# fails <name> <compile commands> <pattern> [options]: exit status 254 and a message.
fails() {
    local dir="$scratch/fails-$1" commands=$2 pattern=$3 status=0
    flags_project "$dir" "$commands"
    shift 3
    translate "$dir" src/flags.cpp "$@" >"$dir/out" 2>&1 || status=$?
    cat "$dir/out"
    [[ $status == 254 ]] && grep -Eq "$pattern" "$dir/out"
}
entry() { printf '{"directory": ".", "file": "src/flags.cpp", "command": "%s"}' "$1"; }

run_case accepts default ''
run_case accepts werror "[$(entry 'clang++ -std=c++20 -Wall -Wextra -Weverything -Werror -pedantic-errors -c src/flags.cpp -o flags.o')]"
run_case accepts nix "[$(entry 'ccache g++ -std=gnu++23 -O2 -fwrapv -fno-strict-overflow -MD -MF flags.d -DNAME=\\\"a\\ b\\\" -c src/flags.cpp -oflags.o')]"
run_case accepts sanitized '[{"directory": "src", "file": "../src/flags.cpp", "arguments": ["g++", "-std=c++20", "-fsanitize=undefined", "-fno-sanitize-recover=all", "flags.cpp"]}]'
run_case accepts elsewhere '[{"directory": ".", "file": "src/none.cpp", "command": "c++ -m32 src/none.cpp"}]'
run_case refuses without-std "[$(entry 'clang++ -c src/flags.cpp')]" '__cplusplus is 201703L, the translation needs C++20 (202002L); add -std=c++20'
two_commands() {
    local dir="$scratch/two-commands"
    flags_project "$dir" "[$(entry 'c++ -std=c++20 -c src/flags.cpp'), $(entry 'c++ -std=c++17 -c src/flags.cpp')]"
    translate "$dir" src/flags.cpp >"$dir/out" 2>&1 || return 1
    cat "$dir/out"
    ! grep -q '^translated' "$dir/out" &&
        grep -q "^src/flags.cpp:$same_line:29: error: unextracted flags::same: __cplusplus is 201703L" "$dir/out"
}
run_case two_commands
run_case refuses lp32 '' 'the target is not LP64: long has 4 bytes, the translation needs 8' --config '{"cxxflags": ["-m32"]}'
run_case refuses enums '' 'compiled with -fshort-enums, which changes the size of the type' --config '{"cxxflags": ["-fshort-enums"]}'
run_case refuses integer '' 'compiled with -fsanitize=integer, which stops operations that the translation computes' \
    --config '{"cxxflags": ["-fsanitize=integer", "-fsanitize-trap=integer"]}'
run_case fails missing '' '/build/commands.json: the file of the setting compile-commands does not exist' \
    --config '{"compile-commands": "build/commands.json"}'
run_case fails syntax '' "flags.cpp: clang\+\+ exited with 1" --config '{"cxxflags": ["-DLEANFRAN_SCANNING=1", "-Dstep=("]}'
run_case fails limit '' 'clang\+\+ wrote more than 2000 bytes' --limit 2000

# A clang that does not end, with a child process that holds its output.
slow_clang() {
    mkdir -p "$scratch/slow"
    printf '#!/bin/sh\nsleep 987 &\nwait\n' >"$scratch/slow/clang"
    chmod +x "$scratch/slow/clang"
    local start=$SECONDS
    fails timeout '' '/clang ran for more than 300 ms' --timeout 300 --config "{\"clang\": \"$scratch/slow/clang\"}" || return 1
    ((SECONDS - start < 30)) && ! pgrep -f 'sleep 987' >/dev/null
}
run_case slow_clang

# The hash of `flags::same` after the edits of a sed script.
hash_after() {
    local dir="$scratch/hash-$1"
    flags_project "$dir"
    sed -i -E "$2" "$dir/src/flags.cpp"
    translate "$dir" src/flags.cpp --hashes 2>/dev/null | sed -n 's/^translated flags::same //p' >"$dir/hash"
    test -s "$dir/hash"
}
keeps=('comment=s/^namespace flags \{/\n\n&\n\/\/ 位置/' 'crlf=s/$/\r/' 'space=s/value, bool ignored/value,   bool\n ignored/'
    'moved=1i // The first line.' 'long=s/#include <cstdint>/#define INT8_C(x) x\nnamespace std { using int8_t = signed char; using uint8_t = unsigned char; using int32_t = int; using int64_t = long long; }/')
changes=('body=s/= value;/= value + 1;/' 'constant=s/base = 40/base = 41/' 'enumerator=s/low, high = 7/low, high = 7, higher/' 'noexcept=s/ noexcept / /'
    'linkage=s/MODEL std::int32_t same/MODEL static std::int32_t same/' 'type=s/bool ignored/std::int8_t ignored/')
for edit in "${keeps[@]}" "${changes[@]}"; do run_case hash_after "${edit%%=*}" "${edit#*=}"; done
run_case hash_after none ''

translate "$fixtures/fixture" src/fixture.cpp --config "$include" --module "$scratch/Fixture.lean" \
    --oracle "$scratch/Oracle.lean" --driver "$scratch/driver.hpp" >"$scratch/translated.txt" 2>"$scratch/unextracted.txt"
diff -u /dev/null "$scratch/unextracted.txt"
marked=$(cat "$fixtures"/fixture/src/*.cpp "$fixtures/fixture/include/shared.hpp" | grep -c 'LEANFRAN_MODEL(')
test "$(grep -c '^translated ' "$scratch/translated.txt")" -eq "$marked"
grep -Fxq 'called shop::inner::square' "$scratch/translated.txt"

project="$scratch/project"
mkdir -p "$project/LeanCppLib" "$project/LeanCppModel"
cp lean/LeanCppLib/Cpp.lean "$project/LeanCppLib/Cpp.lean"
cp "$scratch/Fixture.lean" "$project/LeanCppModel/Fixture.lean"
cp "$scratch/Oracle.lean" "$project/Oracle.lean"
cat >"$project/lakefile.toml" <<'LAKE'
name = "translation"
defaultTargets = ["oracle"]

[[lean_lib]]
name = "LeanCppLib"
globs = ["LeanCppLib.+"]

[[lean_lib]]
name = "LeanCppModel"
globs = ["LeanCppModel.+"]

[[lean_exe]]
name = "oracle"
root = "Oracle"
LAKE

export NIX_HARDENING_ENABLE=""
flags=(-std=c++20 -Wall -Wextra -Werror -pedantic -Wno-unused-function -Wno-return-type -Wno-bool-operation
    -I "$scratch" -I "$fixtures/fixture" -I "$fixtures/fixture/include")
sanitize=(-fno-wrapv -fsanitize=undefined -fno-sanitize-recover=all)
# macOS has no g++: the compiler of the inputs and the compilers compared with the model.
compilers=(clang++)
single=clang++
if [[ $(uname -s) == Linux ]]; then compilers=(g++ clang++); single=g++; fi

(cd "$project" && lake build --wfail oracle) &
oracle=$!
"$single" "${flags[@]}" "$fixtures/driver.cpp" -o "$scratch/inputs"
"$scratch/inputs" --inputs >"$scratch/inputs.txt"
wait "$oracle"
"$project/.lake/build/bin/oracle" <"$scratch/inputs.txt" >"$scratch/lean.txt"
test "$(wc -l <"$scratch/lean.txt")" -eq "$(wc -l <"$scratch/inputs.txt")"
if grep ' = !fuelExhausted' "$scratch/lean.txt"; then
    exit 1
fi
grep -v ' = !' "$scratch/lean.txt" >"$scratch/defined.txt"
grep ' = !' "$scratch/lean.txt" >"$scratch/undefined.txt"
sed 's/ = .*//' "$scratch/defined.txt" >"$scratch/defined-inputs.txt"
sed 's/ = .*//' "$scratch/undefined.txt" >"$scratch/undefined-inputs.txt"
for exc in signedOverflow divisionByZero invalidShift missingReturn; do
    grep -q " = !$exc\$" "$scratch/undefined.txt"
done

# The diagnostics of GCC and Clang for each exception of the model.
exceptions() {
    sed -E \
        -e 's/ = !(signed integer overflow|negation of|division of .* by -1 cannot).*/ = !signedOverflow/' \
        -e 's/ = !division by zero.*/ = !divisionByZero/' \
        -e 's/ = !shift exponent .*/ = !invalidShift/' \
        -e 's/ = !execution reached the end of a value-returning function.*/ = !missingReturn/' "$1"
}

compare() {
    local cxx=$1 opt=$2 out="$scratch/$1$2"
    "$cxx" "${flags[@]}" "$opt" "$fixtures/driver.cpp" -o "$out.native"
    "$out.native" <"$scratch/defined-inputs.txt" >"$out.txt"
    diff -u "$scratch/defined.txt" "$out.txt"
    "$cxx" "${flags[@]}" "$opt" "${sanitize[@]}" "$fixtures/driver.cpp" -o "$out.sanitized"
    "$out.sanitized" <"$scratch/defined-inputs.txt" >"$out.sanitized.txt"
    diff -u "$scratch/defined.txt" "$out.sanitized.txt"
    "$out.sanitized" --traps <"$scratch/undefined-inputs.txt" >"$out.traps.txt"
    diff -u "$scratch/undefined.txt" <(exceptions "$out.traps.txt")
    echo "$cxx $opt: $(wc -l <"$scratch/defined.txt") values and $(wc -l <"$scratch/undefined.txt") traps matched the models"
}
jobs=()
for cxx in "${compilers[@]}"; do
    for opt in -O0 -O2; do
        compare "$cxx" "$opt" >"$scratch/$cxx$opt.log" 2>&1 &
        jobs+=("$!:$cxx$opt")
    done
done
failed=0
for job in "${jobs[@]}"; do
    wait "${job%%:*}" || failed=1
    head -n 60 "$scratch/${job#*:}.log"
done
test "$failed" -eq 0

for pid in "${case_pids[@]}"; do wait "$pid"; done
if [[ -s $failures ]]; then
    cat "$failures" >&2
    exit 1
fi
expected=$(cat "$scratch/hash-none/hash")
for edit in "${keeps[@]}"; do
    test "$(cat "$scratch/hash-${edit%%=*}/hash")" = "$expected" || { echo "the hash depends on: $edit" >&2 && exit 1; }
done
for edit in "${changes[@]}"; do
    test "$(cat "$scratch/hash-${edit%%=*}/hash")" != "$expected" || { echo "the hash ignores: $edit" >&2 && exit 1; }
done
echo "translate: $(cat "$fixtures"/unsupported/*.txt | grep -c ': error: unextracted ') unsupported constructs reported with their positions, ${#case_pids[@]} cases of flags, limits and hashes"
