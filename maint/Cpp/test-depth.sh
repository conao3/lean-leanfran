#!/usr/bin/env bash
# Runs tail calls and frees values that are 100,000 levels deep on a stack of 256 KiB.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Cpp"
out=test-out/depth
mkdir -p "$out"

lake build LeanCppTest.Core.Stress LeanCppTest.Core.Emit
stress=LeanCppTest.Core.Stress
lake env lean --run LeanCppTest/Core/Emit.lean "$stress" "$out/depth.gen.cpp" \
  "self_tail=$stress.selfTail" "mutual_tail=$stress.mutualTail" \
  "closure_tail=$stress.closureTail" "continuations=$stress.continuations" \
  "free_deep=$stress.freeDeep" "free_shared=$stress.freeShared"

build() {
  local name=$1
  shift
  "$@" -std=c++20 -Wall -Wextra -Werror -fno-rtti -Iinclude "$out/depth.gen.cpp" tests/core/depth.cpp \
    src/rt_{version,core,object,string,array,float,io,extern,bignum}.cpp -o "$out/$name"
}
pids=()
if [[ $(uname -s) == Linux ]]; then
  build gcc g++ -O2 & pids+=($!)
  # Without optimization the compiler removes no tail call. Nix adds _FORTIFY_SOURCE, which needs one.
  NIX_HARDENING_ENABLE='' build gcc-debug g++ -O0 & pids+=($!)
fi
NIX_HARDENING_ENABLE='' build clang-debug clang++ -O0 & pids+=($!)
for pid in "${pids[@]}"; do wait "$pid"; done
names=(clang-debug)
if [[ $(uname -s) == Linux ]]; then names=(gcc gcc-debug clang-debug); fi
for name in "${names[@]}"; do
  "$out/$name" > "$out/$name.txt"
  echo "test-depth: $name passed $(wc -l < "$out/$name.txt") cases"
done
