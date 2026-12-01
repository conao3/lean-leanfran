# Rust development

Paths in this guide are relative to `langs/Rust/`.

## Layout

- `LeanRust/` and `LeanRust/Cli.lean`: Lean IR emitter and compiler CLI. `LeanRust/Embed.lean` has the `Backend` of `leanfran --lang rust sync`, `check` and `status`.
- `crates/leanfran-runtime/`: runtime and C-symbol externs.
- `crates/leanfran-build/`: the build script (the copy of the cache and its keys), and the syntax of `lean!` and `#[leanfran::model]`, which the macros and `cargo-leanfran` share.
- `crates/leanfran-macros/`: host-language macros.
- `crates/leanfran/`: public API.
- `crates/cargo-leanfran/`: the commands `scan` (`src/scan.rs`, the `lean!` blocks with the cache keys of the build script, and the functions) and `translate` (`src/translate.rs`, Charon and Aeneas) that the compiler runs. `src/gen.rs` reads the output of Aeneas and writes the obligations.
- `tests/`, `LeanRustTest/`, `samples/`: host tests, native oracles and examples.

## Conventions

- Raise `generatorVersion` in `LeanRust/Cli.lean` and `GENERATOR_VERSION` in `crates/leanfran-build/src/lib.rs` together when the generated code changes. The caches of the samples hold it in their first line.
- `make gen-externs` regenerates the extern table.
- The cache key of a block has only what the build script reads: the name of the crate, the file, the name, the imports and the source of the block, the keys of the blocks in `uses`, and `GENERATOR_VERSION`. Other changes rewrite the file of the same key in `sync`.
- The model of a function of `#[leanfran::opaque]` is a block `<crate>::<function> [opaque]` in the output of `scan`, whose Lean file only imports the model.
- `translate` sets `LEANFRAN_EXTRACTING=1` for Charon: the build script does not stop at a block without code, and the macros expand to the bare items.

## Testing

Build the shared compiler with `lake --dir ../.. build leanfran` and run `../../.lake/build/bin/leanfran --lang rust --help`. Install it on your PATH with `nix profile install 'github:conao3/lean-leanfran#leanfran'`.

Inside `nix develop ../..#rust` (elan, Rust, cargo-nextest):

```
make check
```

runs the format check, clippy, the diff tests against Lean's C backend (`../../maint/Rust/test-diff.sh`), the
public API tests (`../../maint/Rust/test-public.sh`), the tests of the crates, the `lean!` tests
(`tests/embed/test.sh` for the build, and `tests/embed/sync.sh` for `leanfran --lang rust sync`), the
tests of `tests/verify` and the samples, a project of Rust and C (`tests/project`), the theorems of
the blocks (`../../maint/test-theorems.sh`), and builds the runtime for
`wasm32-unknown-unknown` and runs `tests/wasm` in node, all without Charon or Mathlib.

```
make check-verify
```

translates the functions and checks the proofs again: `tests/verify/test.sh` (`check` reproduces the
committed files; stale states, `require = "proved"`, wrong specs and a wrong implementation on
copies in `test-out/verify/`) and `make verify` of the samples. It needs Mathlib: `packages-dir` of
the `leanfran.toml` files shares `.lake-aeneas/packages/` (7.9 GB, git-ignored), which the first
`sync` fills.

See the [backend README](../langs/Rust/README.md) for supported features and examples.

## Publishing

The `Release` and `Publish` workflows release every backend under one version, as [CONTRIBUTING.md](../CONTRIBUTING.md#releases) describes. `../../maint/Rust/bump-version.sh` writes the version to the crates, `README.md` and `../../docs/rust-guide.md`, and the `Publish` job publishes the crates to crates.io with trusted publishing.
