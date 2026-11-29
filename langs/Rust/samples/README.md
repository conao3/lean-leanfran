# Samples

Programs built with leanfran, each small enough to read in one sitting. Every directory is a
crate of the repository's cargo workspace that depends on `leanfran` by path, with its own
README and a `make test` that the repository's `make check` runs. Run the samples inside
`nix develop` of the repository root.

[`steps/`](steps) introduces the features one crate at a time, from a first `lean!` block to a
generic verified function; start there. The samples below combine them into small programs.

leanfran is used in three ways here, and the samples follow them.

## 1. Write functions in Lean inside a Rust file

`lean!` holds Lean source in a Rust file. The build script (`leanfran-build`) checks the
definitions and their proofs with Lean and generates a Rust module; the functions become Rust
functions of that module. The generated code is cached in `.leanfran/rust/cache/`, so a build
without Lean works as long as the Lean source is unchanged.

| Sample | What it shows |
|---|---|
| [`todo-cli`](todo-cli) | structures (`Task`, `Todo`) and theorems about the list operations, behind a Rust CLI |
| [`word-count`](word-count) | `imports` (`Std.Data.HashMap`), `do` notation, and a result of `List (String × Nat)` |

## 2. Compile a lake project to Rust modules

`leanfran generate` builds a lake project and writes a Rust module per Lean module of `leanfran.toml`,
which you commit and build without Lean.

| Sample | What it shows |
|---|---|
| [`roman-numerals`](roman-numerals) | an ordinary lake project compiled to committed Rust modules |

## 3. Verify Rust functions in Lean

`#[leanfran::model]` binds a Rust function to specs written in Lean. `cargo leanfran extract`
translates the function to Lean with Charon and Aeneas and states its obligations,
`cargo leanfran check` checks the proofs in `lean/Proofs/`, and `cargo test` tests the
function against the specs. The extracted models, obligations and proof states are committed,
so `make test` needs neither Lean nor Charon; `make verify` extracts and checks again.

| Sample | What it shows |
|---|---|
| [`verified-rust`](verified-rust) | `refines` (a proved one replaces its spec by the Rust function), `ensures`, `requires`, a `Prop` spec, loop labels, proofs of loops |
| [`sorted-search`](sorted-search) | `refines` under `requires` (binary search on a sorted slice) |
| [`inventory`](inventory) | structs and enums in specs (`derive(leanfran::Model)`), a `BTreeMap` modelled in `lean/External.lean` |
| [`generic-search`](generic-search) | generic functions (`instances`): `max_of` and a binary search proved once for every `Ord` type, specs instantiated with `rust_instances` |

## Where to start

Read [`steps/`](steps) in order, then `todo-cli` for `lean!`, `roman-numerals` for a lake
project, and `verified-rust` for verifying Rust.
