#[derive(Clone, Debug, PartialEq, leanfran::Model)]
pub enum One {
    V,
}

#[derive(Clone, Debug, PartialEq, leanfran::Model)]
pub enum Three {
    A = 5,
    B = 1,
    C = 3,
}

#[derive(Clone, Debug, PartialEq, leanfran::Model)]
pub struct Tuple(pub u32);

#[derive(Clone, Debug, PartialEq, leanfran::Model)]
pub enum Only {
    V(u64),
}

#[derive(Clone, Debug, PartialEq, leanfran::Model)]
pub struct Mixed {
    pub a: u8,
    pub b: u64,
    pub c: bool,
    pub d: i16,
    pub e: Vec<u8>,
    pub f: Option<i128>,
    pub g: usize,
    pub h: Three,
}

#[derive(Clone, Debug, PartialEq, leanfran::Model)]
pub enum Fields {
    A(u8, i64),
    B { x: Vec<u16>, y: bool },
    C,
    D(Box<Mixed>),
}

#[derive(Clone, Debug, PartialEq, leanfran::Model)]
pub struct Nested {
    pub o: Option<Three>,
    pub r: Result<i8, Tuple>,
    pub t: (u8, Only),
    pub u: [Three; 2],
    pub v: Vec<(One, u128)>,
    pub w: Option<Option<bool>>,
}

#[derive(Clone, Debug, PartialEq, leanfran::Model)]
pub enum Both {
    V {
        a: bool,
        b: Vec<u8>,
        c: One,
        d: Three,
    },
}

#[derive(Clone, Debug, PartialEq, leanfran::Model)]
pub struct Units {
    pub a: One,
    pub b: bool,
    pub c: (),
    pub d: Only,
    pub e: Option<One>,
}

#[derive(Clone, Debug, PartialEq, leanfran::Model)]
pub struct Pair<T> {
    pub a: T,
    pub b: T,
}

#[leanfran::model]
pub fn one(x: One) -> (One, u8) {
    match x {
        One::V => (x, 1),
    }
}

#[leanfran::model]
pub fn three(x: Three) -> (i32, Three) {
    match x {
        Three::A => (1, Three::B),
        Three::B => (2, Three::C),
        Three::C => (3, Three::A),
    }
}

#[leanfran::model]
pub fn only(x: Only) -> (u64, Only) {
    let Only::V(n) = x;
    (n, Only::V(n ^ 1))
}

#[leanfran::model]
pub fn mixed(x: Mixed) -> (u64, (bool, (i16, Mixed))) {
    let mut y = x;
    let n = y.b ^ (y.a as u64) ^ (y.g as u64);
    y.d ^= 1;
    y.g ^= 1;
    (n, (y.c, (y.d, y)))
}

#[leanfran::model]
pub fn fields(x: Fields) -> (i64, Fields) {
    match x {
        Fields::A(a, b) => (b, Fields::A(a ^ 1, b)),
        Fields::B { x, y } => (1, Fields::B { x, y: !y }),
        Fields::C => (2, Fields::A(3, -4)),
        Fields::D(m) => (m.b as i64, Fields::D(m)),
    }
}

#[leanfran::model]
pub fn nested(x: Nested) -> (u64, Nested) {
    let Only::V(n) = x.t.1;
    let m = match &x.r {
        Ok(a) => *a as u64,
        Err(t) => t.0 as u64,
    };
    (n ^ m, x)
}

#[leanfran::model]
pub fn pair(x: Pair<i8>) -> Pair<i8> {
    Pair { a: x.b, b: x.a }
}

#[leanfran::model]
pub fn both(x: Both) -> (bool, Both) {
    let Both::V { a, b, c, d } = x;
    let d = match d {
        Three::A => Three::B,
        _ => Three::A,
    };
    (a, Both::V { a: !a, b, c, d })
}

#[leanfran::model]
pub fn units(x: Units) -> (bool, (u64, Units)) {
    let mut y = x;
    let Only::V(n) = y.d;
    y.b = !y.b;
    (!y.b, (n, y))
}
