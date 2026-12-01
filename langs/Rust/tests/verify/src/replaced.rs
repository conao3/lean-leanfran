//! Functions that replace their specs in the generated code that calls the specs.

use crate::effects::trace;
use crate::spec::specs;

/// A constant.
#[leanfran::model(refines = specs::limit)]
pub fn limit() -> u32 {
    trace();
    100
}

/// Returns a `Result`.
#[leanfran::model(refines = specs::halved_exactly)]
pub fn halved_exactly(x: u32) -> Result<u32, u32> {
    trace();
    if x % 2 == 0 {
        Ok(x / 2)
    } else {
        Err(x)
    }
}

/// Its spec is recursive.
#[leanfran::model(refines = specs::sum_to, strategy = crate::replaced::small)]
pub fn sum_to(n: u32) -> u64 {
    trace();
    sum(n)
}

fn sum(n: u32) -> u64 {
    if n == 0 {
        0
    } else {
        sum(n - 1).wrapping_add(n as u64)
    }
}

#[cfg(test)]
fn small() -> impl leanfran::check::proptest::strategy::Strategy<Value = u32> {
    0u32..1000
}

/// Its spec borrows the argument.
#[allow(clippy::ptr_arg)]
#[leanfran::model(refines = specs::is_empty)]
pub fn is_empty(v: &Vec<u64>) -> bool {
    trace();
    v.len() == 0
}

/// Its spec keeps the argument.
#[leanfran::model(refines = specs::kept)]
pub fn kept(v: Vec<u64>) -> Vec<u64> {
    trace();
    v
}
