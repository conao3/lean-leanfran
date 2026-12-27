package io.github.conao3.leanfran.rt;

import java.math.BigDecimal;
import java.math.RoundingMode;

abstract class RtFloats extends RtFixed {
    private static long toUnsigned(double a, int width) {
        if (!(a > 0)) {
            return 0;
        }
        if (a >= Math.scalb(1.0, width)) {
            return -1L >>> (64 - width);
        }
        return a < 0x1p63 ? (long) a : Long.MIN_VALUE | (long) (a - 0x1p63);
    }

    private static long toSigned(double a, int width) {
        if (Double.isNaN(a)) {
            return 0;
        }
        double limit = Math.scalb(1.0, width - 1);
        if (a >= limit) {
            return Long.MAX_VALUE >>> (64 - width);
        }
        return a <= -limit ? -(1L << (width - 1)) : (long) a;
    }

    private static int floatExponent(double a) {
        if (a == 0 || !Double.isFinite(a)) {
            return 0;
        }
        if (Math.abs(a) < Double.MIN_NORMAL) {
            return Math.getExponent(Math.scalb(a, 52)) - 51;
        }
        return Math.getExponent(a) + 1;
    }

    private static Object formatFloat(double a) {
        if (Double.isNaN(a)) {
            return Rt.string("NaN");
        }
        if (Double.isInfinite(a)) {
            return Rt.string(a < 0 ? "-inf" : "inf");
        }
        // Format the exact binary value to six decimal places, including signed zero.
        String magnitude = new BigDecimal(Math.abs(a)).setScale(6, RoundingMode.HALF_EVEN).toPlainString();
        return Rt.string(Double.doubleToRawLongBits(a) < 0 ? "-" + magnitude : magnitude);
    }

    private static String scientific(Object mantissa, int negative, Object exponent, int limit) {
        String digits = mantissa.toString();
        if (negative != 0) {
            limit += digits.length();
        }
        if (!(exponent instanceof Long e) || e > limit) {
            return negative != 0 || "0".equals(digits) ? "0" : "Infinity";
        }
        return digits + "e" + (negative != 0 ? -e : e);
    }

    public static float lean_float_to_float32(double a) { return (float) a; }
    public static double lean_float32_to_float(float a) { return a; }
    public static double lean_float_of_bits(long bits) {
        double a = Double.longBitsToDouble(bits);
        return Double.isNaN(a) ? Double.NaN : a;
    }
    public static float lean_float32_of_bits(int bits) {
        float a = Float.intBitsToFloat(bits);
        return Float.isNaN(a) ? Float.NaN : a;
    }
    public static long lean_float_to_bits(double a) { return Double.doubleToLongBits(a); }
    public static int lean_float32_to_bits(float a) { return Float.floatToIntBits(a); }

    public static double acosh(double a) {
        if (a < 1.0) {
            return Double.NaN;
        }
        if (a > 0x1p28) {
            return Math.log(a) + Math.log(2.0);
        }
        double d = a - 1.0;
        return Math.log1p(d + Math.sqrt(d * (d + 2.0)));
    }

    public static double asinh(double a) {
        double x = Math.abs(a);
        double result = x > 0x1p28 ? Math.log(x) + Math.log(2.0)
                : Math.log1p(x + x * x / (1.0 + Math.sqrt(1.0 + x * x)));
        return Math.copySign(result, a);
    }

    public static double atanh(double a) {
        double x = Math.abs(a);
        return Math.copySign(0.5 * Math.log1p(2.0 * x / (1.0 - x)), a);
    }

    public static double exp2(double a) { return Math.pow(2.0, a); }
    public static double fmod(double a, double b) { return a % b; }
    public static double log2(double a) {
        if (a > 0 && Double.isFinite(a)) {
            int exponent = floatExponent(a) - 1;
            double mantissa = Math.scalb(a, -exponent);
            return exponent + Math.log1p(mantissa - 1) / Math.log(2.0);
        }
        return Math.log(a);
    }
    public static double pow(double a, double b) {
        return a == 1.0 || (a == -1.0 && Double.isInfinite(b)) ? 1.0 : Math.pow(a, b);
    }
    public static double round(double a) {
        double x = Math.abs(a);
        double floor = Math.floor(x);
        return Math.copySign(x - floor >= 0.5 ? floor + 1.0 : floor, a);
    }
    public static double lean_float_add(double a, double b) { return a + b; }
    public static double lean_float_minimum(double a, double b) { return Math.min(a, b); }
    public static double lean_float_maximum(double a, double b) { return Math.max(a, b); }
    public static double lean_float_minimum_number(double a, double b) {
        return Double.isNaN(a) ? b : Double.isNaN(b) ? a : Math.min(a, b);
    }
    public static double lean_float_maximum_number(double a, double b) {
        return Double.isNaN(a) ? b : Double.isNaN(b) ? a : Math.max(a, b);
    }
    public static double lean_float_sub(double a, double b) { return a - b; }
    public static double lean_float_mul(double a, double b) { return a * b; }
    public static double lean_float_div(double a, double b) { return a / b; }
    public static int lean_float_beq(double a, double b) { return bool(a == b); }
    public static int lean_float_decLt(double a, double b) { return bool(a < b); }
    public static int lean_float_decLe(double a, double b) { return bool(a <= b); }
    public static double lean_float_negate(double a) { return -a; }
    public static int lean_float_isnan(double a) { return bool(Double.isNaN(a)); }
    public static int lean_float_isfinite(double a) { return bool(Double.isFinite(a)); }
    public static int lean_float_isinf(double a) { return bool(Double.isInfinite(a)); }
    public static Object lean_float_to_string(double a) { return formatFloat(a); }
    public static double lean_float_of_nat(Object a) { return ((Number) a).doubleValue(); }
    public static double lean_float_of_int(Object a) { return ((Number) a).doubleValue(); }
    public static int lean_float_to_uint8(double a) { return (int) toUnsigned(a, 8) & 0xff; }
    public static int lean_float_to_uint16(double a) { return (int) toUnsigned(a, 16) & 0xffff; }
    public static int lean_float_to_uint32(double a) { return (int) toUnsigned(a, 32); }
    public static long lean_float_to_uint64(double a) { return toUnsigned(a, 64); }
    public static long lean_float_to_usize(double a) { return toUnsigned(a, 64); }
    public static int lean_float_to_int8(double a) { return (int) toSigned(a, 8) & 0xff; }
    public static int lean_float_to_int16(double a) { return (int) toSigned(a, 16) & 0xffff; }
    public static int lean_float_to_int32(double a) { return (int) toSigned(a, 32); }
    public static long lean_float_to_int64(double a) { return toSigned(a, 64); }
    public static long lean_float_to_isize(double a) { return toSigned(a, 64); }

    public static Object lean_float_frexp(double a) {
        int n = floatExponent(a);
        return construct(0, boxFloat(Math.scalb(a, -n)), box(n));
    }
    public static double lean_float_scaleb(double a, Object exponent) {
        if (exponent instanceof Long e && e >= Integer.MIN_VALUE && e <= Integer.MAX_VALUE) {
            return Math.scalb(a, e.intValue());
        }
        return a == 0 || lean_int_dec_nonneg(exponent) == 0 ? 0 : a * Double.POSITIVE_INFINITY;
    }
    public static double lean_float_of_scientific(Object mantissa, int negative, Object exponent) {
        return Double.parseDouble(scientific(mantissa, negative, exponent, 325));
    }
    public static float lean_float32_add(float a, float b) { return a + b; }
    public static float lean_float32_minimum(float a, float b) { return Math.min(a, b); }
    public static float lean_float32_maximum(float a, float b) { return Math.max(a, b); }
    public static float lean_float32_minimum_number(float a, float b) {
        return Float.isNaN(a) ? b : Float.isNaN(b) ? a : Math.min(a, b);
    }
    public static float lean_float32_maximum_number(float a, float b) {
        return Float.isNaN(a) ? b : Float.isNaN(b) ? a : Math.max(a, b);
    }
    public static float lean_float32_sub(float a, float b) { return a - b; }
    public static float lean_float32_mul(float a, float b) { return a * b; }
    public static float lean_float32_div(float a, float b) { return a / b; }
    public static int lean_float32_beq(float a, float b) { return bool(a == b); }
    public static int lean_float32_decLt(float a, float b) { return bool(a < b); }
    public static int lean_float32_decLe(float a, float b) { return bool(a <= b); }
    public static float lean_float32_negate(float a) { return -a; }
    public static int lean_float32_isnan(float a) { return bool(Float.isNaN(a)); }
    public static int lean_float32_isfinite(float a) { return bool(Float.isFinite(a)); }
    public static int lean_float32_isinf(float a) { return bool(Float.isInfinite(a)); }
    public static Object lean_float32_to_string(float a) { return formatFloat(a); }
    public static float lean_float32_of_nat(Object a) { return ((Number) a).floatValue(); }
    public static float lean_float32_of_int(Object a) { return ((Number) a).floatValue(); }
    public static int lean_float32_to_uint8(float a) { return (int) toUnsigned(a, 8) & 0xff; }
    public static int lean_float32_to_uint16(float a) { return (int) toUnsigned(a, 16) & 0xffff; }
    public static int lean_float32_to_uint32(float a) { return (int) toUnsigned(a, 32); }
    public static long lean_float32_to_uint64(float a) { return toUnsigned(a, 64); }
    public static long lean_float32_to_usize(float a) { return toUnsigned(a, 64); }
    public static int lean_float32_to_int8(float a) { return (int) toSigned(a, 8) & 0xff; }
    public static int lean_float32_to_int16(float a) { return (int) toSigned(a, 16) & 0xffff; }
    public static int lean_float32_to_int32(float a) { return (int) toSigned(a, 32); }
    public static long lean_float32_to_int64(float a) { return toSigned(a, 64); }
    public static long lean_float32_to_isize(float a) { return toSigned(a, 64); }

    public static Object lean_float32_frexp(float a) {
        int n = floatExponent(a);
        return construct(0, boxFloat32(Math.scalb(a, -n)), box(n));
    }
    public static float lean_float32_scaleb(float a, Object exponent) {
        if (exponent instanceof Long e && e >= Integer.MIN_VALUE && e <= Integer.MAX_VALUE) {
            return Math.scalb(a, e.intValue());
        }
        return a == 0 || lean_int_dec_nonneg(exponent) == 0 ? 0 : a * Float.POSITIVE_INFINITY;
    }
    public static float lean_float32_of_scientific(Object mantissa, int negative, Object exponent) {
        return Float.parseFloat(scientific(mantissa, negative, exponent, 46));
    }
    public static double fabs(double a) { return Math.abs(a); }
    public static float fabsf(float a) { return Math.abs(a); }
    public static double acos(double a) { return Math.acos(a); }
    public static float acosf(float a) { return (float) acos(a); }
    public static double asin(double a) { return Math.asin(a); }
    public static float asinf(float a) { return (float) asin(a); }
    public static double atan(double a) { return Math.atan(a); }
    public static float atanf(float a) { return (float) atan(a); }
    public static double atan2(double a, double b) { return Math.atan2(a, b); }
    public static float atan2f(float a, float b) { return (float) atan2(a, b); }
    public static double cbrt(double a) { return Math.cbrt(a); }
    public static float cbrtf(float a) { return (float) cbrt(a); }
    public static double ceil(double a) { return Math.ceil(a); }
    public static float ceilf(float a) { return (float) ceil(a); }
    public static double cos(double a) { return Math.cos(a); }
    public static float cosf(float a) { return (float) cos(a); }
    public static double cosh(double a) { return Math.cosh(a); }
    public static float coshf(float a) { return (float) cosh(a); }
    public static double exp(double a) { return Math.exp(a); }
    public static float expf(float a) { return (float) exp(a); }
    public static double floor(double a) { return Math.floor(a); }
    public static float floorf(float a) { return (float) floor(a); }
    public static double fma(double a, double b, double c) { return Math.fma(a, b, c); }
    public static float fmaf(float a, float b, float c) { return Math.fma(a, b, c); }
    public static double log(double a) { return Math.log(a); }
    public static float logf(float a) { return (float) log(a); }
    public static double log10(double a) { return Math.log10(a); }
    public static float log10f(float a) { return (float) log10(a); }
    public static double sin(double a) { return Math.sin(a); }
    public static float sinf(float a) { return (float) sin(a); }
    public static double sinh(double a) { return Math.sinh(a); }
    public static float sinhf(float a) { return (float) sinh(a); }
    public static double sqrt(double a) { return Math.sqrt(a); }
    public static float sqrtf(float a) { return (float) sqrt(a); }
    public static double tan(double a) { return Math.tan(a); }
    public static float tanf(float a) { return (float) tan(a); }
    public static double tanh(double a) { return Math.tanh(a); }
    public static float tanhf(float a) { return (float) tanh(a); }
    public static float acoshf(float a) { return (float) acosh(a); }
    public static float asinhf(float a) { return (float) asinh(a); }
    public static float atanhf(float a) { return (float) atanh(a); }
    public static float exp2f(float a) { return (float) exp2(a); }
    public static float fmodf(float a, float b) { return (float) fmod(a, b); }
    public static float log2f(float a) { return (float) log2(a); }
    public static float powf(float a, float b) { return (float) pow(a, b); }
    public static float roundf(float a) { return (float) round(a); }
}
