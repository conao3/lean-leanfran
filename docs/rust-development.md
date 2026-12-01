# Rust development

Paths in this guide are relative to `langs/Rust/`.

## Layout

- `LeanRust/` and `LeanRust/Cli.lean`: Lean IR emitter and compiler CLI. `LeanRust/Embed.lean` has the `Backend` of `leanfran --lang rust sync`.
- `crates/leanfran-runtime/`: runtime and C-symbol externs.
- `crates/leanfran-build/`: embedding, generation and verification.
- `crates/leanfran-macros/`: host-language macros.
- `crates/leanfran/`: public API.
- `crates/cargo-leanfran/`: Cargo CLI. The compiler runs `cargo leanfran scan` (`src/scan.rs`), which prints the `lean!` blocks with the cache keys of the build script.
- `tests/`, `LeanRustTest/`, `samples/`: host tests, native oracles and examples.

## Conventions

- Raise `generatorVersion` in `LeanRust/Cli.lean` and `GENERATOR_VERSION` in `crates/leanfran-build/src/lib.rs` together when the generated code changes. The caches and `LeanRustGen/` files of the samples hold it in their first line.
- `make gen-externs` regenerates the extern table.
- `OTHER_LIBRARIES` in `crates/leanfran-build/src/gen.rs` lists the Lean libraries of the other languages, whose proofs `cargo leanfran check` skips. `crates/leanfran-build/tests/gen.rs` compares it with `languages` of `../../Leanfran/Config.lean`.

## Testing

Build the shared compiler with `lake --dir ../.. build leanfran` and run `../../.lake/build/bin/leanfran --lang rust --help`. Install it on your PATH with `nix profile install 'github:conao3/lean-leanfran#leanfran'`.

Inside `nix develop ../..#rust` (elan, Rust, cargo-nextest):

```
make check
```

runs the format check, clippy, the diff tests against Lean's C backend (`../../maint/Rust/test-diff.sh`), the
public API tests (`../../maint/Rust/test-public.sh`), the runtime and build tests, the `lean!` tests
(`tests/embed/test.sh`, and `tests/embed/sync.sh` for `leanfran --lang rust sync`), the tests of `tests/verify` and the samples, the project files with the real
`cargo leanfran` (`tests/project`), and builds the runtime for
`wasm32-unknown-unknown` and runs `tests/wasm` in node, all without Charon or Mathlib.

```
make check-verify
```

extracts and checks the proofs again: `tests/verify/test.sh` (extraction reproduces the
committed files; stale states, `require = "proved"`, wrong specs and a wrong implementation on
copies in `test-out/verify/`) and `make verify` of the samples. It needs Mathlib: the Lean
packages of the repository share `.lake-aeneas/packages/` (7.9 GB, git-ignored), filled by
`make aeneas-packages`.

See the [backend README](../langs/Rust/README.md) for supported features and examples.

## Publishing

The `Release` and `Publish` workflows release every backend under one version, as [CONTRIBUTING.md](../CONTRIBUTING.md#releases) describes. `../../maint/Rust/bump-version.sh` writes the version to the crates, `README.md` and `../../docs/rust-guide.md`, and the `Publish` job publishes the crates to crates.io with trusted publishing.
