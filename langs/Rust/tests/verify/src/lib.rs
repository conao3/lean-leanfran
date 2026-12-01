//! Modelled functions in each state of their proofs, for the tests of `cargo leanfran`.

pub mod arith;
pub mod arrays;
pub mod counter;
pub mod effects;
pub mod generic;
#[allow(clippy::len_zero, clippy::manual_is_multiple_of)]
pub mod replaced;
pub mod spec;
pub mod vecs;
