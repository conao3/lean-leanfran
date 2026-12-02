pub fn ok(x: u8) -> u8 {
    x / 2
}

pub fn lift(x: u8) -> u8 {
    x / 2
}

pub fn massert(x: bool) -> bool {
    !x
}

pub fn fail(x: u8) -> u8 {
    x / 3
}

pub fn some(x: u8) -> u8 {
    x / 3
}

pub fn limit() -> u8 {
    1
}

#[leanfran::model]
pub fn id(x: u8) -> u8 {
    if x > 9 {
        ok(x)
    } else {
        x
    }
}

#[leanfran::model]
pub fn wrapped(x: u8) -> u8 {
    let y = x.wrapping_add(1);
    lift(y) ^ limit() ^ crate::limit()
}

#[leanfran::model]
pub fn asserted(x: u8) -> Option<u8> {
    assert!(massert(x > 3));
    if x == 2 {
        panic!();
    }
    Some(some(x) ^ fail(x))
}
