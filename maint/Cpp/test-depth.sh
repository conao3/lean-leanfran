#!/usr/bin/env bash
# Runs tail calls and frees values that are 100,000 levels deep on a stack of 256 KiB.
set -euo pipefail
# The builds are small, so all of them run at a time.
export CPP_BUILDS=4
# shellcheck source=maint/Cpp/lib.sh
source "$(dirname "$0")/lib.sh"
cd "$cpp_backend"
out=test-out/depth
mkdir -p "$out"

lake build LeanCppTest.Core.Stress LeanCppTest.Core.Emit
stress=LeanCppTest.Core.Stress
lake env lean --run LeanCppTest/Core/Emit.lean "$stress" "$out/depth.gen.cpp" \
  "self_tail=$stress.selfTail" "mutual_tail=$stress.mutualTail" \
  "closure_tail=$stress.closureTail" "continuations=$stress.continuations" \
  "free_deep=$stress.freeDeep" "free_shared=$stress.freeShared"

build() {
  local name=$1 runtime json
  local flags=(-std=c++20 -Wall -Wextra -Werror -fno-rtti -Iinclude)
  shift
  # The flags of test-core.sh, whose further warnings change no code.
  runtime_objects "$@" -std=c++20 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion -Wsign-conversion \
    -fno-rtti -Iinclude
  "$@" "${flags[@]}" "$out/depth.gen.cpp" tests/core/depth.cpp "${runtime[@]}" -o "$out/$name"
}
if [[ $os == Linux ]]; then
  start_build build gcc g++ -O2
  # Without optimization the compiler removes no tail call. Nix adds _FORTIFY_SOURCE, which needs one.
  NIX_HARDENING_ENABLE='' start_build build gcc-debug g++ -O0
fi
NIX_HARDENING_ENABLE='' start_build build clang-debug clang++ -O0
finish
names=(clang-debug)
if [[ $os == Linux ]]; then names=(gcc gcc-debug clang-debug); fi
for name in "${names[@]}"; do
  "$out/$name" > "$out/$name.txt"
  echo "test-depth: $name passed $(wc -l < "$out/$name.txt") cases"
done
