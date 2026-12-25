#!/usr/bin/env bash
# Destroys public values that are 100,000 levels deep on a stack of 256 KiB, and converts values at the
# limit of 10,000 levels.
set -euo pipefail
# The builds are small, so all of them run at a time.
export CPP_BUILDS=4
# shellcheck source=maint/Cpp/lib.sh
source "$(dirname "$0")/lib.sh"
cd "$cpp_backend"
out=test-out/depth-types
mkdir -p "$out"
# shellcheck source=langs/Cpp/tests/types/fixture.sh
source tests/types/fixture.sh
generate_types
if has clang++; then probe_leaks; fi

run() {
  local name=$1
  build_types "$out" "$name" tests/types/depth.cpp "${@:2}"
  "$out/$name" > "$out/$name.txt"
  echo "test-depth-types: $name passed $(wc -l < "$out/$name.txt") cases"
}
if has g++; then
  start_build run gcc g++ -std=c++20 -O2
  start_build run gcc-debug g++ -std=c++20 -O0
fi
if has clang++; then
  start_build run clang-debug clang++ -std=c++20 -O0
  start_build run clang-asan clang++ -std=c++20 -O1 -g1 -fsanitize=address,undefined -fno-sanitize-recover=all
fi
finish
