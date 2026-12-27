using System;
using System.Globalization;
using System.Numerics;

namespace Leanfran;

/// <summary>A <c>Nat</c> of 2^64 or more, or an <c>Int</c> outside the 64-bit range. Smaller numbers are words.</summary>
internal sealed class LeanBig(BigInteger value) : LeanObj
{
    internal readonly BigInteger Value = value;
}

public static partial class RT
{
    public static LeanVal Nat(BigInteger n) => n <= ulong.MaxValue ? new((ulong)n) : new(new LeanBig(n));

    public static LeanVal Nat(string digits) => Nat(BigInteger.Parse(digits, CultureInfo.InvariantCulture));

    public static LeanVal Int(BigInteger n) =>
        n >= long.MinValue && n <= long.MaxValue ? Int((long)n) : new(new LeanBig(n));

    public static LeanVal Int(long n) => new((ulong)n);

    public static BigInteger NatValue(LeanVal x) => x.Obj is LeanBig big ? big.Value : x.Scalar;

    public static BigInteger IntValue(LeanVal x) => x.Obj is LeanBig big ? big.Value : (long)x.Scalar;

    private static bool Small(LeanVal[] a) => a[0].Obj is null && a[1].Obj is null;

    private static LeanVal Consume(LeanVal x, LeanVal result)
    {
        Dec(x);
        return result;
    }

    public static LeanVal lean_nat_add(LeanVal[] a)
    {
        ulong sum = a[0].Scalar + a[1].Scalar;
        return Small(a) && sum >= a[0].Scalar ? new(sum) : Nat(NatValue(a[0]) + NatValue(a[1]));
    }
    public static LeanVal lean_nat_sub(LeanVal[] a)
    {
        if (Small(a)) return new(a[0].Scalar - Math.Min(a[0].Scalar, a[1].Scalar));
        return Nat(BigInteger.Max(NatValue(a[0]) - NatValue(a[1]), BigInteger.Zero));
    }
    public static LeanVal lean_nat_mul(LeanVal[] a)
    {
        if (Small(a) && Math.BigMul(a[0].Scalar, a[1].Scalar, out ulong low) == 0) return new(low);
        return Nat(NatValue(a[0]) * NatValue(a[1]));
    }
    public static LeanVal lean_nat_div(LeanVal[] a)
    {
        if (a[1] is { Obj: null, Scalar: 0 }) return default;
        return Small(a) ? new(a[0].Scalar / a[1].Scalar) : Nat(NatValue(a[0]) / NatValue(a[1]));
    }
    public static LeanVal lean_nat_div_exact(LeanVal[] a) => lean_nat_div(a);
    public static LeanVal lean_nat_mod(LeanVal[] a)
    {
        if (a[1] is { Obj: null, Scalar: 0 }) return Inc(a[0]);
        return Small(a) ? new(a[0].Scalar % a[1].Scalar) : Nat(NatValue(a[0]) % NatValue(a[1]));
    }
    public static LeanVal lean_nat_succ(LeanVal[] a) => lean_nat_add([a[0], new(1UL)]);
    public static LeanVal lean_nat_pred(LeanVal[] a) => lean_nat_sub([a[0], new(1UL)]);
    public static LeanVal lean_nat_dec_eq(LeanVal[] a) =>
        LeanVal.Bool(Small(a) ? a[0].Scalar == a[1].Scalar : NatValue(a[0]) == NatValue(a[1]));
    public static LeanVal lean_nat_dec_le(LeanVal[] a) =>
        LeanVal.Bool(Small(a) ? a[0].Scalar <= a[1].Scalar : NatValue(a[0]) <= NatValue(a[1]));
    public static LeanVal lean_nat_dec_lt(LeanVal[] a) =>
        LeanVal.Bool(Small(a) ? a[0].Scalar < a[1].Scalar : NatValue(a[0]) < NatValue(a[1]));
    public static LeanVal lean_nat_repr(LeanVal[] a) =>
        String(NatValue(a[0]).ToString(CultureInfo.InvariantCulture));
    public static LeanVal lean_nat_gcd(LeanVal[] a)
    {
        if (!Small(a)) return Nat(BigInteger.GreatestCommonDivisor(NatValue(a[0]), NatValue(a[1])));
        (ulong x, ulong y) = (a[0].Scalar, a[1].Scalar);
        while (y != 0) (x, y) = (y, x % y);
        return new(x);
    }
    public static LeanVal lean_nat_land(LeanVal[] a) => Nat(NatValue(a[0]) & NatValue(a[1]));
    public static LeanVal lean_nat_lor(LeanVal[] a) => Nat(NatValue(a[0]) | NatValue(a[1]));
    public static LeanVal lean_nat_lxor(LeanVal[] a) => Nat(NatValue(a[0]) ^ NatValue(a[1]));
    public static LeanVal lean_nat_log2(LeanVal[] a) =>
        new((ulong)Math.Max((long)NatValue(a[0]).GetBitLength() - 1, 0));
    public static LeanVal lean_nat_pow(LeanVal[] a) => Nat(Power(NatValue(a[0]), a[1]));
    private static LeanVal TrailingZeros(BigInteger n) =>
        new(n.IsZero ? 0 : (ulong)(n & -n).GetBitLength() - 1);
    public static LeanVal lean_nat_trailing_zeros(LeanVal[] a) => TrailingZeros(NatValue(a[0]));
    public static LeanVal lean_int_trailing_zeros(LeanVal[] a) => TrailingZeros(BigInteger.Abs(IntValue(a[0])));
    public static LeanVal lean_nat_extended_gcd(LeanVal[] a)
    {
        (BigInteger r, BigInteger s, BigInteger t) = (NatValue(a[0]), 1, 0);
        (BigInteger lastR, BigInteger lastS, BigInteger lastT) = (NatValue(a[1]), 0, 1);
        while (!r.IsZero)
        {
            BigInteger q = lastR / r;
            (r, s, t, lastR, lastS, lastT) = (lastR - q * r, lastS - q * s, lastT - q * t, r, s, t);
        }
        return Ctor(0, [Nat(lastR), Int(lastS), Int(lastT)]);
    }
    public static LeanVal lean_nat_powmod(LeanVal[] a)
    {
        BigInteger m = NatValue(a[2]);
        return m.IsZero ? lean_nat_pow(a) : Nat(BigInteger.ModPow(NatValue(a[0]), NatValue(a[1]), m));
    }
    public static LeanVal lean_nat_shiftl(LeanVal[] a)
    {
        BigInteger x = NatValue(a[0]);
        return x.IsZero ? default : Nat(x << Exponent(a[1]));
    }
    public static LeanVal lean_nat_shiftr(LeanVal[] a)
    {
        BigInteger x = NatValue(a[0]);
        return NatValue(a[1]) >= x.GetBitLength() ? default : Nat(x >> (int)a[1].Scalar);
    }

    private static int Exponent(LeanVal n) =>
        n.Obj is null && n.Scalar <= int.MaxValue ? (int)n.Scalar : throw new LeanPanicException("exponent is too big");

    private static BigInteger Power(BigInteger x, LeanVal n)
    {
        // Powers of these bases stay small for every exponent.
        if (x.IsZero || x.IsOne) return n is { Obj: null, Scalar: 0 } ? BigInteger.One : x;
        if (x == BigInteger.MinusOne) return NatValue(n).IsEven ? BigInteger.One : x;
        return BigInteger.Pow(x, Exponent(n));
    }

    public static LeanVal lean_nat_to_int(LeanVal[] a) =>
        a[0].Obj is null && a[0].Scalar <= long.MaxValue ? a[0] : Consume(a[0], Int(NatValue(a[0])));
    public static LeanVal lean_int_neg_succ_of_nat(LeanVal[] a) => Consume(a[0], Int(-NatValue(a[0]) - 1));
    public static LeanVal lean_int_to_nat(LeanVal[] a) => Consume(a[0], lean_nat_abs(a));
    public static LeanVal lean_nat_abs(LeanVal[] a) => Nat(BigInteger.Abs(IntValue(a[0])));
    public static LeanVal lean_int_add(LeanVal[] a)
    {
        (long x, long y) = ((long)a[0].Scalar, (long)a[1].Scalar);
        long sum = unchecked(x + y);
        bool overflow = ((x ^ sum) & (y ^ sum)) < 0;
        return Small(a) && !overflow ? Int(sum) : Int(IntValue(a[0]) + IntValue(a[1]));
    }
    public static LeanVal lean_int_sub(LeanVal[] a)
    {
        (long x, long y) = ((long)a[0].Scalar, (long)a[1].Scalar);
        long difference = unchecked(x - y);
        bool overflow = ((x ^ y) & (x ^ difference)) < 0;
        return Small(a) && !overflow ? Int(difference) : Int(IntValue(a[0]) - IntValue(a[1]));
    }
    public static LeanVal lean_int_mul(LeanVal[] a)
    {
        if (Small(a) && Math.BigMul((long)a[0].Scalar, (long)a[1].Scalar, out long low) == low >> 63) return Int(low);
        return Int(IntValue(a[0]) * IntValue(a[1]));
    }
    public static LeanVal lean_int_neg(LeanVal[] a) => Int(-IntValue(a[0]));

    // div and mod truncate toward zero; ediv and emod keep the remainder nonnegative.
    // Division by zero gives 0 and leaves the dividend as the remainder.
    private static (BigInteger, BigInteger) Divide(LeanVal[] a, bool euclidean)
    {
        (BigInteger x, BigInteger y) = (IntValue(a[0]), IntValue(a[1]));
        if (y.IsZero) return (BigInteger.Zero, x);
        BigInteger q = BigInteger.DivRem(x, y, out BigInteger r);
        return euclidean && r.Sign < 0 ? (q - y.Sign, r + BigInteger.Abs(y)) : (q, r);
    }
    public static LeanVal lean_int_div(LeanVal[] a) => Int(Divide(a, false).Item1);
    public static LeanVal lean_int_div_exact(LeanVal[] a) => lean_int_div(a);
    public static LeanVal lean_int_mod(LeanVal[] a) => Int(Divide(a, false).Item2);
    public static LeanVal lean_int_ediv(LeanVal[] a) => Int(Divide(a, true).Item1);
    public static LeanVal lean_int_emod(LeanVal[] a) => Int(Divide(a, true).Item2);
    public static LeanVal lean_int_dec_eq(LeanVal[] a) => LeanVal.Bool(IntValue(a[0]) == IntValue(a[1]));
    public static LeanVal lean_int_dec_le(LeanVal[] a) => LeanVal.Bool(IntValue(a[0]) <= IntValue(a[1]));
    public static LeanVal lean_int_dec_lt(LeanVal[] a) => LeanVal.Bool(IntValue(a[0]) < IntValue(a[1]));
    public static LeanVal lean_int_dec_nonneg(LeanVal[] a) => LeanVal.Bool(IntValue(a[0]).Sign >= 0);
    public static LeanVal lean_int_repr(LeanVal[] a) =>
        String(IntValue(a[0]).ToString(CultureInfo.InvariantCulture));
    public static LeanVal lean_int_pow(LeanVal[] a) => Int(Power(IntValue(a[0]), a[1]));
    // BigInteger operates on the infinite two's complement form, as Int does.
    public static LeanVal lean_int_land(LeanVal[] a) => Int(IntValue(a[0]) & IntValue(a[1]));
    public static LeanVal lean_int_lor(LeanVal[] a) => Int(IntValue(a[0]) | IntValue(a[1]));
    public static LeanVal lean_int_xor(LeanVal[] a) => Int(IntValue(a[0]) ^ IntValue(a[1]));
}
