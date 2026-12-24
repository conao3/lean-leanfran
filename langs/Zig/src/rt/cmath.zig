//! The functions of `math.h` that `Float` and `Float32` use. Every `pub fn` here is an extern under
//! its C name. The results of the transcendental functions can differ from those of another C
//! library in the last digits.

const std = @import("std");
const math = std.math;
const compose = @import("float.zig").compose;

/// An unevaluated sum `hi + lo` with `|lo| <= ulp(hi) / 2`.
const Double = struct {
    hi: f64,
    lo: f64,

    fn sum(a: f64, b: f64) Double {
        const s = a + b;
        const t = s - a;
        return .{ .hi = s, .lo = (a - (s - t)) + (b - t) };
    }

    fn add(a: Double, b: Double) Double {
        const s = sum(a.hi, b.hi);
        const t = sum(a.lo, b.lo);
        const u = sum(s.hi, s.lo + t.hi);
        return sum(u.hi, u.lo + t.lo);
    }

    fn mul(a: Double, b: Double) Double {
        const p = a.hi * b.hi;
        const e = @mulAdd(f64, a.hi, b.hi, -p);
        return sum(p, e + (a.hi * b.lo + a.lo * b.hi));
    }

    fn div(a: Double, b: f64) Double {
        const q = a.hi / b;
        const r = @mulAdd(f64, -q, b, a.hi) + a.lo;
        return sum(q, r / b);
    }
};

const ln2: Double = .{ .hi = 0x1.62e42fefa39efp-1, .lo = 0x1.abc9e3b39803fp-56 };

/// `e^x` as a sum times a power of two, for `|x| < 2000`.
fn expDouble(x: Double) struct { Double, i32 } {
    const k = @round(x.hi / ln2.hi);
    const squarings = 8;
    var r = x.add(ln2.mul(.{ .hi = -k, .lo = 0 }));
    r.hi /= 1 << squarings;
    r.lo /= 1 << squarings;
    // e^r - 1 by its Taylor series. Squaring e^r - 1 keeps the digits that e^r would lose.
    var term = r;
    var s = r;
    var n: f64 = 2;
    while (n <= 10) : (n += 1) {
        term = term.mul(r).div(n);
        s = s.add(term);
    }
    for (0..squarings) |_| {
        const twice: Double = .{ .hi = 2 * s.hi, .lo = 2 * s.lo };
        s = twice.add(s.mul(s));
    }
    return .{ s.add(.{ .hi = 1, .lo = 0 }), @intFromFloat(k) };
}

/// The natural logarithm of a positive finite `x`.
fn logDouble(x: f64) Double {
    const parts = math.frexp(x);
    const e: f64 = @floatFromInt(parts.exponent);
    // One Newton step doubles the digits of the logarithm of the significand.
    const y = @log(parts.significand);
    const p, const k = expDouble(.{ .hi = -y, .lo = 0 });
    const scale: f64 = math.ldexp(@as(f64, 1), k);
    const q = p.mul(.{ .hi = parts.significand * scale, .lo = 0 });
    const log_m = (Double{ .hi = y, .lo = 0 }).add(q.add(.{ .hi = -1, .lo = 0 }));
    return ln2.mul(.{ .hi = e, .lo = 0 }).add(log_m);
}

/// `a^b` with the special cases of C and an error below one unit in the last place. The loop of
/// `std.math.pow` loses more digits the larger `b` is.
pub fn pow(a: f64, b: f64) f64 {
    if (b == 0 or a == 1) return 1;
    if (math.isNan(a) or math.isNan(b)) return math.nan(f64);
    const x = @abs(a);
    if (math.isInf(b)) {
        if (x == 1) return 1;
        return if ((x > 1) == (b > 0)) math.inf(f64) else 0;
    }
    const integral = @trunc(b) == b;
    // All floats from 2^53 on are even.
    const odd = integral and @abs(b) < 0x1p53 and @rem(b, 2) != 0;
    const sign: f64 = if (odd and math.signbit(a)) -1 else 1;
    if (x == 0 or math.isInf(x)) {
        return if ((x == 0) == (b < 0)) sign * math.inf(f64) else sign * 0.0;
    }
    if (a < 0 and !integral) return math.nan(f64);
    if (x == 1) return sign;
    const log_x = logDouble(x);
    const estimate = b * log_x.hi;
    if (estimate > 800) return sign * math.inf(f64);
    if (estimate < -800) return sign * 0.0;
    const r, const k = expDouble(log_x.mul(.{ .hi = b, .lo = 0 }));
    // Round the 128-bit sum once, also when the result is subnormal.
    const wide: u128 = @intFromFloat(r.hi * 0x1p100);
    const low: i128 = @intFromFloat(r.lo * 0x1p100);
    const bits: u128 = @intCast(@as(i128, @intCast(wide)) + low);
    return compose(f64, sign < 0, @truncate(bits >> 37), bits & ((1 << 37) - 1) != 0, @as(i64, k) - 63);
}

pub fn powf(a: f32, b: f32) f32 {
    return @floatCast(pow(a, b));
}

pub inline fn sin(a: f64) f64 {
    return @sin(a);
}

pub inline fn cos(a: f64) f64 {
    return @cos(a);
}

pub inline fn tan(a: f64) f64 {
    return @tan(a);
}

pub inline fn exp(a: f64) f64 {
    return @exp(a);
}

pub inline fn exp2(a: f64) f64 {
    return @exp2(a);
}

pub inline fn log(a: f64) f64 {
    return @log(a);
}

pub inline fn log2(a: f64) f64 {
    return @log2(a);
}

pub inline fn log10(a: f64) f64 {
    return @log10(a);
}

pub inline fn sqrt(a: f64) f64 {
    return @sqrt(a);
}

pub inline fn floor(a: f64) f64 {
    return @floor(a);
}

pub inline fn ceil(a: f64) f64 {
    return @ceil(a);
}

pub inline fn round(a: f64) f64 {
    return @round(a);
}

pub inline fn fabs(a: f64) f64 {
    return @abs(a);
}

pub inline fn asin(a: f64) f64 {
    return math.asin(a);
}

pub inline fn acos(a: f64) f64 {
    return math.acos(a);
}

pub inline fn atan(a: f64) f64 {
    return math.atan(a);
}

pub inline fn sinh(a: f64) f64 {
    return math.sinh(a);
}

pub inline fn cosh(a: f64) f64 {
    return math.cosh(a);
}

pub inline fn tanh(a: f64) f64 {
    return math.tanh(a);
}

pub inline fn asinh(a: f64) f64 {
    return math.asinh(a);
}

pub inline fn acosh(a: f64) f64 {
    // `math.acosh` gives a number for a large negative argument.
    return if (a < 1) math.nan(f64) else math.acosh(a);
}

pub inline fn atanh(a: f64) f64 {
    return math.atanh(a);
}

pub inline fn cbrt(a: f64) f64 {
    return math.cbrt(a);
}

pub inline fn atan2(a: f64, b: f64) f64 {
    return math.atan2(a, b);
}

pub inline fn fma(a: f64, b: f64, c: f64) f64 {
    return @mulAdd(f64, a, b, c);
}

pub inline fn sinf(a: f32) f32 {
    return @sin(a);
}

pub inline fn cosf(a: f32) f32 {
    return @cos(a);
}

pub inline fn tanf(a: f32) f32 {
    return @tan(a);
}

pub inline fn expf(a: f32) f32 {
    return @exp(a);
}

pub inline fn exp2f(a: f32) f32 {
    return @exp2(a);
}

pub inline fn logf(a: f32) f32 {
    return @log(a);
}

pub inline fn log2f(a: f32) f32 {
    return @log2(a);
}

pub inline fn log10f(a: f32) f32 {
    return @log10(a);
}

pub inline fn sqrtf(a: f32) f32 {
    return @sqrt(a);
}

pub inline fn floorf(a: f32) f32 {
    return @floor(a);
}

pub inline fn ceilf(a: f32) f32 {
    return @ceil(a);
}

pub inline fn roundf(a: f32) f32 {
    return @round(a);
}

pub inline fn fabsf(a: f32) f32 {
    return @abs(a);
}

pub inline fn asinf(a: f32) f32 {
    return math.asin(a);
}

pub inline fn acosf(a: f32) f32 {
    return math.acos(a);
}

pub inline fn atanf(a: f32) f32 {
    return math.atan(a);
}

pub inline fn sinhf(a: f32) f32 {
    return math.sinh(a);
}

pub inline fn coshf(a: f32) f32 {
    return math.cosh(a);
}

pub inline fn tanhf(a: f32) f32 {
    return math.tanh(a);
}

pub inline fn asinhf(a: f32) f32 {
    return math.asinh(a);
}

pub inline fn acoshf(a: f32) f32 {
    // `math.acosh` gives a number for a large negative argument.
    return if (a < 1) math.nan(f32) else math.acosh(a);
}

pub inline fn atanhf(a: f32) f32 {
    return math.atanh(a);
}

pub inline fn cbrtf(a: f32) f32 {
    return math.cbrt(a);
}

pub inline fn atan2f(a: f32, b: f32) f32 {
    return math.atan2(a, b);
}

pub inline fn fmaf(a: f32, b: f32, c: f32) f32 {
    return @mulAdd(f32, a, b, c);
}

test {
    std.testing.refAllDecls(@This());
}
