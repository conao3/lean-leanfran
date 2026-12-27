package io.github.conao3.leanfran.rt;

import java.math.BigInteger;

abstract class RtNumbers extends RtCore {
    public static Object integer(String n) { return integer(new BigInteger(n)); }

    public static Object integer(BigInteger n) {
        return n.bitLength() <= 63 ? box(n.longValue()) : n;
    }

    public static BigInteger asBigInteger(Object n) {
        return n instanceof BigInteger big ? big : BigInteger.valueOf(unbox(n));
    }

    public static Object unsigned(long n) {
        return n >= 0 ? box(n) : BigInteger.valueOf(n & Long.MAX_VALUE).setBit(63);
    }

    static long lowBits(Object n) { return ((Number) n).longValue(); }
    private static boolean zero(Object n) { return ZERO.equals(n); }

    private static int compare(Object a, Object b) {
        if (a instanceof Long x && b instanceof Long y) {
            return Long.compare(x, y);
        }
        return asBigInteger(a).compareTo(asBigInteger(b));
    }

    private static int sign(Object a) {
        return a instanceof Long small ? Long.signum(small) : ((BigInteger) a).signum();
    }

    public static Object lean_cstr_to_nat(String n) {
        Object result = integer(n);
        if (sign(result) < 0) {
            throw new InternalPanic("Negative Nat literal: " + n);
        }
        return result;
    }

    public static Object lean_cstr_to_int(String n) { return integer(n); }

    public static Object lean_nat_add(Object a, Object b) { return lean_int_add(a, b); }
    public static Object lean_nat_sub(Object a, Object b) {
        if (a instanceof Long x && b instanceof Long y) {
            return box(Math.max(0L, x - y));
        }
        return integer(asBigInteger(a).subtract(asBigInteger(b)).max(BigInteger.ZERO));
    }
    public static Object lean_nat_mul(Object a, Object b) { return lean_int_mul(a, b); }
    public static Object lean_nat_div(Object a, Object b) { return lean_int_div(a, b); }
    public static Object lean_nat_div_exact(Object a, Object b) { return lean_nat_div(a, b); }
    public static Object lean_nat_mod(Object a, Object b) { return lean_int_mod(a, b); }
    public static Object lean_nat_succ(Object a) { return lean_int_add(a, ONE); }
    public static Object lean_nat_pred(Object a) { return lean_nat_sub(a, ONE); }
    public static int lean_nat_dec_eq(Object a, Object b) { return lean_int_dec_eq(a, b); }
    public static int lean_nat_dec_le(Object a, Object b) { return lean_int_dec_le(a, b); }
    public static int lean_nat_dec_lt(Object a, Object b) { return lean_int_dec_lt(a, b); }
    public static Object lean_nat_land(Object a, Object b) { return lean_int_land(a, b); }
    public static Object lean_nat_lor(Object a, Object b) { return lean_int_lor(a, b); }
    public static Object lean_nat_lxor(Object a, Object b) { return lean_int_xor(a, b); }
    public static Object lean_nat_log2(Object a) {
        int bits = a instanceof Long n ? Long.SIZE - Long.numberOfLeadingZeros(n) : asBigInteger(a).bitLength();
        return box(Math.max(0, bits - 1));
    }
    public static Object lean_nat_shiftl(Object a, Object b) {
        if (zero(a)) {
            return ZERO;
        }
        int distance = exponent(b);
        if (a instanceof Long n && distance < 63 && n <= (Long.MAX_VALUE >> distance)) {
            return box(n << distance);
        }
        return integer(asBigInteger(a).shiftLeft(distance));
    }
    public static Object lean_nat_shiftr(Object a, Object b) { return lean_int_shift_right(a, b); }

    public static Object lean_int_shift_right(Object a, Object b) {
        if (!(b instanceof Long distance) || distance > Integer.MAX_VALUE) {
            return box(sign(a) < 0 ? -1 : 0);
        }
        if (a instanceof Long n) {
            return box(n >> (int) Math.min(63L, distance));
        }
        return integer(asBigInteger(a).shiftRight(distance.intValue()));
    }

    private static int exponent(Object n) {
        if (n instanceof Long small && small >= 0 && small <= Integer.MAX_VALUE) {
            return small.intValue();
        }
        throw new InternalPanic("Exponent exceeds the supported integer size");
    }

    public static Object lean_nat_pow(Object a, Object b) { return lean_int_pow(a, b); }
    public static Object lean_int_pow(Object a, Object b) {
        if (zero(b)) {
            return ONE;
        }
        if (zero(a) || ONE.equals(a)) {
            return a;
        }
        if (Long.valueOf(-1L).equals(a)) {
            return box((lowBits(b) & 1L) == 0 ? 1 : -1);
        }
        return integer(asBigInteger(a).pow(exponent(b)));
    }
    public static Object lean_nat_powmod(Object a, Object b, Object modulus) {
        return zero(modulus) ? lean_nat_pow(a, b)
                : integer(asBigInteger(a).modPow(asBigInteger(b), asBigInteger(modulus)));
    }
    public static Object lean_nat_gcd(Object a, Object b) {
        return integer(asBigInteger(a).gcd(asBigInteger(b)));
    }
    public static Object lean_nat_extended_gcd(Object a, Object b) {
        BigInteger[] row = {asBigInteger(a), BigInteger.ONE, BigInteger.ZERO};
        BigInteger[] last = {asBigInteger(b), BigInteger.ZERO, BigInteger.ONE};
        while (row[0].signum() != 0) {
            BigInteger q = last[0].divide(row[0]);
            for (int i = 0; i < 3; i++) {
                BigInteger next = last[i].subtract(q.multiply(row[i]));
                last[i] = row[i];
                row[i] = next;
            }
        }
        return construct(0, integer(last[0]), integer(last[1]), integer(last[2]));
    }
    public static Object lean_nat_trailing_zeros(Object a) {
        return zero(a) ? ZERO : box(asBigInteger(a).getLowestSetBit());
    }
    public static Object lean_int_trailing_zeros(Object a) { return lean_nat_trailing_zeros(a); }
    public static Object lean_nat_lcm(Object a, Object b) {
        if (zero(a) || zero(b)) {
            return ZERO;
        }
        BigInteger x = asBigInteger(a);
        BigInteger y = asBigInteger(b);
        return integer(x.divide(x.gcd(y)).multiply(y));
    }
    public static Object lean_nat_to_int(Object a) { return a; }
    public static Object lean_int_to_nat(Object a) { return sign(a) < 0 ? ZERO : a; }
    public static Object lean_int_neg_succ_of_nat(Object a) {
        return a instanceof Long n ? box(~n) : integer(asBigInteger(a).not());
    }
    public static Object lean_nat_abs(Object a) {
        if (a instanceof Long n && n != Long.MIN_VALUE) {
            return box(Math.abs(n));
        }
        return integer(asBigInteger(a).abs());
    }
    public static Object lean_int_neg(Object a) {
        if (a instanceof Long n && n != Long.MIN_VALUE) {
            return box(-n);
        }
        return integer(asBigInteger(a).negate());
    }
    public static Object lean_int_add(Object a, Object b) {
        if (a instanceof Long x && b instanceof Long y) {
            long sum = x + y;
            if (((sum ^ x) & (sum ^ y)) >= 0) {
                return box(sum);
            }
        }
        return integer(asBigInteger(a).add(asBigInteger(b)));
    }
    public static Object lean_int_sub(Object a, Object b) {
        if (a instanceof Long x && b instanceof Long y) {
            long difference = x - y;
            if (((x ^ y) & (x ^ difference)) >= 0) {
                return box(difference);
            }
        }
        return integer(asBigInteger(a).subtract(asBigInteger(b)));
    }
    public static Object lean_int_mul(Object a, Object b) {
        if (a instanceof Long x && b instanceof Long y) {
            long product = x * y;
            if (Math.multiplyHigh(x, y) == (product >> 63)) {
                return box(product);
            }
        }
        return integer(asBigInteger(a).multiply(asBigInteger(b)));
    }
    public static Object lean_int_div(Object a, Object b) {
        if (zero(b)) {
            return ZERO;
        }
        if (a instanceof Long x && b instanceof Long y && !(x == Long.MIN_VALUE && y == -1)) {
            return box(x / y);
        }
        return integer(asBigInteger(a).divide(asBigInteger(b)));
    }
    public static Object lean_int_div_exact(Object a, Object b) { return lean_int_div(a, b); }
    public static Object lean_int_mod(Object a, Object b) {
        if (zero(b)) {
            return a;
        }
        if (a instanceof Long x && b instanceof Long y) {
            return box(x % y);
        }
        return integer(asBigInteger(a).remainder(asBigInteger(b)));
    }
    public static Object lean_int_ediv(Object a, Object b) {
        if (zero(b)) {
            return ZERO;
        }
        if (a instanceof Long x && b instanceof Long y && !(x == Long.MIN_VALUE && y == -1)) {
            long quo = x / y;
            return box(x % y < 0 ? quo - Long.signum(y) : quo);
        }
        BigInteger divisor = asBigInteger(b);
        BigInteger[] qr = asBigInteger(a).divideAndRemainder(divisor);
        return integer(qr[1].signum() < 0 ? qr[0].subtract(BigInteger.valueOf(divisor.signum())) : qr[0]);
    }
    public static Object lean_int_emod(Object a, Object b) {
        if (zero(b)) {
            return a;
        }
        if (a instanceof Long x && b instanceof Long y) {
            long rem = x % y;
            return box(rem < 0 ? y < 0 ? rem - y : rem + y : rem);
        }
        return integer(asBigInteger(a).mod(asBigInteger(b).abs()));
    }
    public static int lean_int_dec_eq(Object a, Object b) { return bool(a.equals(b)); }
    public static int lean_int_dec_lt(Object a, Object b) { return bool(compare(a, b) < 0); }
    public static int lean_int_dec_le(Object a, Object b) { return bool(compare(a, b) <= 0); }
    public static int lean_int_dec_nonneg(Object a) { return bool(sign(a) >= 0); }

    public static Object lean_int_land(Object a, Object b) {
        if (a instanceof Long x && b instanceof Long y) {
            return box(x & y);
        }
        return integer(asBigInteger(a).and(asBigInteger(b)));
    }
    public static Object lean_int_lor(Object a, Object b) {
        if (a instanceof Long x && b instanceof Long y) {
            return box(x | y);
        }
        return integer(asBigInteger(a).or(asBigInteger(b)));
    }
    public static Object lean_int_xor(Object a, Object b) {
        if (a instanceof Long x && b instanceof Long y) {
            return box(x ^ y);
        }
        return integer(asBigInteger(a).xor(asBigInteger(b)));
    }

    public static Object lean_unsigned_to_nat(int n) { return box(Integer.toUnsignedLong(n)); }
    public static Object lean_big_usize_to_nat(long n) { return unsigned(n); }
    public static Object lean_int64_to_int(long n) { return box(n); }
    public static int lean_uint32_mix_hash(int h, int k) {
        k *= 0xcc9e2d51;
        k = (k ^ (k >>> 15)) * 0x1b873593;
        return Integer.rotateLeft(h ^ k, 13) * 5 + 0xe6546b64;
    }
    public static long lean_uint64_mul_mod(long a, long b, long m) {
        if (m == 0) {
            return a * b;
        }
        BigInteger product = asBigInteger(unsigned(a)).multiply(asBigInteger(unsigned(b)));
        return product.mod(asBigInteger(unsigned(m))).longValue();
    }
    public static long lean_uint64_mix_hash(long h, long k) {
        long multiplier = 0xc6a4a7935bd1e995L;
        long mixed = k * multiplier;
        return (h ^ mixed ^ (mixed >>> 47) ^ multiplier) * multiplier;
    }
}
