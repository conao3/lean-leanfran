#[leanfran::model]
pub fn add8(a: u8, b: u8) -> u8 {
    a + b
}

#[leanfran::model]
pub fn sub_i8(a: i8, b: i8) -> i8 {
    a - b
}

#[leanfran::model]
pub fn sub_u32(a: u32, b: u32) -> u32 {
    a - b
}

#[leanfran::model]
pub fn mul_i64(a: i64, b: i64) -> i64 {
    a * b
}

#[leanfran::model]
pub fn mul_u128(a: u128, b: u128) -> u128 {
    a * b
}

#[leanfran::model]
pub fn add_isize(a: isize, b: isize) -> isize {
    a + b
}

#[leanfran::model]
pub fn div_i32(a: i32, b: i32) -> i32 {
    a / b
}

#[leanfran::model]
pub fn rem_i32(a: i32, b: i32) -> i32 {
    a % b
}

#[leanfran::model]
pub fn rem_i8(a: i8, b: i8) -> i8 {
    a % b
}

#[leanfran::model]
pub fn rem_isize(a: isize, b: isize) -> isize {
    a % b
}

#[leanfran::model]
pub fn rem_u8(a: u8, b: u8) -> u8 {
    a % b
}

#[leanfran::model]
pub fn neg_i128(a: i128) -> i128 {
    -a
}

#[leanfran::model]
pub fn not_i8(a: i8) -> i8 {
    !a
}

#[leanfran::model]
pub fn and_i8(a: i8, b: i8) -> i8 {
    a & b
}

#[leanfran::model]
pub fn xor_i128(a: i128, b: i128) -> i128 {
    a ^ b
}

#[leanfran::model]
pub fn bxor(a: bool, b: bool) -> bool {
    a ^ b
}

#[leanfran::model]
pub fn shl_i8(a: i8, b: i32) -> i8 {
    a << b
}

#[leanfran::model]
pub fn shr_i32(a: i32, b: u32) -> i32 {
    a >> b
}

#[leanfran::model]
pub fn shr_u64(a: u64, b: i8) -> u64 {
    a >> b
}

#[leanfran::model]
pub fn shl_u128(a: u128, b: u128) -> u128 {
    a << b
}

#[leanfran::model]
pub fn shl_usize(a: usize, b: usize) -> usize {
    a << b
}

#[leanfran::model]
pub fn eq(a: i32, b: i32) -> bool {
    a == b
}

#[leanfran::model]
pub fn lt(a: i8, b: i8) -> bool {
    a < b
}

#[leanfran::model]
pub fn ge(a: i128, b: i128) -> bool {
    a >= b
}

#[leanfran::model]
pub fn lt_bool(a: bool, b: bool) -> bool {
    a < b
}

#[leanfran::model]
pub fn eq_unit(a: (), b: ()) -> bool {
    a == b
}

#[leanfran::model]
pub fn cast_i8_u128(a: i8) -> u128 {
    a as u128
}

#[leanfran::model]
pub fn cast_u64_i32(a: u64) -> i32 {
    a as i32
}

#[leanfran::model]
pub fn cast_u128_i16(a: u128) -> i16 {
    a as i16
}

#[leanfran::model]
pub fn cast_i32_usize(a: i32) -> usize {
    a as usize
}

#[leanfran::model]
pub fn cast_bool_i32(a: bool) -> i32 {
    a as i32
}

#[leanfran::model]
pub fn from_i8(a: i8) -> i64 {
    i64::from(a)
}

#[leanfran::model]
pub fn from_bool(a: bool) -> u8 {
    u8::from(a)
}

#[leanfran::model]
pub fn try_into_u32(a: usize) -> bool {
    let r: Result<u32, _> = a.try_into();
    r.is_ok()
}

#[leanfran::model]
pub fn usize_max(a: usize) -> bool {
    a == usize::MAX
}

#[leanfran::model]
pub fn isize_min(a: isize) -> bool {
    a == isize::MIN
}

#[leanfran::model]
pub fn usize_bits(a: u32) -> u32 {
    a & usize::BITS
}
