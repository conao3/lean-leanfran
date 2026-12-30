<p align="center">
  <img src="docs/assets/banner.svg" alt="leanfran: prove in Lean, run in your language" width="100%">
</p>

<p align="center"><strong>Write it in Lean. Prove it in Lean. Run it in your language.</strong></p>

<p align="center">
  <a href="https://github.com/conao3/lean-leanfran/tags"><img src="https://img.shields.io/github/v/tag/conao3/lean-leanfran?sort=semver&amp;label=release" alt="Latest release"></a>
  <a href="https://github.com/conao3/lean-leanfran/actions/workflows/ci.yml"><img src="https://img.shields.io/github/actions/workflow/status/conao3/lean-leanfran/ci.yml?branch=master&amp;label=CI" alt="CI"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-Apache--2.0-blue.svg" alt="License: Apache-2.0"></a>
  <a href="lean-toolchain"><img src="https://img.shields.io/badge/Lean-v4.37.1-0f4c81.svg" alt="Lean v4.37.1"></a>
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
  <a href="#quick-start">Quick start</a> |
  <a href="#supported-languages">Languages</a> |
  <a href="#key-capabilities">Capabilities</a> |
  <a href="#documentation">Docs</a> |
  <a href="#ecosystem">Ecosystem</a> |
  <a href="#development">Development</a>
</p>

# leanfran

Keeping production code aligned with a formal specification usually means maintaining two separate codebases or shipping a heavy proof runtime. `leanfran` embeds Lean 4 definitions, proof-bearing boundary types, and theorems directly inside host source files across 16 languages, checks proofs at build time, and compiles them into native code that runs in production with zero Lean dependency.

<p align="center">
  <img src="docs/assets/architecture.svg" alt="leanfran bidirectional architecture: forward compilation from Lean 4 to 16 languages and reverse host verification with csimp replacement" width="100%">
</p>

## Quick start

Install the prebuilt compiler (Linux and macOS):

```sh
curl -fsSL https://github.com/conao3/lean-leanfran/releases/latest/download/install.sh | sh
```

Embed a Lean specification next to your host code (shown in TypeScript; the same workflow applies to all 16 host languages) and bind a fast implementation with `model(...)`:

```ts
// src/pricing.ts
import { lean } from "leanfran"
import { model } from "leanfran/verify"
import * as pricing from "./_lean/pricing.ts"
import type { Order } from "./_lean/pricing.ts"

export const block = lean("pricing", String.raw`
inductive Discount where
  | none | percent (p : Nat) (h : p ≤ 100) | fixed (amount : Nat)

structure LineItem where qty : Nat; unitPrice : Nat
structure Order where items : List LineItem; discount : Discount

def subtotal (items : List LineItem) : Nat :=
  items.foldl (fun acc i => acc + i.qty * i.unitPrice) 0

def total (o : Order) : Nat :=
  match o.discount with
  | .none => subtotal o.items
  | .percent p _ => subtotal o.items - subtotal o.items * p / 100
  | .fixed a => subtotal o.items - a

theorem total_le (o : Order) : total o ≤ subtotal o.items := by
  unfold total; split <;> omega
`)

export function fastTotal(o: Order): bigint {
  let sub = 0n
  for (const i of o.items) sub += i.qty * i.unitPrice
  if (o.discount.ctor === "none") return sub
  if (o.discount.ctor === "percent") return (sub * (100n - o.discount.p)) / 100n
  return sub - o.discount.amount
}

model(fastTotal, { refines: pricing.total })
```

Run `sync` to verify `total_le` in Lean 4.37.1 and emit native types, runtime validators, and functions, then run `checkModel(fastTotal)` to catch the floor-rounding bug with a shrunk counterexample:

```console
$ leanfran --lang typescript sync
Build completed successfully (8 jobs).
leanfran: 1 blocks checked and generated

$ LEANFRAN_SEED=1 pnpm test
PropertyFailure: src/pricing.ts:fastTotal [refines]: mismatch (seed 1, run 3)
  input: o={ items: [{ qty: 1n, unitPrice: 1n }], discount: { ctor: "percent", p: 1n } }
  expected: 1n, got: 0n
```

Fix `fastTotal`, discharge the proof under `lean/Proofs/`, and run `leanfran --lang typescript check --require proved` to lock the proof in `leanfran.lock` and replace calls via `csimp`. At runtime boundaries, proof fields like `(h : p ≤ 100)` compile into validators:

```ts
pricing.Discount["~standard"].validate({ ctor: "percent", p: 120n })
// => {"issues":[{"message":"Discount.percent.h: p ≤ 100","path":[]}]}
```

## Supported languages

| Language | Package & quick start | Block & model syntax | Boundary & runtime | Guide & samples |
| --- | --- | --- | --- | --- |
| Rust | [crates.io](https://crates.io/crates/leanfran) \| [Quick start](langs/Rust/README.md) | `lean!`, `#[leanfran::model]` | Charon + Aeneas, `wasm32`, Cargo build | [Guide](docs/rust-guide.md) \| [Samples](langs/Rust/samples/README.md) |
| Python | [PyPI](https://pypi.org/project/leanfran/) \| [Quick start](langs/Python/README.md) | `lean(...)`, `@model` | Pydantic v2 models, subtype validators | [Guide](docs/python-guide.md) \| [Samples](langs/Python/samples/README.md) |
| TypeScript | [npm](https://www.npmjs.com/package/leanfran) \| [Quick start](langs/TypeScript/README.md) | `lean(...)`, `model(...)`, `.lean` `import` | Standard Schema / Zod, [unplugin](docs/typescript-guide.md#bundler-plugin-unplugin) bundlers, [TS 7.1 Content Mapper](docs/typescript-guide.md#typescript-71-content-mappers), stateful oracles | [Guide](docs/typescript-guide.md) \| [Samples](langs/TypeScript/samples/README.md) \| [Vite sample](https://github.com/conao3/sample-leanfran-unplugin) |
| Go | [pkg.go.dev](https://pkg.go.dev/github.com/conao3/leanfran-go) \| [Quick start](langs/Go/README.md) | `leanfran.Lean`, `//leanfran:model` | 2-word `rt.V`, RC in-place arrays | [Guide](docs/go-guide.md) \| [Samples](langs/Go/samples/) |
| C | [Git tags](https://github.com/conao3/lean-leanfran/tags) \| [Quick start](langs/C/README.md) | `/* leanfran:lean */`, `LF_MODEL` | Lean C emitter, pkg-config, Make, CMake | [Guide](docs/c-guide.md) \| [Samples](langs/C/samples/) |
| C++ | [Git tags](https://github.com/conao3/lean-leanfran/tags) \| [Quick start](langs/Cpp/README.md) | `LEANFRAN_BLOCK`, `LEANFRAN_MODEL` | Pure C++20 runtime (`leanfran::cpp`), JSON Schema | [Guide](docs/cpp-guide.md) \| [Samples](langs/Cpp/samples/) |
| Clojure | [Clojars](https://clojars.org/io.github.conao3/leanfran) \| [Quick start](langs/Clojure/README.md) | `deflean`, `leanfran.typed/verify` | JVM and [ClojureScript](langs/Clojure/samples/portable) namespaces, Malli, REPL `check!` | [Guide](docs/clojure-guide.md) \| [Samples](langs/Clojure/samples/README.md) |
| Java | [Maven Central](https://central.sonatype.com/artifact/io.github.conao3/leanfran-java) \| [Quick start](langs/Java/README.md) | `@LeanBlock`, `@Model` | JDK 21, records, sealed interfaces, JSON Schema | [Guide](docs/java-guide.md) \| [Samples](langs/Java/samples/) |
| Ruby | [RubyGems](https://rubygems.org/gems/leanfran) \| [Quick start](langs/Ruby/README.md) | `Leanfran.lean`, `model` | Ruby 3.4+, immutable values, JSON Schema, Prism | [Guide](docs/ruby-guide.md) \| [Samples](langs/Ruby/samples/) |
| Swift | [SwiftPM](https://github.com/conao3/leanfran-swift) \| [Quick start](langs/Swift/README.md) | `Leanfran.lean`, `// leanfran:model` | Swift 6+, `Sendable` values, JSON Schema | [Guide](docs/swift-guide.md) \| [Samples](langs/Swift/samples/) |
| C# | [NuGet](https://www.nuget.org/packages/Leanfran) \| [Quick start](langs/CSharp/README.md) | `Lean.Block`, `[LeanModel]` | .NET 10+, sealed records, JSON Schema, Roslyn | [Guide](docs/csharp-guide.md) \| [Samples](langs/CSharp/samples/) |
| Elixir | [Hex.pm](https://hex.pm/packages/leanfran) \| [Quick start](langs/Elixir/README.md) | `lean :name, ~S"""`, `model` | Elixir 1.18+ / OTP 27+, structs, JSON Schema | [Guide](docs/elixir-guide.md) \| [Samples](langs/Elixir/samples/) |
| Kotlin | [Maven Central](https://central.sonatype.com/artifact/io.github.conao3/leanfran-kotlin) \| [Quick start](langs/Kotlin/README.md) | `@LeanBlock`, `@Model` | Kotlin 2.5 / JDK 21+, checked constructors, JSON Schema | [Guide](docs/kotlin-guide.md) \| [Samples](langs/Kotlin/samples/) |
| Dart | [pub.dev](https://pub.dev/packages/leanfran) \| [Quick start](langs/Dart/README.md) | `LeanBlock`, `@LeanModel` | Dart 3.14.3+, sealed classes, strict JSON Schema | [Guide](docs/dart-guide.md) \| [Samples](langs/Dart/samples/) |
| Zig | [Mirror](https://github.com/conao3/leanfran-zig) \| [Quick start](langs/Zig/README.md) | `leanfran.lean`, `// leanfran:model` | Zig 0.17.1, tagged unions, explicit allocators | [Guide](docs/zig-guide.md) \| [Samples](langs/Zig/samples/) |
| PHP | [Packagist](https://packagist.org/packages/conao3/leanfran) \| [Quick start](langs/PHP/README.md) | `#[Lean]`, `#[Model]` | Generated PHP classes, Valinor, JSON Schema | [Guide](docs/php-guide.md) \| [Samples](langs/PHP/samples/README.md) |

### Standalone and synthesis targets

These targets compile proved Lean 4 modules or restricted kernel expressions one-way without a host runtime.

| Target | Quick start & CLI | Output & runtime | Guide & samples |
| --- | --- | --- | --- |
| Emacs Lisp | [Quick start](langs/Elisp/README.md) \| `leanfran --lang elisp` / `leanfran generate` | GNU Emacs 27+ lexical-binding `.el`, bignums, typed `elisp:` externs | [Guide](docs/elisp-guide.md) \| [Samples](langs/Elisp/samples/) |
| WebAssembly | `nix run github:conao3/lean-leanfran#wasm -- build` | `wasm32` binary with ESM and `.d.ts` bindings for Node, browsers, and Workers | [Guide](docs/wasm-guide.md) |
| Verilog-2001 | [Quick start](langs/Verilog/README.md) \| `leanfran --lang verilog` | Synthesizable combinational and sequential RTL (Verilator, Icarus Verilog, Yosys) | [Guide](docs/verilog-guide.md) \| [Samples](langs/Verilog/samples/) |
| PostgreSQL / SQLite SQL | [Quick start](langs/SQL/README.md) \| `leanfran --lang sql` | PostgreSQL `LANGUAGE SQL` functions, SQLite expressions, and `CHECK` constraints | [Guide](docs/sql-guide.md) \| [Samples](langs/SQL/samples/) |
| DynamoDB | [Quick start](langs/DynamoDB/README.md) \| `leanfran --lang dynamodb` | `ConditionExpression` strings and attribute/value JSON for atomic conditional writes | [Guide](docs/dynamodb-guide.md) \| [Samples](langs/DynamoDB/samples/) |

## Key capabilities

- **Proved modules without a Lean runtime**: Compile pure Lean 4 logic and theorems into native source files; proofs are kernel-checked at build time and erased.
- **Boundary validation from proof fields**: Structures, inductive types, and proof fields generate runtime validators (Standard Schema, Pydantic v2, Malli, Valinor, or JSON Schema).
- **Bidirectional host verification with `csimp`**: Translate host functions to Lean, shrink bugs with seeded random tests, prove obligations under `lean/Proofs/`, and emit `csimp` replacements for native speed.
- **AI coding agent integration**: Install official [Agent Skills](skills/) (`npx skills add conao3/lean-leanfran`) or run the stdio MCP server (`npx -y leanfran mcp`).

## Documentation

- [CLI, installation & trust model](docs/reference.md): Per-language install steps, `sync`/`check`/`status`/`generate` commands, exit codes, and trusted computing base.
- [Generate from `leanfran.toml`](docs/generate-guide.md): Share standalone Lake modules across languages.
- [Adding a language](docs/add-language.md) & [CONTRIBUTING.md](CONTRIBUTING.md): Backend development guides and release workflow.

## Ecosystem

- [leanassay](https://github.com/conao3/lean-leanassay): Mutation testing for Lean theorems (`#assay`).
- [leangage](https://github.com/conao3/lean-leangage): Web services with a Lean-proved core compiled to Rust, Python, and Go.
- [ritsuryo](https://github.com/conao3/lean-ritsuryo): Japanese statutory computation formalized and proved in Lean 4.
- [leansail](https://github.com/conao3/rust-leansail) | [leanwake](https://github.com/conao3/rust-leanwake) | [leanwisp](https://github.com/conao3/rust-leanwisp) | [leankeel](https://github.com/conao3/rust-leankeel) | [leansplice](https://github.com/conao3/lean-leansplice): Lean 4 LSP host, profiler, formatter, linter, and verified diff library.

## Development

```sh
nix develop
make check
make check BACKENDS=Python
```

## License

[Apache-2.0](LICENSE)
