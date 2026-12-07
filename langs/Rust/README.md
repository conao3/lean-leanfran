# Rust

[leanfran](https://github.com/conao3/lean-leanfran/blob/master/README.md) for Rust: embed Lean 4 blocks with `lean!`, generate native Rust types and functions, and verify Rust functions against Lean specifications through Charon and Aeneas.

## Install

Install the prebuilt `leanfran` and `cargo-leanfran` binaries (Linux and macOS):

```sh
curl -fsSL https://github.com/conao3/lean-leanfran/releases/latest/download/install.sh | sh
```

You can also install with Nix (`nix profile install 'github:conao3/lean-leanfran/v<version>#leanfran'` and `#cargo-leanfran`, or `#rust` to include Aeneas), or with `cargo binstall cargo-leanfran`. Use the same release version for the compiler and crates. Generation requires Lean 4.35.0 (`lean` and `lake`) on `PATH`. The crates require Rust 1.88, and `cargo-leanfran` requires Rust 1.89.

Add the crates to `Cargo.toml`:

```toml
[dependencies]
leanfran = "0.17.0"

[build-dependencies]
leanfran-build = "0.17.0"
```

## First Lean block

Add `build.rs`:

```rust
fn main() {
    leanfran_build::Builder::new().compile().unwrap();
}
```

Embed a Lean block with a validated structure and theorem in `src/main.rs`:

```rust
leanfran::lean! {
    pub mod pricing;
    r#"
    structure Discount where
      percent : Nat
      ok : percent ≤ 100

    def applyDiscount (price : Nat) (d : Discount) : Nat :=
      price - price * d.percent / 100

    theorem applyDiscount_le (price : Nat) (d : Discount) :
        applyDiscount price d ≤ price := by
      unfold applyDiscount; omega
    "#
}

fn main() {
    let d = pricing::Discount::new(20u64.into()).unwrap();
    assert_eq!(pricing::apply_discount(100u64.into(), d), 80u64.into());
}
```

Run `leanfran --lang rust sync` to check the Lean block and generate Rust code in `.leanfran/rust/cache/`. After `sync`, `cargo build` builds without Lean or Lake. Commit `.leanfran/rust/cache/`, `leanfran.manifest.json`, and `.leanfran/.gitignore`.

### Verifying Rust functions

Mark a Rust function with `#[leanfran::model(...)]` to translate it to a Lean model via Charon and Aeneas, check obligations in `lean/Proofs/`, and replace the generated spec call with your native Rust implementation (`csimp`) once `refines` is proved:

```rust
#[leanfran::model(refines = bits::popcount)]
pub fn popcount_fast(mut x: u64) -> u32 {
    let mut n = 0u32;
    'clear: while x != 0 {
        x &= x - 1;
        n += 1;
    }
    n
}
```

Run `leanfran --lang rust check --require proved` to verify obligations and update `leanfran.lock`, and `leanfran --lang rust status` in CI without Lean. Configure shared settings in the project file `leanfran.toml`; Lake keeps its disposable workspace in `.leanfran/rust/workspace`.

## Next steps

- [Full Rust guide](https://github.com/conao3/lean-leanfran/blob/master/docs/rust-guide.md): value conversions, Lake projects, `#[leanfran::model]`, Aeneas verification, WebAssembly, configuration and limits.
- [Samples](https://github.com/conao3/lean-leanfran/blob/master/langs/Rust/samples/README.md) and [step-by-step examples](https://github.com/conao3/lean-leanfran/blob/master/langs/Rust/samples/steps/README.md).
- [Development](https://github.com/conao3/lean-leanfran/blob/master/CONTRIBUTING.md) and [implementation notes](https://github.com/conao3/lean-leanfran/blob/master/docs/rust-development.md).
