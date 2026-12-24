#!/usr/bin/env bash
# Verifies that a tagged checkout of the repository installs and builds the C++20 package the way
# the consumers do: `FetchContent` with `SOURCE_SUBDIR`, `cmake --install` with `find_package`,
# and pkg-config. Without an argument it clones the current state and writes the next patch
# version into it, so `make check` runs it offline. maint/Cpp/test-publish.sh [vX.Y.Z]
set -euo pipefail

if [[ $# -gt 1 || ( $# == 1 && ! $1 =~ ^v[0-9]+\.[0-9]+\.[0-9]+$ ) ]]; then
    echo 'usage: maint/Cpp/test-publish.sh [vX.Y.Z]' >&2
    exit 2
fi

root=$(cd "$(dirname "$0")/../.." && pwd)
temp=$(mktemp -d)
trap 'rm -rf -- "$temp"' EXIT
CXX=${CXX:-c++}

if [[ $# == 1 ]]; then
    tag=$1
    remote=https://github.com/conao3/lean-leanfran.git
    flake="github:conao3/lean-leanfran/$tag"
else
    source="$temp/source"
    branch=$(git -C "$root" symbolic-ref --quiet --short HEAD || true)
    git clone --quiet --no-local --depth 1 ${branch:+--branch "$branch"} "$root" "$source"
    git -C "$root" diff --binary HEAD -- | git -C "$source" apply --allow-empty
    # The files of the worktree that the clone cannot have because they are not committed yet.
    git -C "$root" ls-files -z --others --exclude-standard |
        while IFS= read -r -d '' file; do
            mkdir -p "$source/$(dirname "$file")"
            cp "$root/$file" "$source/$file"
            git -C "$source" add "$file"
        done
    version=$("$source/maint/next-version.sh" patch)
    "$source/maint/set-version.sh" "$version" Cpp
    git -C "$source" -c user.name='Cpp publish check' -c user.email='cpp-publish@example.invalid' \
        -c commit.gpgsign=false -c core.hooksPath=/dev/null commit --quiet -am "Test Cpp release v$version"
    tag="v$version"
    git -C "$source" tag --no-sign "$tag"
    remote="file://$source"
fi

checkout="$temp/checkout"
version=${tag#v}
git -c advice.detachedHead=false clone --quiet --depth 1 --branch "$tag" "$remote" "$checkout"

check_version() {
    local actual
    actual=$(sed -En "$2" "$1")
    if [[ $actual != "$version" ]]; then
        printf 'test-publish.sh: %s: expected version %s, found %s\n' \
            "$1" "$version" "${actual:-<missing>}" >&2
        return 1
    fi
}

check_version "$checkout/langs/Cpp/CMakeLists.txt" 's/^project\(leanfran_cpp VERSION ([^ ]*) LANGUAGES CXX\)$/\1/p'
check_version "$checkout/langs/Cpp/include/leanfran/version.hpp" 's/^#define LEANFRAN_CPP_VERSION "([^"]*)"$/\1/p'
for doc in langs/Cpp/README.md docs/cpp-guide.md; do
    check_version "$checkout/$doc" 's/^[[:space:]]*GIT_TAG v([0-9.]+)$/\1/p'
done

# check_consumers <leanfran> <mode>: the project of Test 1 with FetchContent, and the installed
# package of Test 2 with find_package and pkg-config.
check_consumers() {
    local leanfran=$1 mode=$2 work="$temp/$2"
    export LEANFRAN_CLI=$leanfran
    unset LEANFRAN_AUTO_SYNC MAKEFLAGS MAKELEVEL

    # Test 1: a project with a generated header, an embedded block and a model, that fetches the
    # package of the tag with SOURCE_SUBDIR.
    mkdir -p "$work/fetch"
    cat >"$work/fetch/leanfran.toml" <<TOML
[[generate]]
lang = "cpp"
lake-dir = "."
output-dir = "generated"
path = "sample"
modules = ["Pricing"]

[embed.cpp]
sources = ["src/**/*.cpp"]
namespace = "demo::lean"
# The headers of the package in the tag and of the generated modules.
cxxflags = ["-I$checkout/langs/Cpp/include", "-I$work/fetch/generated"]
TOML
    cp "$checkout/langs/Cpp/samples/pricing/Pricing.lean" "$work/fetch/"
    cp "$checkout/langs/Cpp/samples/pricing/lakefile.toml" "$work/fetch/"
    cp "$checkout/lean-toolchain" "$work/fetch/"
    mkdir -p "$work/fetch/src"
    cat >"$work/fetch/src/a.hpp" <<'CPP'
#ifndef CONSUMER_A_HPP
#define CONSUMER_A_HPP

#include <cstdint>

namespace demo {

std::int32_t clamp(std::int32_t x, std::int32_t lo, std::int32_t hi) noexcept;

} // namespace demo

#endif
CPP
    cat >"$work/fetch/src/a.cpp" <<'CPP'
#include "a.hpp"

#include <facts.hpp>
#include <pricing.hpp>
#include <leanfran/types.hpp>

#include <cstdint>

LEANFRAN_BLOCK(facts, R"lean(
@[noinline] def clamp (x lo hi : Int32) : Int32 :=
  if x < lo then lo else if x > hi then hi else x
)lean");

namespace demo {

LEANFRAN_MODEL("refines=clamp")
std::int32_t clamp(std::int32_t x, std::int32_t lo, std::int32_t hi) noexcept {
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}

} // namespace demo
CPP
    cat >"$work/fetch/src/main.cpp" <<'CPP'
#include "a.hpp"

#include <facts.hpp>
#include <pricing.hpp>
#include <leanfran/types.hpp>

#include <cstdint>
#include <cstdio>

int main() {
    using sample::pricing::LineItem;
    const auto item = LineItem::from_json(R"({"cents":125,"quantity":3})");
    const auto total = sample::pricing::total(
        {item, LineItem(leanfran::Nat(100U), leanfran::Nat(2U))});
    if (!(total == leanfran::Nat(575U))) {
        return 1;
    }
    const auto clamped = demo::lean::facts::clamp(120, 0, 100);
    std::printf("%s cents, clamp(120, 0, 100) = %d\n", total.to_string().c_str(),
                static_cast<int>(clamped));
    return clamped == 100 ? 0 : 1;
}
CPP
    (cd "$work/fetch" && "$leanfran" generate)
    # The proof of the model, like the samples commit next to the blocks.
    mkdir -p "$work/fetch/lean/Proofs"
    cat >"$work/fetch/lean/Proofs/Clamp.lean" <<'LEAN'
import LeanCppModels

namespace LeanCppModel.demo

theorem clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi
  simp only [clamp, _root_.clamp]
  split
  · rfl
  · split <;> rfl

end LeanCppModel.demo
LEAN
    (cd "$work/fetch" && "$leanfran" --lang cpp sync)
    (cd "$work/fetch" && "$leanfran" --lang cpp check --require proved) >"$work/fetch.check"
    grep -Fqx 'demo::clamp [refines]: proved' "$work/fetch.check" ||
        { cat "$work/fetch.check" >&2; echo 'test-publish.sh: the model of the consumer is not proved' >&2; return 1; }
    test -f "$work/fetch/generated/pricing.hpp"
    test -f "$work/fetch/leanfran-cpp/facts.hpp"
    cat >"$work/fetch/CMakeLists.txt" <<CMAKE
cmake_minimum_required(VERSION 3.20)
project(consumer LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(FetchContent)
FetchContent_Declare(leanfran_cpp
  GIT_REPOSITORY "$remote"
  GIT_TAG "$tag"
  SOURCE_SUBDIR langs/Cpp)
FetchContent_MakeAvailable(leanfran_cpp)
include("leanfran-cpp/leanfran.cmake")
file(GLOB consumer_sources CONFIGURE_DEPENDS src/*.cpp)
add_executable(app \${consumer_sources} generated/pricing.cpp)
target_link_libraries(app PRIVATE leanfran::blocks)
target_include_directories(app PRIVATE generated)
target_compile_options(app PRIVATE -Wall -Wextra -Wpedantic -Werror)
CMAKE
    cmake -S "$work/fetch" -B "$work/fetch-build" -G Ninja >"$work/fetch.log" 2>&1
    cmake --build "$work/fetch-build" >>"$work/fetch.log" 2>&1
    "$work/fetch-build/app"

    # Test 2: `cmake --install` and the two consumers of the installed package.
    cmake -S "$checkout/langs/Cpp" -B "$work/build" -G Ninja -DCMAKE_INSTALL_PREFIX="$work/prefix" \
        >"$work/install.log" 2>&1
    cmake --build "$work/build" >>"$work/install.log" 2>&1
    cmake --install "$work/build" >>"$work/install.log" 2>&1
    test -f "$work/prefix/share/doc/leanfran_cpp/LICENSE" ||
        { echo 'test-publish.sh: LICENSE is not installed into the doc directory' >&2; return 1; }
    # Some distributions install the libraries into lib64.
    libdir=$(dirname "$(dirname "$(find "$work/prefix" -name leanfran-cpp.pc -print -quit)")")
    test -n "$libdir" || { echo 'test-publish.sh: leanfran-cpp.pc is not installed' >&2; return 1; }
    if grep -rF -e "$temp/checkout" -e "$work/build" \
        "$libdir/cmake" "$libdir/pkgconfig"; then
        echo 'test-publish.sh: the installed package has the path of the build' >&2
        return 1
    fi
    actual=$(PKG_CONFIG_PATH="$libdir/pkgconfig" pkg-config --modversion leanfran-cpp)
    if [[ $actual != "$version" ]]; then
        echo "test-publish.sh: pkg-config: expected version $version, found $actual" >&2
        return 1
    fi

    mkdir -p "$work/installed"
    cat >"$work/installed/main.cpp" <<'CPP'
#include <leanfran/types.hpp>

#include <cstdio>

int main() {
    const leanfran::Nat a(570U), b(5U);
    if (!(a + b == leanfran::Nat(575U))) {
        return 1;
    }
    std::printf("%s\n", (a + b).to_string().c_str());
    return 0;
}
CPP
    cat >"$work/installed/CMakeLists.txt" <<CMAKE
cmake_minimum_required(VERSION 3.20)
project(consumer LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(leanfran_cpp CONFIG REQUIRED)
add_executable(app main.cpp)
target_link_libraries(app PRIVATE leanfran::cpp)
CMAKE
    cmake -S "$work/installed" -B "$work/find-build" -G Ninja \
        -DCMAKE_PREFIX_PATH="$work/prefix" >"$work/find.log" 2>&1
    cmake --build "$work/find-build" >>"$work/find.log" 2>&1
    "$work/find-build/app"

    flags=$(PKG_CONFIG_PATH="$libdir/pkgconfig" pkg-config --cflags --libs leanfran-cpp)
    eval "\"$CXX\" -std=c++20 \"$work/installed/main.cpp\" -o \"$work/installed/app-pc\" $flags"
    "$work/installed/app-pc"

    # check_pkg_config <name> <directory of leanfran-cpp.pc> <include directory> <library directory>
    check_pkg_config() {
        local name=$1 pc=$2 include library
        test -f "$pc/leanfran-cpp.pc" || { echo "test-publish.sh: $name: no $pc/leanfran-cpp.pc" >&2; return 1; }
        include=$(PKG_CONFIG_PATH="$pc" pkg-config --variable=includedir leanfran-cpp)
        library=$(PKG_CONFIG_PATH="$pc" pkg-config --variable=libdir leanfran-cpp)
        if [[ $(realpath "$include") != $(realpath "$3") || $(realpath "$library") != $(realpath "$4") ]]; then
            echo "test-publish.sh: $name: pkg-config has $include and $library" >&2
            return 1
        fi
        flags=$(PKG_CONFIG_PATH="$pc" pkg-config --cflags --libs leanfran-cpp)
        eval "\"$CXX\" -std=c++20 \"$work/installed/main.cpp\" -o \"$work/installed/app-$name\" $flags"
        "$work/installed/app-$name"
    }

    # Test 3: `cmake --install --prefix` with another prefix than that of the configuration.
    cmake --install "$work/build" --prefix "$work/moved" >>"$work/install.log" 2>&1
    moved=$work/moved${libdir#"$work/prefix"}
    if grep -F "$work/prefix" "$moved/pkgconfig/leanfran-cpp.pc"; then
        echo 'test-publish.sh: leanfran-cpp.pc has the prefix of the configuration' >&2
        return 1
    fi
    check_pkg_config moved "$moved/pkgconfig" "$work/moved/include" "$moved"

    # Test 4: absolute directories for the libraries and the headers.
    cmake -S "$checkout/langs/Cpp" -B "$work/absolute-build" -G Ninja -DCMAKE_INSTALL_PREFIX="$work/unused" \
        -DCMAKE_INSTALL_LIBDIR="$work/absolute/lib" -DCMAKE_INSTALL_INCLUDEDIR="$work/absolute/include" \
        >"$work/absolute.log" 2>&1
    cmake --build "$work/absolute-build" >>"$work/absolute.log" 2>&1
    cmake --install "$work/absolute-build" >>"$work/absolute.log" 2>&1
    check_pkg_config absolute "$work/absolute/lib/pkgconfig" "$work/absolute/include" "$work/absolute/lib"
    printf 'Cpp consumers passed for %s via %s\n' "$tag" "$mode"
}

if [[ $# == 1 ]]; then
    nix profile install --profile "$temp/profile" "$flake#leanfran"
    check_consumers "$temp/profile/bin/leanfran" nix

    (cd "$checkout" && lake build leanfran)
    check_consumers "$checkout/.lake/build/bin/leanfran" lake
else
    check_consumers "$root/.lake/build/bin/leanfran" local
fi
