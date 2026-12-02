//! Functions whose models would not return what Rust returns in every build: `name` is refused for
//! the reason in its comment.

#![allow(dead_code)]

use std::mem::size_of;

pub struct Guard<'a>(&'a mut u8);

impl Drop for Guard<'_> {
    fn drop(&mut self) {
        *self.0 = 9;
    }
}

pub struct Loud(u8);

impl Drop for Loud {
    fn drop(&mut self) {
        assert!(self.0 != 3);
    }
}

pub struct Nested {
    loud: Option<Loud>,
}

/// the model does not run the Drop of leanfran_verify_test::refused::Guard
#[leanfran::model(ensures(x = "any"))]
pub fn guarded(a: u8) -> u8 {
    let mut n = a;
    {
        let _g = Guard(&mut n);
    }
    n
}

/// the model does not run the Drop of leanfran_verify_test::refused::Loud
#[leanfran::model(ensures(x = "any"))]
pub fn field(a: u8) -> u8 {
    let n = Nested {
        loud: Some(Loud(a)),
    };
    let _ = &n;
    a
}

/// the model does not run the Drop of leanfran_verify_test::refused::Loud
#[leanfran::model(ensures(x = "any"))]
pub fn in_vec(a: u8) -> u8 {
    let _v = vec![Loud(a)];
    a
}

/// the model does not run the Drop of leanfran_verify_test::refused::Loud
#[leanfran::model(ensures(x = "any"))]
pub fn assigned(l: &mut Loud) {
    *l = Loud(0);
}

fn takes(_: Loud) -> u8 {
    1
}

/// the model does not run the Drop of leanfran_verify_test::refused::Loud
#[leanfran::model(ensures(x = "any"))]
pub fn argument(l: Loud) -> u8 {
    takes(l)
}

/// the code under cfg! differs between the builds of the crate
#[leanfran::model(ensures(x = "any"))]
pub fn checked(a: u8) -> u8 {
    if cfg!(debug_assertions) {
        a
    } else {
        !a
    }
}

/// the code under #[cfg] differs between the builds of the crate
#[leanfran::model(ensures(x = "any"))]
pub fn statement(a: u8) -> u8 {
    #[cfg(debug_assertions)]
    let a = a | 1;
    a
}

#[cfg(debug_assertions)]
fn mode() -> u8 {
    1
}

#[cfg(not(debug_assertions))]
fn mode() -> u8 {
    2
}

/// leanfran_verify_test::refused::mode: the code under #[cfg] differs between the builds of the crate
#[leanfran::model(ensures(x = "any"))]
pub fn helper(a: u8) -> u8 {
    a ^ mode()
}

#[cfg(debug_assertions)]
type Word = u8;
#[cfg(not(debug_assertions))]
type Word = u16;

/// Word differs between the builds of the crate (#[cfg])
#[leanfran::model(ensures(x = "any"))]
pub fn alias(a: u16) -> u16 {
    let w = a as Word;
    w as u16
}

macro_rules! level {
    () => {
        if cfg!(feature = "level") {
            1
        } else {
            2
        }
    };
}

/// the code under cfg! differs between the builds of the crate
#[leanfran::model(ensures(x = "any"))]
pub fn by_macro(a: u8) -> u8 {
    a ^ level!()
}

/// debug_assert! evaluates its condition only in some builds of the crate
#[leanfran::model(ensures(x = "any"))]
pub fn effect(a: u8) -> u8 {
    let mut n = a;
    debug_assert!({
        n |= 1;
        n > 0
    });
    n
}

/// the value of line! does not depend on the code of the function only
#[leanfran::model(ensures(x = "any"))]
pub fn position(a: u32) -> u32 {
    a ^ line!()
}

/// the value of column! does not depend on the code of the function only
#[leanfran::model(ensures(x = "any"))]
pub fn column(a: u32) -> u32 {
    a ^ column!()
}

/// leanfran does not see the code of the macro ready!, which is not in the crate
#[leanfran::model(ensures(x = "any"))]
pub fn foreign(p: std::task::Poll<u8>) -> std::task::Poll<u8> {
    let x = std::task::ready!(p);
    std::task::Poll::Ready(x ^ 1)
}

/// the function depends on the size of usize in the compiler
#[leanfran::model(ensures(x = "any"))]
pub fn bytes(a: u8) -> usize {
    [a; size_of::<usize>()].len()
}

/// the function depends on the size of usize in the compiler
#[leanfran::model(ensures(x = "any"))]
pub fn pattern(a: u64) -> bool {
    const LAST: u64 = usize::MAX as u64;
    matches!(a, LAST)
}

/// the function depends on the size of usize in the compiler
#[leanfran::model(ensures(x = "any"))]
pub fn looped(a: u64) -> u64 {
    const LAST: u64 = usize::MAX as u64;
    let mut n = a;
    'halve: while n > 3 {
        if matches!(n, LAST) {
            return 1;
        }
        n /= 2;
    }
    n
}

/// floating-point numbers have no model
#[leanfran::model(ensures(x = "any"))]
pub fn float(c: bool, a: f64, b: f64) -> f64 {
    if c {
        a
    } else {
        b
    }
}

/// get_unchecked has no model
#[leanfran::model(ensures(x = "any"))]
pub fn unchecked(a: &[u8]) -> u8 {
    if a.is_empty() {
        0
    } else {
        unsafe { *a.get_unchecked(0) }
    }
}

/// with_capacity panics above isize::MAX bytes, and its model does not
#[leanfran::model(ensures(x = "any"))]
pub fn capacity(n: usize) -> usize {
    let v: Vec<u8> = Vec::with_capacity(n);
    v.len()
}

pub struct Count(u8);

impl Clone for Count {
    fn clone(&self) -> Count {
        Count(self.0.wrapping_add(1))
    }
}

/// vec![x; n], resize and fill have no model with a Clone that is not derived
#[leanfran::model(ensures(x = "any"))]
pub fn cloned(a: u8) -> u8 {
    let v = vec![Count(a); 3];
    v[2].0
}

pub struct From(u8);

impl Clone for From {
    fn clone(&self) -> From {
        From(self.0)
    }
    fn clone_from(&mut self, o: &From) {
        self.0 = o.0.wrapping_add(7);
    }
}

/// the Clone of an array, a Vec or a Box has no model with a clone_from of the elements
#[leanfran::model(ensures(x = "any"))]
pub fn cloned_from(a: u8) -> u8 {
    let mut x = [From(1)];
    x.clone_from(&[From(a)]);
    x[0].0
}

pub struct Least(u8);

impl PartialEq for Least {
    fn eq(&self, o: &Least) -> bool {
        self.0 <= o.0
    }
}

/// contains has no model with a PartialEq that is not derived
#[leanfran::model(ensures(x = "any"))]
pub fn contains(a: u8, b: u8) -> bool {
    [Least(a)].contains(&Least(b))
}

pub struct Other(u8);

#[allow(clippy::partialeq_ne_impl)]
impl PartialEq for Other {
    fn eq(&self, o: &Other) -> bool {
        self.0 == o.0
    }
    fn ne(&self, o: &Other) -> bool {
        self.0 < o.0
    }
}

/// the PartialEq of a Vec or a Box has no model with an ne of the elements
#[leanfran::model(ensures(x = "any"))]
pub fn vectors(a: u8, b: u8) -> bool {
    vec![Other(a)] == vec![Other(b)]
}

fn zeroed<I: std::slice::SliceIndex<[u8], Output = [u8]>>(s: &mut [u8], i: I) {
    if let Some(t) = s.get_mut(i) {
        t[0] = 0;
    }
}

/// a range without an end has no model as the index of a generic function
#[leanfran::model(ensures(x = "any"))]
pub fn generic_range(a: [u8; 4]) -> [u8; 4] {
    let mut a = a;
    zeroed(&mut a, 2..);
    a
}

pub trait Get<T> {
    fn get(&self) -> u8;
}

pub struct Both;

impl Get<u8> for Both {
    #[leanfran::model(ensures(x = "any"))]
    fn get(&self) -> u8 {
        1
    }
}

impl Get<u16> for Both {
    #[leanfran::model(ensures(x = "any"))]
    fn get(&self) -> u8 {
        2
    }
}
