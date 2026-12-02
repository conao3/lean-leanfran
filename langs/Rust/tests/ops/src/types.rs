#[derive(Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Debug)]
pub enum E {
    A = 5,
    B = 1,
    C = 3,
}
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
#[repr(u8)]
pub enum G {
    A = 0,
    B,
    C = 200,
}
#[derive(Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Debug)]
pub enum H {
    X(u8),
    Y { a: u8, b: i8 },
    Z,
}
#[derive(Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Debug, Default)]
pub struct P {
    pub a: u8,
    pub b: i8,
}
#[derive(Clone, Copy, PartialEq, Debug, Default)]
pub struct Q(pub u8, pub bool);
#[derive(Clone, Copy)]
pub struct U {
    pub v: u8,
}
impl PartialEq for U {
    fn eq(&self, o: &U) -> bool {
        self.v <= o.v
    }
}
#[derive(Clone, Copy)]
pub struct N {
    pub v: u8,
}
impl PartialEq for N {
    fn eq(&self, o: &N) -> bool {
        self.v == o.v
    }
    fn ne(&self, o: &N) -> bool {
        self.v < o.v
    }
}
pub trait T {
    const K: u8;
    fn m(&self) -> u8;
    fn d(&self) -> u8 {
        self.m() / 2
    }
}
impl T for P {
    const K: u8 = 7;
    fn m(&self) -> u8 {
        self.a
    }
}
impl T for Q {
    const K: u8 = 9;
    fn m(&self) -> u8 {
        self.0
    }
    fn d(&self) -> u8 {
        1
    }
}
fn gen<X: T>(x: &X) -> u8 {
    x.d() ^ X::K
}
fn e(x: u8) -> E {
    match x {
        0 => E::A,
        1 => E::B,
        _ => E::C,
    }
}
fn h(x: u8, y: u8) -> H {
    match x {
        0 => H::X(y),
        1 => H::Y {
            a: y,
            b: (y & 127) as i8,
        },
        _ => H::Z,
    }
}
const C1: u8 = 3;
const C2: u32 = (C1 as u32) << 4;
static S1: [u8; 3] = [4, 5, 6];
impl std::ops::Add for P {
    type Output = P;
    fn add(self, o: P) -> P {
        P {
            a: self.a ^ o.a,
            b: self.b,
        }
    }
}
impl std::ops::Neg for P {
    type Output = P;
    fn neg(self) -> P {
        P {
            a: !self.a,
            b: self.b,
        }
    }
}
impl std::ops::Index<u8> for P {
    type Output = u8;
    fn index(&self, i: u8) -> &u8 {
        &self.a
    }
}
impl From<u8> for P {
    fn from(x: u8) -> P {
        P { a: x, b: 1 }
    }
}

#[leanfran::model]
pub fn enum_lt(a: u8, b: u8) -> bool {
    e(a) < e(b)
}

#[leanfran::model]
pub fn enum_max(a: u8, b: u8) -> i32 {
    e(a).max(e(b)) as i32
}

#[leanfran::model]
pub fn enum_as(a: u8) -> i32 {
    e(a) as i32
}

#[leanfran::model]
pub fn enum_g_as_u64(a: bool) -> u64 {
    (if a { G::A } else { G::C }) as u64
}

#[leanfran::model]
pub fn enum_h_eq(a: u8, b: u8, x: u8, y: u8) -> bool {
    h(a & 3, x) == h(b & 3, y)
}

#[leanfran::model]
pub fn enum_h_lt(a: u8, b: u8, x: u8, y: u8) -> bool {
    h(a & 3, x) < h(b & 3, y)
}

#[leanfran::model]
pub fn struct_eq(a: u8, b: i8, c: u8, d: i8) -> bool {
    P { a, b } == P { a: c, b: d }
}

#[leanfran::model]
pub fn struct_lt(a: u8, b: i8, c: u8, d: i8) -> bool {
    P { a, b } < P { a: c, b: d }
}

#[leanfran::model]
pub fn struct_max(a: u8, b: i8, c: u8, d: i8) -> (u8, i8) {
    let m = P { a, b }.max(P { a: c, b: d });
    (m.a, m.b)
}

#[leanfran::model]
pub fn struct_default(a: u8) -> (u8, i8) {
    let p = P::default();
    (p.a, p.b)
}

#[leanfran::model]
pub fn struct_update(a: u8) -> (u8, i8) {
    let p = P { a: 1, b: 2 };
    let q = P { a, ..p };
    (q.a, q.b)
}

#[leanfran::model]
pub fn user_ne(a: u8, b: u8) -> bool {
    U { v: a } != U { v: b }
}

#[leanfran::model]
pub fn user_arr_eq(a: u8, b: u8) -> bool {
    [U { v: a }] == [U { v: b }]
}

#[leanfran::model]
pub fn user_vec_eq(a: u8, b: u8) -> bool {
    vec![U { v: a }] == vec![U { v: b }]
}

#[leanfran::model]
pub fn n_ne(a: u8, b: u8) -> bool {
    N { v: a } != N { v: b }
}

#[leanfran::model]
pub fn n_arr_eq(a: u8, b: u8) -> bool {
    [N { v: a }] == [N { v: b }]
}

#[leanfran::model]
pub fn n_slice_ne(a: u8, b: u8) -> bool {
    let (x, y) = ([N { v: a }], [N { v: b }]);
    x[..] != y[..]
}

#[leanfran::model]
pub fn trait_d(a: u8) -> u8 {
    gen(&P { a, b: 0 })
}

#[leanfran::model]
pub fn trait_o(a: u8) -> u8 {
    gen(&Q(a, true))
}

#[leanfran::model]
pub fn consts(a: u8) -> u32 {
    C2 ^ a as u32
}

#[leanfran::model]
pub fn statics(a: usize) -> u8 {
    S1[a]
}

#[leanfran::model]
pub fn op_index(a: u8) -> u8 {
    P { a, b: 0 }[3]
}

#[leanfran::model]
pub fn op_from(a: u8) -> u8 {
    let p: P = a.into();
    p.a
}

#[leanfran::model]
pub fn box_mut(a: u8) -> u8 {
    let mut b = Box::new(a);
    *b /= 2;
    *b
}
