#!/usr/bin/env bash
# Checks the public types of generated code: values against the native code of Lean, invariants, strict
# JSON, JSON Schema, IO, sanitizers, threads, and code that must not compile.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Cpp"
out=test-out/types
# macOS has no g++: the compiler of a check that names one compiler, and whether the GCC jobs run.
os=$(uname -s)
single=g++
if [[ $os != Linux ]]; then single=clang++; fi
# shellcheck source=langs/Cpp/tests/types/fixture.sh
source tests/types/fixture.sh
generate_types "$out"

pids=()
start() { "$@" & pids+=($!); }
finish() {
  local failed=0 pid
  for pid in "${pids[@]}"; do wait "$pid" || failed=1; done
  pids=()
  return "$failed"
}

if grep -n '<leanfran/rt.hpp>\|"leanfran/rt.hpp"\|using namespace\|#pragma' "$out"/generated/*.hpp; then
  echo "test-types: a public header has the runtime, a using directive or a pragma" >&2
  exit 1
fi
if "$single" -std=c++20 -Iinclude -I"$out/generated" -MM "$out/generated/types.hpp" | grep -E 'leanfran/(rt|detail/object)\.hpp'; then
  echo "test-types: a public header includes the runtime" >&2
  exit 1
fi

# Each job compiles two files at a time.
sanitizers=(-O1 -g1 -fsanitize=address,undefined -fno-sanitize-recover=all)
start build_types "$out" native tests/types/main.cpp "$single" -std=c++20 -O2
start build_types "$out" clang-asan tests/types/main.cpp clang++ -std=c++20 "${sanitizers[@]}"
finish
if [[ $os == Linux ]]; then
  start build_types "$out" gcc-asan tests/types/main.cpp g++ -std=c++20 -fno-rtti "${sanitizers[@]}"
fi
start build_types "$out" tsan tests/types/threads.cpp clang++ -std=c++20 -O1 -g1 -fsanitize=thread
finish
if [[ $os == Linux ]]; then
  start build_types "$out" gcc-23 tests/types/main.cpp g++ -std=c++23 -O0
fi
start build_types "$out" clang-23 tests/types/main.cpp clang++ -std=c++23 -fno-rtti -O0
finish

reject() {
  local compiler=$1 case=$2 status=0
  local command=("$compiler" -std=c++20 -Iinclude -I"$out/generated" "-DCASE=$case" -fsyntax-only tests/types/reject.cpp)
  "${command[@]}" > "$out/reject.$compiler.$case" 2>&1 || status=$?
  if [[ $case == 0 && $status != 0 ]] || [[ $case != 0 && $status == 0 ]] || grep -q 'unknown case' "$out/reject.$compiler.$case"; then
    cat "$out/reject.$compiler.$case" >&2
    echo "test-types: case $case of tests/types/reject.cpp: $compiler exited with status $status" >&2
    return 1
  fi
}
cases=$(grep -c '^#\(el\)\?if CASE == ' tests/types/reject.cpp)
for ((case = 0; case < cases; case++)); do
  if [[ $os == Linux ]]; then start reject g++ "$case"; fi
  start reject clang++ "$case"
  if ((case % 2)); then finish; fi
done
finish
collisions() {
  "$1" -std=c++20 -Wall -Wextra -Werror -Iinclude -I"$out/generated" -c tests/types/collisions.cpp -o "$out/collisions.$1.o"
}
if [[ $os == Linux ]]; then start collisions g++; fi
start collisions clang++
finish
block() {
  printf '%s\n' '#include "block/shapes.hpp"' \
    'static_assert(::leanfran_blocks::shapes_block::matches(""));' \
    'static_assert(!::leanfran_blocks::shapes_block::matches("def x := 1"));' |
    "$single" -std=c++20 -Wall -Wextra -Werror -Iinclude -I"$out" -fsyntax-only -x c++ -
}
# The constants of an embedded block, which only batch jobs name.
echo '[{"module": "Shapes", "output_dir": "'"$out"'/block", "path": "app::block", "block": "shapesBlock", "block_hash": "0"}]' \
  > "$out/block.json"
IFS=: read -ra search_path <<< "$(cd "$out/lean" && lake env printenv LEAN_PATH)"
../../.lake/build/bin/leanfran --lang cpp module generate --batch "$out/block.json" --search-path "${search_path[@]}" > "$out/block.txt"
block

(cd "$out/lean" && lake env lean --run Types.lean) > "$out/lean.txt"
export LEAN_BACKTRACE=0
probe_leaks
check_program() {
  local name=$1
  # The program writes a file there.
  mkdir -p "$out/$name.tmp"
  TMPDIR="$PWD/$out/$name.tmp" "$out/$name" > "$out/$name.txt"
  "$out/$name" lines > "$out/$name.lines"
  diff -a -u "$out/lean.txt" "$out/$name.lines"
  "$out/$name" schemas > "$out/$name.schemas"
  cmp "$out/expected.schemas" "$out/$name.schemas"
}
"$out/native" schemas > "$out/expected.schemas"
names=(native clang-asan clang-23)
if [[ $os == Linux ]]; then names=(native clang-asan gcc-asan gcc-23 clang-23); fi
for name in "${names[@]}"; do start check_program "$name"; done
finish
python3 tests/types/schemas.py < "$out/expected.schemas"
"$out/tsan"
printf 'test-types: %s passed; %s compile cases\n' "${names[*]}" "$cases"
