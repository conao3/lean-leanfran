//! Fixed-width integers with the results of `lean.h`: wrapping arithmetic, division by zero that
//! gives 0, a remainder by zero that gives the dividend, and shift counts modulo the width.

const std = @import("std");
const value = @import("value.zig");
const bigint = @import("bigint.zig");
const Heap = @import("heap.zig").Heap;
const Error = @import("../leanfran.zig").Error;

const V = value.V;
const box = value.box;
const natLow = bigint.natLow;
const intLow = bigint.intLow;

/// Truncated division. `minInt / -1` wraps.
pub inline fn sdiv(comptime T: type, a: T, b: T) T {
    if (b == 0) return 0;
    if (b == -1) return 0 -% a;
    return @divTrunc(a, b);
}

/// The remainder of `sdiv`, with the sign of `a`.
pub inline fn smod(comptime T: type, a: T, b: T) T {
    if (b == 0) return a;
    if (b == -1) return 0;
    return @rem(a, b);
}

/// Truncates `a` and saturates at the bounds of `T`; NaN gives 0.
pub inline fn floatToInt(comptime T: type, a: anytype) T {
    const F = @TypeOf(a);
    const info = @typeInfo(T).int;
    const signed = info.signedness == .signed;
    // 2^(value bits) is exact in both float types, unlike the largest integer.
    const limit = comptime std.math.pow(F, 2, @floatFromInt(info.bits - @intFromBool(signed)));
    // `std.math.isNan` is no inline function, so it would not stop the analysis of a constant NaN.
    if (a != a) return 0;
    if (a >= limit) return std.math.maxInt(T);
    if (signed) {
        if (a <= -limit) return std.math.minInt(T);
    } else if (a <= 0) return 0;
    return @intFromFloat(a);
}

/// `mixHash`.
pub inline fn lean_uint32_mix_hash(a: u32, b: u32) u32 {
    var k = b *% 0xcc9e2d51;
    k ^= k >> 15;
    k *%= 0x1b873593;
    return std.math.rotl(u32, a ^ k, 13) *% 5 +% 0xe6546b64;
}

pub inline fn lean_uint64_mul_mod(a: u64, b: u64, m: u64) u64 {
    if (m == 0) return a *% b;
    return @intCast(@as(u128, a) * b % m);
}

pub inline fn lean_uint64_mix_hash(a: u64, b: u64) u64 {
    const m: u64 = 0xc6a4a7935bd1e995;
    var k = b *% m;
    k ^= k >> 47;
    k ^= m;
    return (a ^ k) *% m;
}

// uint8

pub inline fn lean_uint8_of_nat(a: V) u8 {
    return @truncate(natLow(a));
}

/// Consumes `a`.
pub inline fn lean_uint8_of_nat_mk(h: *Heap, a: V) u8 {
    const r = lean_uint8_of_nat(a);
    h.dec(a);
    return r;
}

pub inline fn lean_uint8_to_nat(a: u8) V {
    return box(a);
}

pub inline fn lean_uint8_add(a: u8, b: u8) u8 {
    return a +% b;
}

pub inline fn lean_uint8_sub(a: u8, b: u8) u8 {
    return a -% b;
}

pub inline fn lean_uint8_mul(a: u8, b: u8) u8 {
    return a *% b;
}

pub inline fn lean_uint8_neg(a: u8) u8 {
    return 0 -% a;
}

pub inline fn lean_uint8_div(a: u8, b: u8) u8 {
    return if (b == 0) 0 else a / b;
}

pub inline fn lean_uint8_mod(a: u8, b: u8) u8 {
    return if (b == 0) a else a % b;
}

pub inline fn lean_uint8_land(a: u8, b: u8) u8 {
    return a & b;
}

pub inline fn lean_uint8_lor(a: u8, b: u8) u8 {
    return a | b;
}

pub inline fn lean_uint8_xor(a: u8, b: u8) u8 {
    return a ^ b;
}

pub inline fn lean_uint8_complement(a: u8) u8 {
    return ~a;
}

pub inline fn lean_uint8_shift_left(a: u8, b: u8) u8 {
    return a << @truncate(b);
}

pub inline fn lean_uint8_shift_right(a: u8, b: u8) u8 {
    return a >> @truncate(b);
}

pub inline fn lean_uint8_log2(a: u8) u8 {
    return if (a < 2) 0 else 7 - @as(u8, @clz(a));
}

pub inline fn lean_uint8_dec_eq(a: u8, b: u8) u8 {
    return @intFromBool(a == b);
}

pub inline fn lean_uint8_dec_lt(a: u8, b: u8) u8 {
    return @intFromBool(a < b);
}

pub inline fn lean_uint8_dec_le(a: u8, b: u8) u8 {
    return @intFromBool(a <= b);
}

pub inline fn lean_uint8_to_float(a: u8) f64 {
    return @floatFromInt(a);
}

pub inline fn lean_uint8_to_float32(a: u8) f32 {
    return @floatFromInt(a);
}

pub inline fn lean_uint8_of_float(a: f64) u8 {
    return floatToInt(u8, a);
}

pub inline fn lean_uint8_of_float32(a: f32) u8 {
    return floatToInt(u8, a);
}

pub inline fn lean_bool_to_uint8(a: u8) u8 {
    return a;
}

pub inline fn lean_uint8_to_uint16(a: u8) u16 {
    return a;
}

pub inline fn lean_uint8_to_uint32(a: u8) u32 {
    return a;
}

pub inline fn lean_uint8_to_uint64(a: u8) u64 {
    return a;
}

pub inline fn lean_uint8_to_usize(a: u8) usize {
    return a;
}

// uint16

pub inline fn lean_uint16_of_nat(a: V) u16 {
    return @truncate(natLow(a));
}

/// Consumes `a`.
pub inline fn lean_uint16_of_nat_mk(h: *Heap, a: V) u16 {
    const r = lean_uint16_of_nat(a);
    h.dec(a);
    return r;
}

pub inline fn lean_uint16_to_nat(a: u16) V {
    return box(a);
}

pub inline fn lean_uint16_add(a: u16, b: u16) u16 {
    return a +% b;
}

pub inline fn lean_uint16_sub(a: u16, b: u16) u16 {
    return a -% b;
}

pub inline fn lean_uint16_mul(a: u16, b: u16) u16 {
    return a *% b;
}

pub inline fn lean_uint16_neg(a: u16) u16 {
    return 0 -% a;
}

pub inline fn lean_uint16_div(a: u16, b: u16) u16 {
    return if (b == 0) 0 else a / b;
}

pub inline fn lean_uint16_mod(a: u16, b: u16) u16 {
    return if (b == 0) a else a % b;
}

pub inline fn lean_uint16_land(a: u16, b: u16) u16 {
    return a & b;
}

pub inline fn lean_uint16_lor(a: u16, b: u16) u16 {
    return a | b;
}

pub inline fn lean_uint16_xor(a: u16, b: u16) u16 {
    return a ^ b;
}

pub inline fn lean_uint16_complement(a: u16) u16 {
    return ~a;
}

pub inline fn lean_uint16_shift_left(a: u16, b: u16) u16 {
    return a << @truncate(b);
}

pub inline fn lean_uint16_shift_right(a: u16, b: u16) u16 {
    return a >> @truncate(b);
}

pub inline fn lean_uint16_log2(a: u16) u16 {
    return if (a < 2) 0 else 15 - @as(u16, @clz(a));
}

pub inline fn lean_uint16_dec_eq(a: u16, b: u16) u8 {
    return @intFromBool(a == b);
}

pub inline fn lean_uint16_dec_lt(a: u16, b: u16) u8 {
    return @intFromBool(a < b);
}

pub inline fn lean_uint16_dec_le(a: u16, b: u16) u8 {
    return @intFromBool(a <= b);
}

pub inline fn lean_uint16_to_float(a: u16) f64 {
    return @floatFromInt(a);
}

pub inline fn lean_uint16_to_float32(a: u16) f32 {
    return @floatFromInt(a);
}

pub inline fn lean_uint16_of_float(a: f64) u16 {
    return floatToInt(u16, a);
}

pub inline fn lean_uint16_of_float32(a: f32) u16 {
    return floatToInt(u16, a);
}

pub inline fn lean_bool_to_uint16(a: u8) u16 {
    return a;
}

pub inline fn lean_uint16_to_uint8(a: u16) u8 {
    return @truncate(a);
}

pub inline fn lean_uint16_to_uint32(a: u16) u32 {
    return a;
}

pub inline fn lean_uint16_to_uint64(a: u16) u64 {
    return a;
}

pub inline fn lean_uint16_to_usize(a: u16) usize {
    return a;
}

// uint32

pub inline fn lean_uint32_of_nat(a: V) u32 {
    return @truncate(natLow(a));
}

/// Consumes `a`.
pub inline fn lean_uint32_of_nat_mk(h: *Heap, a: V) u32 {
    const r = lean_uint32_of_nat(a);
    h.dec(a);
    return r;
}

pub inline fn lean_uint32_to_nat(a: u32) V {
    return box(a);
}

pub inline fn lean_uint32_add(a: u32, b: u32) u32 {
    return a +% b;
}

pub inline fn lean_uint32_sub(a: u32, b: u32) u32 {
    return a -% b;
}

pub inline fn lean_uint32_mul(a: u32, b: u32) u32 {
    return a *% b;
}

pub inline fn lean_uint32_neg(a: u32) u32 {
    return 0 -% a;
}

pub inline fn lean_uint32_div(a: u32, b: u32) u32 {
    return if (b == 0) 0 else a / b;
}

pub inline fn lean_uint32_mod(a: u32, b: u32) u32 {
    return if (b == 0) a else a % b;
}

pub inline fn lean_uint32_land(a: u32, b: u32) u32 {
    return a & b;
}

pub inline fn lean_uint32_lor(a: u32, b: u32) u32 {
    return a | b;
}

pub inline fn lean_uint32_xor(a: u32, b: u32) u32 {
    return a ^ b;
}

pub inline fn lean_uint32_complement(a: u32) u32 {
    return ~a;
}

pub inline fn lean_uint32_shift_left(a: u32, b: u32) u32 {
    return a << @truncate(b);
}

pub inline fn lean_uint32_shift_right(a: u32, b: u32) u32 {
    return a >> @truncate(b);
}

pub inline fn lean_uint32_log2(a: u32) u32 {
    return if (a < 2) 0 else 31 - @as(u32, @clz(a));
}

pub inline fn lean_uint32_dec_eq(a: u32, b: u32) u8 {
    return @intFromBool(a == b);
}

pub inline fn lean_uint32_dec_lt(a: u32, b: u32) u8 {
    return @intFromBool(a < b);
}

pub inline fn lean_uint32_dec_le(a: u32, b: u32) u8 {
    return @intFromBool(a <= b);
}

pub inline fn lean_uint32_to_float(a: u32) f64 {
    return @floatFromInt(a);
}

pub inline fn lean_uint32_to_float32(a: u32) f32 {
    return @floatFromInt(a);
}

pub inline fn lean_uint32_of_float(a: f64) u32 {
    return floatToInt(u32, a);
}

pub inline fn lean_uint32_of_float32(a: f32) u32 {
    return floatToInt(u32, a);
}

pub inline fn lean_bool_to_uint32(a: u8) u32 {
    return a;
}

pub inline fn lean_uint32_to_uint8(a: u32) u8 {
    return @truncate(a);
}

pub inline fn lean_uint32_to_uint16(a: u32) u16 {
    return @truncate(a);
}

pub inline fn lean_uint32_to_uint64(a: u32) u64 {
    return a;
}

pub inline fn lean_uint32_to_usize(a: u32) usize {
    return a;
}

// uint64

pub inline fn lean_uint64_of_nat(a: V) u64 {
    return @truncate(natLow(a));
}

/// Consumes `a`.
pub inline fn lean_uint64_of_nat_mk(h: *Heap, a: V) u64 {
    const r = lean_uint64_of_nat(a);
    h.dec(a);
    return r;
}

pub inline fn lean_uint64_to_nat(h: *Heap, a: u64) Error!V {
    return bigint.lean_usize_to_nat(h, a);
}

pub inline fn lean_uint64_add(a: u64, b: u64) u64 {
    return a +% b;
}

pub inline fn lean_uint64_sub(a: u64, b: u64) u64 {
    return a -% b;
}

pub inline fn lean_uint64_mul(a: u64, b: u64) u64 {
    return a *% b;
}

pub inline fn lean_uint64_neg(a: u64) u64 {
    return 0 -% a;
}

pub inline fn lean_uint64_div(a: u64, b: u64) u64 {
    return if (b == 0) 0 else a / b;
}

pub inline fn lean_uint64_mod(a: u64, b: u64) u64 {
    return if (b == 0) a else a % b;
}

pub inline fn lean_uint64_land(a: u64, b: u64) u64 {
    return a & b;
}

pub inline fn lean_uint64_lor(a: u64, b: u64) u64 {
    return a | b;
}

pub inline fn lean_uint64_xor(a: u64, b: u64) u64 {
    return a ^ b;
}

pub inline fn lean_uint64_complement(a: u64) u64 {
    return ~a;
}

pub inline fn lean_uint64_shift_left(a: u64, b: u64) u64 {
    return a << @truncate(b);
}

pub inline fn lean_uint64_shift_right(a: u64, b: u64) u64 {
    return a >> @truncate(b);
}

pub inline fn lean_uint64_log2(a: u64) u64 {
    return if (a < 2) 0 else 63 - @as(u64, @clz(a));
}

pub inline fn lean_uint64_dec_eq(a: u64, b: u64) u8 {
    return @intFromBool(a == b);
}

pub inline fn lean_uint64_dec_lt(a: u64, b: u64) u8 {
    return @intFromBool(a < b);
}

pub inline fn lean_uint64_dec_le(a: u64, b: u64) u8 {
    return @intFromBool(a <= b);
}

pub inline fn lean_uint64_to_float(a: u64) f64 {
    return @floatFromInt(a);
}

pub inline fn lean_uint64_to_float32(a: u64) f32 {
    return @floatFromInt(a);
}

pub inline fn lean_uint64_of_float(a: f64) u64 {
    return floatToInt(u64, a);
}

pub inline fn lean_uint64_of_float32(a: f32) u64 {
    return floatToInt(u64, a);
}

pub inline fn lean_bool_to_uint64(a: u8) u64 {
    return a;
}

pub inline fn lean_uint64_to_uint8(a: u64) u8 {
    return @truncate(a);
}

pub inline fn lean_uint64_to_uint16(a: u64) u16 {
    return @truncate(a);
}

pub inline fn lean_uint64_to_uint32(a: u64) u32 {
    return @truncate(a);
}

pub inline fn lean_uint64_to_usize(a: u64) usize {
    return a;
}

// usize

pub inline fn lean_usize_of_nat(a: V) usize {
    return @truncate(natLow(a));
}

/// Consumes `a`.
pub inline fn lean_usize_of_nat_mk(h: *Heap, a: V) usize {
    const r = lean_usize_of_nat(a);
    h.dec(a);
    return r;
}

pub inline fn lean_usize_add(a: usize, b: usize) usize {
    return a +% b;
}

pub inline fn lean_usize_sub(a: usize, b: usize) usize {
    return a -% b;
}

pub inline fn lean_usize_mul(a: usize, b: usize) usize {
    return a *% b;
}

pub inline fn lean_usize_neg(a: usize) usize {
    return 0 -% a;
}

pub inline fn lean_usize_div(a: usize, b: usize) usize {
    return if (b == 0) 0 else a / b;
}

pub inline fn lean_usize_mod(a: usize, b: usize) usize {
    return if (b == 0) a else a % b;
}

pub inline fn lean_usize_land(a: usize, b: usize) usize {
    return a & b;
}

pub inline fn lean_usize_lor(a: usize, b: usize) usize {
    return a | b;
}

pub inline fn lean_usize_xor(a: usize, b: usize) usize {
    return a ^ b;
}

pub inline fn lean_usize_complement(a: usize) usize {
    return ~a;
}

pub inline fn lean_usize_shift_left(a: usize, b: usize) usize {
    return a << @truncate(b);
}

pub inline fn lean_usize_shift_right(a: usize, b: usize) usize {
    return a >> @truncate(b);
}

pub inline fn lean_usize_log2(a: usize) usize {
    return if (a < 2) 0 else 63 - @as(usize, @clz(a));
}

pub inline fn lean_usize_dec_eq(a: usize, b: usize) u8 {
    return @intFromBool(a == b);
}

pub inline fn lean_usize_dec_lt(a: usize, b: usize) u8 {
    return @intFromBool(a < b);
}

pub inline fn lean_usize_dec_le(a: usize, b: usize) u8 {
    return @intFromBool(a <= b);
}

pub inline fn lean_usize_to_float(a: usize) f64 {
    return @floatFromInt(a);
}

pub inline fn lean_usize_to_float32(a: usize) f32 {
    return @floatFromInt(a);
}

pub inline fn lean_usize_of_float(a: f64) usize {
    return floatToInt(usize, a);
}

pub inline fn lean_usize_of_float32(a: f32) usize {
    return floatToInt(usize, a);
}

pub inline fn lean_bool_to_usize(a: u8) usize {
    return a;
}

pub inline fn lean_usize_to_uint8(a: usize) u8 {
    return @truncate(a);
}

pub inline fn lean_usize_to_uint16(a: usize) u16 {
    return @truncate(a);
}

pub inline fn lean_usize_to_uint32(a: usize) u32 {
    return @truncate(a);
}

pub inline fn lean_usize_to_uint64(a: usize) u64 {
    return a;
}

// int8, in the unsigned type of the same width

pub inline fn lean_int8_of_int(a: V) u8 {
    return @truncate(intLow(a));
}

pub inline fn lean_int8_of_nat(a: V) u8 {
    return @truncate(natLow(a));
}

pub inline fn lean_int8_to_int(a: u8) V {
    return bigint.boxSmallInt(@as(i8, @bitCast(a)));
}

pub inline fn lean_int8_add(a: u8, b: u8) u8 {
    return a +% b;
}

pub inline fn lean_int8_sub(a: u8, b: u8) u8 {
    return a -% b;
}

pub inline fn lean_int8_mul(a: u8, b: u8) u8 {
    return a *% b;
}

pub inline fn lean_int8_neg(a: u8) u8 {
    return 0 -% a;
}

pub inline fn lean_int8_div(a: u8, b: u8) u8 {
    return @bitCast(sdiv(i8, @bitCast(a), @bitCast(b)));
}

pub inline fn lean_int8_mod(a: u8, b: u8) u8 {
    return @bitCast(smod(i8, @bitCast(a), @bitCast(b)));
}

pub inline fn lean_int8_abs(a: u8) u8 {
    return @abs(@as(i8, @bitCast(a)));
}

pub inline fn lean_int8_land(a: u8, b: u8) u8 {
    return a & b;
}

pub inline fn lean_int8_lor(a: u8, b: u8) u8 {
    return a | b;
}

pub inline fn lean_int8_xor(a: u8, b: u8) u8 {
    return a ^ b;
}

pub inline fn lean_int8_complement(a: u8) u8 {
    return ~a;
}

pub inline fn lean_int8_shift_left(a: u8, b: u8) u8 {
    return a << @truncate(b);
}

pub inline fn lean_int8_shift_right(a: u8, b: u8) u8 {
    return @bitCast(@as(i8, @bitCast(a)) >> @truncate(b));
}

pub inline fn lean_int8_dec_eq(a: u8, b: u8) u8 {
    return @intFromBool(a == b);
}

pub inline fn lean_int8_dec_lt(a: u8, b: u8) u8 {
    return @intFromBool(@as(i8, @bitCast(a)) < @as(i8, @bitCast(b)));
}

pub inline fn lean_int8_dec_le(a: u8, b: u8) u8 {
    return @intFromBool(@as(i8, @bitCast(a)) <= @as(i8, @bitCast(b)));
}

pub inline fn lean_int8_to_float(a: u8) f64 {
    return @floatFromInt(@as(i8, @bitCast(a)));
}

pub inline fn lean_int8_to_float32(a: u8) f32 {
    return @floatFromInt(@as(i8, @bitCast(a)));
}

pub inline fn lean_int8_of_float(a: f64) u8 {
    return @bitCast(floatToInt(i8, a));
}

pub inline fn lean_int8_of_float32(a: f32) u8 {
    return @bitCast(floatToInt(i8, a));
}

pub inline fn lean_bool_to_int8(a: u8) u8 {
    return a;
}

pub inline fn lean_int8_to_int16(a: u8) u16 {
    return @bitCast(@as(i16, @as(i8, @bitCast(a))));
}

pub inline fn lean_int8_to_int32(a: u8) u32 {
    return @bitCast(@as(i32, @as(i8, @bitCast(a))));
}

pub inline fn lean_int8_to_int64(a: u8) u64 {
    return @bitCast(@as(i64, @as(i8, @bitCast(a))));
}

pub inline fn lean_int8_to_isize(a: u8) usize {
    return @bitCast(@as(isize, @as(i8, @bitCast(a))));
}

// int16, in the unsigned type of the same width

pub inline fn lean_int16_of_int(a: V) u16 {
    return @truncate(intLow(a));
}

pub inline fn lean_int16_of_nat(a: V) u16 {
    return @truncate(natLow(a));
}

pub inline fn lean_int16_to_int(a: u16) V {
    return bigint.boxSmallInt(@as(i16, @bitCast(a)));
}

pub inline fn lean_int16_add(a: u16, b: u16) u16 {
    return a +% b;
}

pub inline fn lean_int16_sub(a: u16, b: u16) u16 {
    return a -% b;
}

pub inline fn lean_int16_mul(a: u16, b: u16) u16 {
    return a *% b;
}

pub inline fn lean_int16_neg(a: u16) u16 {
    return 0 -% a;
}

pub inline fn lean_int16_div(a: u16, b: u16) u16 {
    return @bitCast(sdiv(i16, @bitCast(a), @bitCast(b)));
}

pub inline fn lean_int16_mod(a: u16, b: u16) u16 {
    return @bitCast(smod(i16, @bitCast(a), @bitCast(b)));
}

pub inline fn lean_int16_abs(a: u16) u16 {
    return @abs(@as(i16, @bitCast(a)));
}

pub inline fn lean_int16_land(a: u16, b: u16) u16 {
    return a & b;
}

pub inline fn lean_int16_lor(a: u16, b: u16) u16 {
    return a | b;
}

pub inline fn lean_int16_xor(a: u16, b: u16) u16 {
    return a ^ b;
}

pub inline fn lean_int16_complement(a: u16) u16 {
    return ~a;
}

pub inline fn lean_int16_shift_left(a: u16, b: u16) u16 {
    return a << @truncate(b);
}

pub inline fn lean_int16_shift_right(a: u16, b: u16) u16 {
    return @bitCast(@as(i16, @bitCast(a)) >> @truncate(b));
}

pub inline fn lean_int16_dec_eq(a: u16, b: u16) u8 {
    return @intFromBool(a == b);
}

pub inline fn lean_int16_dec_lt(a: u16, b: u16) u8 {
    return @intFromBool(@as(i16, @bitCast(a)) < @as(i16, @bitCast(b)));
}

pub inline fn lean_int16_dec_le(a: u16, b: u16) u8 {
    return @intFromBool(@as(i16, @bitCast(a)) <= @as(i16, @bitCast(b)));
}

pub inline fn lean_int16_to_float(a: u16) f64 {
    return @floatFromInt(@as(i16, @bitCast(a)));
}

pub inline fn lean_int16_to_float32(a: u16) f32 {
    return @floatFromInt(@as(i16, @bitCast(a)));
}

pub inline fn lean_int16_of_float(a: f64) u16 {
    return @bitCast(floatToInt(i16, a));
}

pub inline fn lean_int16_of_float32(a: f32) u16 {
    return @bitCast(floatToInt(i16, a));
}

pub inline fn lean_bool_to_int16(a: u8) u16 {
    return a;
}

pub inline fn lean_int16_to_int8(a: u16) u8 {
    return @truncate(a);
}

pub inline fn lean_int16_to_int32(a: u16) u32 {
    return @bitCast(@as(i32, @as(i16, @bitCast(a))));
}

pub inline fn lean_int16_to_int64(a: u16) u64 {
    return @bitCast(@as(i64, @as(i16, @bitCast(a))));
}

pub inline fn lean_int16_to_isize(a: u16) usize {
    return @bitCast(@as(isize, @as(i16, @bitCast(a))));
}

// int32, in the unsigned type of the same width

pub inline fn lean_int32_of_int(a: V) u32 {
    return @truncate(intLow(a));
}

pub inline fn lean_int32_of_nat(a: V) u32 {
    return @truncate(natLow(a));
}

pub inline fn lean_int32_to_int(a: u32) V {
    return bigint.boxSmallInt(@as(i32, @bitCast(a)));
}

pub inline fn lean_int32_add(a: u32, b: u32) u32 {
    return a +% b;
}

pub inline fn lean_int32_sub(a: u32, b: u32) u32 {
    return a -% b;
}

pub inline fn lean_int32_mul(a: u32, b: u32) u32 {
    return a *% b;
}

pub inline fn lean_int32_neg(a: u32) u32 {
    return 0 -% a;
}

pub inline fn lean_int32_div(a: u32, b: u32) u32 {
    return @bitCast(sdiv(i32, @bitCast(a), @bitCast(b)));
}

pub inline fn lean_int32_mod(a: u32, b: u32) u32 {
    return @bitCast(smod(i32, @bitCast(a), @bitCast(b)));
}

pub inline fn lean_int32_abs(a: u32) u32 {
    return @abs(@as(i32, @bitCast(a)));
}

pub inline fn lean_int32_land(a: u32, b: u32) u32 {
    return a & b;
}

pub inline fn lean_int32_lor(a: u32, b: u32) u32 {
    return a | b;
}

pub inline fn lean_int32_xor(a: u32, b: u32) u32 {
    return a ^ b;
}

pub inline fn lean_int32_complement(a: u32) u32 {
    return ~a;
}

pub inline fn lean_int32_shift_left(a: u32, b: u32) u32 {
    return a << @truncate(b);
}

pub inline fn lean_int32_shift_right(a: u32, b: u32) u32 {
    return @bitCast(@as(i32, @bitCast(a)) >> @truncate(b));
}

pub inline fn lean_int32_dec_eq(a: u32, b: u32) u8 {
    return @intFromBool(a == b);
}

pub inline fn lean_int32_dec_lt(a: u32, b: u32) u8 {
    return @intFromBool(@as(i32, @bitCast(a)) < @as(i32, @bitCast(b)));
}

pub inline fn lean_int32_dec_le(a: u32, b: u32) u8 {
    return @intFromBool(@as(i32, @bitCast(a)) <= @as(i32, @bitCast(b)));
}

pub inline fn lean_int32_to_float(a: u32) f64 {
    return @floatFromInt(@as(i32, @bitCast(a)));
}

pub inline fn lean_int32_to_float32(a: u32) f32 {
    return @floatFromInt(@as(i32, @bitCast(a)));
}

pub inline fn lean_int32_of_float(a: f64) u32 {
    return @bitCast(floatToInt(i32, a));
}

pub inline fn lean_int32_of_float32(a: f32) u32 {
    return @bitCast(floatToInt(i32, a));
}

pub inline fn lean_bool_to_int32(a: u8) u32 {
    return a;
}

pub inline fn lean_int32_to_int8(a: u32) u8 {
    return @truncate(a);
}

pub inline fn lean_int32_to_int16(a: u32) u16 {
    return @truncate(a);
}

pub inline fn lean_int32_to_int64(a: u32) u64 {
    return @bitCast(@as(i64, @as(i32, @bitCast(a))));
}

pub inline fn lean_int32_to_isize(a: u32) usize {
    return @bitCast(@as(isize, @as(i32, @bitCast(a))));
}

// int64, in the unsigned type of the same width

pub inline fn lean_int64_of_int(a: V) u64 {
    return @truncate(intLow(a));
}

pub inline fn lean_int64_of_nat(a: V) u64 {
    return @truncate(natLow(a));
}

pub inline fn lean_int64_to_int_sint(h: *Heap, a: u64) Error!V {
    return bigint.lean_int64_to_int(h, @bitCast(a));
}

pub inline fn lean_int64_add(a: u64, b: u64) u64 {
    return a +% b;
}

pub inline fn lean_int64_sub(a: u64, b: u64) u64 {
    return a -% b;
}

pub inline fn lean_int64_mul(a: u64, b: u64) u64 {
    return a *% b;
}

pub inline fn lean_int64_neg(a: u64) u64 {
    return 0 -% a;
}

pub inline fn lean_int64_div(a: u64, b: u64) u64 {
    return @bitCast(sdiv(i64, @bitCast(a), @bitCast(b)));
}

pub inline fn lean_int64_mod(a: u64, b: u64) u64 {
    return @bitCast(smod(i64, @bitCast(a), @bitCast(b)));
}

pub inline fn lean_int64_abs(a: u64) u64 {
    return @abs(@as(i64, @bitCast(a)));
}

pub inline fn lean_int64_land(a: u64, b: u64) u64 {
    return a & b;
}

pub inline fn lean_int64_lor(a: u64, b: u64) u64 {
    return a | b;
}

pub inline fn lean_int64_xor(a: u64, b: u64) u64 {
    return a ^ b;
}

pub inline fn lean_int64_complement(a: u64) u64 {
    return ~a;
}

pub inline fn lean_int64_shift_left(a: u64, b: u64) u64 {
    return a << @truncate(b);
}

pub inline fn lean_int64_shift_right(a: u64, b: u64) u64 {
    return @bitCast(@as(i64, @bitCast(a)) >> @truncate(b));
}

pub inline fn lean_int64_dec_eq(a: u64, b: u64) u8 {
    return @intFromBool(a == b);
}

pub inline fn lean_int64_dec_lt(a: u64, b: u64) u8 {
    return @intFromBool(@as(i64, @bitCast(a)) < @as(i64, @bitCast(b)));
}

pub inline fn lean_int64_dec_le(a: u64, b: u64) u8 {
    return @intFromBool(@as(i64, @bitCast(a)) <= @as(i64, @bitCast(b)));
}

pub inline fn lean_int64_to_float(a: u64) f64 {
    return @floatFromInt(@as(i64, @bitCast(a)));
}

pub inline fn lean_int64_to_float32(a: u64) f32 {
    return @floatFromInt(@as(i64, @bitCast(a)));
}

pub inline fn lean_int64_of_float(a: f64) u64 {
    return @bitCast(floatToInt(i64, a));
}

pub inline fn lean_int64_of_float32(a: f32) u64 {
    return @bitCast(floatToInt(i64, a));
}

pub inline fn lean_bool_to_int64(a: u8) u64 {
    return a;
}

pub inline fn lean_int64_to_int8(a: u64) u8 {
    return @truncate(a);
}

pub inline fn lean_int64_to_int16(a: u64) u16 {
    return @truncate(a);
}

pub inline fn lean_int64_to_int32(a: u64) u32 {
    return @truncate(a);
}

pub inline fn lean_int64_to_isize(a: u64) usize {
    return @bitCast(@as(isize, @as(i64, @bitCast(a))));
}

// isize, in the unsigned type of the same width

pub inline fn lean_isize_of_int(a: V) usize {
    return @truncate(intLow(a));
}

pub inline fn lean_isize_of_nat(a: V) usize {
    return @truncate(natLow(a));
}

pub inline fn lean_isize_to_int(h: *Heap, a: usize) Error!V {
    return bigint.lean_int64_to_int(h, @bitCast(a));
}

pub inline fn lean_isize_add(a: usize, b: usize) usize {
    return a +% b;
}

pub inline fn lean_isize_sub(a: usize, b: usize) usize {
    return a -% b;
}

pub inline fn lean_isize_mul(a: usize, b: usize) usize {
    return a *% b;
}

pub inline fn lean_isize_neg(a: usize) usize {
    return 0 -% a;
}

pub inline fn lean_isize_div(a: usize, b: usize) usize {
    return @bitCast(sdiv(isize, @bitCast(a), @bitCast(b)));
}

pub inline fn lean_isize_mod(a: usize, b: usize) usize {
    return @bitCast(smod(isize, @bitCast(a), @bitCast(b)));
}

pub inline fn lean_isize_abs(a: usize) usize {
    return @abs(@as(isize, @bitCast(a)));
}

pub inline fn lean_isize_land(a: usize, b: usize) usize {
    return a & b;
}

pub inline fn lean_isize_lor(a: usize, b: usize) usize {
    return a | b;
}

pub inline fn lean_isize_xor(a: usize, b: usize) usize {
    return a ^ b;
}

pub inline fn lean_isize_complement(a: usize) usize {
    return ~a;
}

pub inline fn lean_isize_shift_left(a: usize, b: usize) usize {
    return a << @truncate(b);
}

pub inline fn lean_isize_shift_right(a: usize, b: usize) usize {
    return @bitCast(@as(isize, @bitCast(a)) >> @truncate(b));
}

pub inline fn lean_isize_dec_eq(a: usize, b: usize) u8 {
    return @intFromBool(a == b);
}

pub inline fn lean_isize_dec_lt(a: usize, b: usize) u8 {
    return @intFromBool(@as(isize, @bitCast(a)) < @as(isize, @bitCast(b)));
}

pub inline fn lean_isize_dec_le(a: usize, b: usize) u8 {
    return @intFromBool(@as(isize, @bitCast(a)) <= @as(isize, @bitCast(b)));
}

pub inline fn lean_isize_to_float(a: usize) f64 {
    return @floatFromInt(@as(isize, @bitCast(a)));
}

pub inline fn lean_isize_to_float32(a: usize) f32 {
    return @floatFromInt(@as(isize, @bitCast(a)));
}

pub inline fn lean_isize_of_float(a: f64) usize {
    return @bitCast(floatToInt(isize, a));
}

pub inline fn lean_isize_of_float32(a: f32) usize {
    return @bitCast(floatToInt(isize, a));
}

pub inline fn lean_bool_to_isize(a: u8) usize {
    return a;
}

pub inline fn lean_isize_to_int8(a: usize) u8 {
    return @truncate(a);
}

pub inline fn lean_isize_to_int16(a: usize) u16 {
    return @truncate(a);
}

pub inline fn lean_isize_to_int32(a: usize) u32 {
    return @truncate(a);
}

pub inline fn lean_isize_to_int64(a: usize) u64 {
    return @bitCast(@as(i64, @as(isize, @bitCast(a))));
}

test {
    std.testing.refAllDecls(@This());
}
