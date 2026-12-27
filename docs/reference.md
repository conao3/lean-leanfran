# leanfran Reference

Detailed installation options, CLI commands, exit codes, and trust boundaries for `leanfran`.

## Installation

Install the compiler (`leanfran`) and Lean 4.37.1 (`lean` and `lake` on `PATH`), matching the compiler release and the host package release:

- **Prebuilt binaries (Linux x86_64/arm64, macOS arm64/x86_64):**
  ```sh
  curl -fsSL https://github.com/conao3/lean-leanfran/releases/latest/download/install.sh | sh
  ```
- **Python and TypeScript automatic bootstrap:** `uv add leanfran` or `pnpm add leanfran` provides a `leanfran` CLI wrapper (`leanfran setup`, `leanfran doctor`, and automatic verified binary caching on first run; set `LEANFRAN_NO_AUTO_INSTALL=1` to opt out).
- **Nix:** `nix profile install 'github:conao3/lean-leanfran/v<version>#leanfran'` (`#rust` bundles `cargo-leanfran` and Aeneas).
- **From source:** check out a release tag and run `lake build leanfran` (Rust crates require Rust 1.88; `cargo-leanfran` requires Rust 1.89).
- **Java 21:** Use [Maven or Gradle](java-guide.md#install) with `io.github.conao3:leanfran-java` from Maven Central at the compiler release version. To build from source, run `make build BACKENDS=Java` and set `LEANFRAN_JAVA_CLASSPATH` to the absolute path of `langs/Java/test-out/leanfran-java.jar`.
- **Ruby 3.4+:** Install the matching runtime with `gem install leanfran -v <version>`. See [Ruby installation](ruby-guide.md#install) for Bundler and local builds.
- **Swift 6.0+:** Add the `Leanfran` product from `leanfran-swift` to your SwiftPM target. See [Swift installation](swift-guide.md#install) for the matching version and local path.
- **C# (.NET 10 SDK+):** Add the matching package with `dotnet add package Leanfran --version <version>`. See [C# installation](csharp-guide.md#install) for local builds.
- **Elixir 1.18+ (OTP 27+):** Add `{:leanfran, "<version>"}` to the dependencies in `mix.exs`, then run `mix deps.get` and `mix deps.compile leanfran`. See [Elixir installation](elixir-guide.md#install) for source checkouts.
- **Kotlin 2.5 (JDK 21+):** Use [Gradle or Maven](kotlin-guide.md#install) with `io.github.conao3:leanfran-kotlin` from Maven Central at the compiler release version. To build from source, run `nix develop .#kotlin -c make -C langs/Kotlin jar-bundle` and set `LEANFRAN_KOTLIN_CLASSPATH` to the absolute paths of `leanfran-kotlin.jar` and `leanfran-java.jar` in `langs/Kotlin/test-out/`, separated by `:`.
- **Dart 3.14.3+ (64-bit native VM):** Add `leanfran` from pub.dev with `dart pub add leanfran:<version>`. See [Dart installation](dart-guide.md#install) for source checkouts.
- **Zig 0.17.1:** Run `zig fetch --save git+https://github.com/conao3/leanfran-zig#v<version>` and call `setup` of the package in `build.zig`. See [Zig installation](zig-guide.md#install) for `build.zig` and source checkouts.
- **C++20 (GCC 14+ or Clang 17+):** Fetch `leanfran::cpp` with CMake `FetchContent` (`SOURCE_SUBDIR langs/Cpp`), or install with `cmake --install` for `find_package(leanfran_cpp CONFIG REQUIRED)` and `pkg-config --cflags --libs leanfran-cpp`. See [C++ installation](cpp-guide.md#install).

## Commands and Project File

| Command | Effect |
| --- | --- |
| `leanfran --lang <lang> sync` | Builds embedded Lean blocks with Lake, generates host files, and writes `leanfran.manifest.json`. |
| `leanfran --lang <lang> check` | Runs `sync`, translates bound host functions, checks proofs, emits `csimp` replacements, and writes `leanfran.lock`. |
| `leanfran --lang <lang> status` | Checks sources against `leanfran.manifest.json`, generated files, and `leanfran.lock` without Lean or Lake (`--output json` supported). |
| `leanfran generate` | Compiles standalone Lake modules declared in `[[generate]]` tables of `leanfran.toml` across multiple languages. |
| `leanfran config check` | Validates `leanfran.toml` without Lake or host-language tools (`--output json` supported). |

Omit `--lang` on `sync`, `check`, or `status` to run across every `[embed.<language>]` table in `leanfran.toml` (see the [generate guide](generate-guide.md#settings-of-sync-check-and-status)). Commit generated files, `leanfran.manifest.json`, `leanfran.lock`, and `.leanfran/.gitignore` (C keeps its generated output directory out of git because link settings store absolute paths).

### Exit Codes

| Code | Meaning |
| --- | --- |
| `0` | Success |
| `1` | Stale, missing, unproved, or failed obligation |
| `252` | Invalid CLI arguments |
| `254` | Lean or project error (reported at host `<file>:<line>:<column>`) |
| `255` | Missing tool or compiler/package version mismatch |

## Trust Model

Every formal tool has a trusted computing base (TCB). `leanfran` keeps the boundary explicit:

| Layer | Status | How leanfran checks it |
| --- | --- | --- |
| Lean 4 definitions & theorems | **Kernel-checked** | Verified by Lean 4.37.1 during `sync` and `check`; `sorry` rejected under `--require proved`. |
| Code emitters & host runtimes | **Trusted (TCB)** | Continuously differential-tested and fuzzed against Lean's native C backend across the backends, with native-oracle comparisons for Java, Ruby, Swift, C#, Elixir, Kotlin, Dart, Zig, and C++. |
| Host-to-Lean translators | **Trusted (TCB)** | Cross-checked by seeded random model tests with counterexample shrinking (plus ASan in C, UBSan in C++, and Charon/Aeneas in Rust). |
| Calling contract & subset limits | **Documented** | Listed per backend in each language guide (for example [C proof scope](c-guide.md#c-subset-and-proof-scope) and [Go proof scope](go-guide.md#go-subset-and-proof-scope)). |

`sync`, `check` and `status` read project sources. Treat a project as trusted code before running them: the scans of Python (`import` of the modules), TypeScript (`import` of the modules), Clojure (`require` of the namespaces) and PHP (the Composer autoloader and reflection) load the project's code, and Rust's `check` translates models with Charon, which builds the crate with Cargo and runs its build scripts and procedural macros. The scans of Go, C, C++, Java, Ruby, Swift, C#, Elixir, Kotlin, Dart and Zig read syntax only and run no project code. Model tests of every language run the functions they test.
