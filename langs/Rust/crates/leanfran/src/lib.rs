//! Run Lean functions from Rust and verify Rust functions in Lean.
//!
//! - [`lean!`] embeds Lean source in a Rust file. The build script of the crate
//!   (`leanfran_build::Builder::new().compile()`) checks it with Lean and generates the Rust
//!   module that the macro includes.
//! - [`model`] binds a Rust function to Lean specs: `cargo leanfran extract` translates it to
//!   Lean with Charon and Aeneas and states the proof obligations, `cargo leanfran check`
//!   checks the proofs, and `cargo test` tests the function against the specs.
//! - [`runtime`] is the runtime of the generated code. [`Nat`] and [`Int`] are the Rust types of
//!   Lean's `Nat` and `Int`; [`ToLean`] and [`FromLean`] convert values, [`Model`] converts them
//!   to the representation of Aeneas's model.

pub use leanfran_macros::{exported, lean, model, opaque, Model};
pub use leanfran_runtime as runtime;
pub use leanfran_runtime::{
    Array, Fin, FromLean, Int, IntoLean, Lean, LeanRepr, List, Local, Model, Nat, Owned, ToLean,
};

#[cfg(feature = "check")]
pub mod check;

pub mod spec;
