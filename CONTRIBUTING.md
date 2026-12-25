# Contributing

Install GNU Make and Nix with flakes enabled. From the repository root:

```sh
make build
make check
make format
make check BACKENDS="Python TypeScript"
```

These targets check less than `make check`, or run one step of a backend:

| Command | What it runs |
| --- | --- |
| `make check-fast BACKENDS=Ruby` | `build`, `format-check`, `externs-check` and the comparison with Lean's C backend, for the edit loop. It prints what it skips: secondary shells, publish, samples, the full csimp checks and the rest of `check`. |
| `make check-primary BACKENDS=Ruby` | The whole `check` in the first shell of the backend, without the secondary shells `php85`, `go126`, `java25`, `ruby40`, `elixir120`, `kotlin25` and `cpp14`. |
| `make check-Ruby` | `make check BACKENDS=Ruby` after a build of the compiler. `make -j2 check-Ruby check-Java` checks two backends at the same time with one build. |
| `make run BACKEND=Ruby TARGET=test-generate` | One target of `langs/Ruby/Makefile` in the first shell of the backend. |

`JOBS` sets the number of commands that run at a time in `maint/run-parallel.sh` and in the scripts that read it. The root Makefile sets it to the number of processors, and a backend's Makefile on its own uses 2. Use `JOBS=2` on a computer with little memory. `LEANFRAN_CACHE_DIR` is the directory of the [support libraries](docs/generate-guide.md#the-cache-of-the-support-library) that the checks build, `.lake/leanfran-cache` by default. An environment variable or an argument of `make` replaces both values.

The root `flake.nix` and `flake.lock` define the development environments and the compiler package. The root Makefile selects a named environment for each backend. `BACKENDS` defaults to `Rust Python TypeScript Clojure PHP Go C Java Ruby Swift CSharp Elixir Kotlin Dart Zig Cpp`. To use backend-specific commands, run `nix develop .#python` or select the `.#rust`, `.#typescript`, `.#clojure`, `.#php`, `.#php85`, `.#go`, `.#go126`, `.#c`, `.#java`, `.#java25`, `.#ruby`, `.#ruby40`, `.#swift`, `.#csharp`, `.#elixir`, `.#elixir120`, `.#kotlin`, `.#kotlin25`, `.#dart`, `.#zig`, `.#cpp`, `.#cpp14`, `.#verilog`, or `.#sql` shell at the root, then enter the backend directory. Use the named Java and Kotlin shells to select a JDK explicitly.

The root `lakefile.toml` builds the compiler. `lake build leanfran` writes `.lake/build/bin/leanfran`, one executable that holds every backend, and `--lang` selects the backend. The command line of a backend is the module `Lean<X>.Cli` in `langs/<language>/Lean<X>/Cli.lean`. Each backend's Makefile builds the compiler with `lake --dir ../.. build leanfran`. `leanfran generate` (`Leanfran/Generate.lean`) reads `leanfran.toml` and runs the backends' `module generate --batch`. `leanfran --lang <language> sync`, `check`, and `status` for all sixteen backends run in `Leanfran/Embed/`: it calls the language package's `scan` and `translate`, builds the Lake workspace in `.leanfran/<language>/workspace`, and writes `leanfran.manifest.json` and `leanfran.lock`. `Leanfran/Embed/Support.lean` copies the built `supportFiles` of the backend from a [cache](docs/generate-guide.md#the-cache-of-the-support-library) to the workspace. `maint/test-embed.sh` checks that flow with a fake language package, and `maint/test-status.sh <leanfran>` runs `status` on committed Python, TypeScript, PHP, Java, Ruby, Swift, C#, Elixir, Kotlin, Dart, Zig and C++ samples; pull request and push CI runs both on Linux in `leanfran (all languages, ubuntu-latest)`. Before it runs a language package, the compiler compares the package's release with its own (`Host.mismatch` in `Leanfran/Embed/Host.lean`), and each package stops with 255 when an older compiler passes it `sync`, `check` or `status`. Every backend's check uses `maint/test-generate.sh` to generate and build the programs in `tests/generate/`. `nix build .#leanfran` builds the compiler package, and `.#rust` adds the Cargo CLI and Aeneas to it. `nix fmt` formats Nix, Rust, and Python across the repository. `make format` also formats TypeScript, Clojure, PHP, Go, C, C++, Ruby, Swift, Elixir, Kotlin, Dart, and Zig. Maintenance scripts live in `maint/`, with backend-specific scripts in its language subdirectories.

## Backend development

| Backend    | Source and usage                             | Implementation guide                                     |
| ---------- | -------------------------------------------- | -------------------------------------------------------- |
| Rust       | [langs/Rust/README.md](langs/Rust/README.md)             | [Rust development](docs/rust-development.md)             |
| Python     | [langs/Python/README.md](langs/Python/README.md)         | [Python development](docs/python-development.md)         |
| TypeScript | [langs/TypeScript/README.md](langs/TypeScript/README.md) | [TypeScript development](docs/typescript-development.md) |
| Clojure    | [langs/Clojure/README.md](langs/Clojure/README.md)       | [Clojure development](docs/clojure-development.md)       |
| PHP        | [langs/PHP/README.md](langs/PHP/README.md)               | [PHP development](docs/php-development.md)                |
| Go         | [langs/Go/README.md](langs/Go/README.md)                 | [Go development](docs/go-development.md)                  |
| C          | [langs/C/README.md](langs/C/README.md)                  | [C development](docs/c-development.md)                    |
| Java       | [langs/Java/README.md](langs/Java/README.md)            | [Java development](docs/java-development.md)              |
| Ruby       | [langs/Ruby/README.md](langs/Ruby/README.md)             | [Ruby development](docs/ruby-development.md)              |
| Swift      | [langs/Swift/README.md](langs/Swift/README.md)           | [Swift development](docs/swift-development.md)            |
| C#         | [langs/CSharp/README.md](langs/CSharp/README.md)         | [C# development](docs/csharp-development.md)             |
| Elixir     | [langs/Elixir/README.md](langs/Elixir/README.md)         | [Elixir development](docs/elixir-development.md)         |
| Kotlin     | [langs/Kotlin/README.md](langs/Kotlin/README.md)         | [Kotlin development](docs/kotlin-development.md)         |
| Dart       | [langs/Dart/README.md](langs/Dart/README.md)             | [Dart development](docs/dart-development.md)             |
| Zig        | [langs/Zig/README.md](langs/Zig/README.md)               | [Zig development](docs/zig-development.md)               |
| C++        | [langs/Cpp/README.md](langs/Cpp/README.md)               | [C++ development](docs/cpp-development.md)               |

[Verilog](docs/verilog-guide.md) is a hardware synthesis target, outside `BACKENDS` like the [Wasm](docs/wasm-guide.md) target. It has no package, no `[[generate]]` table and no job in `Publish`; `Release` checks the tag with `make test-verilog`. `make test-verilog` checks it in the `.#verilog` shell, the only one with Verilator, Icarus Verilog and Yosys, and the CI job `Verilog` runs that command when the target or a shared file changes. Run the commands of the guide again when the generated code or the options change. See [Verilog development](docs/verilog-development.md).

[SQL](docs/sql-guide.md) is an SQL synthesis target, outside `BACKENDS` like [Wasm](docs/wasm-guide.md) and [Verilog](docs/verilog-guide.md). It has no package, no `[[generate]]` table and no job in `Publish`; `Release` checks the tag with `make test-sql`. `make test-sql` checks it in the `.#sql` shell, the only one with PostgreSQL 18 and SQLite, and the CI job `SQL` runs that command when the target or a shared file changes. Run the commands of the guide again when the generated code or the options change. See [SQL development](docs/sql-development.md).

Every backend's Makefile has the targets `build`, `test`, `test-generate`, `check-samples`, `check-verify`, `check-cli`, `check`, `check-fast`, `format`, `format-check`, `gen-externs`, and `externs-check`, which `maint/test-make-targets.sh` checks; a target without work in a backend does nothing. `check` runs the others that check something; Rust's `check-verify`, which needs Aeneas and Mathlib, runs separately. `maint/run-parallel.sh` runs the shared scripts of `check-verify` and `check-cli` at the same time and prints their outputs in a fixed order. Keep scripts that measure time, such as `test-complexity.sh`, and the samples out of it. Keep native-oracle differential tests, host-language tests, and sample verification in the backend's `make check`. Pull request and push CI runs on Linux: it executes that command for all backends, checks PHP with PHP 8.4 and 8.5, Go with Go 1.27 and 1.26, Java with JDK 21 and 25, Ruby with 3.4 and 4.0, C# with .NET 10, Elixir with 1.18 on OTP 27 and 1.20 on OTP 29, Kotlin with JDK 21 and 25, Dart with Dart 3.14.3, Zig 0.17.1, and C++ with GCC 16, GCC 14, and Clang 21, and builds `.#leanfran`. `CI (macOS)` builds `.#leanfran` and checks the CLI, C (`test` and `test-generate`), C++ (`test`, `test-generate`, and `check-samples`), Swift, Dart, and Zig on macOS arm64 in a single job weekly and on manual dispatch. The Java check covers immutable byte values, IO and BaseIO calls, strict JSON round trips, JSON Schema validation for Draft 2020-12, Draft 7 and OpenAPI 3.0, annotated method translation, JDK differential comparisons, isolated proof obligations, seeded counterexample shrinking, replacement and range fallback, and the verified-clamp sample. The PHP check also covers embedded models, PHP-to-Lean translation and proof states, and seeded tests against generated Lean specifications. The C check covers embedded Lean blocks, compares the C operation model and the C-to-Lean translation with compiled C under GCC and Clang, checks the obligation states and `leanfran.lock`, runs the model tests under UBSan, and runs the samples. A Makefile that compiles host code includes `maint/inputs.mk` and gives each output the rule of a file, which depends on the sources and on a list of the compiler version and the source names, so `make jar` in `langs/Java` or `langs/Kotlin`, `make cli` in `langs/CSharp` or `langs/Zig` and `make pack` in `langs/TypeScript` compile again only after a change.

The Rust and PHP environments contain store paths that cache.nixos.org lacks: Aeneas with Charon, and PHPStan built for the selected PHP. `maint/ci-nix-cache.sh save` exports those paths from the realised shells, and `maint/ci-nix-cache.sh restore` imports them before the CI and Release checks enter the shells. `CI` and `Release` keep the export in the GitHub Actions cache under the hash that `maint/ci-nix-cache.sh key` prints. It covers the derivations of those packages, so other edits of `flake.nix` keep the cache. `CI` saves the export on `master` only. Paths over 2 GB, the unpacked Rust toolchain parts, are rebuilt from their downloads instead of exported. The checks themselves start from clean build outputs. The version step and the crates.io and Packagist publish jobs use only the tools they need, through `nix shell --inputs-from`, without entering the development environments.

`CI` and `CI (macOS)` cache `.lake/build` under a key with the hash of `maint/ci-lake-key.sh` and that of the Lean sources, the Lake files and `langs/C/support/`. The first hash covers the store paths of the Lean and C tools in `.#c`, so a change of another shell keeps the build. `Release` derives its key from `flake.nix`, `flake.lock` and `lean-toolchain`.

Pull requests run the checks for affected backends, including cross-backend test inputs listed in `maint/ci-backends.sh`. Shared or unrecognized paths trigger all checks. A pull request runs the second version of a language (PHP 8.5, Go 1.26, JDK 25 for Java and Kotlin, Ruby 4.0, Elixir 1.20, and GCC 14) only after a change of the backend's own files or of the flake; a change of Java also selects it for Kotlin. `maint/ci-backends.sh --secondary` prints the selection. The short checks of the job `check-late` start after `SQL`, because the account runs 20 jobs at a time and the long checks need the first places. `python3 maint/targets.py check` compares the jobs, the scripts and the documents with `maint/targets/` in the job `Select CI backends`. A new commit cancels the previous CI run for that pull request. Runs on `master` and release tags still check every backend.

`maint/test-all-languages.sh .lake/build/bin/leanfran` runs `sync`, `check`, and `status` in one project with all sixteen embedding backends and compares the manifest and lock byte for byte across command orders. Run it in `nix develop .#integration` or the default development shell after building the compiler and preparing the Python environment, TypeScript distribution, PHP dependencies, Java JAR (`make -C langs/Java jar`), Swift CLI (`make -C langs/Swift cli`), C# CLI (`make -C langs/CSharp cli`), Elixir package (`mix compile` in `langs/Elixir`), Kotlin JARs (`make -C langs/Kotlin jar-bundle`), and Zig CLI (`make -C langs/Zig cli`). `maint/test-property-parity.sh .lake/build/bin/leanfran <language>` uses the same counterexample and boolean inputs in each backend's development shell. It prints the first failing run and the shrunk input so their values can be compared across languages.

### Public type conformance

Each backend's `test-generate` target runs [the contract matrix](maint/test-contract.sh) on [Contract.lean](tests/generate/Contract.lean). Linux CI runs it through `make check`, Clojure’s `check-core` and the C integration job. Run one row with `nix develop .#go -c make -C langs/Go test-generate`. The matrix checks public exports, reasons for skipping roots and generated types or schemas. Host programs exercise the bounds of `Fin 256` and, where supported, a record with numeric bounds, a Unicode length limit and a decider excluding 4.

| Backend | Nested options | Subtypes and proof fields | Function arguments and undecidable proofs |
| --- | --- | --- | --- |
| Rust | Nested `Option` | Skips subtypes and proof-bearing inputs | Skips both |
| Python | Skips ambiguous nullable types | Model validators | Skips both |
| TypeScript, PHP | Skips ambiguous nullable inputs | Runtime deciders | Skips both |
| Clojure | Raw Lean value | Decidable fields checked | Raw function, skips undecidable proofs or fails explicit roots with status 254 |
| Go | Nested pointers | Returns errors | Skips both |
| C | Nested tags | Returns `LF_INVALID` | Explicit roots fail with status 254 |
| Java | Nested `Optional`, including JSON and JSON Schema | Exports numeric and length bounds and throws `ValidationException` with the invalid argument, field or JSON path | Skips both |
| Ruby | Nested `Option::Some` and `Option::NONE`, including JSON | Checks deciders, exports numeric and length bounds and reports `Leanfran::ValidationError#path` | Skips both |
| Swift | Nested optionals (`T??`), including JSON | Checks deciders, exports numeric and length bounds and throws `ValidationError` with a path | Skips both |
| C# | Nested `LeanOption`, including JSON | Checks deciders in constructors, function arguments and JSON, exports numeric and length bounds and throws `ValidationException` with a path | Skips both |
| Elixir | Nested `{:some, value}` and `:none`, including JSON | Checks deciders in constructors, function arguments and JSON, exports numeric and length bounds and raises `Leanfran.ValidationError` with a path | Skips both |
| Kotlin | `T?`, with nested `LeanSome`, including JSON | Checks deciders in constructors, function arguments and JSON, exports numeric and length bounds and throws `ValidationException` with a path | Skips both |
| Dart | `T?`, with nested `LeanSome`, including JSON | Checks deciders in constructors, function arguments and JSON, exports numeric and length bounds and throws `ValidationException` with a path | Skips both |
| Zig | Nested optionals (`??T`), including JSON | Checks deciders of function arguments, in `validate` and in JSON, exports numeric and length bounds and returns `error.Invalid` with a path in `Diagnostics` | Skips both |
| C++ | Nested `std::optional`, including JSON | Checks deciders in constructors, function arguments and JSON, exports numeric and length bounds and throws `leanfran::ValidationError` with `.path()` | Skips both |

## Packaging

[LICENSE](LICENSE) applies to all backends. Cargo inherits its path from the Rust workspace. Hatch includes it in Python wheels and source distributions. The TypeScript `make pack` target copies it into `dist/LICENSE`, and the Clojure and Java JARs include it as `META-INF/LICENSE`. The PHP runtime declares the repository's Apache-2.0 license in its Composer manifest.

Run `make pack` in TypeScript before `npm pack` or `npm publish`, and `clojure -T:build jar` in Clojure to build its JAR. Build Python distributions with `uv build` and Rust crates with `cargo package` inside their backend environments.

PHP applications install the runtime from Packagist with `composer require conao3/leanfran`. The release snapshot places the Composer manifest, runtime, README, license, and any CLI scripts at the root of the read-only mirror `conao3/leanfran-php`. Packagist derives the package version from the mirror's Git tag.

Go applications install the module with `go get github.com/conao3/leanfran-go`. The release snapshot places the module and its license at the root of the read-only mirror `conao3/leanfran-go`. Go resolves versions from the mirror's Git tags.

C applications build the compiler and support files with `nix build .#leanfran`. See the [C guide](docs/c-guide.md) for generating an API and linking it with the Lean toolchain.

Java applications use `io.github.conao3:leanfran-java` from Maven Central at the compiler release version. See the [Java guide](docs/java-guide.md#install) for Maven and Gradle examples. To test a local build, build the runtime JAR with `make build BACKENDS=Java` or install it with `nix develop .#java -c mvn -f langs/Java/pom.xml install`.

Ruby applications use the `leanfran` gem at the compiler version. See [Ruby installation](docs/ruby-guide.md#install) for Bundler and local development. Package the runtime, Prism tools, Lean operation model, README and root license together.

Swift applications link `Leanfran` and optionally `LeanfranTesting` from the matching SwiftPM package. Package `langs/Swift/Package.swift`, `langs/Swift/Sources/` and `langs/Swift/README.md` with the root license. See [Swift installation](docs/swift-guide.md#install).

C# applications use the NuGet package `Leanfran`, which contains the runtime, `Leanfran.Cli` under `tools/net10.0/any/`, the operation model `lean/LeanCSharpLib/CSharp.lean`, `langs/CSharp/README.md` and the root license. Build it with `make -C langs/CSharp cli` and `maint/CSharp/pack.sh <directory>` in `nix develop .#csharp`. `maint/CSharp/test-publish.sh` installs it from a local feed. See [C# installation](docs/csharp-guide.md#install).

Elixir applications use the Hex package `leanfran` at the compiler version. It contains `langs/Elixir/lib` with the operation model `lean/LeanElixirLib/Elixir.lean`, `mix.exs`, `.formatter.exs`, `langs/Elixir/README.md` and the root license. Build it with `maint/Elixir/build-package.sh <directory>` in `nix develop .#elixir`. `maint/Elixir/test-publish.sh` uses the package in new projects. See [Elixir installation](docs/elixir-guide.md#install).

Kotlin applications use `io.github.conao3:leanfran-kotlin` from Maven Central at the compiler release version, which depends on `kotlin-stdlib` and on `leanfran-java` of the same version. The JAR has the runtime, the host commands, the compiler plugin of the translation as an inner JAR, and the root license. Build its contents with `make -C langs/Kotlin jar-bundle` in `nix develop .#kotlin`. `maint/Kotlin/test-publish.sh` checks them and uses the JARs in a new project. See [Kotlin installation](docs/kotlin-guide.md#install).

Dart applications use the `leanfran` package from pub.dev at the compiler release version, with zero runtime or development dependencies. It contains `pubspec.yaml`, `lib/`, `bin/`, `lean/LeanDartLib/Dart.lean`, `README.md`, `CHANGELOG.md`, and the root license. Collect it with `maint/Dart/build-package.sh <directory>` and verify offline with `maint/Dart/test-publish.sh` in `nix develop .#dart`. See [Dart installation](docs/dart-guide.md#install).

Zig applications use the package `leanfran` from the `conao3/leanfran-zig` mirror, by the tag of the compiler version. It contains `build.zig`, `build.zig.zon`, `src/` with the operation model `lean/LeanZigLib/Zig.lean`, `cli/`, `langs/Zig/README.md` and the root license. `maint/Zig/mirror-snapshot.sh <tag> <directory>` builds it in `nix develop .#zig`, and `maint/Zig/test-publish.sh` uses it in a new project. See [Zig installation](docs/zig-guide.md#install).

C++ applications fetch `langs/Cpp` from the release Git tag via CMake `FetchContent` (`SOURCE_SUBDIR langs/Cpp`) or install `libleanfran_cpp.a`, its headers, CMake config files, and `leanfran-cpp.pc` with `cmake --install` for `find_package(leanfran_cpp CONFIG REQUIRED)` and `pkg-config --cflags --libs leanfran-cpp`. `maint/Cpp/test-publish.sh` checks installation, consumption, and `maint/Cpp/bump-version.sh`. See [C++ installation](docs/cpp-guide.md#install).

## Releases

Before starting `Release`, run `CI (macOS)` on `master` with manual dispatch and confirm that the checks of C, C++, Swift, Dart, and Zig pass.

Start the `Release` workflow once per release. It chooses the next version from the version files and the `vX.Y.Z` tags, writes it into every backend, and pushes the release commit `release vX.Y.Z` on the latest `master` together with the `vX.Y.Z` tag in one atomic push. If `master` moved while the version was written, the run reapplies the version changes onto the new `master`, rechecks version consistency, and pushes again. It then runs the shared compiler checks, the SQL and Verilog checks, and every backend's `make check` on the tagged commit and starts `Publish` from the tag once all checks pass. Pull requests may merge while a release runs. A tag whose checks fail stays on `master` without a publish, and the next `Release` takes the following version. `Publish` ends by publishing the GitHub Release for the tag after uploading the prebuilt binaries, so a `vX.Y.Z` tag without a published GitHub Release was not fully published. If a check fails for a runner or network reason, rerun the failed jobs of the same `Release` run with `gh run rerun <run-id> --failed`; that checks the same tag and starts `Publish`. The `release` concurrency group runs one `Release` at a time and queues at most one pending run (a newer queued run replaces an earlier pending one). If publishing to any registry fails, rerun `Publish` with the same tag. It skips versions already published.

`Publish` validates the tag and version manifests first, and checks before any registry job that the four mirror repositories are reachable, that `leanfran` exists on pub.dev, and that the required GitHub environments exist when the token can list them. If pub.dev has no package `leanfran`, `Publish` stops in `validate` before it publishes to any registry. It then distributes the `vX.Y.Z` tag to crates.io, PyPI, npm, Clojars, Packagist, the Go module mirror, Maven Central, RubyGems, the SwiftPM mirror, NuGet, Hex.pm, pub.dev, and the Zig mirror. The compiler records the shared release version in `Leanfran/Version.lean`, and each language package records it in its own files. Generator versions track emitted-code compatibility separately from release versions. `leanfran.manifest.json` and `leanfran.lock` record the generator version and the Lean version of each language. After every registry job succeeds, `Publish` creates a draft GitHub Release for the tag (with GitHub's generated release notes), builds and uploads the prebuilt `leanfran` compiler archives, `install.sh`, and `SHA256SUMS.txt`, and marks the release published once all required assets are present.

For the first release, pub.dev has no package `leanfran`, so `Publish` stops in `validate` after `Release` creates the tag. Publish the first release by hand from the tag as [Dart development](docs/dart-development.md#first-release) describes: run `maint/Dart/build-package.sh /tmp/leanfran-pub` from the tag, run `dart pub publish` in that directory, enable GitHub Actions publishing on pub.dev, and run `Publish` again with the same tag. The environment `pub.dev` must allow deployments from tags that match `v*`.

The PHP Publish job checks the shared tag against `Leanfran/Version.lean`, pushes the snapshot and the same tag to the mirror, then requests and verifies the Packagist update. For the registry and required environment secrets, see the [PHP publishing guide](docs/php-development.md#publishing).

The Go Publish job runs `maint/Go/mirror-snapshot.sh`, which checks the shared tag against `Leanfran/Version.lean` and `leanfran.go`, pushes the snapshot and tag to the mirror, and verifies that Go resolves the tag. See the [Go publishing guide](docs/go-development.md#publishing) for the deployment environment and local consumer check.

The Java Publish job checks the tag against the POM and `Lean.VERSION` and skips versions already on Maven Central. See [Java publishing](docs/java-development.md#publishing) for the release profile, environment secrets and local bundle check.

Use RubyGems trusted publishing for the Ruby gem. Check the tag against `Leanfran::VERSION` and skip versions already published. See [Ruby publishing](docs/ruby-development.md#publishing) for the local installation test and OIDC setup.

For Swift, match the compiler and `Leanfran.version` to the `vX.Y.Z` tag in the read-only `conao3/leanfran-swift` mirror. Verify SwiftPM resolves `X.Y.Z` with the [local mirror check](docs/swift-development.md#publishing).

The NuGet Publish job checks the tag against `Leanfran.csproj` and `LeanfranVersion.Version`, skips a version already on nuget.org, and pushes the package with Trusted Publishing. See [C# publishing](docs/csharp-development.md#publishing) for the policy, the environment secret and the local feed check.

The Hex.pm Publish job checks the tag against `mix.exs` and `Leanfran.Version`, skips a version already on Hex.pm, and publishes with a workload identity. It cannot create the package, so the owner publishes the first release by hand. See [Elixir publishing](docs/elixir-development.md#publishing) for that release, the workload identity and the GitHub environment.

The Kotlin Publish job runs after the Java job, because its POM depends on `leanfran-java` of the same version. It checks the tag against the POM and `Lean.VERSION`, skips a version already on Maven Central, builds the classes and publishes them with the environment `maven-central` of the Java job. See [Kotlin publishing](docs/kotlin-development.md#publishing) for the contents of the artifacts and the local bundle check.

The pub.dev Publish job checks the tag against `pubspec.yaml`, `lib/src/version.dart`, and `CHANGELOG.md`, skips a version already on pub.dev, and dispatches `.github/workflows/publish-dart.yml` on `refs/tags/vX.Y.Z` so pub.dev receives an OIDC token from the tag ref in the `pub.dev` environment. Because pub.dev automated publishing cannot create a new package, the owner publishes the first release by hand. See [Dart publishing](docs/dart-development.md#publishing) for the first release, OIDC setup, and local offline check.

The Zig Publish job checks the tag against `Leanfran/Version.lean`, `build.zig.zon` and `src/version.zig`, pushes the snapshot and the tag to the read-only `conao3/leanfran-zig` mirror, and compares the package hash of the fetched tag with that of the snapshot. See [Zig publishing](docs/zig-development.md#publishing) for the GitHub environment and the local mirror check.

C++ has no external package registry: `Release` updates `GIT_TAG vX.Y.Z` in `langs/Cpp/README.md` and `docs/cpp-guide.md`, and `Publish` verifies the tag installation with `maint/Cpp/test-publish.sh`. See [C++ publishing](docs/cpp-development.md#publishing).
