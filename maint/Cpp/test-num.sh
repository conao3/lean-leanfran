#!/usr/bin/env bash
# Compares the arbitrary-precision runtime with compiled Lean under GCC and Clang.
set -euo pipefail
# shellcheck source=maint/Cpp/lib.sh
source "$(dirname "$0")/lib.sh"
cd "$cpp_backend"
out=test-out/num
mkdir -p "$out"

warnings=(-std=c++20 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion -Wsign-conversion -fno-rtti)
sources=(src/rt_bignum.cpp tests/num/runner.cpp)

oracle() {
    lean -c "$out/oracle.c" LeanCppTest/Num/Oracle.lean
    leanc -O1 -o "$out/oracle" "$out/oracle.c"
    "$out/oracle" > "$out/vectors"
}
build() { # <name> <compiler> <flag>...
    local name=$1
    shift
    "$@" "${warnings[@]}" -Iinclude "${sources[@]}" -o "$out/runner-$name"
}
compare() { "$out/runner-$1" "$out/vectors" > "$out/$1.log" 2>&1; }

start oracle
if has g++; then start build gcc g++ -O2; fi
if has clang++; then start build clang clang++ -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all; fi
finish

if has g++; then start compare gcc; fi
if has clang++; then start compare clang; fi
status=0
finish || status=1
if has g++; then sed 's/^/gcc -O2: /' "$out/gcc.log"; fi
if has clang++; then sed 's/^/clang asan+ubsan: /' "$out/clang.log"; fi
exit "$status"
