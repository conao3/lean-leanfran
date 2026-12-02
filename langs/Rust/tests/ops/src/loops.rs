#[leanfran::model]
pub fn range_i(a: i8, b: i8) -> u32 {
    let mut t = 0u32;
    'l: for i in a..b {
        t = t.wrapping_mul(3).wrapping_add(i as u32);
    }
    t
}

#[leanfran::model]
pub fn range_inc(a: u8, b: u8) -> u32 {
    let mut t = 0u32;
    'l: for i in a..=b {
        t = t.wrapping_mul(3).wrapping_add(i as u32);
    }
    t
}

#[leanfran::model]
pub fn range_inc_i(a: i8, b: i8) -> u32 {
    let mut t = 0u32;
    'l: for i in a..=b {
        t = t.wrapping_mul(3).wrapping_add(i as u32);
    }
    t
}

#[leanfran::model]
pub fn range_rev(a: u8, b: u8) -> u32 {
    let mut t = 0u32;
    'l: for i in (a..b).rev() {
        t = t.wrapping_mul(3).wrapping_add(i as u32);
    }
    t
}

#[leanfran::model]
pub fn range_rev_i(a: i8, b: i8) -> u32 {
    let mut t = 0u32;
    'l: for i in (a..b).rev() {
        t = t.wrapping_mul(3).wrapping_add(i as u32);
    }
    t
}

#[leanfran::model]
pub fn range_inc_rev(a: u8, b: u8) -> u32 {
    let mut t = 0u32;
    'l: for i in (a..=b).rev() {
        t = t.wrapping_mul(3).wrapping_add(i as u32);
    }
    t
}

#[leanfran::model]
pub fn range_inc_rev_i(a: i8, b: i8) -> u32 {
    let mut t = 0u32;
    'l: for i in (a..=b).rev() {
        t = t.wrapping_mul(3).wrapping_add(i as u32);
    }
    t
}

#[leanfran::model]
pub fn step_by(a: u8, b: u8, n: u8) -> u32 {
    let mut t = 0u32;
    'l: for i in (a..b).step_by((n & 3) as usize) {
        t = t.wrapping_mul(3).wrapping_add(i as u32);
    }
    t
}

#[leanfran::model]
pub fn step_by_inc(a: u8, b: u8, n: u8) -> u32 {
    let mut t = 0u32;
    'l: for i in (a..=b).step_by((n & 3) as usize) {
        t = t.wrapping_mul(3).wrapping_add(i as u32);
    }
    t
}

#[leanfran::model]
pub fn take(a: u8, b: u8, n: u8) -> u32 {
    let mut t = 0u32;
    'l: for i in (a..b).take((n & 3) as usize) {
        t = t.wrapping_mul(3).wrapping_add(i as u32);
    }
    t
}

#[leanfran::model]
pub fn enumerate(s: &[u8]) -> u32 {
    let mut t = 0u32;
    'l: for (i, x) in s.iter().enumerate() {
        t = t.wrapping_mul(3).wrapping_add(i as u32 + *x as u32);
    }
    t
}

#[leanfran::model]
pub fn zip(s: &[u8], u: &[u8]) -> u32 {
    let mut t = 0u32;
    'l: for (x, y) in s.iter().zip(u.iter()) {
        t = t.wrapping_mul(3).wrapping_add(*x as u32 * *y as u32);
    }
    t
}

#[leanfran::model]
pub fn iter(s: &[u8]) -> u32 {
    let mut t = 0u32;
    'l: for x in s {
        t = t.wrapping_mul(3).wrapping_add(*x as u32);
    }
    t
}

#[leanfran::model]
pub fn iter_rev(s: &[u8]) -> u32 {
    let mut t = 0u32;
    'l: for x in s.iter().rev() {
        t = t.wrapping_mul(3).wrapping_add(*x as u32);
    }
    t
}

#[leanfran::model]
pub fn iter_mut(s: Vec<u8>) -> Vec<u8> {
    let mut s = s;
    'l: for x in s.iter_mut() {
        *x /= 2;
    }
    s
}

#[leanfran::model]
pub fn into_iter(s: Vec<u8>) -> u32 {
    let mut t = 0u32;
    'l: for x in s {
        t = t.wrapping_mul(3).wrapping_add(x as u32);
    }
    t
}

#[leanfran::model]
pub fn arr_ref(s: [u8; 3]) -> u32 {
    let mut t = 0u32;
    'l: for x in &s {
        t = t.wrapping_mul(3).wrapping_add(*x as u32);
    }
    t
}

#[leanfran::model]
pub fn take_while(s: &[u8]) -> u32 {
    let mut t = 0u32;
    'l: for x in s.iter().take_while(|x| **x > 0) {
        t = t.wrapping_mul(3).wrapping_add(*x as u32);
    }
    t
}

#[leanfran::model]
pub fn next_back(s: &[u8]) -> u32 {
    let mut it = s.iter();
    let mut t = 0u32;
    'l: while let Some(x) = it.next_back() {
        t = t * 3 + *x as u32;
        if let Some(y) = it.next() {
            t = t * 3 + *y as u32;
        }
    }
    t
}

#[leanfran::model]
pub fn range_next(a: u8, b: u8) -> (Option<u8>, Option<u8>) {
    let mut r = a..b;
    let x = r.next();
    let y = r.next_back();
    (x, y)
}

#[leanfran::model]
pub fn shadow_end(a: u8) -> u32 {
    let mut n = a & 3;
    let mut t = 0u32;
    'l: for i in 0..n {
        n = 0;
        t += 1;
    }
    t
}

#[leanfran::model]
pub fn step_step(a: u8) -> u32 {
    let mut t = 0u32;
    'l: for i in (0..a).step_by(2).step_by(3) {
        t = t.wrapping_mul(3).wrapping_add(i as u32);
    }
    t
}

#[leanfran::model]
pub fn step_next(a: u8, n: u8) -> (Option<u8>, Option<u8>) {
    let mut r = (0..a).step_by((n & 3) as usize);
    let x = r.next();
    let y = r.next();
    (x, y)
}

#[leanfran::model]
pub fn range_isize_rev(a: isize) -> u32 {
    let mut t = 0u32;
    'l: for i in ((a / 2 - 1)..(a / 2)).rev() {
        t += 1;
    }
    t
}
