#!/usr/bin/env bash
set -euo pipefail

backend="$(cd "$(dirname "$0")/../../langs/Cpp" && pwd)"
mkdir -p "$backend/test-out"
scratch=$(mktemp -d "$backend/test-out/model.XXXXXXXX")
trap 'rm -rf "$scratch"' EXIT

cd "$backend"
lake build LeanCppLib LeanCppTest.Verify.Model
source_file=tests/translation/model.cpp

export NIX_HARDENING_ENABLE=""
flags=(-std=c++20 -Wall -Wextra -Werror -pedantic)
sanitize=(-fno-wrapv -fsanitize=undefined -fno-sanitize-recover=all)
# macOS has no g++: the compiler of the inputs and the compilers compared with Lean.
compilers=(clang++)
single=clang++
if [[ $(uname -s) == Linux ]]; then compilers=(g++ clang++); single=g++; fi

"$single" "${flags[@]}" "$source_file" -o "$scratch/inputs"
"$scratch/inputs" --inputs >"$scratch/inputs.txt"
lake env lean --run LeanCppTest/Verify/Model.lean <"$scratch/inputs.txt" >"$scratch/lean.txt"
test "$(wc -l <"$scratch/lean.txt")" -eq "$(wc -l <"$scratch/inputs.txt")"

grep -Fxq 'i64 loop 99 1 = 0' "$scratch/lean.txt"
grep -Fxq 'i64 loop 100 0 = !fuelExhausted' "$scratch/lean.txt"
grep -v '^i64 loop 100 0 ' "$scratch/lean.txt" >"$scratch/compared.txt"

grep -v ' = !' "$scratch/compared.txt" >"$scratch/defined.txt"
sed 's/ = .*//' "$scratch/defined.txt" >"$scratch/defined-inputs.txt"
grep ' = !' "$scratch/compared.txt" >"$scratch/undefined.txt"
sed 's/ = .*//' "$scratch/undefined.txt" >"$scratch/undefined-inputs.txt"
for exc in signedOverflow divisionByZero invalidShift; do
    grep -q " = !$exc\$" "$scratch/undefined.txt"
done
for case in 'i32 shl -1 1 = -2' 'i32 shl 2147483647 1 = -2' 'i32 shl 1 31 = -2147483648' 'i64 shl -1 63 = -9223372036854775808' \
    'i32 shr -1 31 = -1' 'i32 shr -7 1 = -4' 'i32 div -7 2 = -3' 'i32 mod -7 2 = -1'; do
    grep -Fxq -- "$case" "$scratch/defined.txt"
done

# The diagnostics of GCC and Clang for each exception of the model.
exceptions() {
    sed -E \
        -e 's/ = !(signed integer overflow|negation of|division of .* by -1 cannot).*/ = !signedOverflow/' \
        -e 's/ = !division by zero.*/ = !divisionByZero/' \
        -e 's/ = !shift exponent .*/ = !invalidShift/' "$1"
}

compare() {
    local cxx=$1 opt=$2 out="$scratch/$1$2"
    mkdir "$out"
    "$cxx" "${flags[@]}" "$opt" "$source_file" -o "$out/native"
    "$out/native" <"$scratch/defined-inputs.txt" >"$out/native.txt"
    diff -u "$scratch/defined.txt" "$out/native.txt"

    "$cxx" "${flags[@]}" "$opt" "${sanitize[@]}" "$source_file" -o "$out/sanitized"
    "$out/sanitized" <"$scratch/defined-inputs.txt" >"$out/sanitized.txt"
    diff -u "$scratch/defined.txt" "$out/sanitized.txt"
    "$out/sanitized" --traps <"$scratch/undefined-inputs.txt" >"$out/traps.txt"
    exceptions "$out/traps.txt" >"$out/exceptions.txt"
    diff -u "$scratch/undefined.txt" "$out/exceptions.txt"
    echo "$cxx $opt: $(wc -l <"$scratch/defined.txt") values and $(wc -l <"$scratch/undefined.txt") traps matched LeanCppLib.Cpp"
}

pids=()
for cxx in "${compilers[@]}"; do
    for opt in -O0 -O2; do
        compare "$cxx" "$opt" &
        pids+=("$!")
    done
done
for pid in "${pids[@]}"; do wait "$pid"; done
