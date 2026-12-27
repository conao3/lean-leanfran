//! `Float` (`f64`) and `Float32` (`f32`), without the functions of `math.h`.

const std = @import("std");
const lf = @import("../leanfran.zig");
const value = @import("value.zig");
const object = @import("object.zig");
const bigint = @import("bigint.zig");
const int = @import("int.zig");
const string = @import("string.zig");
const Heap = @import("heap.zig").Heap;

const math = std.math;
const Limb = std.math.big.Limb;
const Const = std.math.big.int.Const;
const Managed = std.math.big.int.Managed;
const Error = lf.Error;
const V = value.V;
const box = value.box;

fn Bits(comptime T: type) type {
    return @Int(.unsigned, @bitSizeOf(T));
}

/// The float nearest to `(m + f) * 2^exp`, ties to even, where `0 < f < 1` if `inexact` and
/// `f = 0` otherwise. If `inexact`, `m` must have at least 62 significant bits.
pub fn compose(comptime T: type, negative: bool, m: u64, inexact: bool, exp: i64) T {
    const B = Bits(T);
    const fraction_bits = math.floatFractionalBits(T);
    const sign: B = @as(B, @intFromBool(negative)) << (@bitSizeOf(T) - 1);
    if (m == 0) return @bitCast(sign);
    const lz = @clz(m);
    const top = m << @intCast(lz);
    const e = exp +| (63 - @as(i64, lz));
    if (e > math.floatExponentMax(T)) return @bitCast(sign | @as(B, @bitCast(math.inf(T))));
    const e_min = math.floatExponentMin(T);
    const below = if (e < e_min) e_min -| e else 0;
    if (below > fraction_bits + 1) return @bitCast(sign);
    const dropped: u7 = @intCast(63 - fraction_bits + below);
    const kept: u64 = @truncate(@as(u128, top) >> dropped);
    const rest = @as(u128, top) & ((@as(u128, 1) << dropped) - 1);
    const half = @as(u128, 1) << (dropped - 1);
    const up = rest > half or (rest == half and (inexact or kept & 1 == 1));
    // The leading bit of a normal significand adds one to the exponent field, and so does a carry.
    const field: B = if (e < e_min) 0 else @intCast(e - e_min);
    const magnitude = (field << fraction_bits) + @as(B, @intCast(kept)) + @intFromBool(up);
    return @bitCast(sign | magnitude);
}

/// The float nearest to `c * 2^exp`, with the fraction bits that `inexact` stands for.
fn composeBig(comptime T: type, c: Const, inexact: bool, exp: i64) T {
    const bits = c.bitCountAbs();
    if (bits <= 64) return compose(T, !c.positive, c.limbs[0], inexact, exp);
    const shift = bits - 64;
    const i = shift / 64;
    const s: u6 = @intCast(shift % 64);
    var m = c.limbs[i] >> s;
    if (s != 0) m |= c.limbs[i + 1] << @intCast(64 - @as(u7, s));
    const lost = c.limbs[i] << @intCast((64 - @as(u7, s)) % 64);
    var rest = inexact or (s != 0 and lost != 0);
    for (c.limbs[0..i]) |l| rest = rest or l != 0;
    return compose(T, !c.positive, m, rest, exp + @as(i64, @intCast(shift)));
}

/// The significand and the exponent of a finite `a`.
fn decompose(a: anytype) struct { m: u64, exp: i64 } {
    const T = @TypeOf(a);
    const fraction_bits = math.floatFractionalBits(T);
    const u: Bits(T) = @bitCast(@abs(a));
    const field = u >> fraction_bits;
    const fraction = u & ((@as(Bits(T), 1) << fraction_bits) - 1);
    const e_min = math.floatExponentMin(T) - fraction_bits;
    if (field == 0) return .{ .m = fraction, .exp = e_min };
    return .{ .m = fraction | @as(Bits(T), 1) << fraction_bits, .exp = e_min + @as(i64, @intCast(field)) - 1 };
}

// Text

/// The longest text: a sign, 309 digits, a point and 6 decimals.
const max_text = 320;

/// `a` as `printf("%.6f")` writes it, or `NaN`, `inf` and `-inf`.
fn formatFixed(buf: *[max_text]u8, a: f64) []const u8 {
    if (math.isNan(a)) return "NaN";
    if (math.isInf(a)) return if (a > 0) "inf" else "-inf";
    const sign = if (math.signbit(a)) "-" else "";
    const d = decompose(a);
    if (d.exp < 0) {
        // The value in millionths, below 2^73, with ties to even.
        const scaled = @as(u128, d.m) * 1_000_000;
        const shift: u64 = @intCast(-d.exp);
        var n: u128 = 0;
        if (shift < 128) {
            const s: u7 = @intCast(shift);
            n = scaled >> s;
            const rest = scaled - (n << s);
            const half = @as(u128, 1) << (s - 1);
            if (rest > half or (rest == half and n & 1 == 1)) n += 1;
        }
        return std.fmt.bufPrint(buf, "{s}{d}.{d:0>6}", .{ sign, n / 1_000_000, n % 1_000_000 }) catch unreachable;
    }
    const big = std.math.big.int;
    const len = 1024 / 64 + 1;
    var limbs: [len]Limb = undefined;
    var m: big.Mutable = .init(&limbs, d.m);
    m.shiftLeft(m.toConst(), @intCast(d.exp));
    var tmp: [big.calcToStringLimbsBufferLen(len, 10)]Limb = undefined;
    var digits: [len * 20]u8 = undefined;
    const n = m.toConst().toString(&digits, 10, .lower, &tmp);
    return std.fmt.bufPrint(buf, "{s}{s}.000000", .{ sign, digits[0..n] }) catch unreachable;
}

pub fn lean_float_to_string(h: *Heap, a: f64) Error!V {
    var buf: [max_text]u8 = undefined;
    return string.mkAscii(h, formatFixed(&buf, a));
}

pub fn lean_float32_to_string(h: *Heap, a: f32) Error!V {
    return lean_float_to_string(h, a);
}

// Exponents

/// The fraction in [1/2, 1) and the exponent of a finite `a` that is not zero.
fn splitExponent(a: anytype) struct { @TypeOf(a), i32 } {
    const T = @TypeOf(a);
    if (a == 0 or !math.isFinite(a)) return .{ a, 0 };
    const d = decompose(a);
    const bits = 64 - @as(i64, @clz(d.m));
    return .{ compose(T, a < 0, d.m, false, -bits), @intCast(d.exp + bits) };
}

pub fn lean_float_frexp(h: *Heap, a: f64) Error!V {
    const m, const e = splitExponent(a);
    return object.ctor(h, 0, &.{ try object.lean_box_float(h, m), bigint.boxSmallInt(e) });
}

pub fn lean_float32_frexp(h: *Heap, a: f32) Error!V {
    const m, const e = splitExponent(a);
    return object.ctor(h, 0, &.{ try object.lean_box_float32(h, m), bigint.boxSmallInt(e) });
}

fn scale(a: anytype, b: V) @TypeOf(a) {
    if (!value.isScalar(b)) {
        // As the C runtime does for an exponent outside `i32`.
        if (a == 0 or bigint.lean_int_dec_nonneg(b) == 0) return 0;
        return a * math.inf(@TypeOf(a));
    }
    if (a == 0 or !math.isFinite(a)) return a;
    const d = decompose(a);
    const n: i64 = @bitCast(bigint.intLow(b));
    return compose(@TypeOf(a), a < 0, d.m, false, d.exp + n);
}

/// `a * 2^b` for an `Int` `b`.
pub fn lean_float_scaleb(a: f64, b: V) f64 {
    return scale(a, b);
}

pub fn lean_float32_scaleb(a: f32, b: V) f32 {
    return scale(a, b);
}

// Conversions

pub inline fn lean_float_to_float32(a: f64) f32 {
    return @floatCast(a);
}

pub inline fn lean_float32_to_float(a: f32) f64 {
    return a;
}

fn ofNat(comptime T: type, a: V) T {
    var buf: [1]Limb = undefined;
    return composeBig(T, bigint.natConst(a, &buf), false, 0);
}

fn ofInt(comptime T: type, a: V) T {
    var buf: [1]Limb = undefined;
    return composeBig(T, bigint.intConst(a, &buf), false, 0);
}

/// `Float.ofNat`, rounded to the nearest float.
pub fn lean_float_of_nat(a: V) f64 {
    return ofNat(f64, a);
}
pub fn lean_float32_of_nat(a: V) f32 {
    return ofNat(f32, a);
}
pub fn lean_float_of_int(a: V) f64 {
    return ofInt(f64, a);
}
pub fn lean_float32_of_int(a: V) f32 {
    return ofInt(f32, a);
}

/// `m * 10^e`, or `m * 10^-e` if `negative`, rounded once to the nearest float.
fn ofScientific(comptime T: type, h: *Heap, m: V, negative: bool, e: V) Error!T {
    if (m == box(0)) return 0;
    var buf: [1]Limb = undefined;
    const c = bigint.natConst(m, &buf);
    // No float reaches 10^400 or a tenth of 10^-400; `m` has fewer digits than bits.
    const limit = 400 + if (negative) c.bitCountAbs() else 0;
    const exponent = bigint.natToUsize(e) orelse math.maxInt(usize);
    if (exponent > limit) return if (negative) 0 else math.inf(T);
    const gpa = h.gpa;
    var x = try c.toManaged(gpa);
    defer x.deinit();
    if (exponent == 0) return composeBig(T, c, false, 0);
    // 10^e = 5^e * 2^e.
    var five = try Managed.initSet(gpa, 5);
    defer five.deinit();
    var power = try Managed.init(gpa);
    defer power.deinit();
    try power.pow(&five, @intCast(exponent));
    var q = try Managed.init(gpa);
    defer q.deinit();
    const exp: i64 = @intCast(exponent);
    if (!negative) {
        const len = c.limbs.len + power.len();
        try q.ensureCapacity(len);
        var r = q.toMutable();
        r.mulNoAlias(c, power.toConst(), null);
        return composeBig(T, r.toConst(), false, exp);
    }
    // Scale the dividend so that the quotient has more than 64 bits.
    const shift = (power.bitCountAbs() + 66) -| c.bitCountAbs();
    try x.shiftLeft(&x, shift);
    var r = try Managed.init(gpa);
    defer r.deinit();
    try q.divTrunc(&r, &x, &power);
    return composeBig(T, q.toConst(), !r.eqlZero(), -exp - @as(i64, @intCast(shift)));
}

/// `OfScientific.ofScientific` for `Float`; borrows its arguments.
pub fn lean_float_of_scientific(h: *Heap, m: V, negative: u8, e: V) Error!f64 {
    return ofScientific(f64, h, m, negative != 0, e);
}

pub fn lean_float32_of_scientific(h: *Heap, m: V, negative: u8, e: V) Error!f32 {
    return ofScientific(f32, h, m, negative != 0, e);
}

/// The smaller number, where -0.0 is less than 0.0, or NaN if there is one.
fn minimum(a: anytype, b: @TypeOf(a)) @TypeOf(a) {
    if (math.isNan(a) or math.isNan(b)) return math.nan(@TypeOf(a));
    if (a == b) return if (math.signbit(a)) a else b;
    return if (a < b) a else b;
}

fn minimumNumber(a: anytype, b: @TypeOf(a)) @TypeOf(a) {
    if (math.isNan(a)) return b;
    return if (math.isNan(b)) a else minimum(a, b);
}

pub fn lean_float_minimum(a: f64, b: f64) f64 {
    return minimum(a, b);
}

pub fn lean_float_minimum_number(a: f64, b: f64) f64 {
    return minimumNumber(a, b);
}

pub fn lean_float_maximum(a: f64, b: f64) f64 {
    return -minimum(-a, -b);
}

pub fn lean_float_maximum_number(a: f64, b: f64) f64 {
    return -minimumNumber(-a, -b);
}

pub fn lean_float32_minimum(a: f32, b: f32) f32 {
    return minimum(a, b);
}

pub fn lean_float32_minimum_number(a: f32, b: f32) f32 {
    return minimumNumber(a, b);
}

pub fn lean_float32_maximum(a: f32, b: f32) f32 {
    return -minimum(-a, -b);
}

pub fn lean_float32_maximum_number(a: f32, b: f32) f32 {
    return -minimumNumber(-a, -b);
}

// float

pub inline fn lean_float_add(a: f64, b: f64) f64 {
    return a + b;
}

pub inline fn lean_float_sub(a: f64, b: f64) f64 {
    return a - b;
}

pub inline fn lean_float_mul(a: f64, b: f64) f64 {
    return a * b;
}

pub inline fn lean_float_div(a: f64, b: f64) f64 {
    return a / b;
}

pub inline fn lean_float_negate(a: f64) f64 {
    return -a;
}

pub inline fn lean_float_beq(a: f64, b: f64) u8 {
    return @intFromBool(a == b);
}

pub inline fn lean_float_decLt(a: f64, b: f64) u8 {
    return @intFromBool(a < b);
}

pub inline fn lean_float_decLe(a: f64, b: f64) u8 {
    return @intFromBool(a <= b);
}

pub inline fn lean_float_isnan(a: f64) u8 {
    return @intFromBool(std.math.isNan(a));
}

pub inline fn lean_float_isfinite(a: f64) u8 {
    return @intFromBool(std.math.isFinite(a));
}

pub inline fn lean_float_isinf(a: f64) u8 {
    return @intFromBool(std.math.isInf(a));
}

/// All NaNs become the quiet NaN.
pub inline fn lean_float_of_bits(u: u64) f64 {
    const r: f64 = @bitCast(u);
    return if (std.math.isNan(r)) @bitCast(@as(u64, 0x7ff8000000000000)) else r;
}

/// All NaNs give the bits of the quiet NaN.
pub inline fn lean_float_to_bits(a: f64) u64 {
    return if (std.math.isNan(a)) 0x7ff8000000000000 else @bitCast(a);
}

pub inline fn lean_float_to_uint8(a: f64) u8 {
    return int.floatToInt(u8, a);
}

pub inline fn lean_float_to_uint16(a: f64) u16 {
    return int.floatToInt(u16, a);
}

pub inline fn lean_float_to_uint32(a: f64) u32 {
    return int.floatToInt(u32, a);
}

pub inline fn lean_float_to_uint64(a: f64) u64 {
    return int.floatToInt(u64, a);
}

pub inline fn lean_float_to_usize(a: f64) usize {
    return int.floatToInt(usize, a);
}

pub inline fn lean_float_to_int8(a: f64) u8 {
    return @bitCast(int.floatToInt(i8, a));
}

pub inline fn lean_float_to_int16(a: f64) u16 {
    return @bitCast(int.floatToInt(i16, a));
}

pub inline fn lean_float_to_int32(a: f64) u32 {
    return @bitCast(int.floatToInt(i32, a));
}

pub inline fn lean_float_to_int64(a: f64) u64 {
    return @bitCast(int.floatToInt(i64, a));
}

pub inline fn lean_float_to_isize(a: f64) usize {
    return @bitCast(int.floatToInt(isize, a));
}

// float32

pub inline fn lean_float32_add(a: f32, b: f32) f32 {
    return a + b;
}

pub inline fn lean_float32_sub(a: f32, b: f32) f32 {
    return a - b;
}

pub inline fn lean_float32_mul(a: f32, b: f32) f32 {
    return a * b;
}

pub inline fn lean_float32_div(a: f32, b: f32) f32 {
    return a / b;
}

pub inline fn lean_float32_negate(a: f32) f32 {
    return -a;
}

pub inline fn lean_float32_beq(a: f32, b: f32) u8 {
    return @intFromBool(a == b);
}

pub inline fn lean_float32_decLt(a: f32, b: f32) u8 {
    return @intFromBool(a < b);
}

pub inline fn lean_float32_decLe(a: f32, b: f32) u8 {
    return @intFromBool(a <= b);
}

pub inline fn lean_float32_isnan(a: f32) u8 {
    return @intFromBool(std.math.isNan(a));
}

pub inline fn lean_float32_isfinite(a: f32) u8 {
    return @intFromBool(std.math.isFinite(a));
}

pub inline fn lean_float32_isinf(a: f32) u8 {
    return @intFromBool(std.math.isInf(a));
}

/// All NaNs become the quiet NaN.
pub inline fn lean_float32_of_bits(u: u32) f32 {
    const r: f32 = @bitCast(u);
    return if (std.math.isNan(r)) @bitCast(@as(u32, 0x7fc00000)) else r;
}

/// All NaNs give the bits of the quiet NaN.
pub inline fn lean_float32_to_bits(a: f32) u32 {
    return if (std.math.isNan(a)) 0x7fc00000 else @bitCast(a);
}

pub inline fn lean_float32_to_uint8(a: f32) u8 {
    return int.floatToInt(u8, a);
}

pub inline fn lean_float32_to_uint16(a: f32) u16 {
    return int.floatToInt(u16, a);
}

pub inline fn lean_float32_to_uint32(a: f32) u32 {
    return int.floatToInt(u32, a);
}

pub inline fn lean_float32_to_uint64(a: f32) u64 {
    return int.floatToInt(u64, a);
}

pub inline fn lean_float32_to_usize(a: f32) usize {
    return int.floatToInt(usize, a);
}

pub inline fn lean_float32_to_int8(a: f32) u8 {
    return @bitCast(int.floatToInt(i8, a));
}

pub inline fn lean_float32_to_int16(a: f32) u16 {
    return @bitCast(int.floatToInt(i16, a));
}

pub inline fn lean_float32_to_int32(a: f32) u32 {
    return @bitCast(int.floatToInt(i32, a));
}

pub inline fn lean_float32_to_int64(a: f32) u64 {
    return @bitCast(int.floatToInt(i64, a));
}

pub inline fn lean_float32_to_isize(a: f32) usize {
    return @bitCast(int.floatToInt(isize, a));
}

test {
    std.testing.refAllDecls(@This());
}
