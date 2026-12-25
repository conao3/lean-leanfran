#!/usr/bin/env bash
# Checks the form of the generated C++, and that a program has no symbol of Lean's
# runtime, mimalloc, GMP or libuv.
set -euo pipefail
# shellcheck source=maint/Cpp/lib.sh
source "$(dirname "$0")/lib.sh"
cd "$cpp_backend"
out=test-out/emit
mkdir -p "$out"

lake build LeanCppTest.Core.Main LeanCppTest.Core.Replacement LeanCppTest.Core.Emit
lake env lean --run LeanCppTest/Core/Emit.lean LeanCppTest.Core.Main "$out/main.gen.cpp" run=main
lake env lean --run LeanCppTest/Core/Emit.lean LeanCppTest.Core.Replacement "$out/replaced.gen.cpp" \
  caller=LeanCppTest.Core.Replaced.caller direct=LeanCppTest.Core.Replaced.direct

# A module that needs a function outside the runtime has no output, unless its roots do not reach the function.
lake --dir ../.. build leanfran
unsupported=$out/unsupported
rm -rf "$unsupported"
mkdir -p "$unsupported"
cp tests/core/Unsupported.lean "$unsupported/"
lake env lean -o "$unsupported/Unsupported.olean" "$unsupported/Unsupported.lean"
IFS=: read -ra search_path <<< "$(lake env printenv LEAN_PATH)"
generate_unsupported() {
  local expected=$1 name=$2 status=0
  shift 2
  ../../.lake/build/bin/leanfran --lang cpp module generate --module-name Unsupported \
    --search-path "$unsupported" "${search_path[@]}" --output-dir "$unsupported/$name" --cpp-namespace unsupported \
    --output text "$@" > "$unsupported/$name.out" 2> "$unsupported/$name.err" || status=$?
  if [[ $status != "$expected" ]]; then
    cat "$unsupported/$name.err" >&2
    echo "test-emit: $name: expected status $expected, found $status" >&2
    exit 1
  fi
}
rejected() {
  local symbol=$1
  generate_unsupported 254 "$@"
  grep -Fq "$symbol" "$unsupported/$symbol.err" || {
    cat "$unsupported/$symbol.err" >&2
    echo "test-emit: the message does not name $symbol" >&2
    exit 1
  }
  if [[ -d $unsupported/$symbol && $(find "$unsupported/$symbol" -type f) ]]; then
    echo "test-emit: files of a rejected module: $symbol" >&2
    exit 1
  fi
}
rejected lean_io_process_get_pid
rejected lean_io_as_task --roots Unsupported.background
rejected lean_io_promise_new --roots Unsupported.promise
generate_unsupported 0 supported --roots Unsupported.supported
test -f "$unsupported/supported/unsupported.hpp"
test -f "$unsupported/supported/unsupported.cpp"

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
  local compiler=$1 runtime json
  # The flags of the externs builds of test-core.sh, which have the same runtime.
  local flags=(-O1 -std=c++20 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion -Wsign-conversion
    -fno-rtti -Iinclude)
  runtime_objects "$compiler" "${flags[@]}"
  "$compiler" "${flags[@]}" "$out/main.gen.cpp" tests/core/run_main.cpp "${runtime[@]}" -o "$out/$compiler"
  "$compiler" "${flags[@]}" "$out/replaced.gen.cpp" tests/core/replaced.cpp "${runtime[@]}" -o "$out/replaced-$compiler"
  "$out/replaced-$compiler"
}
for compiler in "${compilers[@]}"; do start build "$compiler"; done
finish

for compiler in "${compilers[@]}"; do
  program=$out/$compiler
  nm "$program" | awk '{print $NF}' > "$program.symbols"
  if grep -E '^_?(lean_|mi_|__gmp|uv_)' "$program.symbols"; then
    echo "test-emit: $program has symbols of another runtime" >&2
    exit 1
  fi
  # macOS has no ldd; otool -L lists the linked libraries.
  if [[ $os == Darwin ]]; then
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
