#!/usr/bin/env bash
# Compares the arbitrary-precision runtime with compiled Lean under GCC and Clang.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Cpp"
out=test-out/num
mkdir -p "$out"

warnings=(-std=c++20 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion -Wsign-conversion -fno-rtti)
sources=(src/rt_bignum.cpp tests/num/runner.cpp)

oracle() {
    lean -c "$out/oracle.c" LeanCppTest/Num/Oracle.lean
    leanc -O1 -o "$out/oracle" "$out/oracle.c"
    "$out/oracle" > "$out/vectors"
}

jobs=()
oracle & jobs+=($!)
if [[ $(uname -s) == Linux ]]; then
    g++ "${warnings[@]}" -O2 -Iinclude "${sources[@]}" -o "$out/runner-gcc" & jobs+=($!)
fi
clang++ "${warnings[@]}" -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all \
    -Iinclude "${sources[@]}" -o "$out/runner-clang" & jobs+=($!)
for job in "${jobs[@]}"; do wait "$job"; done

jobs=()
if [[ $(uname -s) == Linux ]]; then
    "$out/runner-gcc" "$out/vectors" > "$out/gcc.log" 2>&1 & jobs+=($!)
fi
"$out/runner-clang" "$out/vectors" > "$out/clang.log" 2>&1 & jobs+=($!)
status=0
for job in "${jobs[@]}"; do wait "$job" || status=1; done
if [[ -f $out/gcc.log ]]; then sed 's/^/gcc -O2: /' "$out/gcc.log"; fi
sed 's/^/clang asan+ubsan: /' "$out/clang.log"
exit "$status"
