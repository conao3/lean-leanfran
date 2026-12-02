# Rust guide

[leanfran](../README.md) | [Rust quick start](../langs/Rust/README.md)

Source paths below are relative to `langs/Rust/`.

## Install

Install the compiler and see the [Rust quick start](../langs/Rust/README.md) for the Cargo dependencies.

```sh
nix profile install 'github:conao3/lean-leanfran/v<version>#leanfran'
```

`<version>` is the release of the crates. For Rust verification, install the Cargo command with `nix profile install 'github:conao3/lean-leanfran/v<version>#cargo-leanfran'` and use the Charon and Aeneas tools from the repository's `nix develop .#rust` environment.

The crates need Rust 1.88, and `cargo-leanfran` needs Rust 1.89. Generation needs `lean` and `lake` of Lean 4.35.0 on `PATH`.

## Quick start

Install the [Rust dependencies](../langs/Rust/README.md#install) before adding a block.

```rust
// build.rs
fn main() {
    leanfran_build::Builder::new().compile().unwrap();
}
```

```rust
// src/lib.rs
leanfran::lean! {
    /// Documentation of the module.
    #[lean(imports = ["Std.Data.HashMap"], uses = [crate::geometry::shapes])]
    pub mod arith;
    r#"
    def double (n : Nat) : Nat := n + n
    "#
}
```

`cargo build` checks the Lean source and generates the Rust module, so `arith::double(21u64.into())` is
callable in the crate.

### A Lake project

List the modules in `leanfran.toml`:

```toml
[[generate]]
lang = "rust"
lake-dir = "lean"
output-dir = "src/generated"
path = "crate::generated"
modules = ["Roman"]
```

`leanfran generate` builds the modules and writes `src/generated/<module>.rs` for each of them and a
`mod.rs`. Declare `mod generated;` in the crate and depend on `leanfran`. The
[generate guide](generate-guide.md) describes the keys.

### Samples

[`samples/steps/`](../langs/Rust/samples/steps) introduces the features one crate at a time, in 17 steps from a
first `lean!` block to a generic verified function. [`samples/`](../langs/Rust/samples) also has `todo-cli`
and `word-count` (`lean!`), `roman-numerals` (a lake project with committed generated modules),
and `verified-rust`, `sorted-search`, `inventory` and `generic-search` (Rust functions verified
in Lean, the last one generic).

## Lean blocks

The build script finds every `lean!` in `src/**/*.rs`. For a block that is not in
`.leanfran/rust/cache/`, it writes the source (wrapped in `namespace <name>`) into the crate's Lean
package `lean/LeanRustGen/Embed/`, creating `lean/` with a `lakefile.toml` when it is missing,
runs `lake build`, and runs `leanfran --lang rust module generate`. Lean errors are reported at the Rust
file and line of the source. `imports` are Lean modules to import; `uses` are other `lean!`
blocks of the crate, whose module is imported and opened and whose generated types are shared.

If an import names a handwritten module in `lean/`, leanfran fingerprints that module, its
transitive local imports, and the Lake configuration. Changes to these inputs invalidate the
block's cache and proof hashes; edits to unrelated Lean files, including proof files that the
block does not import, do not. Regenerate the cache online and commit it alongside the source
changes before building with `LEANFRAN_OFFLINE=1`.
With `lakefile.toml`, imports are resolved against configured libraries and source directories,
including Lake path dependencies under `lean/` as locked by `lake-manifest.json`, but excluding
downloaded packages. The fingerprint includes the root and local packages' Lake configuration and
manifest files. Keep these files alongside the cache for offline builds.
For Git dependencies from local repositories, a changed locked revision also invalidates
blocks with explicit imports, even if the Git checkout is absent.
For a path dependency with `copy = true`, leanfran fingerprints the copy that Lake builds.
If the copy is absent, it uses the original path that Lake would copy from. Keep that source
in sync with the copy used to generate the cache if you build offline without the copied directory.
When there are no Lake package overrides and all requirements can be read from local TOML
configurations, unused lockfile entries cannot claim an import from a package still in use.
With overrides, leanfran fingerprints all matching local package candidates.
Executable `lakefile.lean` configurations are not evaluated on a cache hit; their local imports
are matched by path suffix instead.

## Types

| Lean                                               | Rust                                                                                                                          |
| -------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------- |
| `Bool` (and `Decidable p`)                         | `bool`                                                                                                                        |
| `Nat`, `Int`                                       | `leanfran::Nat`, `leanfran::Int` (arbitrary precision; `From<u64>`, `TryFrom<Nat> for u64`, `Display`, `FromStr`, arithmetic) |
| `UInt8`…`UInt64`, `USize`                          | `u8`…`u64`, `usize`                                                                                                           |
| `Int8`…`Int64`, `ISize`                            | `i8`…`i64`, `isize`                                                                                                           |
| `Float`, `Float32`                                 | `f64`, `f32`                                                                                                                  |
| `Char`                                             | `char`                                                                                                                        |
| `String`                                           | `String` (arguments take `impl AsRef<str>`)                                                                                   |
| `Unit`                                             | `()`                                                                                                                          |
| `List α`, `Array α`                                | `Vec<T>`                                                                                                                      |
| `Option α`                                         | `Option<T>`                                                                                                                   |
| `Except ε α`                                       | `Result<T, E>`                                                                                                                |
| `α × β`                                            | `(A, B)`                                                                                                                      |
| `Fin n` (`n` reduces to a literal below 2^64)      | `usize`, checked against `n` (panics when out of range)                                                                       |
| `Fin n` (`n` reduces to a literal of 2^64 or more) | `leanfran::Nat`, unchecked                                                                                                    |
| a structure                                        | a generated `pub struct` with snake_case fields                                                                               |
| an inductive type                                  | a generated `pub enum` (a field-less `enum` when every constructor is nullary)                                                |
| `IO α`                                             | `std::io::Result<T>` (`IO.Error` becomes `std::io::Error` with Lean's message)                                                |

Generated structs and enums derive `Debug`, `Clone` and `PartialEq`, plus `Eq` and `Hash` when
the Lean type has `DecidableEq`. Recursive fields are boxed (`Box<Tree>`).

A definition whose type uses anything else is not public; `--output json` lists it under
`skipped` with the reason: type variables, function types, `Subtype`, type families, proof
arguments, and argument types with proof fields (Rust could not keep their invariant). Type
arguments are dropped, and instance arguments of a concrete type are synthesized at generation
time. Names are the last components of the Lean name in snake_case relative to the module's
namespace (`Point.add` → `point_add`, `find?` → `find_q`, `get!` → `get_bang`, `x'` →
`x_prime`, keywords as `r#type`). Each function has a doc comment with its Lean name and type,
and `#[leanfran::exported("<Lean name>")]`. A `@[csimp]` replacement in the definition's module
is what the function runs.

### Handles

A public function converts its arguments to Lean values and its result back on every call, which
costs time in proportion to their size. `leanfran::Lean<L>` keeps a value as the Lean object
instead. The module `lean` of a generated module has every public function again, taking Rust
values or handles and returning a handle:

```rust
use leanfran::Lean;

let mut snapshot: Lean<kernel::Snapshot> = kernel::lean::init();
let result = kernel::lean::transition(actor, &snapshot, command).get();
snapshot = kernel::lean::apply(snapshot, write);
```

- `L` names the Lean type by the Rust type of the table above, with `leanfran::List<T>` for
  `List α`, `leanfran::Array<T>` for `Array α` (both are `Vec<T>` as values) and
  `leanfran::Fin<N>` for `Fin n`: `Lean<List<Memory>>`, `Lean<Result<(Option<Memory>, Reply), Error>>`.
- `Lean::new(value)` converts a Rust value once and `get()` converts the handle back.
- An argument is `impl IntoLean<L>`: the Rust value, `&Lean<L>` or `Lean<L>`.
- `Lean<L>` is `Clone`, `Send` and `Sync`. A clone refers to the same object. A handle can be
  kept behind a `Mutex` and used from several threads. The objects of a handle have atomic
  reference counts, and Lean functions that receive them build new objects instead of updating
  in place.

`leanfran::Local<L>` is the handle for one thread, returned by the functions of the module
`local`. It is neither `Send` nor `Sync`, and its objects keep the reference counts of one
thread, so a Lean function that receives the only handle of a value by value updates the value
in place:

```rust
use leanfran::Local;

let mut snapshot: Local<kernel::Snapshot> = kernel::local::init();
let result = kernel::local::transition(actor, &snapshot, command).get();
snapshot = kernel::local::apply(snapshot, write); // moved: the list is updated in place
```

- Passing `&snapshot`, or holding a clone, keeps the old value: the function then builds new
  objects for what it changes.
- `local.share()` gives the `Lean<L>` of the value and `lean.to_local()` a `Local<L>` of a
  shared value. The functions of both modules take both kinds of handle.

`leanfran::Owned<L>` is a value with one owner that can move between threads and is still
updated in place. It is `Send`, not `Sync` and not `Clone`, and it lends the value as a `Local`
for the time of a closure:

```rust
use leanfran::Owned;
use std::sync::Mutex;

let engine = Mutex::new(Owned::<kernel::Snapshot>::new(kernel::init()));

let reply = engine.lock().unwrap().with(|snapshot| {
    match kernel::local::transition(actor, &snapshot, command).get() {
        Ok((write, reply)) => (kernel::local::apply(snapshot, write), Ok(reply)),
        Err(error) => (snapshot, Err(error)),
    }
});
```

- The closure returns the `Local` that becomes the new value, and a result.
- Every other `Local` made in the closure should be gone when it returns. One that is kept (in
  a captured variable or in the result) is detected, and so is a `Local` from outside used in
  the closure: what they share with the value is then marked as shared between threads. The
  program stays correct, and those objects are no longer updated in place.
- `owned.get()` converts the value, `owned.share()` gives the `Lean<L>`, and
  `Owned::from(lean)` takes a shared value.

`IO` actions, polymorphic functions, functions implemented by Rust and types with proof fields
have no handle version.

One command (a scan and an update) on a snapshot of two-number structures in a `List`
(`cargo run --release -p leanfran-public-test --bin handle-bench` in `langs/Rust`):

| rows   | Rust values | `Lean`  | `Local` | `Owned` in a `Mutex` |
| ------ | ----------- | ------- | ------- | -------------------- |
| 1      | 0.18 µs     | 0.25 µs | 0.10 µs | 0.12 µs              |
| 100    | 4.6 µs      | 2.4 µs  | 0.36 µs | 0.37 µs              |
| 10,000 | 758 µs      | 223 µs  | 38 µs   | 37 µs                |

What remains with `Local` and `Owned` is the Lean code itself: a `List` is searched and rebuilt
cell by cell. A snapshot in an `Array` is written in one slot (`Array.setIfInBounds` on the only
reference).

### Polymorphic functions

`rust_instances` (from `LeanRust.Instances`, which `lean!` blocks that use it import) compiles
a polymorphic function for chosen types and makes it one generic Rust function:

```rust
leanfran::lean! {
    pub mod sorting;
    r#"
    def largest {α : Type} [Ord α] [Inhabited α] (xs : List α) : α :=
      xs.foldl (fun a b => if compare a b == .lt then b else a) default

    rust_instances largest [Nat, String]
    "#
}

fn main() {
    assert_eq!(sorting::largest(vec!["b".to_string(), "a".to_string()]), "b");
}
```

`rust_instances f [Nat, String]` defines `f.inst_Nat := @f Nat _` (the instances synthesized)
and `f.inst_String`; several type parameters take named arguments, `rust_instances g [(α := Nat)
(β := String)]`. The Rust function `largest<T: __leanfran_inst::Largest>(xs: Vec<T>) -> T`
dispatches through a sealed trait implemented for the instantiated types only (another type is
a rustc error); the trait of a function with several type parameters is implemented for the
first one, with the others as associated types (`T::T1`). The instantiations are also public
functions (`largest_inst_nat`), and a `@[csimp]` lemma can replace one of them. A lake project
compiled with `leanfran generate` imports `LeanRust.Instances` from this repository's `LeanRust`
library.

## Generated code

The generated Rust of a block is in `.leanfran/rust/cache/<key>.rs` of the crate, and the Lean sources are in
`lean/LeanRustGen/`. A generated Rust file starts with

```rust
// Code generated by leanfran --lang rust (generator 7) from LeanRustGen.Embed.my_crate.h<hash>.arith. DO NOT EDIT.
```

and the Lean files that `cargo leanfran` writes with the same line after `--`.

Commit `.leanfran/rust/cache/` and `lean/` (its `.gitignore` excludes `lean/.lake/`), and add
`.leanfran/rust/cache/**` to the crate's `include` when you publish it. The macro only includes the
generated file, so rust-analyzer never runs Lean.

If an offline build reports a missing cache entry, restore `.leanfran/rust/cache/` from the
same source revision. After editing a block or upgrading the generator, unset
`LEANFRAN_OFFLINE`, rebuild with matching versions of Lean and the compiler, and commit
the refreshed cache and Lean files.

### WebAssembly

Generated code builds for `wasm32-unknown-unknown` (for a browser through `wasm-bindgen`) with

```toml
leanfran = { version = "0.15.0", default-features = false }
```

Pure functions behave as on Unix. The `IO` actions that need an operating system (files,
directories, handles other than the standard streams, child processes, locks, the current
directory, random bytes, `IO.Process.exit`) return `IO.Error.unsupportedOperation` (Rust's
`ErrorKind::Unsupported`) with the message `<operation> is not supported on
wasm32-unknown-unknown`. `IO.getEnv` returns `none`, the process id is 0, the monotonic clocks
stay at their start, `dbgSleep` returns at once, the standard input is empty, and the standard
output and error (with panic messages) are discarded.

## Commands

```
leanfran --lang rust --help | --version | --generator-version
leanfran --lang rust module generate (--module-name <Name> | --batch <file>) [--roots <Name> ...]
          [--namespace <Name>] [--type-module <Name>=<path> ...] [--import <Name> ...]
          [--model-namespace <Name>] [--search-path <dir> ...] [--output-file <path>]
          [--runtime-path <path>] [--facade-path <path>] [--internal-only] [--output json|text]
leanfran --lang rust obligations check --obligations <file> (--modules <Name> ... | --lake-dir <dir>)
          [--search-path <dir> ...]
cargo leanfran init [--manifest-path <Cargo.toml>] [--packages-dir <dir>] [--no-cache]
cargo leanfran extract [--manifest-path <Cargo.toml>]
cargo leanfran check [--manifest-path <Cargo.toml>] [--require proved]
cargo leanfran status [--manifest-path <Cargo.toml>] [--require proved] [--output json|text]
```

Rust has no `leanfran --lang rust sync`, `check` and `status`: `cargo build` generates the blocks, and
`cargo leanfran check` and `status` check the verified functions.

`--roots` defaults to the module's public definitions written in its source (not instances).
`--batch` runs the jobs of a JSON array against one environment; a job has the keys `module`,
`output_file`, `roots`, `namespace`, `type_modules` (`{"namespace", "target"}`), `model_namespace`,
`path`, and `type_group`. `--import` adds modules whose `@[csimp]` lemmas apply, and
`--model-namespace` maps the types of a crate's Aeneas model to its Rust types. `obligations check`
judges the proofs of obligations (used by `cargo leanfran check`); `--lake-dir` takes the search
path and the toolchain from a built Lean package. `leanfran --lang rust <command> --help` and
`cargo leanfran <command> --help` print the options.

`cargo leanfran` runs `charon` and `aeneas` (the flake's packages; Aeneas reads only the LLBC
of its own Charon), `lake` from `LAKE` or `PATH`, and `leanfran --lang rust` using the executable from
`LEANFRAN_CLI` or `PATH`. Lean comes from elan:
nixpkgs' `leantar` cannot unpack Mathlib's cache. `init --packages-dir <dir>` shares Lake's
packages (Mathlib's 7.3 GB) between crates.

The states are in the rustdoc of each function and in `cargo leanfran status`, one line
`<function> [<label>]: <state>` per obligation; `--output json` prints the section of the
lockfile. `check` and `status` exit with 1 when an obligation is `stale`, `failed` or
`unextracted` or a function is `removed`, and with `--require proved` or `require = "proved"`
also when one is in any state but `proved`. With the table `[embed.rust]`, `leanfran check` and
`leanfran status` in the directory of `leanfran.toml` run `cargo leanfran` for its crate after
the languages before it.

### Exit codes

0 success, 1 stale, `failed` or `unextracted` obligations (`cargo leanfran check` and
`status`), 252 invalid parameters, 254 input that cannot be converted (externs the runtime lacks,
unsupported IR, clashing Rust names, a missing module), 255 other errors.

## Configuration

The project file `leanfran.toml` is optional. The
[settings of `sync`, `check` and `status`](generate-guide.md#settings-of-sync-check-and-status) describe
the project root, `[check]` and projects with several languages.

```toml
[check]
require = "proved"

[embed.rust]
```

With `require = "proved"`, `cargo leanfran check` and `status` work as with `--require proved`, and `cargo build`
fails on an obligation in any other state. `[embed.rust]` has no keys. `leanfran check` and `leanfran status` run
`cargo leanfran` for it, and `leanfran sync` does nothing for it. The build script and `cargo leanfran` read the
top-level keys, `[check]` and `[embed.rust]` of the file; `[[require]]` does not change `lean/lakefile.toml`.

| Variable                  | Effect                                                                                                                             |
| ------------------------- | ---------------------------------------------------------------------------------------------------------------------------------- |
| `LEANFRAN_CLI`            | the `leanfran` executable (default: `leanfran` on `PATH`) |
| `LAKE` | the `lake` executable (default: `lake` on `PATH`) |
| `CHARON`, `AENEAS` | the executables of `cargo leanfran extract` (default: on `PATH`) |
| `LEANFRAN_RUNS`, `LEANFRAN_SEED` | the number of inputs and the seed of the [random tests](#random-tests) |
| `LEANFRAN_AUTO_SYNC=1` | `cargo build` runs `leanfran --lang rust sync` for a block that is out of date instead of stopping. It still stops at a block that imports the model of the crate, and in a crate of a registry |
| `LEANFRAN_OFFLINE=1`      | use the cache only; list the blocks missing from it and stop                                                                       |
| `LEANFRAN_EXTRACTING=1`   | set by `cargo leanfran extract` for Charon: use the cache only, skip the lockfile; `lean!` and `#[model]` expand to the bare items |

## Verifying Rust functions

`#[leanfran::model]` binds a Rust function to specs written in Lean. Charon and Aeneas
translate the function to a Lean model; leanfran states the obligations (Lean propositions)
from the specs, checks the proofs written in the crate's `lean/` package, and records their
states in the section `rust` of `leanfran.lock`, which is next to `leanfran.toml`: in the first
directory from the crate upwards that has `leanfran.toml`, or else in the crate. The crate stays on stable Rust: only `cargo leanfran extract` runs
Charon (with its own nightly), and `cargo build` reads the lockfile without Lean or Charon.

```rust
leanfran::lean! {
    #[lean(imports = ["Aeneas"])]
    pub mod bits;
    r#"
    open Aeneas Aeneas.Std

    def max (a b : Std.U32) : Std.U32 := if a.val ≤ b.val then b else a
    def max_bound (a b r : Std.U32) : Bool := decide (a.val ≤ r.val ∧ b.val ≤ r.val)
    "#
}

#[leanfran::model(refines = bits::max, ensures(bound = bits::max_bound))]
pub fn max_u32(a: u32, b: u32) -> u32 {
    if a <= b { b } else { a }
}
```

```lean
-- lean/Proofs/Bits.lean
import LeanRustGen.Obligation.my_crate
open Aeneas Aeneas.Std Result

namespace my_crate

theorem max_u32.proof.refines : max_u32.obligation.refines := by
  intro a b
  unfold max_u32 _root_.bits.max
  by_cases h : a.val ≤ b.val <;> simp [UScalar.le_equiv, h]
```

```
$ cargo leanfran init        # lean/ requiring Aeneas; fetches Mathlib's build cache
$ cargo leanfran extract     # Charon + Aeneas → lean/LeanRustGen/Model/, obligations, lockfile
$ cargo leanfran check       # lake build, then the state of every obligation
crate::max_u32 [bound]: missing
crate::max_u32 [refines]: proved
$ cargo test                  # proptest of each spec against the function
```

### Marking a function

Specs are public functions generated from Lean (`lean!` or `leanfran generate`) and are named by
their Rust path, so rustc checks the name and the argument types; a string names a Lean
definition (a `Prop` is fine) for an obligation without a test. Specs are written in the types
of Aeneas's model: `Std.U8`…`Std.I128`, `Std.Usize` (Rust `u8`…`i128`, `usize`), `Slice α` and
`alloc.vec.Vec α` (`Vec<T>`), `Std.Array α n` (`[T; N]`), `Str` (`String`), `core.result.Result α β` (`Result<T, E>`), `Result α` (the value; a panic unless `ok`),
and the crate's structs and enums, which derive `leanfran::Model` (and `Clone`).

| Key                                     | Obligation `M.obligation.<label>` (M: the model)                                                                                                                       |
| --------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `refines = spec`                        | `∀ args, M args = ok (spec args)` (label `refines`)                                                                                                                    |
| `requires = pre`                        | the assumption `pre args = true →` of every obligation; the tests draw inputs satisfying it                                                                            |
| `ensures(label = post, ..)`             | `∀ args, M args ⦃ r => post args r = true ⦄` (`post` takes the arguments, the result unless `()`, and the values of the `&mut` arguments after the call); a label matches `[a-z][a-z0-9_]*` and is not `refines` or `returns_nat` |
| `check = false`                         | no test                                                                                                                                                                |
| `strategy = path`                       | the proptest strategy of the arguments (a value for one argument, a tuple otherwise); of a generic function, a generic function called with the types of each instance |
| `instances = [u32, i64]`                | the types a generic function is tested with (a tuple per instance for several type parameters)                                                                         |
| `obligations = generic \| per_instance` | the obligations of a generic function: one for every type (default), or one per type of `instances` (label `<label>.<type>`)                                           |

On an impl block, `#[leanfran::model]` models every method; a method's own
`#[leanfran::model(..)]` gives its specs. `#[leanfran::opaque]` keeps the body of a function
out of the model, and on an inherent impl block, the bodies of its methods (a method's own
`#[leanfran::opaque(..)]` gives its `check` and `strategy`): its model is written in
`lean/External.lean` (and the types Aeneas does not know, such as `BTreeMap`, in
`lean/ExternalTypes.lean`), starting from the templates `extract` writes. `cargo test` compares
an opaque function with its model when the model is a definition (the build script compiles it
like a `lean!` block): equal results, or a panic of the function where the model fails. Every loop of a modelled function has a label: `'scan: for ..` in `insert_sorted` is
`insert_sorted.scan`, an alias of Aeneas's `insert_sorted_loop`, so proofs keep their names
when loops are added.

#### Generic functions

A generic function is tested with the types of `instances`, and its obligation holds for every
type. Aeneas passes each trait bound as a structure of the trait's methods (`core.cmp.Ord T`);
the obligation assumes that the structure obeys the laws of a Lean class, stated by
`LeanRustGen/Lib/AeneasModel.lean` (`LeanRust/AeneasModel.lean`, written by `extract`):

| Bound             | Assumption                                                                                 |
| ----------------- | ------------------------------------------------------------------------------------------ |
| `PartialEq`, `Eq` | `[DecidableEq T] [PartialEqModel inst]`: `eq` decides `=`                                  |
| `PartialOrd`      | `[Preorder T] [DecidableRel (· ≤ ·)] [PartialOrdModel inst]`: the comparisons decide `≤`   |
| `Ord`             | `[LinearOrder T] [OrdModel inst]`: `cmp` is `compare`, `max` and `min` are `max` and `min` |
| `Clone`           | `[CloneModel inst]`: `clone` returns the value                                             |
| `Copy`            | nothing                                                                                    |
| `Default`         | `[Inhabited T] [DefaultModel inst]`: `default` is `default`                                |

The classes have `@[step]` lemmas (`ord.partialOrdInst.lt a b ⦃ r => r = decide (a < b) ⦄`),
and Aeneas's instances of the scalars (all classes), `bool` (`PartialEq`, `Clone`), `()`, `Vec`
(`PartialEq`, `Clone`), `Box` and arrays (`Clone`) are proved to be models.

```rust
leanfran::lean! {
    #[lean(imports = ["Aeneas"])]
    pub mod spec;
    r#"
    def max_ge {α : Type} [LinearOrder α] (a b r : α) : Bool := decide (a ≤ r ∧ b ≤ r)
    rust_instances max_ge [Std.U32, Std.I64]
    "#
}

#[leanfran::model(instances = [u32, i64], ensures(ge = spec::max_ge))]
pub fn max_of<T: Ord + Copy>(a: T, b: T) -> T {
    if a >= b { a } else { b }
}
```

```lean
-- the obligation
def max_of.obligation.ge : Prop :=
  ∀ {T : Type} [LinearOrder T] (corecmpOrdInst : core.cmp.Ord T) [LeanRust.OrdModel corecmpOrdInst]
    (coremarkerCopyInst : core.marker.Copy T), ∀ a b,
    max_of corecmpOrdInst coremarkerCopyInst a b ⦃ res => _root_.spec.max_ge a b res (α := T) = true ⦄

theorem max_of.proof.ge : max_of.obligation.ge := by
  intro T _ ord _ copy a b
  unfold max_of
  step*
  · simp_all [_root_.spec.max_ge]
  · simp_all [_root_.spec.max_ge]
    exact le_of_lt (by simpa using ‹_›)
```

The tests call `max_of::<u32>` and `max_of::<i64>` and the spec `spec::max_ge` with the same
types: the spec is a polymorphic Lean function instantiated by `rust_instances` for the model
types of the instances. A bound without a law class (a trait of the crate, `Hash`) needs
`obligations = per_instance`: each obligation passes Aeneas's instances of the type
(`core.cmp.OrdU32`, or the crate's `Item.Insts.CoreCmpOrd`) and the instantiation of the spec
(`spec.max_ge.inst_U32`). A proved `refines` replaces the instantiation of each type whose
obligation holds: with `generic`, the types whose bounds Aeneas's library models; with
`per_instance`, the types of the proved obligations. Methods of generic impl blocks take the
type parameters of the block first, and `derive(leanfran::Model)` implements `Model` for a
generic struct or enum when its parameters do (`impl<T: Model> Model for Pair<T>`); a spec
names it with its Aeneas type (`generic.Pair Std.U32`).

### Obligations and proof status

The proof of `M.obligation.l` is `theorem M.proof.l : M.obligation.l` in `lean/Proofs/`.
`cargo leanfran check` records one of `proved` (the standard axioms only), `sorry`, `axioms`
(others, listed), `missing`, `mismatch` (another statement) or `failed` (the proof has an
error, or the kernel rejects it). `cargo build` adds `stale` (the function, a function it
calls, a constant, an alias, a macro or a `use` that they name, or the spec changed since `extract`, a Lean file of the crate's `lean/` changed since
`check`, or `check` did not run since), `unextracted` and
`removed` (a function that is only in the lockfile), warns about them, and fails on any state but
`proved` with `require = "proved"` in `[check]` of `leanfran.toml`. After an edit of a Lean file in `lean/`, such a
build fails until `cargo leanfran check` runs again.

When a `refines` without `requires` is proved, `check` writes a module of `LeanRustCsimp` in
`.leanfran/rust/workspace/`: a `@[csimp]` lemma replacing the spec by an `@[extern "rs:crate::max_u32(_,_) in <crate>"]`
function. The generated `bits::max` then calls the Rust `max_u32`, and so does every function of the
`lean!` blocks of the crate that calls the spec, also from another block. Lean keeps its own code where it inlines a small spec into a caller
(`@[noinline]` on the spec prevents it) or calls a variant of it. A panic of the Rust function
reaches the caller. The next `sync` drops the replacement when `status` no longer
prints `proved` for the `refines`, and a function that runs generated code whose spec is replaced replaces nothing. Neither does
a function whose Lean types are not those of the spec, up to `abbrev`: Lean coerces the arguments and the result, and
proves more than the types allow (a `u32` function for a spec of `Nat`). The tests keep comparing with the Lean
spec: the public functions that run a replaced spec have a copy in `__leanfran_spec` that runs the Lean definitions only
(`bits::__leanfran_spec::max`). Every model also has `M.rs`, an extern calling the Rust
function from Lean (a panic is `fail panic`), about whose value Lean proves nothing.

| Path                                                        | Content                                                                                      |
| ----------------------------------------------------------- | -------------------------------------------------------------------------------------------- |
| `lean/lakefile.toml`, `lean/lean-toolchain`                 | the Lean package (`require aeneas` at the rev of this leanfran), written by `init`           |
| `lean/LeanRustGen/Model/<crate>/`                           | Aeneas's output                                                                              |
| `lean/LeanRustGen/{Alias,Obligation,Extern}/`,             | the loop aliases, the obligations, the `rs:` externs                                         |
| `lean/External.lean`, `lean/ExternalTypes.lean`             | hand-written models of opaque functions and unknown types                                    |
| `lean/Proofs/`                                              | the proofs                                                                                   |
| `leanfran.lock` (section `rust`)                            | the items each model was extracted from with their hashes, and the state of every obligation |
| `leanfran.toml`                                             | `require` of `[check]` and `[embed.rust]`, written by hand                                   |

Commit all of them (and `.leanfran/rust/cache/`). CI runs `cargo leanfran extract && cargo leanfran
check` and `git diff --exit-code -- lean/LeanRustGen leanfran.lock`.

### Functions without a model

A function is `unextracted` when its model would not return what the function returns in every
build of the crate:

| The function, or a function that it calls                                                                    | Why                                                                                         |
| ------------------------------------------------------------------------------------------------------------ | ------------------------------------------------------------------------------------------- |
| drops a value of a type with a `Drop` of the crate                                                           | the model does not run it                                                                   |
| has code under `cfg`, or names an alias, a `use` or a macro under `cfg`                                      | the model has the code of one build                                                         |
| has a `debug_assert!` with a call or an assignment in its condition                                          | a release build does not run it                                                             |
| calls `line!`, `column!`, `file!`, `env!` or `include!`                                                      | their values do not depend on the function only                                             |
| calls a macro of another crate, or has an attribute macro                                                    | leanfran does not see its code                                                              |
| has a constant that depends on the size of `usize` in an array or a pattern                                  | rustc computes it for one target (leanfran also compiles the crate for a target of 32 bits) |
| uses floating-point numbers or `get_unchecked`                                                               | Aeneas has no model                                                                         |
| calls `Vec::with_capacity` with no sum of constants and lengths                                              | it panics above `isize::MAX` bytes                                                          |
| uses a `Clone` that is not derived with `vec![x; n]`, `resize` or `fill`                                     | Rust moves `x` to the last element                                                          |
| uses a `clone_from`, or an `ne` of a `PartialEq`, with a `Vec`, an array or a `Box`                          | the models of the instances have `clone` and `eq` only                                      |
| uses a `PartialEq` that is not derived with `contains`                                                       | Rust compares the element with the argument                                                 |
| has a name of Aeneas (`ok`, `lift`), or uses one that a type or a module of the crate has (`Result`, `core`) | Lean takes the name for that of the crate                                                   |

The overflow of `+`, `-`, `*`, unary `-`, `<<` and `>>` is a failure of the model, as in a build with
`overflow-checks`. An obligation that is proved holds without it: its function does not overflow for
the arguments that satisfy `requires`, so that a release build returns the same value.

### Random tests

`cargo test` runs each test with 200 inputs of the seed 1 that satisfy `requires`. Without a
`strategy`, they are the boundaries of the types of the arguments (the minimum and the maximum, -1, 0,
1, the powers of two around which a conversion changes a value), small and equal values, empty
collections, and the values of proptest's `any`.
`LEANFRAN_RUNS` (1 to 2147483647) sets the number of inputs and `LEANFRAN_SEED` (0 to
9223372036854775807) the seed. A test fails when it rejects more than 100 inputs per run. A
failure prints the smallest input found and the number (from 0, of the inputs that
satisfy `requires`) of the first input that failed:

```
crate::max_u32 [refines]: mismatch (seed 1, run 0)
  input: a=1, b=0
  expected: 1, got: 0
```

For `ensures`, the first line is `crate::max_u32 [bound]: max_bound does not hold (seed 1,
run 0)`, with the name of the spec in its `lean!` block, and the last one `result: 0`. The value of a
function that panics is `failed: panic: <message>`. When the spec panics, the first line says
`the spec failed` and the last one `error: panic: <message>`. A label `opaque` is the test of a `#[leanfran::opaque]`
function against its model.

## Limits

- Objects use non-atomic reference counts; `Task`s run synchronously where they are created.
- The runtime builds on Unix (Linux and macOS) and on `wasm32-unknown-unknown` (see
  [WebAssembly](#webassembly)).
- `IO` follows the C runtime: files, directories, the environment, child processes (`fork` and
  `execvp`) and promises, with the same `IO.Error`s. Since tasks run synchronously,
  `IO.Process.output` reads the standard output of the child before its standard error, the
  result of an unresolved promise cannot be awaited, `IO.getNumHeartbeats` returns the value
  last set, and `allocprof` prints no profile.
- Each generated module defines its own structs and enums; two modules that mention the same
  Lean type have two Rust types, except for types of the blocks named in `uses`.
- Generic structures are generated per instantiation (`Pair Nat Bool` → `PairNatBool`).
- `#[leanfran::model]` covers what Aeneas covers (no `unsafe`, interior mutability or
  concurrency). A trait method is extracted only for a trait of the crate. An opaque method
  belongs to an inherent impl block that is not generic, and no other method or function of its
  module has its name (Charon finds the method by its module and name). Generic functions take
  neither const generics, trait objects nor `Fn` bounds; Aeneas has no instances of `Ord` for
  `String`, `char` and `bool`, nor of the traits of `Option`, `Result` and slices, so a generic
  proof covers those types only by test.
- A polymorphic Lean function is public only for the types of its `rust_instances`.
- Aeneas's output does not build when a parameter has the name of a module of the crate
  (`item` in the module `item`): rename the parameter.
