#!/usr/bin/env bash
# Checks the form of the generated C++, and that a program has no symbol of Lean's
# runtime, mimalloc, GMP or libuv.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Cpp"
out=test-out/emit
mkdir -p "$out"

lake build LeanCppTest.Core.Main LeanCppTest.Core.Replacement LeanCppTest.Core.Emit
lake env lean --run LeanCppTest/Core/Emit.lean LeanCppTest.Core.Main "$out/main.gen.cpp" run=main
lake env lean --run LeanCppTest/Core/Emit.lean LeanCppTest.Core.Replacement "$out/replaced.gen.cpp" \
  caller=LeanCppTest.Core.Replaced.caller direct=LeanCppTest.Core.Replaced.direct

python3 - "$out/main.gen.cpp" <<'PY'
import re
import sys

text = open(sys.argv[1]).read()
code = re.sub(r'"(?:[^"\\]|\\.)*"', '""', text)
errors = []
functions = 0
for number, line in enumerate(code.splitlines(), 1):
    def report(message):
        errors.append(f"{number}: {message}: {line[:120]}")
    if not line.startswith((" ", "#", "}", "namespace ")) and re.search(r"\w\(.*\)", line):
        functions += 1
        if not line.endswith((") noexcept;", ") noexcept {")):
            report("function without noexcept")
    if re.search(r"(?<!::)\b(std|leanfran)::", line):
        report("name without a leading ::")
    if re.search(r"\busing\b|\bdiagnostic\b|\bthrow\b|\btry\b", line):
        report("forbidden construct")
if not re.search(r"\nnamespace \{\n", code):
    errors.append("no anonymous namespace")
if not functions:
    errors.append("no functions")
if errors:
    sys.exit("\n".join(errors[:20]))
print(f"test-emit: {functions} prototypes and definitions are noexcept")
PY

build() {
  local compiler=$1
  compile() {
    "$compiler" -std=c++20 -O1 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion -Wsign-conversion \
      -fno-rtti -Iinclude "$@" \
      src/rt_{version,core,object,string,array,float,io,extern,bignum}.cpp
  }
  compile "$out/main.gen.cpp" tests/core/run_main.cpp -o "$out/$compiler"
  compile "$out/replaced.gen.cpp" tests/core/replaced.cpp -o "$out/replaced-$compiler"
  "$out/replaced-$compiler"
}
pids=()
compilers=(clang++)
if [[ $(uname -s) == Linux ]]; then compilers=(g++ clang++); fi
for compiler in "${compilers[@]}"; do build "$compiler" & pids+=($!); done
for pid in "${pids[@]}"; do wait "$pid"; done

for compiler in "${compilers[@]}"; do
  program=$out/$compiler
  nm "$program" | awk '{print $NF}' > "$program.symbols"
  if grep -E '^_?(lean_|mi_|__gmp|uv_)' "$program.symbols"; then
    echo "test-emit: $program has symbols of another runtime" >&2
    exit 1
  fi
  # macOS has no ldd; otool -L lists the linked libraries.
  if [[ $(uname -s) == Darwin ]]; then
    otool -L "$program" > "$program.libraries"
  else
    ldd "$program" > "$program.libraries"
  fi
  if grep -E 'lean|mimalloc|gmp|libuv' "$program.libraries"; then
    echo "test-emit: $program needs a library of another runtime" >&2
    exit 1
  fi
done
echo "test-emit: no symbols of another runtime in $(wc -l < "$out/${compilers[0]}.symbols") symbols"
