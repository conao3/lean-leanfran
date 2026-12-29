#!/usr/bin/env bash
# Builds and runs copies of the samples, and compares the generated files of verified-clamp with the committed ones.
# Run it after `make build`.
set -euo pipefail

backend=$(cd "$(dirname "$0")/../../langs/Cpp" && pwd)
root=$(cd "$backend/../.." && pwd)
leanfran=$root/.lake/build/bin/leanfran
export LEANFRAN_CLI=$leanfran
unset LEANFRAN_AUTO_SYNC LEANFRAN_RUNS LEANFRAN_SEED LEANFRAN_MODEL_ISOLATE MAKEFLAGS MAKELEVEL
work=$(cd "$(mktemp -d)" && pwd -P)
trap 'chmod -R u+w "$work"; rm -rf "$work"' EXIT
CXX=${CXX:-c++}

fail() {
    printf 'test-samples.sh: %s\n' "$*" >&2
    exit 1
}

cp -R "$backend/samples/pricing" "$backend/samples/verified-clamp" "$work"
rm -rf "$work/pricing/generated" "$work"/*/.lake "$work"/*/.leanfran
# The files name the headers of leanfran-cpp with a path from the samples.
mkdir -p "$work/langs/Cpp/samples"
mv "$work/pricing" "$work/verified-clamp" "$work/langs/Cpp/samples"
cp -R "$backend/include" "$work/langs/Cpp/include"
samples=$work/langs/Cpp/samples
(cd "$work" && for file in "$backend"/src/*.cpp; do printf '%s\0' "$file"; done |
    xargs -0 -n 1 -P 4 "$CXX" -std=c++20 -O1 -I "$backend/include" -c)
ar rcs "$work/libleanfran_cpp.a" "$work"/*.o

cd "$samples/pricing"
"$leanfran" generate
grep -Fxq '/// An order line with a positive quantity.' generated/*.hpp
grep -Fxq '/// Sum the line totals in cents.' generated/*.hpp
grep -Fxq '/// An empty order costs zero.' generated/*.hpp
"$CXX" -std=c++20 -Wall -Wextra -Werror -I "$backend/include" main.cpp generated/*.cpp "$work/libleanfran_cpp.a" -o pricing
[[ $(./pricing) == '575 cents' ]] || fail 'the result of pricing'

cd "$samples/verified-clamp"
"$leanfran" --lang cpp status --require proved
"$leanfran" --lang cpp check --require proved >"$work/check.out"
grep -Fx 'pricing::clamp [refines]: proved' "$work/check.out"
"$leanfran" --lang cpp sync
diff -r -x .leanfran "$backend/samples/verified-clamp" . || fail 'the committed files of verified-clamp are not fresh'
make --no-print-directory -s CXX="$CXX" LEANFRAN_CPP_LIB="$work/libleanfran_cpp.a" leanfran-model-test >"$work/model.out"
grep -Fx 'pricing::clamp: 200 inputs passed (seed 1)' "$work/model.out"
expected='clamp(-5, 0, 100) = 0, percent 0
clamp(0, 0, 100) = 0, percent 0
clamp(7, 0, 100) = 7, percent 7
clamp(100, 0, 100) = 100, percent 100
clamp(120, 0, 100) = 100, percent 100'
[[ $(make --no-print-directory -s CXX="$CXX" LEANFRAN_CPP_LIB="$work/libleanfran_cpp.a" run) == "$expected" ]] ||
    fail 'the output of verified-clamp'

# The same test with the sources that leanfran.cmake names.
cat >"$work/CMakeLists.txt" <<CMAKE
cmake_minimum_required(VERSION 3.20)
project(sample LANGUAGES CXX)
enable_testing()
add_subdirectory("$backend" runtime)
include("$samples/verified-clamp/leanfran-cpp/leanfran.cmake")
add_executable(model-test \${LEANFRAN_CPP_MODEL_TEST_SOURCES})
target_link_libraries(model-test PRIVATE leanfran::blocks leanfran::testing)
target_compile_options(model-test PRIVATE -fsanitize=undefined -fno-sanitize-recover=all)
target_link_options(model-test PRIVATE -fsanitize=undefined)
add_test(NAME model COMMAND model-test)
CMAKE
{ cmake -S "$work" -B "$work/build" -G Ninja -DCMAKE_CXX_COMPILER="$CXX" -DCMAKE_BUILD_TYPE=Debug &&
    cmake --build "$work/build" -j 4 --target model-test && ctest --test-dir "$work/build" -R '^model$' --output-on-failure; } \
    >"$work/cmake.log" 2>&1 || { cat "$work/cmake.log" >&2; fail 'the random test with CMake'; }
grep -Fq '100% tests passed' "$work/cmake.log" || fail 'no random test with CMake'

grep -Fq '&::pricing::clamp);' leanfran-cpp/facts.cpp || fail 'verified-clamp does not call the proved function'

# The generated code selects the proved function by its type: a changed signature does not compile, and an overload does.
cp src/clamp.hpp "$work/clamp.hpp"
replacement() { # <sed script>: compiles the call of the function with a changed header
    sed "$1" "$work/clamp.hpp" >src/clamp.hpp
    if cmp -s src/clamp.hpp "$work/clamp.hpp"; then fail "nothing to edit in clamp.hpp: $1"; fi
    "$CXX" -std=c++20 -I "$backend/include" -fsyntax-only leanfran-cpp/facts.cpp 2>"$work/replacement.err"
}
for script in 's/clamp(std::int32_t x/clamp(std::int64_t x/' 's/^std::int32_t clamp/std::int64_t clamp/' 's/ noexcept;/;/'; do
    if replacement "$script"; then fail "a changed signature compiles without sync: $script"; fi
    grep -q 'leanfran-cpp/facts.cpp:.*error: .*static_cast' "$work/replacement.err" ||
        { cat "$work/replacement.err" >&2; fail "no error at the cast: $script"; }
done
replacement 's/^std::int32_t clamp.*/&\
std::int64_t clamp(std::int64_t x, std::int64_t lo, std::int64_t hi) noexcept;/' ||
    { cat "$work/replacement.err" >&2; fail 'an overload of the proved function'; }
echo 'test-samples.sh: pricing and verified-clamp passed'
