#[leanfran::model]
pub fn idx(s: &[u8], i: usize) -> u8 {
    s[i]
}

#[leanfran::model]
pub fn set_arr(s: [u8; 3], i: usize) -> [u8; 3] {
    let mut s = s;
    s[i] = 9;
    s
}

#[leanfran::model]
pub fn get(s: &[u8], i: usize) -> Option<u8> {
    match s.get(i) {
        Some(x) => Some(*x),
        None => None,
    }
}

#[leanfran::model]
pub fn get_r(s: &[u8], i: usize, j: usize) -> Option<usize> {
    match s.get(i..j) {
        Some(x) => Some(x.len()),
        None => None,
    }
}

#[leanfran::model]
pub fn get_mut(s: Vec<u8>, i: usize) -> Vec<u8> {
    let mut s = s;
    if let Some(x) = s.get_mut(i) {
        *x = 9;
    }
    s
}

#[leanfran::model]
pub fn get_mut_rf(s: [u8; 4], i: usize) -> [u8; 4] {
    let mut s = s;
    if let Some(x) = s.get_mut(i..) {
        x[0] = 9;
    }
    s
}

#[leanfran::model]
pub fn get_mut_rf_noop(s: Vec<u8>, i: usize) -> Vec<u8> {
    let mut s = s;
    if let Some(x) = s[..].get_mut(i..) {
        if x.len() > 1 {
            x[0] = 9;
        }
    }
    s
}

#[leanfran::model]
pub fn get_mut_rt(s: [u8; 4], i: usize) -> [u8; 4] {
    let mut s = s;
    if let Some(x) = s.get_mut(..i) {
        x[0] = 9;
    }
    s
}

#[leanfran::model]
pub fn get_mut_r(s: [u8; 4], i: usize, j: usize) -> [u8; 4] {
    let mut s = s;
    if let Some(x) = s.get_mut(i..j) {
        if x.len() > 0 {
            x[0] = 9;
        }
    }
    s
}

#[leanfran::model]
pub fn range(s: &[u8], i: usize, j: usize) -> usize {
    s[i..j].len()
}

#[leanfran::model]
pub fn range_to(s: &[u8], j: usize) -> usize {
    s[..j].len()
}

#[leanfran::model]
pub fn range_from(s: &[u8], i: usize) -> usize {
    s[i..].len()
}

#[leanfran::model]
pub fn range_val(s: &[u8], i: usize, j: usize, k: usize) -> u8 {
    s[i..j][k]
}

#[leanfran::model]
pub fn range_mut(s: Vec<u8>, i: usize, j: usize) -> Vec<u8> {
    let mut s = s;
    s[i..j][0] = 9;
    s
}

#[leanfran::model]
pub fn range_mut_from(s: Vec<u8>, i: usize) -> Vec<u8> {
    let mut s = s;
    s[i..][0] = 9;
    s
}

#[leanfran::model]
pub fn range_mut_arr(s: [u8; 4], i: usize, j: usize) -> [u8; 4] {
    let mut s = s;
    s[i..j][1] = 9;
    s
}

#[leanfran::model]
pub fn arr_range_from(s: [u8; 4], i: usize) -> [u8; 4] {
    let mut s = s;
    s[i..][0] = 9;
    s
}

#[leanfran::model]
pub fn split_at(s: &[u8], i: usize) -> (usize, usize) {
    let (a, b) = s.split_at(i);
    (a.len(), b.len())
}

#[leanfran::model]
pub fn split_at_mut(s: Vec<u8>, i: usize) -> Vec<u8> {
    let mut s = s;
    {
        let (a, b) = s.split_at_mut(i);
        a[0] = 8;
        b[0] = 9;
    }
    s
}

#[leanfran::model]
pub fn contains(s: &[u8], x: u8) -> bool {
    s.contains(&x)
}

#[leanfran::model]
pub fn swap(s: Vec<u8>, i: usize, j: usize) -> Vec<u8> {
    let mut s = s;
    s.swap(i, j);
    s
}

#[leanfran::model]
pub fn reverse(s: Vec<u8>) -> Vec<u8> {
    let mut s = s;
    s.reverse();
    s
}

#[leanfran::model]
pub fn fill(s: Vec<u8>, x: u8) -> Vec<u8> {
    let mut s = s;
    s.fill(x);
    s
}

#[leanfran::model]
pub fn copy(s: [u8; 3], t: &[u8]) -> [u8; 3] {
    let mut s = s;
    s.copy_from_slice(t);
    s
}

#[leanfran::model]
pub fn push(s: Vec<u8>, x: u8) -> Vec<u8> {
    let mut s = s;
    s.push(x);
    s
}

#[leanfran::model]
pub fn insert(s: Vec<u8>, i: usize, x: u8) -> Vec<u8> {
    let mut s = s;
    s.insert(i, x);
    s
}

#[leanfran::model]
pub fn resize(s: Vec<u8>, i: u8, x: u8) -> Vec<u8> {
    let mut s = s;
    s.resize((i & 7) as usize, x);
    s
}

#[leanfran::model]
pub fn extend(s: Vec<u8>, t: &[u8]) -> Vec<u8> {
    let mut s = s;
    s.extend_from_slice(t);
    s
}

#[leanfran::model]
pub fn from_elem(x: u8, n: u8) -> Vec<u8> {
    vec![x; (n & 7) as usize]
}

#[leanfran::model]
pub fn to_vec(s: &[u8]) -> Vec<u8> {
    s.to_vec()
}

#[leanfran::model]
pub fn arr_repeat(x: u8) -> [u8; 4] {
    [x; 4]
}

#[leanfran::model]
pub fn arr_eq(s: [u8; 3], t: [u8; 3]) -> bool {
    s == t
}

#[leanfran::model]
pub fn sl_ne(s: &[u8], t: &[u8]) -> bool {
    s != t
}

#[leanfran::model]
pub fn v_eq(s: Vec<u8>, t: Vec<u8>) -> bool {
    s == t
}

#[leanfran::model]
pub fn v_ne(s: Vec<u8>, t: Vec<u8>) -> bool {
    s != t
}

#[leanfran::model]
pub fn arr_try(s: &[u8]) -> Option<[u8; 2]> {
    match <[u8; 2]>::try_from(s) {
        Ok(a) => Some(a),
        Err(_) => None,
    }
}

#[leanfran::model]
pub fn arr_try_mut(s: Vec<u8>) -> Vec<u8> {
    let mut s = s;
    if let Ok(a) = <&mut [u8; 2]>::try_from(&mut s[..]) {
        a[1] = 9;
    }
    s
}

#[leanfran::model]
pub fn arr_from_fn(x: u8) -> [u8; 3] {
    std::array::from_fn(|i| x / (i as u8 + 1))
}

#[leanfran::model]
pub fn arr_as_mut2(s: [u8; 3]) -> [u8; 3] {
    let mut s = s;
    {
        let r: &mut [u8] = s.as_mut();
        r[2] = 9;
    }
    s
}

#[leanfran::model]
pub fn vec_from_arr(s: [u8; 3]) -> Vec<u8> {
    Vec::from(s)
}

#[leanfran::model]
pub fn chunks_exact(s: &[u8], n: u8) -> u32 {
    let mut t = 0u32;
    'l: for c in s.chunks_exact((n & 3) as usize) {
        t = t * 7 + c[0] as u32 + c.len() as u32;
    }
    t
}

#[leanfran::model]
pub fn arr_pat(s: [u8; 3]) -> u8 {
    let [a, b, c] = s;
    a ^ b ^ c
}

#[leanfran::model]
pub fn arr2(s: [[u8; 2]; 2], i: usize, j: usize) -> [[u8; 2]; 2] {
    let mut s = s;
    s[i][j] = 9;
    s
}

#[leanfran::model]
pub fn zst(n: u8) -> usize {
    let mut v: Vec<()> = Vec::new();
    'l: for _ in 0..(n & 3) {
        v.push(());
    }
    v.len()
}

#[leanfran::model]
pub fn deref_mut(s: Vec<u8>) -> Vec<u8> {
    let mut s = s;
    {
        let r: &mut [u8] = &mut s;
        if r.len() > 0 {
            r[0] = 9;
        }
    }
    s
}
