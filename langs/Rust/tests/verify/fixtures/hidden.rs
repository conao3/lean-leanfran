//! Functions whose models take a name of the crate for another: `name` is refused for the reason in
//! its comment.

#![allow(dead_code)]

pub fn lift(x: u8) -> u8 {
    x / 2
}

pub fn limit() -> u8 {
    9
}

pub mod inner {
    pub fn limit() -> u8 {
        1
    }
}

/// the model takes hidden.lift for a name of Aeneas or of another module: rename it
#[leanfran::model(ensures(x = "any"))]
pub fn next(x: u8) -> u8 {
    lift(x).wrapping_add(1) / 2
}

/// the model takes hidden.limit for a name of Aeneas or of another module: rename it
#[leanfran::model(ensures(x = "any"))]
pub fn outer(x: u8) -> u8 {
    x ^ crate::limit()
}

#[leanfran::model]
pub fn own(x: u8) -> u8 {
    x ^ limit()
}

#[leanfran::model]
pub fn copied(x: &[u8]) -> Vec<u8> {
    let mut v = Vec::with_capacity(x.len() + 1);
    v.extend_from_slice(x);
    v
}

#[leanfran::model]
pub fn looped(x: usize) -> usize {
    let mut n = x;
    'halve: while n > 3 {
        n = (n ^ usize::MAX) >> 3;
    }
    n
}
