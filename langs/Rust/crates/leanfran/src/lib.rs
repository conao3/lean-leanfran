//! Run Lean functions from Rust and verify Rust functions in Lean.
//!
//! - [`lean!`] embeds Lean source in a Rust file. `leanfran --lang rust sync` checks it with Lean
//!   and generates the Rust module that the macro includes. The build script of the crate
//!   (`leanfran_build::Builder::new().compile()`) copies the module.
//! - [`model`] binds a Rust function to Lean specs: `leanfran --lang rust check` translates it to
//!   Lean with Charon and Aeneas, states the proof obligations and checks the proofs, and
//!   `cargo test` tests the function against the specs.
//! - [`runtime`] is the runtime of the generated code. [`Nat`] and [`Int`] are the Rust types of
//!   Lean's `Nat` and `Int`; [`ToLean`] and [`FromLean`] convert values, [`Model`] converts them
//!   to the representation of Aeneas's model.

pub use leanfran_macros::{exported, lean, model, opaque, Model};
pub use leanfran_runtime as runtime;
pub use leanfran_runtime::{
    Array, Fin, FromLean, Int, IntoLean, JsonError, Lean, LeanJson, LeanRepr, List, Local, Model,
    Nat, Owned, ToLean, ValidationError,
};

#[cfg(feature = "check")]
pub mod check;

#[cfg(feature = "check")]
mod inputs;

pub mod spec;
