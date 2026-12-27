# C++ development

The C++ backend compiles Lean 4 IR into standalone C++20 headers and sources backed by a pure C++20 static runtime (`libleanfran_cpp.a`), and translates C++20 functions marked with `LEANFRAN_MODEL` into Lean models using `clang++`. Use `nix develop .#cpp` (GCC 16 + Clang 21) as the primary development shell and `nix develop .#cpp14` (GCC 14 + Clang 21) for the secondary compiler check.

## Layout

### Lean compiler modules (`langs/Cpp/LeanCpp/`)

- `langs/Cpp/LeanCpp.lean`: root library module re-exporting the backend.
- `langs/Cpp/LeanCpp/Cli.lean`: CLI command table (`module generate`, `obligations check`, `theorems check`, `sync`, `check`, `status`) and `Policy.replaces` eligibility check.
- `langs/Cpp/LeanCpp/Generate.lean`: module generation entry point, `generatorVersion`, declaration selection, `leanfran_blocks::<name>` freshness code, `csimp` bridges, and `leanfran_spec_<name>` unreplaced spec generation.
- `langs/Cpp/LeanCpp/EmitCpp.lean`, `Emit/Plan.lean`, `Emit/Body.lean`: Lean IR lowering to `noexcept` C++20 functions, tail-call trampolines, and `csimp` call substitution.
- `langs/Cpp/LeanCpp/Marshal.lean`, `Marshal/Inspect.lean`, `Marshal/Convert.lean`, `Marshal/Names.lean`, `Marshal/Schema.lean`: public C++20 type descriptors, recursive cycle boxing (`leanfran::Box<T>`), boundary conversions, JSON codecs, and JSON Schema emitters (Draft 2020-12, Draft 7, OpenAPI 3.0).
- `langs/Cpp/LeanCpp/RuntimeExterns.lean`: generated list of C++ runtime extern symbols (kept in sync by `maint/Cpp/gen-externs`).
- `langs/Cpp/LeanCpp/Lex.lean`: C++20 lexer for `LEANFRAN_BLOCK`, `LEANFRAN_MODEL`, raw string literals, include guards, and namespace scopes without invoking a compiler.
- `langs/Cpp/LeanCpp/Clang.lean`: `compile_commands.json` reader, `clang++` runner (with output-size and timeout limits), predefined macro inspection, dependency scanning, JSON AST loader, and compile-flag checks.
- `langs/Cpp/LeanCpp/Verify/Translate.lean`: C++20 AST-to-Lean translator (`translatorVersion`, `loopFuel = 100000`) targeting `LeanCppLib.Cpp`.
- `langs/Cpp/LeanCpp/Embed.lean`, `Embed/Scan.lean`, `Embed/Files.lean`, `Embed/Build.lean`, `Embed/Model.lean`, `Embed/ModelTest.lean`: `Leanfran.Embed.Backend` implementation for `.leanfran/cpp/workspace`, `[embed.cpp]` configuration, source globbing, `leanfran.mk`/`leanfran.cmake`/`leanfran-sync.sh` generation, model discovery and obligation emission, and `leanfran_model_test.cpp` generation.
- `langs/Cpp/lean/LeanCppLib/Cpp.lean`: Lean operation model for C++20 arithmetic, `P1236R1` shifts, casts, and `Cpp.Exc` failures.

### C++20 runtime and headers (`langs/Cpp/include/leanfran/` and `langs/Cpp/src/`)

- Public headers (`include/leanfran/`): `version.hpp` (C++20, exceptions, LP64, IEEE 754 assertions and version constants), `types.hpp` (`ValidationError`, `IoError`, `Unit`, `Char`, `Bytes`, `Except`, `Nat`, `Int`, `Box`), `json.hpp` (`SchemaDialect`, `validate`, `to_json`, `from_json`, `json_schema`, `detail::Path`, `detail::Json`), `embed.hpp` (`LEANFRAN_BLOCK`, `LEANFRAN_MODEL`), `testing.hpp` (random test runner, shrinking, `fork()` isolation), and `rt.hpp` (internal runtime umbrella header).
- Internal runtime headers (`include/leanfran/detail/`): `word.hpp`, `object.hpp`, `array.hpp`, `bignum_api.hpp`, `closure.hpp`, `float.hpp`, `io.hpp`, `misc.hpp`, `nat.hpp`, `panic.hpp`, `string.hpp`.
- Runtime sources (`src/`): `rt_core.cpp`, `rt_object.cpp`, `rt_array.cpp`, `rt_bignum.cpp`, `rt_extern.cpp`, `rt_float.cpp`, `rt_io.cpp`, `rt_json.cpp`, `rt_string.cpp`, `rt_version.cpp`.
- Packaging files: `langs/Cpp/CMakeLists.txt`, `langs/Cpp/cmake/leanfran-config.cmake.in`, `langs/Cpp/leanfran-cpp.pc.in`.

### Tests, samples, and maintenance scripts

- `langs/Cpp/LeanCppTest/`: Lean test suites and native oracles (`Core/`, `Lex/`, `Num/`, `Verify/`).
- `langs/Cpp/tests/`: C++ test fixtures (`core/`, `embed/`, `lex/`, `num/`, `translation/`, `types/`, `verify/`).
- `langs/Cpp/samples/`: runnable `pricing` and `verified-clamp` samples with `samples/Makefile`.
- `langs/Cpp/mk/`: modular Makefile fragments (`core.mk`, `num.mk`, `generate.mk`, `embed.mk`, `model.mk`, `verify.mk`, `publish.mk`).
- `maint/Cpp/`: test, extern, and release scripts.

## Conventions

- **Formatting**: format handwritten C++ headers and sources with `clang-format --style='{BasedOnStyle: LLVM, IndentWidth: 4}'` via `make -C langs/Cpp format`. Generated code keeps the layout emitted by `LeanCpp`.
- **Header isolation**: public headers (`types.hpp`, `json.hpp`, `embed.hpp`, `version.hpp`) and generated `<name>.hpp` files must never include `<leanfran/rt.hpp>`.
- **Backend independence**: `langs/Cpp/` must not import `LeanC` (checked by `maint/Cpp/test-flags.sh`).
- **Versioning**: keep `generatorVersion` in `langs/Cpp/LeanCpp/Generate.lean` and `LEANFRAN_CPP_GENERATOR_VERSION` in `langs/Cpp/include/leanfran/version.hpp` equal. Raise `generatorVersion` when emitted C++ code, block workspaces, or obligations change; raise `translatorVersion` in `langs/Cpp/LeanCpp/Verify/Translate.lean` when the translation of an unchanged function changes; raise `LEANFRAN_CPP_ABI_VERSION` (and `inline namespace abi1`) on ABI breaks.
- **Externs**: run `make -C langs/Cpp gen-externs` after adding, removing, or renaming runtime extern declarations in `langs/Cpp/include/leanfran/rt.hpp` or their definitions in `langs/Cpp/src/`. `make -C langs/Cpp externs-check` verifies `RuntimeExterns.lean` is up to date.
- **Samples**: when generated code changes, run `make -C langs/Cpp/samples verify` and commit the updated files in `langs/Cpp/samples/verified-clamp/`.

## Testing

Run from the repository root:

```sh
make build BACKENDS=Cpp
make check BACKENDS=Cpp
make format BACKENDS=Cpp
```

`make check BACKENDS=Cpp` runs `check` in `.#cpp` (GCC 16 + Clang 21) and `check-secondary` (skipping `format-check`, `externs-check`, `check-publish`, and `test-csimp.sh`) in `.#cpp14` (GCC 14 + Clang 21). In Linux CI, both primary and secondary checks are split into runtime (`check-runtime` / `check-secondary-runtime`) and verification (`check-verify-suite` / `check-secondary-verify`) targets. `check-secondary` first compares the `clang++` of the two shells: the path in the Nix store, the include directories and the hardening flags. When they are the same, `test-core.sh`, `test-emit.sh`, `test-depth.sh`, `test-num.sh`, `test-types.sh`, `test-depth-types.sh`, `test-model.sh`, `test-translate.sh`, `test-random.sh`, and `test-embed.sh` build with `g++` only, because `check` runs the same builds with that `clang++`. `test-verify.sh`, `test-lex.sh`, `test-flags.sh`, `test-scan.sh`, and `test-cli.sh` start no compiler of GCC, so `check-secondary` leaves them out in that case: they would repeat the run of `check`. `no-gcc.sh` puts failing stand-ins for GCC first on `PATH` in these scripts, and a script that starts one fails. When the Clang differs, all scripts run, and the scripts above build with both compilers. `CI (macOS)` runs `test`, `test-generate`, and `check-samples` on macOS arm64 weekly and on manual dispatch. For Lean-side checks, run `lake build leanfran leanfran-embed-test LeanfranTest` from the repository root.

`JOBS` sets the number of scripts that `check-verify` (default 3) and `check-embed` (default 4) run at a time, and the number of cases of `test-verify.sh` (default 3). CI sets 3 for the verification targets on its runners with four processors, so that the time limits of `clang++` hold. `JOBS` also sets the number of compiler processes of the scripts that build with the runtime of `rt-archive.sh` (default 4): two programs build at a time (four in `test-depth.sh` and `test-depth-types.sh`) and share them equally, with at least one each. `langs/Cpp/test-out/rt-cache/<key>/` holds the compiled runtime of each compiler and set of flags, and `langs/Cpp/test-out/types-fixture/` holds the generated code that `test-types.sh` and `test-depth-types.sh` read.

`maint/test-host.sh` is not applicable to C++ because `scan` and `translate` run inside the `leanfran` compiler binary (like C) rather than in an external host CLI.

| Script in `maint/Cpp/` | Subject |
| --- | --- |
| `gen-externs` | Regenerates (`--check` verifies) `LeanCpp/RuntimeExterns.lean` from `langs/Cpp/include/leanfran/rt.hpp`. |
| `lib.sh` | Sourced by the scripts below: the compilers of a run, background jobs, and the objects of the compiled runtime. |
| `rt-archive.sh` | Compiles `src/rt_*.cpp` once for each compiler, set of flags, environment of the compiler and content of the headers, and prints the path of the archive. |
| `clang-identity.sh` | Compares the `clang++` of the shell with that of `.#cpp` for `check-secondary`. |
| `no-gcc.sh` | Sourced by the scripts that `check-secondary` leaves out when the Clang is the same: failing stand-ins for `g++`, `gcc`, `c++`, and `cc`, and a check that none of them ran. |
| `types-fixture.sh` | Generates the C++ of `tests/types/` for `test-types.sh` and `test-depth-types.sh`. |
| `test-cli.sh` | Command line of `leanfran --lang cpp` (`maint/cli-expect/cpp.txt`) and the generator version of `version.hpp`. |
| `test-core.sh` | Native-oracle differential tests across GCC, Clang, ASan+LSan+UBSan, TSan, and FMA builds. |
| `test-emit.sh` | Emitted C++ compilation, symbol visibility, library dependencies, and replacement emission under GCC and Clang. |
| `test-depth.sh` | Deep recursion, tail-call trampoline, and iterative object destruction without stack overflow. |
| `test-num.sh` | Arbitrary-precision `Nat` and `Int` arithmetic against the native Lean oracle. |
| `test-types.sh` | Public types, invariants, JSON codecs, JSON Schema (Draft 2020-12, Draft 7, OpenAPI 3.0), name collisions, and rejection cases under GCC/Clang C++20/C++23, ASan, and TSan. |
| `test-depth-types.sh` | Deep recursive public values and `Box<T>` iterative destruction under ASan and debug builds. |
| `test-lex.sh` | C++20 lexer fixtures (`tests/lex/`): raw strings, comments, include guards, namespaces, and error diagnostics. |
| `test-scan.sh` | `LEANFRAN_BLOCK` and `LEANFRAN_MODEL` scanning rules and error positions. |
| `test-embed.sh` | End-to-end `sync`, `status`, `check`, CMake `leanfran.cmake`, Make `leanfran.mk`, and `LEANFRAN_AUTO_SYNC=1`. |
| `test-model.sh` | `LeanCppLib.Cpp` operation model compared with compiled C++20 under GCC and Clang at `-O0` and `-O2`, with UBSan traps on modeled failures. |
| `test-translate.sh` | Translation of `tests/translation/fixture/` against compiled C++20, plus `unsupported/rules.txt` and `unsupported/syntax.txt` diagnostics. |
| `test-flags.sh` | Parity between rejected stopping sanitizers and layout flags in `LeanCpp/Clang.lean` and `langs/C/LeanC/Verify/Flags.lean`, plus the no-`LeanC`-import check. |
| `test-verify.sh` | Obligation states (`proved`, `sorry`, `axioms`, `missing`, `mismatch`, `failed`, `unextracted`, `stale`) and `leanfran.lock` freshness. |
| `test-random.sh` | `leanfran-model-test` boundary/random runs, shrinking, `fork()` isolation, `LEANFRAN_MODEL_ISOLATE=0`, and `LEANFRAN_RUNS`/`LEANFRAN_SEED` overrides. |
| `test-samples.sh` | Builds and runs `samples/pricing` and `samples/verified-clamp`. |
| `csimp.sh` | C++ fixture sourced by `maint/test-csimp.sh` to verify `csimp` replacement and unreplaced spec copies. |
| `test-publish.sh` | CMake install, `find_package(leanfran_cpp CONFIG REQUIRED)`, `pkg-config`, `FetchContent` consumer check, and `bump-version.sh` dry run. |

The `Makefile` also runs the shared repository checks `maint/test-generate.sh`, `maint/test-freshness.sh`, `maint/test-theorems.sh`, `maint/test-isolation.sh`, `maint/test-property-parity.sh`, and `maint/test-csimp.sh` for `cpp`.

## Publishing

The `Release` and `Publish` workflows release C++ together with all other backends under one `vX.Y.Z` Git tag, as [CONTRIBUTING.md](../CONTRIBUTING.md#releases) describes. C++ has no external package registry: consumers fetch `langs/Cpp` from the Git tag via CMake `FetchContent` (`SOURCE_SUBDIR langs/Cpp`) or install it from source with `cmake --install` (providing `find_package(leanfran_cpp CONFIG REQUIRED)` and `pkg-config --cflags --libs leanfran-cpp`).

`maint/Cpp/bump-version.sh` updates the release version in `langs/Cpp/CMakeLists.txt`, `langs/Cpp/include/leanfran/version.hpp`, `langs/Cpp/README.md`, and `docs/cpp-guide.md`. Both `langs/Cpp/README.md` and `docs/cpp-guide.md` must keep the `FetchContent_Declare` line `  GIT_TAG v<version>` in that exact format so `bump-version.sh` and `maint/apply-version.sh` update and verify it. Run `maint/Cpp/test-publish.sh` in `nix develop .#cpp` to test packaging, installation, and version bumping locally.
