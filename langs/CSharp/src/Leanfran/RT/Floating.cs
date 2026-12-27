using System;
using System.Numerics;

namespace Leanfran;

// A Float is the bit pattern of a double and a Float32 that of a float, zero-extended to a word.
public static partial class RT
{
    private static double F64(LeanVal x) => BitConverter.UInt64BitsToDouble(x.Scalar);
    private static LeanVal F64(double x) => new(BitConverter.DoubleToUInt64Bits(x));
    private static float F32(LeanVal x) => BitConverter.UInt32BitsToSingle((uint)x.Scalar);
    private static LeanVal F32(float x) => new(BitConverter.SingleToUInt32Bits(x));

    // The conversions to integers truncate and saturate, and NaN gives 0.
    private static LeanVal ToUnsigned<T>(double x) where T : struct, IBinaryInteger<T>, IMinMaxValue<T>
    {
        if (!(x >= 0)) return default;
        return x < Math.ScaleB(1, Width<T>()) ? new((ulong)x) : Word(T.MaxValue);
    }
    private static LeanVal ToSigned<T>(double x) where T : struct, IBinaryInteger<T>, IMinMaxValue<T>
    {
        if (double.IsNaN(x)) return default;
        double limit = Math.ScaleB(1, Width<T>() - 1);
        if (x >= limit) return Word(T.MaxValue);
        return x <= -limit ? Word(T.MinValue) : Word(T.CreateTruncating((long)x));
    }

    // x = m * 2^e with 1/2 <= |m| < 1. Zero, infinities and NaN have the exponent 0.
    private static LeanVal Split(double x, Func<double, LeanVal> word)
    {
        if (x == 0 || !double.IsFinite(x)) return Ctor(0, [word(x), default]);
        int e = Math.ILogB(x) + 1;
        // Two steps keep the factor finite for subnormal numbers.
        return Ctor(0, [word(Math.ScaleB(Math.ScaleB(x, -e / 2), -e - -e / 2)), Int(e)]);
    }

    // Lean returns +0 for every number, infinity and NaN when the exponent is below the range of int.
    private static bool Vanishes(LeanVal n) => IntValue(n) < int.MinValue;
    private static int ScaleCount(LeanVal n) => (int)BigInteger.Clamp(IntValue(n), -100_000, 100_000);

    public static LeanVal lean_float_scaleb(LeanVal[] a) =>
        Vanishes(a[1]) ? default : F64(Math.ScaleB(F64(a[0]), ScaleCount(a[1])));
    public static LeanVal lean_float32_scaleb(LeanVal[] a) =>
        Vanishes(a[1]) ? default : F32(MathF.ScaleB(F32(a[0]), ScaleCount(a[1])));
    public static LeanVal lean_float_frexp(LeanVal[] a) => Split(F64(a[0]), F64);
    public static LeanVal lean_float32_frexp(LeanVal[] a) => Split(F32(a[0]), x => F32((float)x));
    public static LeanVal lean_float_to_float32(LeanVal[] a) => F32((float)F64(a[0]));
    public static LeanVal lean_float32_to_float(LeanVal[] a) => F64(F32(a[0]));

    public static LeanVal lean_float_add(LeanVal[] a) => F64(F64(a[0]) + F64(a[1]));
    public static LeanVal lean_float_sub(LeanVal[] a) => F64(F64(a[0]) - F64(a[1]));
    public static LeanVal lean_float_mul(LeanVal[] a) => F64(F64(a[0]) * F64(a[1]));
    public static LeanVal lean_float_div(LeanVal[] a) => F64(F64(a[0]) / F64(a[1]));
    public static LeanVal lean_float_negate(LeanVal[] a) => F64(-F64(a[0]));
    public static LeanVal lean_float_minimum(LeanVal[] a) => F64(Math.Min(F64(a[0]), F64(a[1])));
    public static LeanVal lean_float_maximum(LeanVal[] a) => F64(Math.Max(F64(a[0]), F64(a[1])));
    public static LeanVal lean_float_minimum_number(LeanVal[] a) => F64(double.MinNumber(F64(a[0]), F64(a[1])));
    public static LeanVal lean_float_maximum_number(LeanVal[] a) => F64(double.MaxNumber(F64(a[0]), F64(a[1])));
    public static LeanVal lean_float_beq(LeanVal[] a) => LeanVal.Bool(F64(a[0]) == F64(a[1]));
    public static LeanVal lean_float_decLe(LeanVal[] a) => LeanVal.Bool(F64(a[0]) <= F64(a[1]));
    public static LeanVal lean_float_decLt(LeanVal[] a) => LeanVal.Bool(F64(a[0]) < F64(a[1]));
    public static LeanVal lean_float_isnan(LeanVal[] a) => LeanVal.Bool(double.IsNaN(F64(a[0])));
    public static LeanVal lean_float_isfinite(LeanVal[] a) => LeanVal.Bool(double.IsFinite(F64(a[0])));
    public static LeanVal lean_float_isinf(LeanVal[] a) => LeanVal.Bool(double.IsInfinity(F64(a[0])));
    public static LeanVal lean_float_of_bits(LeanVal[] a) => a[0];
    public static LeanVal lean_float_to_bits(LeanVal[] a) => double.IsNaN(F64(a[0])) ? new(0x7ff8000000000000) : a[0];
    public static LeanVal sqrt(LeanVal[] a) => F64(Math.Sqrt(F64(a[0])));
    public static LeanVal floor(LeanVal[] a) => F64(Math.Floor(F64(a[0])));
    public static LeanVal ceil(LeanVal[] a) => F64(Math.Ceiling(F64(a[0])));
    public static LeanVal fabs(LeanVal[] a) => F64(Math.Abs(F64(a[0])));
    public static LeanVal round(LeanVal[] a) => F64(Math.Round(F64(a[0]), MidpointRounding.AwayFromZero));
    public static LeanVal lean_float_to_uint8(LeanVal[] a) => ToUnsigned<byte>(F64(a[0]));
    public static LeanVal lean_float_to_uint16(LeanVal[] a) => ToUnsigned<ushort>(F64(a[0]));
    public static LeanVal lean_float_to_uint32(LeanVal[] a) => ToUnsigned<uint>(F64(a[0]));
    public static LeanVal lean_float_to_uint64(LeanVal[] a) => ToUnsigned<ulong>(F64(a[0]));
    public static LeanVal lean_float_to_usize(LeanVal[] a) => ToUnsigned<ulong>(F64(a[0]));
    public static LeanVal lean_float_to_int8(LeanVal[] a) => ToSigned<sbyte>(F64(a[0]));
    public static LeanVal lean_float_to_int16(LeanVal[] a) => ToSigned<short>(F64(a[0]));
    public static LeanVal lean_float_to_int32(LeanVal[] a) => ToSigned<int>(F64(a[0]));
    public static LeanVal lean_float_to_int64(LeanVal[] a) => ToSigned<long>(F64(a[0]));
    public static LeanVal lean_float_to_isize(LeanVal[] a) => ToSigned<long>(F64(a[0]));

    public static LeanVal lean_float32_add(LeanVal[] a) => F32(F32(a[0]) + F32(a[1]));
    public static LeanVal lean_float32_sub(LeanVal[] a) => F32(F32(a[0]) - F32(a[1]));
    public static LeanVal lean_float32_mul(LeanVal[] a) => F32(F32(a[0]) * F32(a[1]));
    public static LeanVal lean_float32_div(LeanVal[] a) => F32(F32(a[0]) / F32(a[1]));
    public static LeanVal lean_float32_negate(LeanVal[] a) => F32(-F32(a[0]));
    public static LeanVal lean_float32_minimum(LeanVal[] a) => F32(MathF.Min(F32(a[0]), F32(a[1])));
    public static LeanVal lean_float32_maximum(LeanVal[] a) => F32(MathF.Max(F32(a[0]), F32(a[1])));
    public static LeanVal lean_float32_minimum_number(LeanVal[] a) => F32(float.MinNumber(F32(a[0]), F32(a[1])));
    public static LeanVal lean_float32_maximum_number(LeanVal[] a) => F32(float.MaxNumber(F32(a[0]), F32(a[1])));
    public static LeanVal lean_float32_beq(LeanVal[] a) => LeanVal.Bool(F32(a[0]) == F32(a[1]));
    public static LeanVal lean_float32_decLe(LeanVal[] a) => LeanVal.Bool(F32(a[0]) <= F32(a[1]));
    public static LeanVal lean_float32_decLt(LeanVal[] a) => LeanVal.Bool(F32(a[0]) < F32(a[1]));
    public static LeanVal lean_float32_isnan(LeanVal[] a) => LeanVal.Bool(float.IsNaN(F32(a[0])));
    public static LeanVal lean_float32_isfinite(LeanVal[] a) => LeanVal.Bool(float.IsFinite(F32(a[0])));
    public static LeanVal lean_float32_isinf(LeanVal[] a) => LeanVal.Bool(float.IsInfinity(F32(a[0])));
    public static LeanVal lean_float32_of_bits(LeanVal[] a) => a[0];
    public static LeanVal lean_float32_to_bits(LeanVal[] a) => float.IsNaN(F32(a[0])) ? new(0x7fc00000) : a[0];
    public static LeanVal sqrtf(LeanVal[] a) => F32(MathF.Sqrt(F32(a[0])));
    public static LeanVal floorf(LeanVal[] a) => F32(MathF.Floor(F32(a[0])));
    public static LeanVal ceilf(LeanVal[] a) => F32(MathF.Ceiling(F32(a[0])));
    public static LeanVal fabsf(LeanVal[] a) => F32(MathF.Abs(F32(a[0])));
    public static LeanVal roundf(LeanVal[] a) => F32(MathF.Round(F32(a[0]), MidpointRounding.AwayFromZero));
    public static LeanVal lean_float32_to_uint8(LeanVal[] a) => ToUnsigned<byte>(F32(a[0]));
    public static LeanVal lean_float32_to_uint16(LeanVal[] a) => ToUnsigned<ushort>(F32(a[0]));
    public static LeanVal lean_float32_to_uint32(LeanVal[] a) => ToUnsigned<uint>(F32(a[0]));
    public static LeanVal lean_float32_to_uint64(LeanVal[] a) => ToUnsigned<ulong>(F32(a[0]));
    public static LeanVal lean_float32_to_usize(LeanVal[] a) => ToUnsigned<ulong>(F32(a[0]));
    public static LeanVal lean_float32_to_int8(LeanVal[] a) => ToSigned<sbyte>(F32(a[0]));
    public static LeanVal lean_float32_to_int16(LeanVal[] a) => ToSigned<short>(F32(a[0]));
    public static LeanVal lean_float32_to_int32(LeanVal[] a) => ToSigned<int>(F32(a[0]));
    public static LeanVal lean_float32_to_int64(LeanVal[] a) => ToSigned<long>(F32(a[0]));
    public static LeanVal lean_float32_to_isize(LeanVal[] a) => ToSigned<long>(F32(a[0]));
}
