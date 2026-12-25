#!/usr/bin/env bash
# Compares the native code of LeanCppTest.Core with the generated C++ on GCC and
# Clang, with sanitizers and with fused multiply-add instructions. Also checks the
# public types, the declarations of the runtime functions, and calls from threads.
set -euo pipefail
# shellcheck source=maint/Cpp/lib.sh
source "$(dirname "$0")/lib.sh"
cd "$cpp_backend"
out=test-out/core
mkdir -p "$out"

warnings=(-std=c++20 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
  -Wsign-conversion -fno-rtti -Iinclude)

emit() { lake env lean --run LeanCppTest/Core/Emit.lean "$@"; }

native() {
  local ir=.lake/build/ir/LeanCppTest/Core
  leanc -O1 "$ir"/{Values,Words,Files,Externs,Limits,Main}.c -o "$out/native"
}
# build <name> <source,...> <compiler> <option>...
build() {
  local name=$1 sources=$2 dir="$out/$1.objects" runtime json
  shift 2
  mkdir -p "$dir"
  runtime_objects "$@" "${warnings[@]}"
  printf '%s\n' ${sources//,/ } | xargs -P "$compile_jobs" -I{} sh -c \
    'source=$1; dir=$2; shift 2; exec "$@" -c "$source" -o "$dir/$(basename "$source" .cpp).o"' \
    sh {} "$dir" "$@" "${warnings[@]}"
  "$@" "$dir"/*.o "${runtime[@]}" -o "$out/$name"
}

lake build LeanCppTest.Core.Main LeanCppTest.Core.Stress LeanCppTest.Core.Emit
stress=LeanCppTest.Core.Stress
start emit LeanCppTest.Core.Main "$out/main.gen.cpp" run=main
start emit "$stress" "$out/threads.gen.cpp" "work=$stress.work" "current=$stress.current"
start emit LeanCppTest.Core.Main "$out/floats.gen.cpp" run=LeanCppTest.Core.Externs.program
start emit --externs "$out/externs.gen.cpp"
start native
finish

rm -rf "$out"/*.objects
sanitizers=(-O1 -g1 -fsanitize=address,undefined -fno-sanitize-recover=all)
main=$out/main.gen.cpp,tests/core/run_main.cpp
fused=()
if [[ -r /proc/cpuinfo ]] && grep -qw fma /proc/cpuinfo; then
  if has g++; then fused+=(gcc-fma); fi
  if has clang++; then fused+=(clang-fma); fi
else
  echo "test-core: this processor has no fused multiply-add; skipped -mfma"
fi
externs=$out/externs.gen.cpp,tests/core/link_externs.cpp
floats=$out/floats.gen.cpp,tests/core/run_main.cpp
# Builds with one compiled runtime are apart from each other, so that none waits for another.
if has g++; then start_build build gcc "$main" g++ -O2; fi
if has clang++; then
  start_build build asan "$main" clang++ "${sanitizers[@]}"
  start_build build tsan "$out/threads.gen.cpp,tests/core/threads.cpp" clang++ -O1 -g1 -fsanitize=thread
fi
if has g++; then start_build build externs-gcc "$externs" g++ -O1; fi
if has clang++; then
  start_build build externs-clang "$externs" clang++ -O1
  start_build build types tests/core/types.cpp clang++ "${sanitizers[@]}"
fi
start_build build runtime tests/core/runtime.cpp "$single" -O2
for name in "${fused[@]}"; do
  case $name in
    gcc-fma) start_build build "$name" "$floats" g++ -O2 -mfma ;;
    clang-fma) start_build build "$name" "$floats" clang++ -O2 -mfma ;;
  esac
done
finish

if "$single" -std=c++20 -Iinclude -ffast-math -fsyntax-only src/rt_float.cpp 2> /dev/null; then
  echo "test-core: -ffast-math must be an error" >&2
  exit 1
fi

if echo '#include <leanfran/types.hpp>' |
  "$single" -std=c++20 -Iinclude -ffast-math -fsyntax-only -x c++ - 2> "$out/fast-math.err"; then
  echo "test-core: -ffast-math must be an error in a public header" >&2
  exit 1
fi
grep -Fq 'compile without -ffast-math' "$out/fast-math.err"

if has clang++; then
  # The leak checker needs ptrace, which some containers refuse.
  echo 'int main() { return 0; }' | clang++ -x c++ -fsanitize=address - -o "$out/leak-probe"
  if ! "$out/leak-probe" 2> /dev/null; then
    echo "test-core: LeakSanitizer cannot run here; leaks are not checked"
    export ASAN_OPTIONS=detect_leaks=0
  fi
fi

export LEAN_BACKTRACE=0 LEANFRAN_TEST_VAR=from-the-environment
run() {
  local program=$1 mode=$2 status=0
  "$out/$program" "$mode" < /dev/null > "$out/$program.$mode.out" 2> "$out/$program.$mode.err" || status=$?
  echo "exit code $status" >> "$out/$program.$mode.err"
}
modes=(values words files externs limits code error missing exit force-exit panic other)
for mode in "${modes[@]}"; do run native "$mode"; done
compare() {
  local program=$1 mode=$2
  run "$program" "$mode"
  diff -u "$out/native.$mode.out" "$out/$program.$mode.out"
  diff -u "$out/native.$mode.err" "$out/$program.$mode.err"
}
programs=()
if has g++; then programs+=(gcc); fi
if has clang++; then programs+=(asan); fi
for mode in "${modes[@]}"; do
  for program in "${programs[@]}"; do compare "$program" "$mode"; done
done
for program in "${fused[@]}"; do compare "$program" externs; done
"$out/runtime"
if has clang++; then
  "$out/types"
  "$out/tsan"
fi
echo "test-core: $(cat "$out"/native.*.out | wc -l) lines match in: ${programs[*]} ${fused[*]}"
