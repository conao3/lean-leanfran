# Development

This repository contains Lean 4 compiler backends released together as leanfran.

## Repository layout

- The backends in `langs/` each have a Lake project. Rust, Python, TypeScript, Clojure, PHP, Go, Java, Ruby, Swift, C#, and Elixir provide emitters, host runtimes, language packages, tests, and samples. `langs/C/` uses Lean's C emitter and runtime and provides C API generation, link configuration, and tests. `langs/Verilog/` is a hardware synthesis target and has no host runtime, embedded blocks or package. The Wasm target is part of `langs/C/`.
- `docs/`: development documentation. Read `CONTRIBUTING.md` and the relevant backend guide before editing a backend.
- `maint/`: repository maintenance, version management, differential tests and extern-list generators.
- `.github/`: CI and release automation.
- `lakefile.toml`, `Main.lean`: the Lake package of the compiler. It links the library of every backend into the one executable `leanfran`, and `Main.lean` passes the arguments to the backend that `--lang` names.
- `Leanfran/`: the compiler's shared Lean library. `Leanfran/Embed/` runs `sync`, `check` and `status` for all twelve backends, and `Leanfran/Generate.lean` runs `leanfran generate` for all backends.
- `flake.nix`, `flake.lock`, `lean-toolchain`: shared development dependencies, the compiler package and Lean version.
- `LICENSE`: the Apache-2.0 text for the entire repository. Package builds include this file in their artifacts.

## Shared conventions

- The root `lean-toolchain` selects Lean for all backends.
- Runtime externs follow Lean's C symbols, argument order, erased arguments and ownership conventions. Inspect the toolchain's Lean sources and `lean.h` when implementing an extern.
- Settings of a project are the tables of `leanfran.toml`, which `Leanfran/Config.lean` reads and passes to the language packages. The first line of a generated file is that of `Leanfran/Header.lean`.
- Add runtime behavior to the backend's native-oracle differential tests; compare the generated program with Lean's C backend.
- Regenerate runtime extern lists with the backend's `make gen-externs` where available.
- Embedded Lean blocks go through `Leanfran.Embed`. A backend supplies a `Leanfran.Embed.Backend` value (`Lean<X>/Embed.lean`, `LeanC/Embed/Backend.lean`), and its language package supplies the runtime and the `scan` and `translate` commands that the compiler runs. Change the shared flow in `Leanfran/Embed/` and check it with `maint/test-embed.sh`; `maint/test-csimp.sh` checks the functions that replace their specs in the generated code.
- When generated code changes, update the emitter's generator version once between two releases. Backends with a host-side freshness version update it together with the emitter's version. `leanfran.manifest.json` and `leanfran.lock` record the generator version and the Lean version of each language. The C backend has one `generatorVersion`; raise it when the generated C, the block workspace, the C translation, or the obligations change.
- Keep shared development rules here and backend implementation details in `docs/`.
- The guides, the language READMEs and the development guides have the sections and the words that `docs/add-language.md` lists. Every `langs/<Language>/samples/Makefile` has `test` and `verify` targets; `maint/test-make-targets.sh` checks them. `maint/C/test-samples.sh` compares code of `docs/c-guide.md` with the samples, and the version scripts edit the versions in the Rust, Java, Ruby, Swift, C# and Elixir guides and in the READMEs of Rust, Clojure, Java, Ruby, Swift, C# and Elixir.

## Verification and releases

For PHP models, maintain proof and translation fixtures alongside the native-oracle comparisons. Run property tests against the generated specs in the shared verification fixture. `make check BACKENDS=PHP` runs the PHP checks under PHP 8.4 and 8.5. `make check BACKENDS=Go` runs the Go checks under Go 1.27 and 1.26, including a local mirror publish and consumer install.

`make check BACKENDS=C` tests the C API, initialization, ownership, and static and shared linking. Its `check-model`, `check-translate`, `check-fuzz`, `check-verify`, `check-random`, and `check-samples` targets compare the C operation model, the translation, and the translation of generated functions with compiled C, check the obligation states, the lock and the functions that replace their specs, run the model tests, and run the samples.

`make check BACKENDS=Java` runs the Java checks on JDK 21 and the secondary checks on JDK 25, without Maven. Java parses literal Lean blocks and translates pure static `@Model` methods with the JDK compiler API and annotation processing disabled. Keep operation comparisons, proof isolation, seeded model tests and csimp bridges in `check-verify`. Keep the POM, `Lean.VERSION` and Maven and Gradle examples in sync. `Release` checks the tagged code; the Java job in `Publish` signs and publishes `io.github.conao3:leanfran-java` to Maven Central. Use the [unsigned bundle dry run](docs/java-development.md#publishing) for local packaging checks.

`make check BACKENDS=Ruby` runs Ruby 3.4 and 4.0. Keep Prism scanning and model translation independent of user code execution. Test boundary conversions, JSON Schema, IO, proof isolation and replacement against the original Lean body. See [Ruby development](docs/ruby-development.md) for local gem checks and publishing.

`make check BACKENDS=Swift` checks Swift 6 compilation, native comparisons, boundary validation, model translation and proof isolation. Keep the scanner independent of user code execution and test replacements against the original Lean body. See [Swift development](docs/swift-development.md) for the local SwiftPM mirror check.

`make check BACKENDS=CSharp` checks native comparisons, public types, block scanning, the freshness of built programs and the NuGet package from a local feed on .NET 10. `Leanfran.Cli` reads sources using Roslyn from the installed SDK and never runs user code. It binds the sources of a project with the settings of its `.csproj` and `Directory.Build.props`, without MSBuild, and translates the static methods marked `[LeanModel]` or `[LeanEnsure]`. Extend `maint/CSharp/test-model.sh`, which compares the translation of operations with .NET, and `maint/CSharp/test-contracts.sh`, which checks the stale proofs and the rejected methods, when changing it; raise `TranslatorVersion` in `Models.cs` when the translation of an unchanged method changes. Keep the [C# guide](docs/csharp-guide.md) in sync with the supported operations, the messages and the options. The runtime compares a block by its literals in the IL of the assembly, so that the check does not depend on source paths. See [C# development](docs/csharp-development.md) for the scripts, the local NuGet feed and publishing.

`make check BACKENDS=Elixir` runs the checks on Elixir 1.18 with OTP 27 and the secondary checks on Elixir 1.20 with OTP 29. It checks native comparisons, public types, block scanning, model translation, proof isolation, replacement and the Hex package from a local directory. `scan` and `translate` read the syntax tree and never run user code. Keep the package free of dependencies and warnings. Raise `@translator_version` in `models.ex` when the translation of an unchanged function changes. When the generated code changes, run `make verify` in `langs/Elixir/samples` and commit the result. Keep the [Elixir guide](docs/elixir-guide.md) in sync with the supported operations, the messages and the options. See [Elixir development](docs/elixir-development.md) for the scripts and publishing.

`make test-verilog` checks the Verilog synthesis target, which is not one of the host-language `BACKENDS`. It compares the generated modules in Verilator and Icarus Verilog with Lean's C backend, synthesizes them with Yosys for generic gates, iCE40 and Xilinx within cell and depth limits, proves the netlists equivalent and checks the reasons of rejected definitions. The generator evaluates kernel expressions, not the compiler's IR. Keep the output free of latches and of `x`, and reject a definition outside the synthesizable subset with status 254. Like [Wasm](docs/wasm-guide.md), it has a guide of its own instead of the sections in `docs/add-language.md`. Keep the [Verilog guide](docs/verilog-guide.md) in sync with the types, the limits and the options, and run its commands again when they change. See [Verilog development](docs/verilog-development.md).

Run `make check` from the repository root, or `make check BACKENDS=Python` for selected backends. Run `make format` before committing.

Start the `Release` workflow once per release. It writes the shared version, pushes the release commit and the `vX.Y.Z` tag to `master` in one atomic push, checks every backend on the tag, and starts `Publish` when the checks pass. A tag whose checks fail stays unpublished, and the next `Release` takes the following version; `Publish` creates a GitHub Release only for published tags. Rerun a check that failed for a transient reason with `gh run rerun <run-id> --failed`. Concurrent `Release` runs execute one at a time. If publishing to any registry fails, rerun `Publish` with the same tag. It skips versions already published or verifies that the Go mirror tag matches the release snapshot. The Go job also verifies that Go resolves the tagged module.
