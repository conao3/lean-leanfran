//! The operations that functions with a model use, for the test that compares the models with Rust.

#![allow(
    dead_code,
    unconditional_panic,
    arithmetic_overflow,
    unused_assignments,
    unused_mut
)]
#![allow(
    unused_must_use,
    unused_variables,
    unused_labels,
    non_local_definitions,
    path_statements
)]
#![allow(clippy::all)]

pub mod flow;
pub mod int;
pub mod loops;
pub mod names;
pub mod num;
pub mod opt;
pub mod seq;
pub mod shapes;
pub mod spec;
pub mod types;
pub mod user;

pub fn limit() -> u8 {
    3
}
