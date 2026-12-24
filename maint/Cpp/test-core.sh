#!/usr/bin/env bash
# Compares the native code of LeanCppTest.Core with the generated C++ on GCC and
# Clang, with sanitizers and with fused multiply-add instructions. Also checks the
# public types, the declarations of the runtime functions, and calls from threads.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Cpp"
out=test-out/core
mkdir -p "$out"

warnings=(-std=c++20 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion
  -Wsign-conversion -fno-rtti -Iinclude)
runtime=(src/rt_{version,core,object,string,array,float,io,extern,bignum}.cpp)
# macOS has no g++: the compiler of a check that names one compiler, and whether the GCC jobs run.
os=$(uname -s)
single=g++
if [[ $os != Linux ]]; then single=clang++; fi

emit() { lake env lean --run LeanCppTest/Core/Emit.lean "$@"; }

pids=()
start() { "$@" & pids+=($!); }
finish() {
  local failed=0 pid
  for pid in "${pids[@]}"; do wait "$pid" || failed=1; done
  pids=()
  return "$failed"
}

native() {
  local ir=.lake/build/ir/LeanCppTest/Core
  leanc -O1 "$ir"/{Values,Words,Files,Externs,Limits,Main}.c -o "$out/native"
}
# build <name> <source,...> <compiler> <option>...: the runtime and the sources, two at a time.
build() {
  local name=$1 sources=$2 dir="$out/$1.objects"
  shift 2
  mkdir -p "$dir"
  printf '%s\n' ${sources//,/ } "${runtime[@]}" | xargs -P 2 -I{} sh -c \
    'source=$1; dir=$2; shift 2; exec "$@" -c "$source" -o "$dir/$(basename "$source" .cpp).o"' \
    sh {} "$dir" "$@" "${warnings[@]}"
  "$@" "$dir"/*.o -o "$out/$name"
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
if [[ $os == Linux ]]; then
  start build gcc "$main" g++ -O2
fi
start build asan "$main" clang++ "${sanitizers[@]}"
finish
start build tsan "$out/threads.gen.cpp,tests/core/threads.cpp" clang++ -O1 -g1 -fsanitize=thread
start build types tests/core/types.cpp clang++ "${sanitizers[@]}"
finish
if [[ $os == Linux ]]; then
  start build runtime tests/core/runtime.cpp g++ -O2
  start build externs-gcc "$out/externs.gen.cpp,tests/core/link_externs.cpp" g++ -O1
else
  start build runtime tests/core/runtime.cpp clang++ -O2
fi
start build externs-clang "$out/externs.gen.cpp,tests/core/link_externs.cpp" clang++ -O1
finish
fused=()
if [[ -r /proc/cpuinfo ]] && grep -qw fma /proc/cpuinfo; then
  fused=(clang-fma)
  if [[ $os == Linux ]]; then fused=(gcc-fma clang-fma); fi
  start build clang-fma "$out/floats.gen.cpp,tests/core/run_main.cpp" clang++ -O2 -mfma
  if [[ $os == Linux ]]; then
    start build gcc-fma "$out/floats.gen.cpp,tests/core/run_main.cpp" g++ -O2 -mfma
  fi
  finish
else
  echo "test-core: this processor has no fused multiply-add; skipped -mfma"
fi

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

# The leak checker needs ptrace, which some containers refuse.
echo 'int main() { return 0; }' | clang++ -x c++ -fsanitize=address - -o "$out/leak-probe"
if ! "$out/leak-probe" 2> /dev/null; then
  echo "test-core: LeakSanitizer cannot run here; leaks are not checked"
  export ASAN_OPTIONS=detect_leaks=0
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
for mode in "${modes[@]}"; do
  if [[ $os == Linux ]]; then compare gcc "$mode"; fi
  compare asan "$mode"
done
for program in "${fused[@]}"; do compare "$program" externs; done
"$out/types"
"$out/runtime"
"$out/tsan"
compilers=(asan)
if [[ $os == Linux ]]; then compilers=(gcc asan); fi
echo "test-core: $(cat "$out"/native.*.out | wc -l) lines match in: ${compilers[*]} ${fused[*]}"
