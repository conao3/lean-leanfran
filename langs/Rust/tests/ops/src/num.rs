#[leanfran::model]
pub fn wsub(a: i8, b: i8) -> i8 {
    a.wrapping_sub(b)
}

#[leanfran::model]
pub fn wmul(a: i64, b: i64) -> i64 {
    a.wrapping_mul(b)
}

#[leanfran::model]
pub fn wshl(a: u8, b: u32) -> u8 {
    a.wrapping_shl(b)
}

#[leanfran::model]
pub fn wshr(a: i8, b: u32) -> i8 {
    a.wrapping_shr(b)
}

#[leanfran::model]
pub fn cadd(a: u8, b: u8) -> Option<u8> {
    a.checked_add(b)
}

#[leanfran::model]
pub fn csub(a: i8, b: i8) -> Option<i8> {
    a.checked_sub(b)
}

#[leanfran::model]
pub fn cmul(a: u64, b: u64) -> Option<u64> {
    a.checked_mul(b)
}

#[leanfran::model]
pub fn cdiv(a: i8, b: i8) -> Option<i8> {
    a.checked_div(b)
}

#[leanfran::model]
pub fn crem(a: i8, b: i8) -> Option<i8> {
    a.checked_rem(b)
}

#[leanfran::model]
pub fn sadd_i(a: i8, b: i8) -> i8 {
    a.saturating_add(b)
}

#[leanfran::model]
pub fn ssub(a: u32, b: u32) -> u32 {
    a.saturating_sub(b)
}

#[leanfran::model]
pub fn ssub_i(a: i128, b: i128) -> i128 {
    a.saturating_sub(b)
}

#[leanfran::model]
pub fn oadd_i(a: i8, b: i8) -> (i8, bool) {
    a.overflowing_add(b)
}

#[leanfran::model]
pub fn osub(a: u16, b: u16) -> (u16, bool) {
    a.overflowing_sub(b)
}

#[leanfran::model]
pub fn omul_i(a: i128, b: i128) -> (i128, bool) {
    a.overflowing_mul(b)
}

#[leanfran::model]
pub fn odiv(a: i8, b: i8) -> (i8, bool) {
    a.overflowing_div(b)
}

#[leanfran::model]
pub fn lz_i(a: i32) -> u32 {
    a.leading_zeros()
}

#[leanfran::model]
pub fn lz128(a: u128) -> u32 {
    a.leading_zeros()
}

#[leanfran::model]
pub fn rl(a: u8, b: u32) -> u8 {
    a.rotate_left(b)
}

#[leanfran::model]
pub fn rr128(a: u128, b: u32) -> u128 {
    a.rotate_right(b)
}

#[leanfran::model]
pub fn is_pow2(a: u8) -> bool {
    a.is_power_of_two()
}

#[leanfran::model]
pub fn div_ceil(a: u8, b: u8) -> u8 {
    a.div_ceil(b)
}

#[leanfran::model]
pub fn mult_of(a: u8, b: u8) -> bool {
    a.is_multiple_of(b)
}

#[leanfran::model]
pub fn cast_u(a: i128) -> u128 {
    a.cast_unsigned()
}

#[leanfran::model]
pub fn to_le(a: u32) -> [u8; 4] {
    a.to_le_bytes()
}

#[leanfran::model]
pub fn from_be(a: [u8; 4]) -> u32 {
    u32::from_be_bytes(a)
}

#[leanfran::model]
pub fn min(a: i8, b: i8) -> i8 {
    a.min(b)
}

#[leanfran::model]
pub fn cmax(a: u8, b: u8) -> u8 {
    std::cmp::max(a, b)
}

#[leanfran::model]
pub fn clamp(a: i8, b: i8, c: i8) -> i8 {
    a.clamp(b, c)
}

#[leanfran::model]
pub fn cmp(a: i8, b: i8) -> i32 {
    match a.cmp(&b) {
        std::cmp::Ordering::Less => 1,
        std::cmp::Ordering::Equal => 2,
        std::cmp::Ordering::Greater => 3,
    }
}
