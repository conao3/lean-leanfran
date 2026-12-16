package io.github.conao3.leanfran;

import java.math.BigInteger;

/** Value checks shared by generated Lean APIs. */
public final class Lean {
    private Lean() {}

    public static <T> T require(T value, String path) {
        if (value == null) {
            throw new ValidationException(path, "must not be null");
        }
        return value;
    }

    public static BigInteger integer(BigInteger value, String path) {
        require(value, path);
        return value.getClass() == BigInteger.class ? value : new BigInteger(value.toByteArray());
    }

    public static @Nat BigInteger nat(BigInteger value, String path) {
        value = integer(value, path);
        if (value.signum() < 0) {
            throw new ValidationException(path, "must be nonnegative");
        }
        return value;
    }

    public static long unsigned(long value, long maximum, String path) {
        if (value < 0 || value > maximum) {
            throw new ValidationException(path, "must be between 0 and " + maximum);
        }
        return value;
    }

    public static BigInteger unsigned(BigInteger value, int bits, String path) {
        value = integer(value, path);
        if (value.signum() < 0 || value.bitLength() > bits) {
            throw new ValidationException(path, "must be between 0 and "
                    + BigInteger.ONE.shiftLeft(bits).subtract(BigInteger.ONE));
        }
        return value;
    }

    public static long finite(long value, BigInteger bound, String path) {
        if (value < 0 || BigInteger.valueOf(value).compareTo(bound) >= 0) {
            throw new ValidationException(path, "must be nonnegative and less than " + bound);
        }
        return value;
    }

    public static BigInteger finite(BigInteger value, BigInteger bound, String path) {
        value = integer(value, path);
        if (value.signum() < 0 || value.compareTo(bound) >= 0) {
            throw new ValidationException(path, "must be nonnegative and less than " + bound);
        }
        return value;
    }

    public static @LeanChar int scalar(int value, String path) {
        if (!Character.isValidCodePoint(value) || value >= 0xD800 && value <= 0xDFFF) {
            throw new ValidationException(path, "must be a Unicode scalar value");
        }
        return value;
    }

    public static String string(String value, String path) {
        require(value, path);
        for (int i = 0; i < value.length(); i++) {
            char c = value.charAt(i);
            if (Character.isHighSurrogate(c)) {
                if (++i == value.length() || !Character.isLowSurrogate(value.charAt(i))) {
                    throw new ValidationException(path, "contains an unpaired UTF-16 surrogate");
                }
            } else if (Character.isLowSurrogate(c)) {
                throw new ValidationException(path, "contains an unpaired UTF-16 surrogate");
            }
        }
        return value;
    }
}
