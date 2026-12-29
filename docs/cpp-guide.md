# C++ guide

[leanfran](../README.md) | [C++ quick start](../langs/Cpp/README.md) | [Generate from the project file](generate-guide.md)

`leanfran --lang cpp` builds Lean blocks in C++20 sources, generates standalone C++20 headers and sources backed by a pure C++20 runtime (`libleanfran_cpp.a`), and verifies C++ functions against Lean 4.37.1 specifications.

## Install

Install the prebuilt `leanfran` compiler (Linux and macOS):

```sh
curl -fsSL https://github.com/conao3/lean-leanfran/releases/latest/download/install.sh | sh
```

Or install with Nix (`nix profile install 'github:conao3/lean-leanfran/v<version>#leanfran'`), or build from a release tag clone with `lake build leanfran` and add `.lake/build/bin` to `PATH`.

Requirements:

- Lean 4.37.1 (`lean` and `lake`) on `PATH` for `sync`, `check`, and `generate`.
- A C++20 compiler with floating-point `std::to_chars` (GCC 14+ or Clang 17+): GCC 14.4, GCC 16.2, Clang 21.1.8, and Apple Clang on macOS 15 are tested. macOS builds need a deployment target of 13.3 or later for floating-point `std::to_chars`.
- `-std=c++20` and C++ exceptions enabled. Compiling with `-fno-exceptions` stops with `#error`; use [`leanfran --lang c`](c-guide.md) for `-fno-exceptions` builds. `-fno-rtti` is supported.
- A 64-bit LP64 platform with 8-bit bytes and IEEE 754 `float` and `double` (`sizeof(void *) == 8`, `sizeof(std::size_t) == 8`, `sizeof(std::ptrdiff_t) == 8`).
- `clang++` on `PATH` (or configured via `clang` in `[embed.cpp]`) for projects that use `LEANFRAN_MODEL`.

### Runtime installation

The runtime library `leanfran::cpp` (and the optional header-only test harness target `leanfran::testing`) lives in `langs/Cpp/`. Add it to a CMake project with `FetchContent`:

```cmake
include(FetchContent)
FetchContent_Declare(
  leanfran_cpp
  GIT_REPOSITORY https://github.com/conao3/lean-leanfran.git
  GIT_TAG v0.32.0
  SOURCE_SUBDIR langs/Cpp
)
FetchContent_MakeAvailable(leanfran_cpp)
```

Or vendor the repository and use `add_subdirectory(path/to/lean-leanfran/langs/Cpp)`.

To install `libleanfran_cpp.a`, its headers, CMake config files, and pkg-config file into a prefix:

```sh
cmake -S langs/Cpp -B build-leanfran-cpp -DCMAKE_BUILD_TYPE=Release
cmake --build build-leanfran-cpp
cmake --install build-leanfran-cpp --prefix /usr/local
```

Then consume it with CMake or pkg-config:

```cmake
find_package(leanfran_cpp CONFIG REQUIRED)
target_link_libraries(my_app PRIVATE leanfran::cpp)
```

```sh
c++ -std=c++20 main.cpp $(pkg-config --cflags --libs leanfran-cpp) -o my_app
```

## Quick start

### Generate from a Lake package (`samples/pricing`)

[`langs/Cpp/samples/pricing/`](../langs/Cpp/samples/pricing/) compiles a standalone Lake package with `leanfran generate`.

```lean
-- Pricing.lean
namespace Pricing

structure LineItem where
  cents : Nat
  quantity : Nat
  positive : 0 < quantity

def total (items : List LineItem) : Nat :=
  items.foldl (fun sum item => sum + item.cents * item.quantity) 0

end Pricing
```

```toml
# leanfran.toml
[[generate]]
lang = "cpp"
lake-dir = "."
output-dir = "generated"
path = "sample"
modules = ["Pricing"]
```

```cpp
// main.cpp
#include "generated/pricing.hpp"

#include <cstdio>

int main() {
    using sample::pricing::LineItem;
    const auto item = LineItem::from_json(R"({"cents":125,"quantity":3})");
    const auto total = sample::pricing::total(
        {item, LineItem(leanfran::Nat(100U), leanfran::Nat(2U))});
    std::printf("%s cents\n", total.to_string().c_str());
    return total == leanfran::Nat(575U) ? 0 : 1;
}
```

```sh
leanfran generate
c++ -std=c++20 main.cpp generated/pricing.cpp $(pkg-config --cflags --libs leanfran-cpp) -o pricing-demo
./pricing-demo
```

The program prints `575 cents`.

### Embed a Lean block and verify a C++ function (`samples/verified-clamp`)

[`langs/Cpp/samples/verified-clamp/`](../langs/Cpp/samples/verified-clamp/) embeds a Lean block, proves a C++ function against its specification, and runs random tests.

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

```cpp
// src/main.cpp
#include "clamp.hpp"

#include <cstdint>
#include <cstdio>
#include <facts.hpp>

int main() {
    for (const std::int32_t x : {-5, 0, 7, 100, 120}) {
        // The generated function calls pricing::clamp, which has a proof.
        std::printf("clamp(%d, 0, 100) = %d, percent %d\n", x,
                    pricing::clamp(x, 0, 100), lean::facts::percent(x));
    }
}
```

```sh
leanfran --lang cpp sync
leanfran --lang cpp check --require proved
make leanfran-model-test
make run
```

## Lean blocks

`leanfran --lang cpp sync` scans C++ sources for `LEANFRAN_BLOCK` invocations without running a C++ compiler, builds the blocks in the Lake workspace `.leanfran/cpp/workspace`, and writes `<name>.hpp` and `<name>.cpp` for each block into `output-dir` (default `leanfran-cpp/`). `sync` also writes `.leanfran/.gitignore` so the workspace stays untracked.

```cpp
#include <facts.hpp>

LEANFRAN_BLOCK(facts, R"lean(
def doubleValue (n : UInt64) : UInt64 := n + n

theorem doubleValue_eq (n : UInt64) : doubleValue n = n + n := rfl
)lean");
```

The macro syntax from `<leanfran/embed.hpp>` is:

```cpp
LEANFRAN_BLOCK(name, R"lean(...)lean");
LEANFRAN_BLOCK(name, R"lean(...)lean", dep1, dep2);
```

- `name` is an unquoted valid C++ identifier (not a reserved keyword). Block names must be unique case-insensitively across the project.
- The source argument must be a single raw string literal (for example `R"lean(...)lean"`) with no encoding prefix (`u8`, `L`, `u`, `U`), no user-defined literal suffix, no string concatenation, no NUL bytes, and at most 65,535 UTF-8 bytes.
- Optional trailing arguments list other block names that this block imports. Dependencies must be acyclic. `sync` prepends `import LeanCppEmbed.<dep>` to the block in the workspace.
- `LEANFRAN_BLOCK` can appear at file, namespace, or class scope. The source file includes `<name>.hpp` (which itself includes `<leanfran/embed.hpp>`).

### Compile-time freshness check

Each generated `<name>.hpp` defines `leanfran_blocks::<name>::matches(std::string_view)`. During normal C++ compilation, `LEANFRAN_BLOCK` expands to:

```cpp
static_assert(::leanfran_blocks::name::matches(source),
              "leanfran: the Lean block " #name
              " is out of date; run 'leanfran --lang cpp sync'");
```

If you edit a Lean block without running `leanfran --lang cpp sync`, compilation stops immediately with that `static_assert` message. During scanning (`clang++ -DLEANFRAN_SCANNING=1`), `LEANFRAN_BLOCK` expands to `static_assert(true, "")`.

### Build integration and `LEANFRAN_AUTO_SYNC=1`

`sync` writes three build-integration files into `output-dir`:

- `leanfran-cpp/leanfran.mk`: include in a GNU Makefile (`include leanfran-cpp/leanfran.mk`). Defines `LEANFRAN_CPP_DIR`, `LEANFRAN_CPP_CPPFLAGS` (`-I$(LEANFRAN_CPP_DIR)`), `LEANFRAN_CPP_SOURCES`, `LEANFRAN_CPP_HEADERS`, and (when `LEANFRAN_MODEL` is present) the `leanfran-model-test` target. Preserves `.DEFAULT_GOAL`.
- `leanfran-cpp/leanfran.cmake`: include in `CMakeLists.txt` (`include(leanfran-cpp/leanfran.cmake)`). Defines `LEANFRAN_CPP_DIR`, `LEANFRAN_CPP_SOURCES`, `LEANFRAN_CPP_HEADERS`, `LEANFRAN_CPP_MODEL_TEST_SOURCES` (when models exist), and the `leanfran::blocks` static library target (which sets C++20, adds `LEANFRAN_CPP_DIR` to include directories, and links `leanfran::cpp`).
- `leanfran-cpp/leanfran-sync.sh`: invoked by both `leanfran.mk` and `leanfran.cmake` only when `LEANFRAN_AUTO_SYNC=1` is set in the environment. When enabled, it runs `leanfran --lang cpp status --output json` and runs `leanfran --lang cpp sync` automatically if a block changed or a generated file is missing.

## Types

### Public type mapping

| Lean type | C++20 public type | Notes |
| --- | --- | --- |
| `Bool` | `bool` | |
| `UInt8`, `UInt16`, `UInt32`, `UInt64` | `std::uint8_t`, `std::uint16_t`, `std::uint32_t`, `std::uint64_t` | |
| `Int8`, `Int16`, `Int32`, `Int64` | `std::int8_t`, `std::int16_t`, `std::int32_t`, `std::int64_t` | |
| `USize`, `ISize` | `std::size_t`, `std::ptrdiff_t` | 64-bit on LP64 |
| `Nat`, `Fin n` | `leanfran::Nat` | Arbitrary-precision natural number; `Fin n` checks `< n` at the boundary |
| `Int` | `leanfran::Int` | Arbitrary-precision signed integer; `/` and `%` use Euclidean division (`tdiv`/`tmod` truncate toward zero) |
| `Float`, `Float32` | `double`, `float` | IEEE 754 binary64 and binary32 |
| `Char` | `leanfran::Char` | Wraps a validated Unicode scalar value (`char32_t`) via `.value()` |
| `String` | `std::string` | Function parameters accept `std::string_view`; validated as UTF-8 |
| `ByteArray` | `leanfran::Bytes` | Owns `std::vector<std::uint8_t>`, exposes `.view()` (`std::span<const std::uint8_t>`) |
| `List α`, `Array α` | `std::vector<T>` | |
| `Option α` | `std::optional<T>` | Nested `Option (Option α)` maps to `std::optional<std::optional<T>>` |
| `Prod α β` | `std::pair<A, B>` | |
| `Except ε α` | `leanfran::Except<E, A>` | `.is_ok()`, `.value()`, `.error()`, `Except::ok(...)`, `Except::error(...)` |
| `Unit` | `leanfran::Unit` | Empty comparable struct |
| `structure` (no proof fields) | `struct` | Aggregate with public fields and `operator==` |
| `structure` (with proof fields) or named `Subtype` | `class` | Validating constructor, deleted default constructor, `const` accessors |
| `inductive` (nullary constructors only) | `enum class` | Underlying type `std::uint8_t`, `std::uint16_t`, or `std::uint32_t` |
| `inductive` (with payloads) | `class` | Wraps `std::variant` with nested constructor structs, static factories, `visit()`, `is<Alt>()`, `get_if<Alt>()`, `valueless_by_exception()` |

Recursive fields inside cyclic structures or inductives are wrapped in `leanfran::Box<T>`, an immutable intrusive reference-counted pointer with iterative destruction so deep recursive values do not overflow the call stack. `operator==` on boxed recursive values is recursive, and `[init]` constants initialize lazily on first use.

Anonymous `Subtype` values use the underlying C++ type and validate the predicate at function and JSON boundaries.

### Validation, JSON, and JSON Schema

Every generated struct, class, and enum supports validation, JSON codecs, and JSON Schema generation through member functions (on structs and classes) and free function templates in `<leanfran/json.hpp>`:

- `leanfran::validate(value)` / `value.validate()`: checks all Lean proof fields and boundary invariants, throwing `leanfran::ValidationError` on failure.
- `leanfran::to_json(value)` / `value.to_json()`: validates and encodes to strict UTF-8 JSON.
- `leanfran::from_json<T>(text)` / `T::from_json(text)`: parses strict UTF-8 JSON and validates all invariants.
- `leanfran::json_schema<T>(dialect)` / `T::json_schema(dialect)`: emits a JSON Schema string for one of three `leanfran::SchemaDialect` values: `Draft2020_12` (default), `Draft07`, or `OpenApi30`.

`leanfran::ValidationError` derives from `std::runtime_error` and provides `.path()` (JSONPath-style location such as `$.lines[2].label`, or empty at the root) and `.message()`.

### `IO`, `BaseIO`, and skipped types

- `BaseIO α` functions return `T` directly.
- `IO α` functions return `T` and throw `leanfran::IoError` (deriving from `std::runtime_error`, with `.code()` for the OS error number or `0` and `.what()` for the Lean `IO.Error` text) on failure.
- Definitions or types that use type variables, propositions, private types, indexed inductive families, type classes, empty inductives, unapplied polymorphic types, function types, or undecidable proof fields are skipped and reported in `skipped` (or with `leanfran: skipped <name>: <reason>` in text output).

## Generated code

Each module or Lean block generates two files:

- `<name>.hpp`: public C++20 declarations, inline `leanfran_blocks::<name>` freshness helpers (for blocks), and function prototypes. Public headers include `<leanfran/types.hpp>` and `<leanfran/json.hpp>` and never include `<leanfran/rt.hpp>`.
- `<name>.cpp`: lowered Lean IR functions, conversion helpers, JSON codecs, JSON Schema emitters, and `csimp` bridges. Internal IR functions are emitted `noexcept` inside an internal namespace.

The generated `.cpp` files link against the pure C++20 static runtime library `libleanfran_cpp.a` (`leanfran::cpp`), with zero dependency on the Lean runtime, mimalloc, GMP, or libuv:

- **Memory model**: 1-word `Obj` representation with tagged small scalars and reference-counted heap objects. The 32-bit `m_rc` has three states: `m_rc > 0` is owned by one thread and `m_rc == 1` allows in-place updates when Lean IR emits reuse instructions; `m_rc < 0` marks an object shared between threads (set by `lean_mark_mt`) whose negated count is updated with atomic operations; `m_rc == 0` is a persistent static IR constant that is never freed.
- **Stack safety**: object release uses an intrusive iterative worklist, and `Box<T>` uses a thread-local iterative destruction queue, so releasing deep lists or trees uses constant stack space. Mutual and self tail calls execute through a trampoline.
- **Thread safety**: generated pure functions and immutable values can be called and shared across threads concurrently because heap reference counts switch to atomic updates when shared via `lean_mark_mt` and `Box<T>` owner counts use `std::atomic`.

Public types and functions in generated headers carry the Lean docstring as one `///` comment per line.

Generated files contain no absolute paths. Commit `leanfran-cpp/` (generated headers, sources, `leanfran.mk`, `leanfran.cmake`, `leanfran-sync.sh`), `leanfran.manifest.json`, `leanfran.lock`, and `.leanfran/.gitignore`. Keep `.leanfran/cpp/workspace` out of version control.

## Commands

Set `LEANFRAN_CLI` to select the compiler executable used by `leanfran-sync.sh` (default: `leanfran` on `PATH`). Set `LAKE` to select Lake (default: `lake` on `PATH`).

- `leanfran --lang cpp module generate --module-name <Module> --output-dir <dir> --cpp-namespace <ns> [--as <name>] [--roots <Name> ...] [--type-module <Ns>=<header>#<ns>] [--batch <file>] [--output json|text]`: generates `<name>.hpp` and `<name>.cpp` for a built Lean module.
- `leanfran --lang cpp sync [--dir <dir>]`: scans Lean blocks, builds them in `.leanfran/cpp/workspace`, writes generated code and build files to `output-dir`, and updates `leanfran.manifest.json`.
- `leanfran --lang cpp check [--dir <dir>] [--require proved]`: runs `sync`, translates `LEANFRAN_MODEL` functions, checks block theorems and proof obligations in `lean/Proofs/`, applies `csimp` replacements for proved functions, and writes `leanfran.lock`.
- `leanfran --lang cpp status [--dir <dir>] [--output json|text] [--require proved]`: checks sources against `leanfran.manifest.json`, generated files, and `leanfran.lock` without running Lean or Lake.
- `leanfran --lang cpp obligations check --modules <Module> ... --obligations <file>`: checks proof modules against an obligations JSON file.
- `leanfran --lang cpp theorems check --modules <Module> ... [--output json|text]`: checks theorems in built Lean modules.
- `leanfran --lang cpp --version` and `leanfran --lang cpp --generator-version`: prints the release and Lean version, or the C++ generator version (`2`).
- `leanfran generate [--dir <dir>] [--output json|text]` and `leanfran config check [--dir <dir>] [--output json|text]`: generates all `[[generate]]` tables or validates `leanfran.toml`.

### Exit codes

- `0`: success.
- `1`: `status` found stale, missing, or removed outputs, or `check`/`status` found an unproved, stale, failed, or unextracted obligation (or unproved block theorem under `--require proved`).
- `252`: invalid CLI arguments or missing `leanfran.toml` for top-level commands.
- `254`: project error (Lean diagnostic mapped to C++ `<file>:<line>:<column>`, invalid block or `LEANFRAN_MODEL`, invalid `leanfran.toml`, or C++ parse error during `check`).
- `255`: environment error (missing `lake`, `lean`, or `clang++`, or version mismatch).

## Configuration

The project root is the nearest directory containing `leanfran.toml`, or `CMakeLists.txt` when no `leanfran.toml` is present. See [Settings of `sync`, `check` and `status`](generate-guide.md#settings-of-sync-check-and-status) for `[check]`, `[[require]]`, and `[lake]`.

```toml
[check]
require = "proved"

[embed.cpp]
sources = ["src/**/*.cpp", "src/**/*.hpp"]
output-dir = "leanfran-cpp"
namespace = "lean"
compile-commands = "compile_commands.json"
cxxflags = ["-I/usr/local/include"]
clang = "clang++"
```

| Key of `[embed.cpp]` | Default | Meaning |
| --- | --- | --- |
| `sources` | `["**/*.cpp", "**/*.cc", "**/*.cxx", "**/*.hpp", "**/*.hh", "**/*.hxx"]` | Glob patterns for C++ files to scan. The output directory and `.git`, `.lake`, and `.leanfran` are excluded. |
| `output-dir` | `"leanfran-cpp"` | Output directory inside the project for generated headers, sources, and build files. |
| `namespace` | `"lean"` | Outer C++ namespace for embedded blocks (each block `<name>` is emitted in `<namespace>::<name>`). |
| `compile-commands` | `"compile_commands.json"` | Path to a JSON compilation database (file or directory containing `compile_commands.json`) used by `clang++` for `LEANFRAN_MODEL`. |
| `cxxflags` | `[]` | Compiler flags passed to `clang++` when a source file has no entry in `compile_commands.json`, and passed to `leanfran-model-test`. |
| `clang` | `"clang++"` | Executable name or path of `clang++` used to parse `LEANFRAN_MODEL` functions. |

`leanfran.toml` and `compile_commands.json` are trusted input: `clang` names a program that `check` and `sync` run, and the flags of `cxxflags` and of the compilation database are passed to it. Run these commands only on projects whose files you trust.

For standalone Lake packages using `leanfran generate`:

```toml
[[generate]]
lang = "cpp"
lake-dir = "lean"
output-dir = "generated"
path = "app::generated"
modules = [
  { name = "Shop.Cart", as = "cart" },
]

[generate.bind]
"Shop.Money" = "../common/money.hpp#common::money"
```

| Environment variable | Effect |
| --- | --- |
| `LEANFRAN_CLI` | Compiler executable used by `leanfran-sync.sh` (default: `leanfran` on `PATH`). |
| `LEANFRAN_AUTO_SYNC` | Set to `1` to run `leanfran --lang cpp sync` automatically from `leanfran.mk` and `leanfran.cmake` when blocks are out of date. |
| `LEANFRAN_RUNS` | Number of accepted inputs per function in `leanfran-model-test` (`1` to `2147483647`, default `200`). |
| `LEANFRAN_SEED` | Random seed for `leanfran-model-test` (`0` to `9223372036854775807`, default `1`). |
| `LEANFRAN_MODEL_ISOLATE` | `1` (default) forks once per function search and once per shrink candidate; `0` runs in-process for ASan/LSan/UBSan diagnostics. |

## Verifying functions

### Marking a function

Attach `LEANFRAN_MODEL(...)` from `<leanfran/embed.hpp>` to a non-template, non-overloaded free function in a named C++ namespace:

```cpp
namespace pricing {

LEANFRAN_MODEL("refines=clamp", "requires=ordered", "ensures=in_bounds:bounded")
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

| `LEANFRAN_MODEL` argument | Meaning |
| --- | --- |
| `refines=<name>` | Lean function taking the same arguments and returning the expected result. |
| `requires=<name>` | Lean function taking the same arguments and returning `Bool`. Assumed `true` in every obligation and used to filter random test inputs. |
| `ensures=<label>:<name>` | Lean function returning `Bool` that takes the arguments followed by the result. Labels start with a lowercase ASCII letter followed by lowercase ASCII letters, digits, or `_`; `refines` is reserved. |
| `spec=<block>` | Lean block containing the specification names. Optional when the file contains exactly one Lean block. |

Provide at least one `refines=` or `ensures=`. `LEANFRAN_MODEL` expands to `[[clang::annotate("leanfran.cpp", "model", ...)]]` under Clang and to nothing under other compilers. `leanfran --lang cpp check` and `sync` parse files with `LEANFRAN_MODEL` using `clang++` (configured via `compile_commands.json` or `cxxflags`). Add `-I<path-to-leanfran-cpp-include>` to `cxxflags` if `compile_commands.json` does not already include the `leanfran-cpp` headers. To enable `csimp` replacement, declare the function in a project header with external linkage (not `inline` or `constexpr`) and mark it `noexcept`.

### Obligations and proof status

#### Supported C++20 subset and divergence rules

The translator models a deterministic C++20 scalar subset in `LeanCppLib.Cpp`:

- **Types**: `bool`, fixed-width integers from `<cstdint>` (`std::int8_t`, `std::int16_t`, `std::int32_t`, `std::int64_t`, `std::uint8_t`, `std::uint16_t`, `std::uint32_t`, `std::uint64_t`), `std::size_t`, `std::ptrdiff_t`, and `enum class` declarations whose written underlying type is one of those integer types.
- **Statements and expressions**: initialized local variables, assignments, compound assignments, `++`/`--` (without unsequenced side effects on the same variable), `if`/`else`, `for`, `while`, `do while` (bounded by 100,000 loop iterations of fuel), `break`, `continue`, `return`, `static_cast`, arithmetic, bitwise, shift, comparison, logical (`&&`, `||`, `!`), ternary (`?:`), `constexpr` constants, and non-recursive calls to other translated functions in the same outermost namespace.
- **`switch` statements**: a `switch` evaluates its integer, `bool`, or scoped enum operand once. Adjacent labels can share a body. Each non-final body must exit with a `return`, a final `break`, or a loop `continue`. Implicit fallthrough and conditional breaks are rejected.
- **`std::optional<T>`**: `std::optional<T>` for a fixed-width integer or `bool` maps to Lean `Option`. Use `std::nullopt` for absence, `opt.has_value()` for presence, and `opt.value_or(x)` for an eagerly evaluated default. Guard `*opt` with a presence test or specify a `requires=` precondition. The proof must exclude an empty dereference.
- **C++20 shift semantics (`P1236R1`)**: signed left shift computes `a * 2 ^ n` modulo `2 ^ width` (including for negative `a`), and signed right shift is arithmetic (`a >>> n`, rounding toward negative infinity). Shift counts outside `[0, width)` fail with `Cpp.Exc.invalidShift`.
- **GCC and Clang divergence rules**:
  1. Only an include guard may enclose a model declaration or constant (`#if`/`#ifdef` around declarations is rejected).
  2. No preprocessing directives (`#ifdef`, `_Pragma`) or macro expansions may appear inside a model function, except `LEANFRAN_MODEL` and the `<cstdint>` limit macros (`INT*_MIN`, `INT*_MAX`, `UINT*_MAX`).
  3. Declarations, locals, and `static_cast` must write explicit fixed-width types (plain `int`/`long`, `typedef`/`using` aliases, and `auto` deduced types are rejected).
  4. Duplicate or hidden declarations and overloads across translation units that Clang does not resolve to the same function are rejected.
  5. Compile commands must target LP64 C++20 (`__cplusplus >= 202002L`) without layout-changing flags (`-fshort-enums`, `-fpack-struct`) or sanitizers that trap on defined C++20 operations (such as `-fsanitize=integer` or `-fsanitize=unsigned-integer-overflow` with `-fno-sanitize-recover` or `-fsanitize-trap`).

Fallible models return `Cpp.M α` (`Except Cpp.Exc α`), where `Cpp.Exc` models `signedOverflow`, `divisionByZero`, `invalidShift`, `missingReturn`, `emptyOptional`, and `fuelExhausted`. Pure models that cannot trigger any modeled failure return `α` directly.

#### Proof files, proof gate, and states

`check` writes the translated functions and obligations into `.leanfran/cpp/workspace` under `LeanCppModel.<namespace>` and exports them through the aggregate module `LeanCppModels`. Prove each obligation `<fn>.obligation.<label>` in `lean/Proofs/*.lean` with a theorem named `<fn>.proof.<label>` inside `namespace LeanCppModel.<namespace>`:

```lean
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

Run `leanfran --lang cpp check --require proved` to enforce the proof gate (exit status `1` unless every obligation and block theorem is `proved`). `check` writes the results and input hashes to the `cpp` section of `leanfran.lock`, which `leanfran --lang cpp status` checks without running Lean or Lake.

| State | Meaning |
| --- | --- |
| `proved` | The proof has the obligation's type, passes the Lean kernel, and depends only on `propext`, `Quot.sound`, and `Classical.choice`. |
| `sorry` | The proof depends on `sorryAx`. |
| `axioms` | The proof depends on another axiom (such as `native_decide`). |
| `missing` | No matching proof declaration was found in `lean/Proofs/`. |
| `mismatch` | The proof declaration has a different type from the obligation. |
| `failed` | The proof or a declaration it uses failed to elaborate or failed kernel checking. |
| `unextracted` | The function is outside the supported C++20 subset, violates a divergence rule or flag check, has invalid `LEANFRAN_MODEL` arguments, or its translation failed to elaborate. |
| `stale` | `status` detected a change in the function, its callees, its Lean block, proofs, `[embed.cpp]`, `[[require]]`, generator version, or Lean version since the lock was written. |

#### Replacing a proved specification (`csimp`)

When `check` proves a `refines` obligation without `requires`, it emits a `LeanCppCsimp` lemma and regenerates the block's `.cpp` file so generated calls invoke the C++ function directly:

- **Eligibility**: the function must have at least one parameter, be declared in a project header with external linkage (neither `inline` nor `constexpr`), be marked `noexcept`, have no `requires` clause, and use only host types that round-trip directly (`Bool`, `Int8`..`Int64`, `ISize`, `UInt8`..`UInt64`, `USize`). The specification must be a public Lean definition without `@[extern]` or `@[implemented_by]`; add `@[noinline]` if Lean would otherwise inline it.
- **Bridge and signature safety**: the generated `.cpp` includes the host header and binds the function through `static_cast<R (*)(A...) noexcept>(&::ns::fn)`, so any signature change in C++ stops compilation until `sync` runs.
- **Lifecycle**: `check` records the proved state in `leanfran.lock` and enables the replacement. If the function, its callees, its block, or its proof changes, the next `sync` drops the replacement until `check` proves it again.
- **Unreplaced spec copy**: whenever `LEANFRAN_MODEL` is present, `sync` also generates `leanfran_spec_<block>.hpp` and `leanfran_spec_<block>.cpp` containing the unreplaced Lean specification bodies for random testing.

### Random tests

When a project has `LEANFRAN_MODEL` functions, `sync` generates `leanfran-cpp/leanfran_model_test.cpp` (using `<leanfran/testing.hpp>`) and adds the `leanfran-model-test` target to `leanfran.mk` (and `LEANFRAN_CPP_MODEL_TEST_SOURCES` to `leanfran.cmake`).

```sh
make -f leanfran-cpp/leanfran.mk CPPFLAGS="$(pkg-config --cflags leanfran-cpp)" LDLIBS="$(pkg-config --libs leanfran-cpp)" leanfran-model-test
LEANFRAN_RUNS=10000 LEANFRAN_SEED=7 make -f leanfran-cpp/leanfran.mk CPPFLAGS="$(pkg-config --cflags leanfran-cpp)" LDLIBS="$(pkg-config --libs leanfran-cpp)" leanfran-model-test
```

- **Execution**: builds with `-std=c++20 -g -fsanitize=undefined -fno-sanitize-recover=all` and compares each modeled C++ function against the unreplaced Lean specification in `leanfran_spec_<block>.cpp`, checking `refines` first and then `ensures` in written order.
- **Inputs**: enumerates boundary values first (up to half of `LEANFRAN_RUNS`) and then draws seeded random values. Default is 200 accepted inputs with seed `1` (`LEANFRAN_RUNS`, `LEANFRAN_SEED`). Inputs rejected by `requires` are discarded. The test fails if the total exceeds `100 * LEANFRAN_RUNS` or if all functions are skipped.
- **Process isolation**: by default (`LEANFRAN_MODEL_ISOLATE=1`), `ModelTester` forks once per function search and once per shrink candidate, with a trivially copyable `State` struct in `MAP_SHARED | MAP_ANONYMOUS` shared memory and a 10-second `alarm` timeout. Crashes, signals, timeouts, and UBSan traps report `failed: <reason>` and testing continues with the remaining functions. Set `LEANFRAN_MODEL_ISOLATE=0` to run in-process when collecting ASan, LSan, or UBSan reports on exit.
- **Shrinking**: on failure, shrinks inputs toward `0` (and `false`) while preserving the failure label and reason (up to 1,000 calls, 10,000 candidates, or 3 timeouts), keeping the original failing `run` index. If the specification itself panics, throws, or has mismatched types, the report prints `the spec failed` with `error: <reason>`.

## Limits

- **Platform**: 64-bit LP64 platforms with 8-bit bytes and IEEE 754 `float` and `double` only (32-bit targets and LLP64/Windows are not supported). macOS builds need a deployment target of 13.3 or later for floating-point `std::to_chars`.
- **Compiler and flags**: C++20 or later with exceptions enabled and floating-point `std::to_chars` is required (`-fno-exceptions` is rejected; use `leanfran --lang c`). GCC 14.4, GCC 16.2, Clang 21.1.8, and Apple Clang on macOS 15 are tested. Compiling with `-ffast-math` is rejected at compile time (`CMakeLists.txt` builds the runtime with `-ffp-contract=off`).
- **Reverse translation scope**: `LEANFRAN_MODEL` translates only non-template, non-overloaded free functions in named namespaces operating on `bool`, `<cstdint>` fixed-width integers, `std::size_t`, `std::ptrdiff_t`, scoped enums with explicit underlying types, and the optional values described above. Floating-point types, templates, overloads, containers (`std::vector`, `std::string`), classes/structs, lambdas, exceptions (`try`/`throw`), pointers, references, range-based `for`, `goto`, `volatile`, and recursion are not translated (and report `unextracted`).
- **JSON and conversion depth**: the JSON parser accepts strict UTF-8 JSON with at most 128 nesting levels, unique object keys, and number tokens of at most 4,096 characters. Value conversion rejects values nested deeper than 10,000 levels.
- **Runtime `IO` scope**: `IO.Process.*`, async `Task.*`, `IO.asTask`, `IO.mapTask`, `IO.bindTask`, `IO.cancel`, `IO.checkCanceled`, `IO.getTaskState`, `IO.wait`, `IO.waitAny`, and `IO.Promise.*` are not in the runtime; reaching them from a generated root stops generation with exit status `254` (`externs not in the runtime: ...`). Synchronous `Task.pure` and `Task.get` are supported.
- **Strings and Lean blocks**: `std::string` and `std::string_view` inputs passed to Lean must be valid UTF-8. Each `LEANFRAN_BLOCK` raw string literal is limited to 65,535 UTF-8 bytes.
