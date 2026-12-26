<p align="center">
  <img src="docs/assets/banner.svg" alt="leanfran: prove in Lean, run in your language" width="100%">
</p>

<p align="center"><strong>Write it in Lean. Prove it in Lean. Run it in your language.</strong></p>

<p align="center">
  <a href="https://github.com/conao3/lean-leanfran/tags"><img src="https://img.shields.io/github/v/tag/conao3/lean-leanfran?sort=semver&amp;label=release" alt="Latest release"></a>
  <a href="https://github.com/conao3/lean-leanfran/actions/workflows/ci.yml"><img src="https://github.com/conao3/lean-leanfran/actions/workflows/ci.yml/badge.svg?branch=master" alt="CI"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-Apache--2.0-blue.svg" alt="License: Apache-2.0"></a>
  <a href="lean-toolchain"><img src="https://img.shields.io/badge/Lean-v4.35.0-0f4c81.svg" alt="Lean v4.35.0"></a>
  <a href="https://github.com/conao3/lean-leanfran/stargazers"><img src="https://img.shields.io/github/stars/conao3/lean-leanfran?style=flat" alt="GitHub stars"></a>
</p>

<p align="center">
  <a href="https://crates.io/crates/leanfran"><img src="https://img.shields.io/crates/v/leanfran?label=Rust" alt="Rust on crates.io"></a>
  <a href="https://pypi.org/project/leanfran/"><img src="https://img.shields.io/pypi/v/leanfran?label=Python" alt="Python on PyPI"></a>
  <a href="https://www.npmjs.com/package/leanfran"><img src="https://img.shields.io/npm/v/leanfran?label=TypeScript" alt="TypeScript on npm"></a>
  <a href="https://clojars.org/io.github.conao3/leanfran"><img src="https://img.shields.io/clojars/v/io.github.conao3/leanfran.svg?label=Clojure" alt="Clojure on Clojars"></a>
  <a href="https://packagist.org/packages/conao3/leanfran"><img src="https://img.shields.io/packagist/v/conao3/leanfran?label=PHP" alt="PHP on Packagist"></a>
  <a href="https://pkg.go.dev/github.com/conao3/leanfran-go"><img src="https://pkg.go.dev/badge/github.com/conao3/leanfran-go.svg" alt="Go on pkg.go.dev"></a>
  <a href="https://central.sonatype.com/artifact/io.github.conao3/leanfran-java"><img src="https://img.shields.io/maven-central/v/io.github.conao3/leanfran-java?label=Java" alt="Java on Maven Central"></a>
  <a href="https://rubygems.org/gems/leanfran"><img src="https://img.shields.io/gem/v/leanfran?label=Ruby" alt="Ruby on RubyGems"></a>
  <a href="https://github.com/conao3/leanfran-swift"><img src="https://img.shields.io/github/v/tag/conao3/leanfran-swift?sort=semver&amp;label=Swift" alt="Swift on SwiftPM"></a>
  <a href="https://www.nuget.org/packages/Leanfran"><img src="https://img.shields.io/nuget/v/Leanfran?label=C%23" alt="C# on NuGet"></a>
  <a href="https://hex.pm/packages/leanfran"><img src="https://img.shields.io/hexpm/v/leanfran?label=Elixir" alt="Elixir on Hex.pm"></a>
  <a href="https://central.sonatype.com/artifact/io.github.conao3/leanfran-kotlin"><img src="https://img.shields.io/maven-central/v/io.github.conao3/leanfran-kotlin?label=Kotlin" alt="Kotlin on Maven Central"></a>
  <a href="https://pub.dev/packages/leanfran"><img src="https://img.shields.io/pub/v/leanfran?label=Dart" alt="Dart on pub.dev"></a>
  <a href="https://github.com/conao3/leanfran-zig"><img src="https://img.shields.io/badge/Zig-package-F7A41D?logo=zig&amp;logoColor=white" alt="Zig package on GitHub"></a>
  <a href="langs/C/README.md"><img src="https://img.shields.io/github/v/tag/conao3/lean-leanfran?sort=semver&amp;label=C" alt="C from Git tags"></a>
  <a href="langs/Cpp/README.md"><img src="https://img.shields.io/github/v/tag/conao3/lean-leanfran?sort=semver&amp;label=C%2B%2B" alt="C++ from Git tags"></a>
</p>

<p align="center">
  <a href="#quick-look">Quick look</a> |
  <a href="#supported-languages">Languages</a> |
  <a href="#use-with-ai-coding-agents">AI Agents</a> |
  <a href="#what-is-proved-vs-what-is-trusted">Trust model</a> |
  <a href="#get-started">Get started</a> |
  <a href="#ecosystem">Ecosystem</a> |
  <a href="#contribution">Contribution</a>
</p>

# leanfran

leanfran brings Lean 4 to Rust, Python, TypeScript, Clojure, PHP, Go, C, Java, Ruby, Swift, C#, Elixir, Kotlin, Dart, Zig, and C++. Embed Lean definitions, proof-bearing boundary types, and theorems directly in host source files and compile them to your language. All sixteen backends can also verify host-language implementations against Lean specifications. Lean checks proofs at build time and erases them; the generated code runs in production without Lean installed.

[Emacs Lisp](docs/elisp-guide.md) is the seventeenth host language. It generates standalone files for Emacs 27+ and calls host functions through typed externs.

Three more targets compile Lean without a host-language package:

- The [WebAssembly target](docs/wasm-guide.md) builds pure Lean functions for Node, browsers, and module Workers. It generates an ES module and TypeScript declarations with exact integers, Unicode strings, and typed arrays. Run `nix run github:conao3/lean-leanfran#wasm -- build --help` for the options.
- The [Verilog target](docs/verilog-guide.md) compiles pure Lean functions on fixed-width values into synthesizable combinational or clocked Verilog-2001 modules. Prove a function with `bv_decide`, then compare the module with a C reference model from the same definition. See the [quick start](langs/Verilog/README.md).
- The [SQL target](docs/sql-guide.md) compiles pure Lean functions on booleans, signed integers, strings, options, and input structures into PostgreSQL `LANGUAGE SQL` functions and SQLite scalar expressions or `CHECK` constraints. Prove domain rules in Lean, then enforce the same logic inside the database. See the [quick start](langs/SQL/README.md).

The name `leanfran` comes from *lingua franca* (a common language), shortened from *leanfranca* to reflect using Lean types and specifications as a common language across host languages.

<p align="center">
  <img src="docs/assets/architecture.svg" alt="leanfran bidirectional architecture: forward compilation from Lean 4 to 16 languages and reverse host verification with csimp replacement" width="100%">
</p>

## Quick look

Install the prebuilt compiler (Linux and macOS) and optional Agent Skills:

```console
$ curl -fsSL https://github.com/conao3/lean-leanfran/releases/latest/download/install.sh | sh
$ npx skills add conao3/lean-leanfran
```

### 1. Embed a Lean specification and bind a host implementation

In TypeScript (and with the same workflow in Rust, Python, Clojure, PHP, Go, C, Java, Ruby, Swift, C#, Elixir, Kotlin, Dart, Zig, and C++), define proof-bearing types and theorems next to your host code, then bind a fast implementation with `model(...)`:

```ts
// src/pricing.ts
import { lean } from "leanfran"
import { model } from "leanfran/verify"
import * as pricing from "./_lean/pricing.ts"
import type { Order } from "./_lean/pricing.ts"

export const block = lean(
  "pricing",
  String.raw`
inductive Discount where
  | none
  | percent (p : Nat) (h : p ≤ 100)
  | fixed (amount : Nat)

structure LineItem where
  qty : Nat
  unitPrice : Nat

structure Order where
  items : List LineItem
  discount : Discount

def subtotal (items : List LineItem) : Nat :=
  items.foldl (fun acc i => acc + i.qty * i.unitPrice) 0

def total (o : Order) : Nat :=
  match o.discount with
  | .none => subtotal o.items
  | .percent p _ => subtotal o.items - subtotal o.items * p / 100
  | .fixed a => subtotal o.items - a

theorem total_le (o : Order) : total o ≤ subtotal o.items := by
  unfold total; split <;> omega
`,
)

export function fastTotal(o: Order): bigint {
  let sub = 0n
  for (const i of o.items) sub += i.qty * i.unitPrice
  if (o.discount.ctor === "none") return sub
  if (o.discount.ctor === "percent") return (sub * (100n - o.discount.p)) / 100n
  return sub - o.discount.amount
}

model(fastTotal, { refines: pricing.total })
```

### 2. Sync proofs and catch host bugs with shrunk counterexamples

`sync` verifies `total_le` in Lean 4.35.0 and emits native TypeScript types, Standard Schema validators, and functions:

```console
$ leanfran --lang typescript sync
info: leanfran-workspace: no previous manifest, creating one from scratch
✔ [2/8] Built LeanTsModels (299ms)
✔ [4/8] Built LeanTsEmbed.pricing.pricing (441ms)
✔ [5/8] Built LeanTsCsimp (226ms)
✔ [7/8] Built LeanTsEmbed (209ms)
Build completed successfully (8 jobs).
leanfran: 1 blocks checked and generated
```

Running `await checkModel(fastTotal)` with `LEANFRAN_SEED=1` immediately catches the floor-rounding mismatch and shrinks it to the smallest counterexample:

```console
PropertyFailure: src/pricing.ts:fastTotal [refines]: mismatch (seed 1, run 3)
  input: o={ items: [{ qty: 1n, unitPrice: 1n }], discount: { ctor: "percent", p: 1n } }
  expected: 1n, got: 0n
```

Fix `fastTotal`, prove the refinement obligation in `lean/Proofs/`, and run `leanfran --lang typescript check --require proved`. Once proved, `leanfran` records the proof in `leanfran.lock` and emits a `csimp` replacement so generated code calls `fastTotal` directly at native speed.

### 3. Enforce proof assumptions at runtime boundaries

The proof field `(h : p ≤ 100)` compiles into a runtime validator (Standard Schema in TypeScript, Pydantic in Python, Malli in Clojure, Valinor in PHP, and JSON Schema with checked constructors in Java, Ruby, Swift, C#, Elixir, Kotlin, Dart, and C++, and JSON Schema with `leanfran.validate` in Zig):

```ts
pricing.Discount["~standard"].validate({ ctor: "percent", p: 120n })
// => {"issues":[{"message":"Discount.percent.h: p ≤ 100","path":[]}]}
```

All outputs above were captured directly from release `v0.27.1` with Lean 4.35.0.

## Supported languages

| Language | Package & quick start | Block & model syntax | Boundary & runtime | Full guide & samples |
| --- | --- | --- | --- | --- |
| Rust | [crates.io](https://crates.io/crates/leanfran) \| [Quick start](langs/Rust/README.md) | `lean!`, `#[leanfran::model]` | Charon + Aeneas, `wasm32`, Cargo build | [Guide](docs/rust-guide.md) \| [Samples](langs/Rust/samples/README.md) |
| Python | [PyPI](https://pypi.org/project/leanfran/) \| [Quick start](langs/Python/README.md) | `lean(...)`, `@model` | Pydantic v2 models, subtype validators | [Guide](docs/python-guide.md) \| [Samples](langs/Python/samples/README.md) |
| TypeScript | [npm](https://www.npmjs.com/package/leanfran) \| [Quick start](langs/TypeScript/README.md) | `lean(...)`, `model(...)` | Standard Schema / Zod, stateful oracles | [Guide](docs/typescript-guide.md) \| [Samples](langs/TypeScript/samples/README.md) |
| Go | [pkg.go.dev](https://pkg.go.dev/github.com/conao3/leanfran-go) \| [Quick start](langs/Go/README.md) | `leanfran.Lean`, `//leanfran:model` | 2-word `rt.V`, RC in-place arrays | [Guide](docs/go-guide.md) \| [Samples](langs/Go/samples/) |
| C | [Git tags](https://github.com/conao3/lean-leanfran/tags) \| [Quick start](langs/C/README.md) | `/* leanfran:lean */`, `LF_MODEL` | Lean C emitter, pkg-config, Make, CMake | [Guide](docs/c-guide.md) \| [Samples](langs/C/samples/) |
| C++ | [Git tags](https://github.com/conao3/lean-leanfran/tags) \| [Quick start](langs/Cpp/README.md) | `LEANFRAN_BLOCK`, `LEANFRAN_MODEL` | Pure C++20 runtime (`leanfran::cpp`), JSON Schema, CMake / Make / pkg-config | [Guide](docs/cpp-guide.md) \| [Samples](langs/Cpp/samples/) |
| Clojure | [Clojars](https://clojars.org/io.github.conao3/leanfran) \| [Quick start](langs/Clojure/README.md) | `deflean`, `leanfran.typed/verify` | JVM namespaces, Malli, REPL `check!` | [Guide](docs/clojure-guide.md) \| [Samples](langs/Clojure/samples/README.md) |
| Java | [Maven Central](https://central.sonatype.com/artifact/io.github.conao3/leanfran-java) \| [Quick start](langs/Java/README.md) | `@LeanBlock`, `@Model` | JDK 21, records, sealed interfaces, validated JSON, immutable bytes, IO, host-function verification | [Guide](docs/java-guide.md) \| [Samples](langs/Java/samples/) |
| Ruby | [RubyGems](https://rubygems.org/gems/leanfran) \| [Quick start](langs/Ruby/README.md) | `Leanfran.lean`, `model` | Ruby 3.4+, immutable values, JSON Schema, IO, Prism models | [Guide](docs/ruby-guide.md) \| [Samples](langs/Ruby/samples/) |
| Swift | [SwiftPM](https://github.com/conao3/leanfran-swift) \| [Quick start](langs/Swift/README.md) | `Leanfran.lean`, `// leanfran:model` | Swift 6+, `Sendable` values, JSON Schema, IO | [Guide](docs/swift-guide.md) \| [Samples](langs/Swift/samples/) |
| C# | [NuGet](https://www.nuget.org/packages/Leanfran) \| [Quick start](langs/CSharp/README.md) | `Lean.Block`, `[LeanModel]` | .NET 10+, sealed records, JSON Schema, IO, Roslyn models | [Guide](docs/csharp-guide.md) \| [Samples](langs/CSharp/samples/) |
| Elixir | [Hex.pm](https://hex.pm/packages/leanfran) \| [Quick start](langs/Elixir/README.md) | `lean :name, ~S"""`, `model` | Elixir 1.18+ on OTP 27+, structs, JSON Schema, IO, AST models | [Guide](docs/elixir-guide.md) \| [Samples](langs/Elixir/samples/) |
| Kotlin | [Maven Central](https://central.sonatype.com/artifact/io.github.conao3/leanfran-kotlin) \| [Quick start](langs/Kotlin/README.md) | `@LeanBlock`, `@Model` | Kotlin 2.5 on JDK 21+, classes with checked constructors, sealed interfaces, JSON Schema, IO, compiler-resolved models | [Guide](docs/kotlin-guide.md) \| [Samples](langs/Kotlin/samples/) |
| Dart | [pub.dev](https://pub.dev/packages/leanfran) \| [Quick start](langs/Dart/README.md) | `LeanBlock`, `@LeanModel` | Dart 3.14.3+ (64-bit native VM), sealed classes, strict JSON and JSON Schema, IO, closed-subset models | [Guide](docs/dart-guide.md) \| [Samples](langs/Dart/samples/) |
| Zig | [Mirror](https://github.com/conao3/leanfran-zig) \| [Quick start](langs/Zig/README.md) | `leanfran.lean`, `// leanfran:model` | Zig 0.17.1, structs and tagged unions, explicit allocators, JSON Schema, IO, `std.zig.Ast` models | [Guide](docs/zig-guide.md) \| [Samples](langs/Zig/samples/) |
| PHP | [Packagist](https://packagist.org/packages/conao3/leanfran) \| [Quick start](langs/PHP/README.md) | `#[Lean]`, `#[Model]` | Generated PHP classes, Valinor, JSON Schema | [Guide](docs/php-guide.md) \| [Samples](langs/PHP/samples/README.md) |

## Documentation

| Task | Guide |
| --- | --- |
| Embed Lean blocks and verify host functions | [Rust](docs/rust-guide.md), [Python](docs/python-guide.md), [TypeScript](docs/typescript-guide.md), [Clojure](docs/clojure-guide.md), [PHP](docs/php-guide.md), [Go](docs/go-guide.md), [C](docs/c-guide.md), [Java](docs/java-guide.md), [Ruby](docs/ruby-guide.md), [Swift](docs/swift-guide.md), [C#](docs/csharp-guide.md), [Elixir](docs/elixir-guide.md), [Kotlin](docs/kotlin-guide.md), [Dart](docs/dart-guide.md), [Zig](docs/zig-guide.md), [C++](docs/cpp-guide.md) |
| Share Lake modules across languages | [Generate from the project file](docs/generate-guide.md) |
| Build for Wasm, hardware, or SQL | [WebAssembly target](docs/wasm-guide.md), [Verilog target](docs/verilog-guide.md), [SQL target](docs/sql-guide.md) |
| Develop a backend | [Backend development guides](CONTRIBUTING.md#backend-development), [Adding a language](docs/add-language.md) |

## What you can build

- **Proved Lean modules in your application.** Write pure core logic and correctness theorems once in Lean 4, compile them to native source files, and call them with zero Lean dependency at runtime.
- **Validated data at the boundary.** Lean structures, inductive types, and proof fields compile into runtime validators so invariants assumed by proofs are enforced on untrusted inputs.
- **Verified host functions with `csimp` replacement.** Translate supported Rust, Python, TypeScript, Clojure, PHP, Go, C, Java, Ruby, Swift, C#, Elixir, Kotlin, Dart, Zig, or C++ functions to Lean, shrink bugs with deterministic random tests, prove obligations under `lean/Proofs/`, and let generated code call the proved native implementation directly.

## Use with AI coding agents

leanfran ships official [Agent Skills](skills/) and a lightweight stdio MCP server for Claude Code, Cursor, Codex, and other coding agents:

```sh
# Install skills (leanfran-verify and leanfran-embed)
npx skills add conao3/lean-leanfran

# Or run the stdio MCP server (exposes leanfran_doctor, leanfran_status, leanfran_sync, leanfran_check, leanfran_counterexample)
npx -y leanfran mcp
```

The `leanfran-verify` skill enforces a five-step verification loop: embed the specification, sync with host-file line diagnostics, shrink bugs via `LEANFRAN_RUNS` / `LEANFRAN_SEED`, discharge proofs under `leanfran check --require proved` with [leankeel](https://github.com/conao3/rust-leankeel) proof-hygiene checks in CI, and audit theorem strength against broken implementations with [lean-leanassay](https://github.com/conao3/lean-leanassay).

## What is proved vs. what is trusted

Every formal tool has a trusted computing base (TCB). leanfran keeps the boundary explicit:

| Layer | Status | How leanfran checks it |
| --- | --- | --- |
| Lean 4 definitions & theorems | **Kernel-checked** | Verified by Lean 4.35.0 during `sync` and `check`; `sorry` rejected under `--require proved`. |
| Code emitters & host runtimes | **Trusted (TCB)** | Continuously differential-tested and fuzzed against Lean's native C backend across the backends, with native-oracle comparisons for Java, Ruby, Swift, C#, Elixir, Kotlin, Dart, Zig, and C++. |
| Host-to-Lean translators | **Trusted (TCB)** | Cross-checked by seeded random model tests with counterexample shrinking (plus ASan in C, UBSan in C++, and Charon/Aeneas in Rust). |
| Calling contract & subset limits | **Documented** | Listed per backend in each language guide (for example [C proof scope](docs/c-guide.md#c-subset-and-proof-scope) and [Go proof scope](docs/go-guide.md#go-subset-and-proof-scope)). |

`sync`, `check` and `status` read the sources of the project. Treat a project as trusted code before running them: the scans of Python (`import` of the modules), TypeScript (`import` of the modules), Clojure (`require` of the namespaces) and PHP (the Composer autoloader and reflection) load the project's code, and Rust's `check` translates the models with Charon, which builds the crate with Cargo and so runs its build scripts and procedural macros. The scans of Go, C, C++, Java, Ruby, Swift, C#, Elixir, Kotlin, Dart and Zig read the syntax and run no code of the project. The model tests of every language run the functions they test.

## Get started

Install the compiler (`leanfran`) and Lean 4.35.0 (`lean` and `lake` on `PATH`):

- **Prebuilt binaries (Linux x86_64/arm64, macOS arm64/x86_64):**
  ```sh
  curl -fsSL https://github.com/conao3/lean-leanfran/releases/latest/download/install.sh | sh
  ```
- **Python and TypeScript automatic bootstrap:** `uv add leanfran` or `pnpm add leanfran` provides a `leanfran` CLI wrapper (`leanfran setup`, `leanfran doctor`, and automatic verified binary caching on first run; set `LEANFRAN_NO_AUTO_INSTALL=1` to opt out).
- **Nix:** `nix profile install 'github:conao3/lean-leanfran/v<version>#leanfran'` (`#rust` bundles `cargo-leanfran` and Aeneas).
- **From source:** check out a release tag and run `lake build leanfran` (Rust crates require Rust 1.88; `cargo-leanfran` requires Rust 1.89).
- **Java 21:** Use [Maven or Gradle](docs/java-guide.md#install) with `io.github.conao3:leanfran-java` from Maven Central at the compiler release version. To build from source, run `make build BACKENDS=Java` and set `LEANFRAN_JAVA_CLASSPATH` to the absolute path of `langs/Java/test-out/leanfran-java.jar`.
- **Ruby 3.4+:** Install the matching runtime with `gem install leanfran -v <version>`. See [Ruby installation](docs/ruby-guide.md#install) for Bundler and local builds.
- **Swift 6.0+:** Add the `Leanfran` product from `leanfran-swift` to your SwiftPM target. See [Swift installation](docs/swift-guide.md#install) for the matching version and local path.
- **C# (.NET 10 SDK+):** Add the matching package with `dotnet add package Leanfran --version <version>`. See [C# installation](docs/csharp-guide.md#install) for local builds.
- **Elixir 1.18+ (OTP 27+):** Add `{:leanfran, "<version>"}` to the dependencies in `mix.exs`, then run `mix deps.get` and `mix deps.compile leanfran`. See [Elixir installation](docs/elixir-guide.md#install) for source checkouts.
- **Kotlin 2.5 (JDK 21+):** Use [Gradle or Maven](docs/kotlin-guide.md#install) with `io.github.conao3:leanfran-kotlin` from Maven Central at the compiler release version. To build from source, run `nix develop .#kotlin -c make -C langs/Kotlin jar-bundle` and set `LEANFRAN_KOTLIN_CLASSPATH` to the absolute paths of `leanfran-kotlin.jar` and `leanfran-java.jar` in `langs/Kotlin/test-out/`, separated by `:`.
- **Dart 3.14.3+ (64-bit native VM):** Add `leanfran` from pub.dev with `dart pub add leanfran:<version>`. See [Dart installation](docs/dart-guide.md#install) for source checkouts.
- **Zig 0.17.1:** Run `zig fetch --save git+https://github.com/conao3/leanfran-zig#v<version>` and call `setup` of the package in `build.zig`. See [Zig installation](docs/zig-guide.md#install) for `build.zig` and source checkouts.
- **C++20 (GCC 14+ or Clang 17+):** Fetch `leanfran::cpp` with CMake `FetchContent` (`SOURCE_SUBDIR langs/Cpp`), or install with `cmake --install` for `find_package(leanfran_cpp CONFIG REQUIRED)` and `pkg-config --cflags --libs leanfran-cpp`. See [C++ installation](docs/cpp-guide.md#install).

Match the compiler release and the host package release.

### Commands and project file

| Command | Effect |
| --- | --- |
| `leanfran --lang <lang> sync` | Builds embedded Lean blocks with Lake, generates host files, and writes `leanfran.manifest.json`. |
| `leanfran --lang <lang> check` | Runs `sync`, translates bound host functions, checks proofs, emits `csimp` replacements, and writes `leanfran.lock`. |
| `leanfran --lang <lang> status` | Checks sources against `leanfran.manifest.json`, generated files, and `leanfran.lock` without Lean or Lake (`--output json` supported). |
| `leanfran generate` | Compiles standalone Lake modules declared in `[[generate]]` tables of `leanfran.toml` across multiple languages. |
| `leanfran config check` | Validates `leanfran.toml` without Lake or host-language tools (`--output json` supported). |

Omit `--lang` on `sync`, `check`, or `status` to run across every `[embed.<language>]` table in `leanfran.toml` (see the [generate guide](docs/generate-guide.md#settings-of-sync-check-and-status)). Commit generated files, `leanfran.manifest.json`, `leanfran.lock`, and `.leanfran/.gitignore` (C keeps its generated output directory out of git because link settings store absolute paths).

Exit codes: `0` success, `1` stale/missing/unproved/failed obligation, `252` invalid CLI arguments, `254` Lean or project error (reported at host `<file>:<line>:<column>`), `255` missing tool or compiler/package version mismatch.

## Ecosystem

Related Lean 4 tools and projects built with or alongside leanfran:

- [conao3/lean-leanassay](https://github.com/conao3/lean-leanassay): Mutation testing for Lean theorems (`#assay`) to catch weak specifications that broken implementations still satisfy.
- [conao3/lean-leangage](https://github.com/conao3/lean-leangage): Web services whose core is one pure function proved in Lean 4 and compiled to Rust, Python, and Go.
- [conao3/lean-ritsuryo](https://github.com/conao3/lean-ritsuryo): Japanese statutory computation formalized and proved in Lean 4.
- [conao3/lean-todo-app](https://github.com/conao3/lean-todo-app): Full-stack Todo app with a Lean 4 verified state-transition core and TanStack Start + React frontend.
- [conao3/rust-leansail](https://github.com/conao3/rust-leansail) | [conao3/rust-leanwake](https://github.com/conao3/rust-leanwake) | [conao3/rust-leanwisp](https://github.com/conao3/rust-leanwisp) | [conao3/rust-leankeel](https://github.com/conao3/rust-leankeel) | [conao3/lean-leansplice](https://github.com/conao3/lean-leansplice): Lean 4 LSP host, proof profiler, formatter, auto-fixing linter, and verified unified-diff library.

## Contribution

New language backends are welcome. Follow [docs/add-language.md](docs/add-language.md), or ask a coding agent:

```text
Read docs/add-language.md and add support for <LANGUAGE> to leanfran.
```

### Development

The repository uses a shared Nix environment and pinned `lean-toolchain`:

```sh
nix develop
make check
make check BACKENDS=Python
```

See [CONTRIBUTING.md](CONTRIBUTING.md) for build targets, formatting, packaging, and coordinated releases.

## License

[Apache-2.0](LICENSE).
