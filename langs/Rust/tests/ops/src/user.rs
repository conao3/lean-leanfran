#[derive(Copy)]
pub struct C {
    pub v: u8,
}
impl Clone for C {
    fn clone(&self) -> C {
        C {
            v: self.v.wrapping_add(1),
        }
    }
}
pub struct K {
    pub v: u8,
}
impl Clone for K {
    fn clone(&self) -> K {
        K {
            v: self.v.wrapping_add(1),
        }
    }
}
pub struct M {
    pub v: u8,
}
impl Clone for M {
    fn clone(&self) -> M {
        M { v: self.v }
    }
    fn clone_from(&mut self, o: &M) {
        self.v = o.v.wrapping_add(7);
    }
}
#[derive(Clone, Copy, PartialEq, Eq)]
pub struct O {
    pub v: u8,
}
impl PartialOrd for O {
    fn partial_cmp(&self, o: &O) -> Option<std::cmp::Ordering> {
        if self.v == 3 {
            None
        } else {
            o.v.partial_cmp(&self.v)
        }
    }
}
impl Ord for O {
    fn cmp(&self, o: &O) -> std::cmp::Ordering {
        self.v.cmp(&o.v)
    }
}
#[derive(Clone, Copy, PartialEq, Eq)]
pub struct O2 {
    pub v: u8,
}
impl PartialOrd for O2 {
    fn partial_cmp(&self, o: &O2) -> Option<std::cmp::Ordering> {
        Some(self.cmp(o))
    }
    fn lt(&self, o: &O2) -> bool {
        self.v > o.v
    }
    fn ge(&self, o: &O2) -> bool {
        self.v == 1
    }
}
impl Ord for O2 {
    fn cmp(&self, o: &O2) -> std::cmp::Ordering {
        self.v.cmp(&o.v)
    }
}
#[derive(Clone, Copy, PartialEq, Eq, PartialOrd, Ord)]
pub struct W(pub O2);
#[derive(Clone, Copy)]
pub struct Z {
    pub v: u8,
}
impl PartialEq for Z {
    fn eq(&self, o: &Z) -> bool {
        10 / o.v > self.v
    }
}
#[derive(Clone, Copy, PartialEq)]
pub struct ZZ(pub Z, pub u8);
#[derive(Clone)]
pub struct KK(pub K, pub u8);

#[leanfran::model]
pub fn c_arr(a: u8) -> u8 {
    let x = [C { v: a }, C { v: 1 }];
    let y = x.clone();
    y[0].v
}

#[leanfran::model]
pub fn c_vec(a: u8) -> u8 {
    let x = vec![C { v: a }];
    let y = x.clone();
    y[0].v
}

#[leanfran::model]
pub fn k_box(a: u8) -> u8 {
    let x = Box::new(K { v: a });
    let y = x.clone();
    y.v
}

#[leanfran::model]
pub fn k_derive(a: u8) -> u8 {
    let x = KK(K { v: a }, 0);
    let y = x.clone();
    y.0.v
}

#[leanfran::model]
pub fn m_from(a: u8) -> u8 {
    let mut x = M { v: 1 };
    x.clone_from(&M { v: a });
    x.v
}

#[leanfran::model]
pub fn o_lt(a: u8, b: u8) -> bool {
    O { v: a } < O { v: b }
}

#[leanfran::model]
pub fn o_max(a: u8, b: u8) -> u8 {
    O { v: a }.max(O { v: b }).v
}

#[leanfran::model]
pub fn o_clamp(a: u8, b: u8, c: u8) -> u8 {
    O { v: a }.clamp(O { v: b }, O { v: c }).v
}

#[leanfran::model]
pub fn o2_le(a: u8, b: u8) -> bool {
    O2 { v: a } <= O2 { v: b }
}

#[leanfran::model]
pub fn w_max(a: u8, b: u8) -> u8 {
    W(O2 { v: a }).max(W(O2 { v: b })).0.v
}

#[leanfran::model]
pub fn z_eq(a: u8, b: u8) -> bool {
    Z { v: a } == Z { v: b }
}

#[leanfran::model]
pub fn z_derive(a: u8, b: u8, c: u8) -> bool {
    ZZ(Z { v: a }, c) == ZZ(Z { v: b }, 1)
}

#[leanfran::model]
pub fn z_arr(a: u8, b: u8, c: u8) -> bool {
    [Z { v: a }, Z { v: c }] == [Z { v: b }, Z { v: 0 }]
}
