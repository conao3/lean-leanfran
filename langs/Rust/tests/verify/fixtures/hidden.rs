//! Functions with names of Aeneas and of other modules: those with a comment are refused for the
//! reason in it.

#![allow(dead_code)]

pub fn limit() -> u8 {
    9
}

/// the function has the name of lift of Aeneas: rename it
#[leanfran::model(ensures(x = "any"))]
pub fn lift(x: u8) -> u8 {
    x / 2
}

/// calls leanfran_verify_test::hidden::lift, which is unextracted
#[leanfran::model(ensures(x = "any"))]
pub fn next(x: u8) -> u8 {
    lift(x).wrapping_add(1) / 2
}

#[leanfran::model]
pub fn added(x: u8) -> u8 {
    x.wrapping_add(1) / 2
}

#[leanfran::model]
pub fn outer(x: u8) -> u8 {
    x ^ crate::limit()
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
