const LIM: u8 = 2;
fn ext(x: &mut u8, y: &u8) -> u8 {
    *x = x.wrapping_add(*y);
    *x
}
fn pick<'a>(a: &'a mut u8, b: &'a mut u8, c: bool) -> &'a mut u8 {
    if c {
        a
    } else {
        b
    }
}
fn fact(n: u8) -> u32 {
    if n == 0 {
        1
    } else {
        (n as u32) * fact(n - 1)
    }
}
fn even(n: u8) -> bool {
    if n == 0 {
        true
    } else {
        odd(n - 1)
    }
}
fn odd(n: u8) -> bool {
    if n == 0 {
        false
    } else {
        even(n - 1)
    }
}
fn cgen<const N: usize>(a: [u8; N]) -> usize {
    N + a.len()
}
fn apply<F: Fn(u8) -> u8>(f: F, x: u8) -> u8 {
    f(f(x))
}
const fn cf(x: u32) -> u32 {
    x / 2 + 1
}
static CF: u32 = cf(9);

#[leanfran::model]
pub fn dbg_assert(a: u8) -> u8 {
    debug_assert!(a > 2);
    a
}

#[leanfran::model]
pub fn assert_eq_(a: u8, b: u8) -> u8 {
    assert_eq!(a, b);
    a
}

#[leanfran::model]
pub fn order_args(a: u8, b: u8) -> u8 {
    let mut x = a;
    let r = ext(&mut x, &b);
    x ^ r
}

#[leanfran::model]
pub fn order_bin(a: u8, b: u8) -> u16 {
    let mut x = a;
    (ext(&mut x, &b) as u16) * 3 + (ext(&mut x, &b) as u16)
}

#[leanfran::model]
pub fn short_and(a: u8, b: u8) -> bool {
    b != 0 && a / b == 1
}

#[leanfran::model]
pub fn strict_and(a: u8, b: u8) -> bool {
    (b != 0) & (a / b == 1)
}

#[leanfran::model]
pub fn guards(a: u8, b: u8) -> u8 {
    match (a, b) {
        (x, y) if x / 2 == y => 1,
        (0, _) => 2,
        (_, 0) => 3,
        (1..=7, 2 | 3) => 4,
        (x @ 8.., _) => x,
        _ => 5,
    }
}

#[leanfran::model]
pub fn guard_or(a: u8, k: u8) -> u8 {
    match a {
        0 | 1 | 2 if k == 1 => 1,
        0 | 3 => 2,
        LIM => 7,
        _ => 3,
    }
}

#[leanfran::model]
pub fn ranges(a: i8) -> u8 {
    match a {
        i8::MIN..=-1 => 1,
        0 => 2,
        1..10 => 3,
        _ => 4,
    }
}

#[leanfran::model]
pub fn ranges128(a: i128) -> u8 {
    match a {
        i128::MIN..=-1 => 1,
        0 => 2,
        1..10 => 3,
        _ => 4,
    }
}

#[leanfran::model]
pub fn binding(a: u8) -> u8 {
    match a {
        n @ (1 | 3) => n,
        n => !n,
    }
}

#[leanfran::model]
pub fn nested(a: Option<(u8, bool)>) -> u8 {
    match a {
        Some((x, true)) if x > 1 => x,
        Some((_, false)) => 1,
        Some(_) => 2,
        None => 3,
    }
}

#[leanfran::model]
pub fn reborrow(a: u8, b: u8, c: bool) -> (u8, u8) {
    let (mut x, mut y) = (a, b);
    {
        let r = pick(&mut x, &mut y, c);
        *r = 9;
    }
    (x, y)
}

#[leanfran::model]
pub fn two_phase(a: u8) -> Vec<u8> {
    let mut v = vec![a];
    v.push(v.len() as u8);
    v
}

#[leanfran::model]
pub fn mem_swap(a: u8, b: u8) -> (u8, u8) {
    let (mut x, mut y) = (a, b);
    std::mem::swap(&mut x, &mut y);
    (x, y)
}

#[leanfran::model]
pub fn mem_replace(a: u8) -> (u8, u8) {
    let mut x = a;
    let y = std::mem::replace(&mut x, 3);
    (x, y)
}

#[leanfran::model]
pub fn while_(a: u8) -> u8 {
    let mut n = a;
    'l: while n > 3 {
        n /= 2;
    }
    n
}

#[leanfran::model]
pub fn while_let(a: u8) -> u8 {
    let mut n = Some(a);
    let mut c = 0;
    'l: while let Some(x) = n {
        c += 1;
        n = if x > 2 { Some(x / 2) } else { None };
    }
    c
}

#[leanfran::model]
pub fn recur(a: u8) -> u32 {
    fact(a & 7)
}

#[leanfran::model]
pub fn mutual(a: u8) -> bool {
    even(a)
}

#[leanfran::model]
pub fn const_generic(a: [u8; 3]) -> usize {
    cgen(a) + cgen([0u8; 2])
}

#[leanfran::model]
pub fn closure(a: u8, b: u8) -> u8 {
    apply(|x| x ^ b, a)
}

#[leanfran::model]
pub fn closure_move(a: u8) -> u8 {
    let mut n = a;
    let f = move || {
        n = 3;
        n
    };
    let mut f = f;
    let r = f();
    n ^ r
}

#[leanfran::model]
pub fn closure_direct(a: u8) -> u8 {
    let mut n = a;
    let mut f = |k: u8| {
        n = k;
    };
    f(3);
    n
}

#[leanfran::model]
pub fn const_fn(a: u32) -> u32 {
    cf(a) ^ CF
}

#[leanfran::model]
pub fn uninit(a: u8) -> u8 {
    let x;
    if a > 2 {
        x = 1
    } else {
        x = 2
    }
    x
}

#[leanfran::model]
pub fn ret_early(a: u8) -> u8 {
    if a > 2 {
        return 1;
    }
    let x = if a == 0 { return 2 } else { 3 };
    x
}

#[leanfran::model]
pub fn int_overflow_branch(a: u8) -> u8 {
    let _ = a + 200;
    1
}

#[leanfran::model]
pub fn unused_div(a: u8) -> u8 {
    let _x = 1 / a;
    1
}

#[leanfran::model]
pub fn discard_idx(s: &[u8]) -> u8 {
    s[1];
    1
}

#[leanfran::model]
pub fn wild_ref(s: &[u8]) -> u8 {
    let _ = &s[2];
    1
}

#[leanfran::model]
pub fn usize_const(a: u64) -> bool {
    const K: u64 = usize::MAX as u64;
    a == K
}
