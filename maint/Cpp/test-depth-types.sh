#!/usr/bin/env bash
# Destroys public values that are 100,000 levels deep on a stack of 256 KiB, and converts values at the
# limit of 10,000 levels.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Cpp"
out=test-out/depth-types
# shellcheck source=langs/Cpp/tests/types/fixture.sh
source tests/types/fixture.sh
generate_types "$out"
probe_leaks

run() {
  local name=$1
  build_types "$out" "$name" tests/types/depth.cpp "${@:2}"
  "$out/$name" > "$out/$name.txt"
  echo "test-depth-types: $name passed $(wc -l < "$out/$name.txt") cases"
}
finish() {
  local pid
  for pid in "${pids[@]}"; do wait "$pid"; done
  pids=()
}
pids=()
if [[ $(uname -s) == Linux ]]; then
  run gcc g++ -std=c++20 -O2 & pids+=($!)
  run gcc-debug g++ -std=c++20 -O0 & pids+=($!)
fi
run clang-debug clang++ -std=c++20 -O0 & pids+=($!)
run clang-asan clang++ -std=c++20 -O1 -g1 -fsanitize=address,undefined -fno-sanitize-recover=all & pids+=($!)
finish
