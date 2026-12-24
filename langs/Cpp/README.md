# C++

[leanfran](https://github.com/conao3/lean-leanfran/blob/master/README.md) for C++20: embed Lean 4 blocks in C++ sources, generate header and source files backed by a pure C++20 static runtime (`leanfran::cpp`), and verify C++ functions against Lean specifications.

## Install

Install the prebuilt `leanfran` compiler (Linux and macOS):

```sh
curl -fsSL https://github.com/conao3/lean-leanfran/releases/latest/download/install.sh | sh
```

Or install with Nix (`nix profile install 'github:conao3/lean-leanfran/v<version>#leanfran'`), or build from a release tag clone with `lake build leanfran`. Generation requires Lean 4.35.0 (`lean` and `lake`) on `PATH`, a C++20 compiler (GCC 14+ or Clang 17+ / Apple Clang) with C++ exceptions enabled on a 64-bit LP64 IEEE 754 platform, and `sha256sum` (`shasum` on macOS). Projects using `LEANFRAN_MODEL` also require `clang++` on `PATH`.

Fetch the `leanfran::cpp` runtime with CMake `FetchContent`:

```cmake
include(FetchContent)
FetchContent_Declare(
  leanfran_cpp
  GIT_REPOSITORY https://github.com/conao3/lean-leanfran.git
  GIT_TAG v0.28.1
  SOURCE_SUBDIR langs/Cpp
)
FetchContent_MakeAvailable(leanfran_cpp)
```

## First Lean block

Declare a function in `src/clamp.hpp` and add a Lean block and a verified C++ function in `src/clamp.cpp`:

```cpp
// src/clamp.hpp
#ifndef PRICING_CLAMP_HPP
#define PRICING_CLAMP_HPP

#include <cstdint>

namespace pricing {

std::int32_t clamp(std::int32_t x, std::int32_t lo, std::int32_t hi) noexcept;

} // namespace pricing

#endif
```

```cpp
// src/clamp.cpp
#include "clamp.hpp"

#include <facts.hpp>

LEANFRAN_BLOCK(facts, R"lean(
@[noinline] def clamp (x lo hi : Int32) : Int32 :=
  if x < lo then lo else if x > hi then hi else x

def percent (x : Int32) : Int32 := clamp x 0 100
)lean");

namespace pricing {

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

} // namespace pricing
```

Configure the project file `leanfran.toml` (pass the include directory of `leanfran-cpp` in `cxxflags` when `clang++` does not find `<leanfran/embed.hpp>` through `compile_commands.json`):

```toml
[embed.cpp]
sources = ["src/**/*.cpp", "src/**/*.hpp"]
cxxflags = ["-I<path-to-leanfran-cpp-include>"]
```

Generate the C++ files in `leanfran-cpp/`, prove the obligation in `lean/Proofs/Clamp.lean`, and check proofs:

```lean
-- lean/Proofs/Clamp.lean
import LeanCppModels

namespace LeanCppModel.pricing

theorem clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi
  simp only [clamp, _root_.clamp]
  split
  · rfl
  · split <;> rfl

end LeanCppModel.pricing
```

```console
$ leanfran --lang cpp sync
$ leanfran --lang cpp check --require proved
```

Include `leanfran-cpp/leanfran.cmake` in `CMakeLists.txt` and link `leanfran::blocks` (which links `leanfran::cpp`), or include `leanfran-cpp/leanfran.mk` in a Makefile. Commit the generated code in `leanfran-cpp/`, `leanfran.manifest.json`, `leanfran.lock`, and `.leanfran/.gitignore` (keep `.leanfran/cpp/workspace` out of git). Run `leanfran --lang cpp status` in CI without Lean.

## Next steps

- [Full C++ guide](https://github.com/conao3/lean-leanfran/blob/master/docs/cpp-guide.md): Lean blocks, public types, JSON and JSON Schema, build integration, verification, commands, configuration, and limits.
- [Samples](https://github.com/conao3/lean-leanfran/tree/master/langs/Cpp/samples), including [verified-clamp](https://github.com/conao3/lean-leanfran/tree/master/langs/Cpp/samples/verified-clamp) and [pricing](https://github.com/conao3/lean-leanfran/tree/master/langs/Cpp/samples/pricing).
- [Development](https://github.com/conao3/lean-leanfran/blob/master/CONTRIBUTING.md) and [implementation notes](https://github.com/conao3/lean-leanfran/blob/master/docs/cpp-development.md).
