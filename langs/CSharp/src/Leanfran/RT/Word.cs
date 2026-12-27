using System;
using System.Numerics;

namespace Leanfran;

// A word crosses the IR as its zero-extended bit pattern, and signed operations reinterpret the bits.
// The operations follow lean.h: arithmetic wraps, division by zero gives 0 and leaves the dividend
// as the remainder, MIN / -1 wraps, and shifts use the count modulo the width.
public static partial class RT
{
    private static T As<T>(LeanVal x) where T : struct, IBinaryInteger<T> => T.CreateTruncating(x.Scalar);

    private static LeanVal Word<T>(T x) where T : struct, IBinaryInteger<T>
    {
        ulong bits = ulong.CreateTruncating(x);
        return new(Width<T>() == 64 ? bits : bits & (1UL << Width<T>()) - 1);
    }

    private static int Width<T>() where T : struct, IBinaryInteger<T> => 8 * T.Zero.GetByteCount();

    private static int Count<T>(LeanVal x) where T : struct, IBinaryInteger<T> => (int)x.Scalar & Width<T>() - 1;

    private static LeanVal Add<T>(LeanVal[] a) where T : struct, IBinaryInteger<T> =>
        Word(T.CreateTruncating(a[0].Scalar + a[1].Scalar));
    private static LeanVal Sub<T>(LeanVal[] a) where T : struct, IBinaryInteger<T> =>
        Word(T.CreateTruncating(a[0].Scalar - a[1].Scalar));
    private static LeanVal Mul<T>(LeanVal[] a) where T : struct, IBinaryInteger<T> =>
        Word(T.CreateTruncating(a[0].Scalar * a[1].Scalar));
    private static LeanVal Neg<T>(LeanVal[] a) where T : struct, IBinaryInteger<T> =>
        Word(T.CreateTruncating(0 - a[0].Scalar));
    private static LeanVal Not<T>(LeanVal[] a) where T : struct, IBinaryInteger<T> => Word(~As<T>(a[0]));

    private static bool IsMinusOne<T>(T x) where T : struct, IBinaryInteger<T> => T.IsNegative(x) && T.IsZero(~x);

    private static LeanVal Div<T>(LeanVal[] a) where T : struct, IBinaryInteger<T>
    {
        T y = As<T>(a[1]);
        if (T.IsZero(y)) return default;
        return IsMinusOne(y) ? Neg<T>(a) : Word(As<T>(a[0]) / y);
    }
    private static LeanVal Mod<T>(LeanVal[] a) where T : struct, IBinaryInteger<T>
    {
        T y = As<T>(a[1]);
        if (T.IsZero(y)) return a[0];
        return IsMinusOne(y) ? default : Word(As<T>(a[0]) % y);
    }

    private static LeanVal And<T>(LeanVal[] a) where T : struct, IBinaryInteger<T> => Word(As<T>(a[0]) & As<T>(a[1]));
    private static LeanVal Or<T>(LeanVal[] a) where T : struct, IBinaryInteger<T> => Word(As<T>(a[0]) | As<T>(a[1]));
    private static LeanVal Xor<T>(LeanVal[] a) where T : struct, IBinaryInteger<T> => Word(As<T>(a[0]) ^ As<T>(a[1]));
    private static LeanVal Shl<T>(LeanVal[] a) where T : struct, IBinaryInteger<T> => Word(As<T>(a[0]) << Count<T>(a[1]));
    private static LeanVal Shr<T>(LeanVal[] a) where T : struct, IBinaryInteger<T> => Word(As<T>(a[0]) >> Count<T>(a[1]));
    private static LeanVal Eq<T>(LeanVal[] a) where T : struct, IBinaryInteger<T> => LeanVal.Bool(As<T>(a[0]) == As<T>(a[1]));
    private static LeanVal Le<T>(LeanVal[] a) where T : struct, IBinaryInteger<T> => LeanVal.Bool(As<T>(a[0]) <= As<T>(a[1]));
    private static LeanVal Lt<T>(LeanVal[] a) where T : struct, IBinaryInteger<T> => LeanVal.Bool(As<T>(a[0]) < As<T>(a[1]));
    private static LeanVal Abs<T>(LeanVal[] a) where T : struct, IBinaryInteger<T> => T.IsNegative(As<T>(a[0])) ? Neg<T>(a) : a[0];
    private static LeanVal Log2<T>(LeanVal[] a) where T : struct, IBinaryInteger<T> => new((ulong)BitOperations.Log2(a[0].Scalar));
    private static LeanVal Cast<T, U>(LeanVal[] a) where T : struct, IBinaryInteger<T> where U : struct, IBinaryInteger<U> =>
        Word(U.CreateTruncating(As<T>(a[0])));

    private static LeanVal OfNat<T>(LeanVal[] a) where T : struct, IBinaryInteger<T> =>
        Word(a[0].Obj is null ? As<T>(a[0]) : T.CreateTruncating(NatValue(a[0])));
    private static LeanVal OfInt<T>(LeanVal[] a) where T : struct, IBinaryInteger<T> =>
        Word(a[0].Obj is null ? As<T>(a[0]) : T.CreateTruncating(IntValue(a[0])));
    private static LeanVal ToInt<T>(LeanVal[] a) where T : struct, IBinaryInteger<T> => Int(long.CreateTruncating(As<T>(a[0])));

    private static LeanVal ToF64<T>(LeanVal[] a) where T : struct, IBinaryInteger<T> => F64(ToFloating<T, double>(As<T>(a[0])));
    private static LeanVal ToF32<T>(LeanVal[] a) where T : struct, IBinaryInteger<T> => F32(ToFloating<T, float>(As<T>(a[0])));

    // A cast of ulong to float can go through double and round twice. Above the signed range, halve the
    // number and keep the lost bit, so that the single conversion of a long decides the rounding.
    private static F ToFloating<T, F>(T x) where T : struct, IBinaryInteger<T> where F : struct, IBinaryFloatingPointIeee754<F>
    {
        ulong bits = ulong.CreateTruncating(x);
        if (T.IsNegative(x) || bits <= long.MaxValue) return Signed<F>((long)bits);
        F half = Signed<F>((long)(bits >> 1 | bits & 1));
        return half + half;
    }
    private static F Signed<F>(long x) where F : struct, IBinaryFloatingPointIeee754<F> =>
        typeof(F) == typeof(float) ? F.CreateTruncating((float)x) : F.CreateTruncating((double)x);

    public static LeanVal lean_uint8_add(LeanVal[] a) => Add<byte>(a);
    public static LeanVal lean_uint8_sub(LeanVal[] a) => Sub<byte>(a);
    public static LeanVal lean_uint8_mul(LeanVal[] a) => Mul<byte>(a);
    public static LeanVal lean_uint8_div(LeanVal[] a) => Div<byte>(a);
    public static LeanVal lean_uint8_mod(LeanVal[] a) => Mod<byte>(a);
    public static LeanVal lean_uint8_neg(LeanVal[] a) => Neg<byte>(a);
    public static LeanVal lean_uint8_land(LeanVal[] a) => And<byte>(a);
    public static LeanVal lean_uint8_lor(LeanVal[] a) => Or<byte>(a);
    public static LeanVal lean_uint8_xor(LeanVal[] a) => Xor<byte>(a);
    public static LeanVal lean_uint8_complement(LeanVal[] a) => Not<byte>(a);
    public static LeanVal lean_uint8_shift_left(LeanVal[] a) => Shl<byte>(a);
    public static LeanVal lean_uint8_shift_right(LeanVal[] a) => Shr<byte>(a);
    public static LeanVal lean_uint8_dec_eq(LeanVal[] a) => Eq<byte>(a);
    public static LeanVal lean_uint8_dec_le(LeanVal[] a) => Le<byte>(a);
    public static LeanVal lean_uint8_dec_lt(LeanVal[] a) => Lt<byte>(a);
    public static LeanVal lean_uint8_to_float(LeanVal[] a) => ToF64<byte>(a);
    public static LeanVal lean_uint8_to_float32(LeanVal[] a) => ToF32<byte>(a);
    public static LeanVal lean_uint8_of_nat(LeanVal[] a) => OfNat<byte>(a);
    public static LeanVal lean_uint8_log2(LeanVal[] a) => Log2<byte>(a);
    public static LeanVal lean_uint8_of_nat_mk(LeanVal[] a) => Consume(a[0], lean_uint8_of_nat(a));
    public static LeanVal lean_uint8_to_nat(LeanVal[] a) => a[0];
    public static LeanVal lean_uint8_to_uint16(LeanVal[] a) => Cast<byte, ushort>(a);
    public static LeanVal lean_uint8_to_uint32(LeanVal[] a) => Cast<byte, uint>(a);
    public static LeanVal lean_uint8_to_uint64(LeanVal[] a) => Cast<byte, ulong>(a);
    public static LeanVal lean_uint8_to_usize(LeanVal[] a) => Cast<byte, ulong>(a);

    public static LeanVal lean_uint16_add(LeanVal[] a) => Add<ushort>(a);
    public static LeanVal lean_uint16_sub(LeanVal[] a) => Sub<ushort>(a);
    public static LeanVal lean_uint16_mul(LeanVal[] a) => Mul<ushort>(a);
    public static LeanVal lean_uint16_div(LeanVal[] a) => Div<ushort>(a);
    public static LeanVal lean_uint16_mod(LeanVal[] a) => Mod<ushort>(a);
    public static LeanVal lean_uint16_neg(LeanVal[] a) => Neg<ushort>(a);
    public static LeanVal lean_uint16_land(LeanVal[] a) => And<ushort>(a);
    public static LeanVal lean_uint16_lor(LeanVal[] a) => Or<ushort>(a);
    public static LeanVal lean_uint16_xor(LeanVal[] a) => Xor<ushort>(a);
    public static LeanVal lean_uint16_complement(LeanVal[] a) => Not<ushort>(a);
    public static LeanVal lean_uint16_shift_left(LeanVal[] a) => Shl<ushort>(a);
    public static LeanVal lean_uint16_shift_right(LeanVal[] a) => Shr<ushort>(a);
    public static LeanVal lean_uint16_dec_eq(LeanVal[] a) => Eq<ushort>(a);
    public static LeanVal lean_uint16_dec_le(LeanVal[] a) => Le<ushort>(a);
    public static LeanVal lean_uint16_dec_lt(LeanVal[] a) => Lt<ushort>(a);
    public static LeanVal lean_uint16_to_float(LeanVal[] a) => ToF64<ushort>(a);
    public static LeanVal lean_uint16_to_float32(LeanVal[] a) => ToF32<ushort>(a);
    public static LeanVal lean_uint16_of_nat(LeanVal[] a) => OfNat<ushort>(a);
    public static LeanVal lean_uint16_log2(LeanVal[] a) => Log2<ushort>(a);
    public static LeanVal lean_uint16_of_nat_mk(LeanVal[] a) => Consume(a[0], lean_uint16_of_nat(a));
    public static LeanVal lean_uint16_to_nat(LeanVal[] a) => a[0];
    public static LeanVal lean_uint16_to_uint8(LeanVal[] a) => Cast<ushort, byte>(a);
    public static LeanVal lean_uint16_to_uint32(LeanVal[] a) => Cast<ushort, uint>(a);
    public static LeanVal lean_uint16_to_uint64(LeanVal[] a) => Cast<ushort, ulong>(a);
    public static LeanVal lean_uint16_to_usize(LeanVal[] a) => Cast<ushort, ulong>(a);

    public static LeanVal lean_uint32_add(LeanVal[] a) => Add<uint>(a);
    public static LeanVal lean_uint32_sub(LeanVal[] a) => Sub<uint>(a);
    public static LeanVal lean_uint32_mul(LeanVal[] a) => Mul<uint>(a);
    public static LeanVal lean_uint32_div(LeanVal[] a) => Div<uint>(a);
    public static LeanVal lean_uint32_mod(LeanVal[] a) => Mod<uint>(a);
    public static LeanVal lean_uint32_neg(LeanVal[] a) => Neg<uint>(a);
    public static LeanVal lean_uint32_land(LeanVal[] a) => And<uint>(a);
    public static LeanVal lean_uint32_lor(LeanVal[] a) => Or<uint>(a);
    public static LeanVal lean_uint32_xor(LeanVal[] a) => Xor<uint>(a);
    public static LeanVal lean_uint32_complement(LeanVal[] a) => Not<uint>(a);
    public static LeanVal lean_uint32_shift_left(LeanVal[] a) => Shl<uint>(a);
    public static LeanVal lean_uint32_shift_right(LeanVal[] a) => Shr<uint>(a);
    public static LeanVal lean_uint32_dec_eq(LeanVal[] a) => Eq<uint>(a);
    public static LeanVal lean_uint32_dec_le(LeanVal[] a) => Le<uint>(a);
    public static LeanVal lean_uint32_dec_lt(LeanVal[] a) => Lt<uint>(a);
    public static LeanVal lean_uint32_to_float(LeanVal[] a) => ToF64<uint>(a);
    public static LeanVal lean_uint32_to_float32(LeanVal[] a) => ToF32<uint>(a);
    public static LeanVal lean_uint32_of_nat(LeanVal[] a) => OfNat<uint>(a);
    public static LeanVal lean_uint32_log2(LeanVal[] a) => Log2<uint>(a);
    public static LeanVal lean_uint32_of_nat_mk(LeanVal[] a) => Consume(a[0], lean_uint32_of_nat(a));
    public static LeanVal lean_uint32_to_nat(LeanVal[] a) => a[0];
    public static LeanVal lean_uint32_to_uint8(LeanVal[] a) => Cast<uint, byte>(a);
    public static LeanVal lean_uint32_to_uint16(LeanVal[] a) => Cast<uint, ushort>(a);
    public static LeanVal lean_uint32_to_uint64(LeanVal[] a) => Cast<uint, ulong>(a);
    public static LeanVal lean_uint32_to_usize(LeanVal[] a) => Cast<uint, ulong>(a);

    public static LeanVal lean_uint64_add(LeanVal[] a) => Add<ulong>(a);
    public static LeanVal lean_uint64_sub(LeanVal[] a) => Sub<ulong>(a);
    public static LeanVal lean_uint64_mul(LeanVal[] a) => Mul<ulong>(a);
    public static LeanVal lean_uint64_div(LeanVal[] a) => Div<ulong>(a);
    public static LeanVal lean_uint64_mod(LeanVal[] a) => Mod<ulong>(a);
    public static LeanVal lean_uint64_neg(LeanVal[] a) => Neg<ulong>(a);
    public static LeanVal lean_uint64_land(LeanVal[] a) => And<ulong>(a);
    public static LeanVal lean_uint64_lor(LeanVal[] a) => Or<ulong>(a);
    public static LeanVal lean_uint64_xor(LeanVal[] a) => Xor<ulong>(a);
    public static LeanVal lean_uint64_complement(LeanVal[] a) => Not<ulong>(a);
    public static LeanVal lean_uint64_shift_left(LeanVal[] a) => Shl<ulong>(a);
    public static LeanVal lean_uint64_shift_right(LeanVal[] a) => Shr<ulong>(a);
    public static LeanVal lean_uint64_dec_eq(LeanVal[] a) => Eq<ulong>(a);
    public static LeanVal lean_uint64_dec_le(LeanVal[] a) => Le<ulong>(a);
    public static LeanVal lean_uint64_dec_lt(LeanVal[] a) => Lt<ulong>(a);
    public static LeanVal lean_uint64_to_float(LeanVal[] a) => ToF64<ulong>(a);
    public static LeanVal lean_uint64_to_float32(LeanVal[] a) => ToF32<ulong>(a);
    public static LeanVal lean_uint64_of_nat(LeanVal[] a) => OfNat<ulong>(a);
    public static LeanVal lean_uint64_log2(LeanVal[] a) => Log2<ulong>(a);
    public static LeanVal lean_uint64_of_nat_mk(LeanVal[] a) => Consume(a[0], lean_uint64_of_nat(a));
    public static LeanVal lean_uint64_to_nat(LeanVal[] a) => a[0];
    public static LeanVal lean_uint64_to_uint8(LeanVal[] a) => Cast<ulong, byte>(a);
    public static LeanVal lean_uint64_to_uint16(LeanVal[] a) => Cast<ulong, ushort>(a);
    public static LeanVal lean_uint64_to_uint32(LeanVal[] a) => Cast<ulong, uint>(a);
    public static LeanVal lean_uint64_to_usize(LeanVal[] a) => Cast<ulong, ulong>(a);

    public static LeanVal lean_usize_add(LeanVal[] a) => Add<ulong>(a);
    public static LeanVal lean_usize_sub(LeanVal[] a) => Sub<ulong>(a);
    public static LeanVal lean_usize_mul(LeanVal[] a) => Mul<ulong>(a);
    public static LeanVal lean_usize_div(LeanVal[] a) => Div<ulong>(a);
    public static LeanVal lean_usize_mod(LeanVal[] a) => Mod<ulong>(a);
    public static LeanVal lean_usize_neg(LeanVal[] a) => Neg<ulong>(a);
    public static LeanVal lean_usize_land(LeanVal[] a) => And<ulong>(a);
    public static LeanVal lean_usize_lor(LeanVal[] a) => Or<ulong>(a);
    public static LeanVal lean_usize_xor(LeanVal[] a) => Xor<ulong>(a);
    public static LeanVal lean_usize_complement(LeanVal[] a) => Not<ulong>(a);
    public static LeanVal lean_usize_shift_left(LeanVal[] a) => Shl<ulong>(a);
    public static LeanVal lean_usize_shift_right(LeanVal[] a) => Shr<ulong>(a);
    public static LeanVal lean_usize_dec_eq(LeanVal[] a) => Eq<ulong>(a);
    public static LeanVal lean_usize_dec_le(LeanVal[] a) => Le<ulong>(a);
    public static LeanVal lean_usize_dec_lt(LeanVal[] a) => Lt<ulong>(a);
    public static LeanVal lean_usize_to_float(LeanVal[] a) => ToF64<ulong>(a);
    public static LeanVal lean_usize_to_float32(LeanVal[] a) => ToF32<ulong>(a);
    public static LeanVal lean_usize_of_nat(LeanVal[] a) => OfNat<ulong>(a);
    public static LeanVal lean_usize_log2(LeanVal[] a) => Log2<ulong>(a);
    public static LeanVal lean_usize_of_nat_mk(LeanVal[] a) => Consume(a[0], lean_usize_of_nat(a));
    public static LeanVal lean_usize_to_nat(LeanVal[] a) => a[0];
    public static LeanVal lean_usize_to_uint8(LeanVal[] a) => Cast<ulong, byte>(a);
    public static LeanVal lean_usize_to_uint16(LeanVal[] a) => Cast<ulong, ushort>(a);
    public static LeanVal lean_usize_to_uint32(LeanVal[] a) => Cast<ulong, uint>(a);
    public static LeanVal lean_usize_to_uint64(LeanVal[] a) => Cast<ulong, ulong>(a);

    public static LeanVal lean_int8_add(LeanVal[] a) => Add<sbyte>(a);
    public static LeanVal lean_int8_sub(LeanVal[] a) => Sub<sbyte>(a);
    public static LeanVal lean_int8_mul(LeanVal[] a) => Mul<sbyte>(a);
    public static LeanVal lean_int8_div(LeanVal[] a) => Div<sbyte>(a);
    public static LeanVal lean_int8_mod(LeanVal[] a) => Mod<sbyte>(a);
    public static LeanVal lean_int8_neg(LeanVal[] a) => Neg<sbyte>(a);
    public static LeanVal lean_int8_land(LeanVal[] a) => And<sbyte>(a);
    public static LeanVal lean_int8_lor(LeanVal[] a) => Or<sbyte>(a);
    public static LeanVal lean_int8_xor(LeanVal[] a) => Xor<sbyte>(a);
    public static LeanVal lean_int8_complement(LeanVal[] a) => Not<sbyte>(a);
    public static LeanVal lean_int8_shift_left(LeanVal[] a) => Shl<sbyte>(a);
    public static LeanVal lean_int8_shift_right(LeanVal[] a) => Shr<sbyte>(a);
    public static LeanVal lean_int8_dec_eq(LeanVal[] a) => Eq<sbyte>(a);
    public static LeanVal lean_int8_dec_le(LeanVal[] a) => Le<sbyte>(a);
    public static LeanVal lean_int8_dec_lt(LeanVal[] a) => Lt<sbyte>(a);
    public static LeanVal lean_int8_to_float(LeanVal[] a) => ToF64<sbyte>(a);
    public static LeanVal lean_int8_to_float32(LeanVal[] a) => ToF32<sbyte>(a);
    public static LeanVal lean_int8_of_nat(LeanVal[] a) => OfNat<sbyte>(a);
    public static LeanVal lean_int8_abs(LeanVal[] a) => Abs<sbyte>(a);
    public static LeanVal lean_int8_of_int(LeanVal[] a) => OfInt<sbyte>(a);
    public static LeanVal lean_int8_to_int(LeanVal[] a) => ToInt<sbyte>(a);
    public static LeanVal lean_int8_to_int16(LeanVal[] a) => Cast<sbyte, short>(a);
    public static LeanVal lean_int8_to_int32(LeanVal[] a) => Cast<sbyte, int>(a);
    public static LeanVal lean_int8_to_int64(LeanVal[] a) => Cast<sbyte, long>(a);
    public static LeanVal lean_int8_to_isize(LeanVal[] a) => Cast<sbyte, long>(a);

    public static LeanVal lean_int16_add(LeanVal[] a) => Add<short>(a);
    public static LeanVal lean_int16_sub(LeanVal[] a) => Sub<short>(a);
    public static LeanVal lean_int16_mul(LeanVal[] a) => Mul<short>(a);
    public static LeanVal lean_int16_div(LeanVal[] a) => Div<short>(a);
    public static LeanVal lean_int16_mod(LeanVal[] a) => Mod<short>(a);
    public static LeanVal lean_int16_neg(LeanVal[] a) => Neg<short>(a);
    public static LeanVal lean_int16_land(LeanVal[] a) => And<short>(a);
    public static LeanVal lean_int16_lor(LeanVal[] a) => Or<short>(a);
    public static LeanVal lean_int16_xor(LeanVal[] a) => Xor<short>(a);
    public static LeanVal lean_int16_complement(LeanVal[] a) => Not<short>(a);
    public static LeanVal lean_int16_shift_left(LeanVal[] a) => Shl<short>(a);
    public static LeanVal lean_int16_shift_right(LeanVal[] a) => Shr<short>(a);
    public static LeanVal lean_int16_dec_eq(LeanVal[] a) => Eq<short>(a);
    public static LeanVal lean_int16_dec_le(LeanVal[] a) => Le<short>(a);
    public static LeanVal lean_int16_dec_lt(LeanVal[] a) => Lt<short>(a);
    public static LeanVal lean_int16_to_float(LeanVal[] a) => ToF64<short>(a);
    public static LeanVal lean_int16_to_float32(LeanVal[] a) => ToF32<short>(a);
    public static LeanVal lean_int16_of_nat(LeanVal[] a) => OfNat<short>(a);
    public static LeanVal lean_int16_abs(LeanVal[] a) => Abs<short>(a);
    public static LeanVal lean_int16_of_int(LeanVal[] a) => OfInt<short>(a);
    public static LeanVal lean_int16_to_int(LeanVal[] a) => ToInt<short>(a);
    public static LeanVal lean_int16_to_int8(LeanVal[] a) => Cast<short, sbyte>(a);
    public static LeanVal lean_int16_to_int32(LeanVal[] a) => Cast<short, int>(a);
    public static LeanVal lean_int16_to_int64(LeanVal[] a) => Cast<short, long>(a);
    public static LeanVal lean_int16_to_isize(LeanVal[] a) => Cast<short, long>(a);

    public static LeanVal lean_int32_add(LeanVal[] a) => Add<int>(a);
    public static LeanVal lean_int32_sub(LeanVal[] a) => Sub<int>(a);
    public static LeanVal lean_int32_mul(LeanVal[] a) => Mul<int>(a);
    public static LeanVal lean_int32_div(LeanVal[] a) => Div<int>(a);
    public static LeanVal lean_int32_mod(LeanVal[] a) => Mod<int>(a);
    public static LeanVal lean_int32_neg(LeanVal[] a) => Neg<int>(a);
    public static LeanVal lean_int32_land(LeanVal[] a) => And<int>(a);
    public static LeanVal lean_int32_lor(LeanVal[] a) => Or<int>(a);
    public static LeanVal lean_int32_xor(LeanVal[] a) => Xor<int>(a);
    public static LeanVal lean_int32_complement(LeanVal[] a) => Not<int>(a);
    public static LeanVal lean_int32_shift_left(LeanVal[] a) => Shl<int>(a);
    public static LeanVal lean_int32_shift_right(LeanVal[] a) => Shr<int>(a);
    public static LeanVal lean_int32_dec_eq(LeanVal[] a) => Eq<int>(a);
    public static LeanVal lean_int32_dec_le(LeanVal[] a) => Le<int>(a);
    public static LeanVal lean_int32_dec_lt(LeanVal[] a) => Lt<int>(a);
    public static LeanVal lean_int32_to_float(LeanVal[] a) => ToF64<int>(a);
    public static LeanVal lean_int32_to_float32(LeanVal[] a) => ToF32<int>(a);
    public static LeanVal lean_int32_of_nat(LeanVal[] a) => OfNat<int>(a);
    public static LeanVal lean_int32_abs(LeanVal[] a) => Abs<int>(a);
    public static LeanVal lean_int32_of_int(LeanVal[] a) => OfInt<int>(a);
    public static LeanVal lean_int32_to_int(LeanVal[] a) => ToInt<int>(a);
    public static LeanVal lean_int32_to_int8(LeanVal[] a) => Cast<int, sbyte>(a);
    public static LeanVal lean_int32_to_int16(LeanVal[] a) => Cast<int, short>(a);
    public static LeanVal lean_int32_to_int64(LeanVal[] a) => Cast<int, long>(a);
    public static LeanVal lean_int32_to_isize(LeanVal[] a) => Cast<int, long>(a);

    public static LeanVal lean_int64_add(LeanVal[] a) => Add<long>(a);
    public static LeanVal lean_int64_sub(LeanVal[] a) => Sub<long>(a);
    public static LeanVal lean_int64_mul(LeanVal[] a) => Mul<long>(a);
    public static LeanVal lean_int64_div(LeanVal[] a) => Div<long>(a);
    public static LeanVal lean_int64_mod(LeanVal[] a) => Mod<long>(a);
    public static LeanVal lean_int64_neg(LeanVal[] a) => Neg<long>(a);
    public static LeanVal lean_int64_land(LeanVal[] a) => And<long>(a);
    public static LeanVal lean_int64_lor(LeanVal[] a) => Or<long>(a);
    public static LeanVal lean_int64_xor(LeanVal[] a) => Xor<long>(a);
    public static LeanVal lean_int64_complement(LeanVal[] a) => Not<long>(a);
    public static LeanVal lean_int64_shift_left(LeanVal[] a) => Shl<long>(a);
    public static LeanVal lean_int64_shift_right(LeanVal[] a) => Shr<long>(a);
    public static LeanVal lean_int64_dec_eq(LeanVal[] a) => Eq<long>(a);
    public static LeanVal lean_int64_dec_le(LeanVal[] a) => Le<long>(a);
    public static LeanVal lean_int64_dec_lt(LeanVal[] a) => Lt<long>(a);
    public static LeanVal lean_int64_to_float(LeanVal[] a) => ToF64<long>(a);
    public static LeanVal lean_int64_to_float32(LeanVal[] a) => ToF32<long>(a);
    public static LeanVal lean_int64_of_nat(LeanVal[] a) => OfNat<long>(a);
    public static LeanVal lean_int64_abs(LeanVal[] a) => Abs<long>(a);
    public static LeanVal lean_int64_of_int(LeanVal[] a) => OfInt<long>(a);
    public static LeanVal lean_int64_to_int(LeanVal[] a) => ToInt<long>(a);
    public static LeanVal lean_int64_to_int_sint(LeanVal[] a) => ToInt<long>(a);
    public static LeanVal lean_int64_to_int8(LeanVal[] a) => Cast<long, sbyte>(a);
    public static LeanVal lean_int64_to_int16(LeanVal[] a) => Cast<long, short>(a);
    public static LeanVal lean_int64_to_int32(LeanVal[] a) => Cast<long, int>(a);
    public static LeanVal lean_int64_to_isize(LeanVal[] a) => Cast<long, long>(a);

    public static LeanVal lean_isize_add(LeanVal[] a) => Add<long>(a);
    public static LeanVal lean_isize_sub(LeanVal[] a) => Sub<long>(a);
    public static LeanVal lean_isize_mul(LeanVal[] a) => Mul<long>(a);
    public static LeanVal lean_isize_div(LeanVal[] a) => Div<long>(a);
    public static LeanVal lean_isize_mod(LeanVal[] a) => Mod<long>(a);
    public static LeanVal lean_isize_neg(LeanVal[] a) => Neg<long>(a);
    public static LeanVal lean_isize_land(LeanVal[] a) => And<long>(a);
    public static LeanVal lean_isize_lor(LeanVal[] a) => Or<long>(a);
    public static LeanVal lean_isize_xor(LeanVal[] a) => Xor<long>(a);
    public static LeanVal lean_isize_complement(LeanVal[] a) => Not<long>(a);
    public static LeanVal lean_isize_shift_left(LeanVal[] a) => Shl<long>(a);
    public static LeanVal lean_isize_shift_right(LeanVal[] a) => Shr<long>(a);
    public static LeanVal lean_isize_dec_eq(LeanVal[] a) => Eq<long>(a);
    public static LeanVal lean_isize_dec_le(LeanVal[] a) => Le<long>(a);
    public static LeanVal lean_isize_dec_lt(LeanVal[] a) => Lt<long>(a);
    public static LeanVal lean_isize_to_float(LeanVal[] a) => ToF64<long>(a);
    public static LeanVal lean_isize_to_float32(LeanVal[] a) => ToF32<long>(a);
    public static LeanVal lean_isize_of_nat(LeanVal[] a) => OfNat<long>(a);
    public static LeanVal lean_isize_abs(LeanVal[] a) => Abs<long>(a);
    public static LeanVal lean_isize_of_int(LeanVal[] a) => OfInt<long>(a);
    public static LeanVal lean_isize_to_int(LeanVal[] a) => ToInt<long>(a);
    public static LeanVal lean_isize_to_int8(LeanVal[] a) => Cast<long, sbyte>(a);
    public static LeanVal lean_isize_to_int16(LeanVal[] a) => Cast<long, short>(a);
    public static LeanVal lean_isize_to_int32(LeanVal[] a) => Cast<long, int>(a);
    public static LeanVal lean_isize_to_int64(LeanVal[] a) => Cast<long, long>(a);

    public static LeanVal lean_bool_to_uint8(LeanVal[] a) => a[0];
    public static LeanVal lean_bool_to_uint16(LeanVal[] a) => a[0];
    public static LeanVal lean_bool_to_uint32(LeanVal[] a) => a[0];
    public static LeanVal lean_bool_to_uint64(LeanVal[] a) => a[0];
    public static LeanVal lean_bool_to_usize(LeanVal[] a) => a[0];
    public static LeanVal lean_bool_to_int8(LeanVal[] a) => a[0];
    public static LeanVal lean_bool_to_int16(LeanVal[] a) => a[0];
    public static LeanVal lean_bool_to_int32(LeanVal[] a) => a[0];
    public static LeanVal lean_bool_to_int64(LeanVal[] a) => a[0];
    public static LeanVal lean_bool_to_isize(LeanVal[] a) => a[0];

    public static LeanVal lean_uint32_mix_hash(LeanVal[] a)
    {
        uint k = (uint)a[1].Scalar * 0xcc9e2d51;
        k = (k ^ k >> 15) * 0x1b873593;
        return new(BitOperations.RotateLeft((uint)a[0].Scalar ^ k, 13) * 5 + 0xe6546b64);
    }
    public static LeanVal lean_uint64_mul_mod(LeanVal[] a)
    {
        UInt128 product = (UInt128)a[0].Scalar * a[1].Scalar;
        return new((ulong)(a[2].Scalar == 0 ? product : product % a[2].Scalar));
    }
    public static LeanVal lean_uint64_mix_hash(LeanVal[] a)
    {
        const ulong m = 0xc6a4a7935bd1e995;
        ulong k = a[1].Scalar * m;
        k = k ^ k >> 47 ^ m;
        return new((a[0].Scalar ^ k) * m);
    }
}
