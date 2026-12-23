package io.github.conao3.leanfran.rt;

/** Fixed-width operations use the unsigned JVM bit pattern for each Lean IR type. */
abstract class RtFixed extends RtNumbers {
    public static int lean_uint8_add(int a, int b) { return (a + b) & 0xff; }
    public static int lean_uint8_sub(int a, int b) { return (a - b) & 0xff; }
    public static int lean_uint8_mul(int a, int b) { return (a * b) & 0xff; }
    public static int lean_uint8_land(int a, int b) { return (a & b) & 0xff; }
    public static int lean_uint8_lor(int a, int b) { return (a | b) & 0xff; }
    public static int lean_uint8_xor(int a, int b) { return (a ^ b) & 0xff; }
    public static int lean_uint8_neg(int a) { return (-a) & 0xff; }
    public static int lean_uint8_complement(int a) { return (~a) & 0xff; }
    public static int lean_uint8_shift_left(int a, int b) { return (a << (b & 7)) & 0xff; }
    public static int lean_uint8_shift_right(int a, int b) { return (a >>> (b & 7)) & 0xff; }
    public static int lean_uint8_div(int a, int b) { return b == 0 ? 0 : (a / b) & 0xff; }
    public static int lean_uint8_mod(int a, int b) { return b == 0 ? a : (a % b) & 0xff; }
    public static int lean_uint8_dec_eq(int a, int b) { return bool(a == b); }
    public static int lean_uint8_dec_le(int a, int b) { return bool(a <= b); }
    public static int lean_uint8_dec_lt(int a, int b) { return bool(a < b); }
    public static int lean_uint8_of_nat(Object a) { return (int) lowBits(a) & 0xff; }
    public static int lean_uint8_of_nat_mk(Object a) { return lean_uint8_of_nat(a); }
    public static int lean_uint8_log2(int a) { return Math.max(0, 31 - Integer.numberOfLeadingZeros(a)); }
    public static Object lean_uint8_to_nat(int a) { return box(a); }
    public static int lean_uint8_to_uint16(int a) { return a; }
    public static int lean_uint8_to_uint32(int a) { return a; }
    public static long lean_uint8_to_uint64(int a) { return a; }
    public static long lean_uint8_to_usize(int a) { return a; }
    public static double lean_uint8_to_float(int a) { return a; }
    public static float lean_uint8_to_float32(int a) { return a; }

    public static int lean_uint16_add(int a, int b) { return (a + b) & 0xffff; }
    public static int lean_uint16_sub(int a, int b) { return (a - b) & 0xffff; }
    public static int lean_uint16_mul(int a, int b) { return (a * b) & 0xffff; }
    public static int lean_uint16_land(int a, int b) { return (a & b) & 0xffff; }
    public static int lean_uint16_lor(int a, int b) { return (a | b) & 0xffff; }
    public static int lean_uint16_xor(int a, int b) { return (a ^ b) & 0xffff; }
    public static int lean_uint16_neg(int a) { return (-a) & 0xffff; }
    public static int lean_uint16_complement(int a) { return (~a) & 0xffff; }
    public static int lean_uint16_shift_left(int a, int b) { return (a << (b & 15)) & 0xffff; }
    public static int lean_uint16_shift_right(int a, int b) { return (a >>> (b & 15)) & 0xffff; }
    public static int lean_uint16_div(int a, int b) { return b == 0 ? 0 : (a / b) & 0xffff; }
    public static int lean_uint16_mod(int a, int b) { return b == 0 ? a : (a % b) & 0xffff; }
    public static int lean_uint16_dec_eq(int a, int b) { return bool(a == b); }
    public static int lean_uint16_dec_le(int a, int b) { return bool(a <= b); }
    public static int lean_uint16_dec_lt(int a, int b) { return bool(a < b); }
    public static int lean_uint16_of_nat(Object a) { return (int) lowBits(a) & 0xffff; }
    public static int lean_uint16_of_nat_mk(Object a) { return lean_uint16_of_nat(a); }
    public static int lean_uint16_log2(int a) { return Math.max(0, 31 - Integer.numberOfLeadingZeros(a)); }
    public static Object lean_uint16_to_nat(int a) { return box(a); }
    public static int lean_uint16_to_uint8(int a) { return (a) & 0xff; }
    public static int lean_uint16_to_uint32(int a) { return a; }
    public static long lean_uint16_to_uint64(int a) { return a; }
    public static long lean_uint16_to_usize(int a) { return a; }
    public static double lean_uint16_to_float(int a) { return a; }
    public static float lean_uint16_to_float32(int a) { return a; }

    public static int lean_uint32_add(int a, int b) { return a + b; }
    public static int lean_uint32_sub(int a, int b) { return a - b; }
    public static int lean_uint32_mul(int a, int b) { return a * b; }
    public static int lean_uint32_land(int a, int b) { return a & b; }
    public static int lean_uint32_lor(int a, int b) { return a | b; }
    public static int lean_uint32_xor(int a, int b) { return a ^ b; }
    public static int lean_uint32_neg(int a) { return -a; }
    public static int lean_uint32_complement(int a) { return ~a; }
    public static int lean_uint32_shift_left(int a, int b) { return a << b; }
    public static int lean_uint32_shift_right(int a, int b) { return a >>> b; }
    public static int lean_uint32_div(int a, int b) { return b == 0 ? 0 : Integer.divideUnsigned(a, b); }
    public static int lean_uint32_mod(int a, int b) { return b == 0 ? a : Integer.remainderUnsigned(a, b); }
    public static int lean_uint32_dec_eq(int a, int b) { return bool(a == b); }
    public static int lean_uint32_dec_le(int a, int b) { return bool(Integer.compareUnsigned(a, b) <= 0); }
    public static int lean_uint32_dec_lt(int a, int b) { return bool(Integer.compareUnsigned(a, b) < 0); }
    public static int lean_uint32_of_nat(Object a) { return (int) (lowBits(a)); }
    public static int lean_uint32_of_nat_mk(Object a) { return lean_uint32_of_nat(a); }
    public static int lean_uint32_log2(int a) { return Math.max(0, 31 - Integer.numberOfLeadingZeros(a)); }
    public static Object lean_uint32_to_nat(int a) { return box(Integer.toUnsignedLong(a)); }
    public static int lean_uint32_to_uint8(int a) { return (a) & 0xff; }
    public static int lean_uint32_to_uint16(int a) { return (a) & 0xffff; }
    public static long lean_uint32_to_uint64(int a) { return Integer.toUnsignedLong(a); }
    public static long lean_uint32_to_usize(int a) { return Integer.toUnsignedLong(a); }
    public static double lean_uint32_to_float(int a) { return Integer.toUnsignedLong(a); }
    public static float lean_uint32_to_float32(int a) { return Integer.toUnsignedLong(a); }

    public static long lean_uint64_add(long a, long b) { return a + b; }
    public static long lean_uint64_sub(long a, long b) { return a - b; }
    public static long lean_uint64_mul(long a, long b) { return a * b; }
    public static long lean_uint64_land(long a, long b) { return a & b; }
    public static long lean_uint64_lor(long a, long b) { return a | b; }
    public static long lean_uint64_xor(long a, long b) { return a ^ b; }
    public static long lean_uint64_neg(long a) { return -a; }
    public static long lean_uint64_complement(long a) { return ~a; }
    public static long lean_uint64_shift_left(long a, long b) { return a << b; }
    public static long lean_uint64_shift_right(long a, long b) { return a >>> b; }
    public static long lean_uint64_div(long a, long b) { return b == 0 ? 0 : Long.divideUnsigned(a, b); }
    public static long lean_uint64_mod(long a, long b) { return b == 0 ? a : Long.remainderUnsigned(a, b); }
    public static int lean_uint64_dec_eq(long a, long b) { return bool(a == b); }
    public static int lean_uint64_dec_le(long a, long b) { return bool(Long.compareUnsigned(a, b) <= 0); }
    public static int lean_uint64_dec_lt(long a, long b) { return bool(Long.compareUnsigned(a, b) < 0); }
    public static long lean_uint64_of_nat(Object a) { return lowBits(a); }
    public static long lean_uint64_of_nat_mk(Object a) { return lean_uint64_of_nat(a); }
    public static long lean_uint64_log2(long a) { return Math.max(0, 63 - Long.numberOfLeadingZeros(a)); }
    public static Object lean_uint64_to_nat(long a) { return unsigned(a); }
    public static int lean_uint64_to_uint8(long a) { return (int) a & 0xff; }
    public static int lean_uint64_to_uint16(long a) { return (int) a & 0xffff; }
    public static int lean_uint64_to_uint32(long a) { return (int) (a); }
    public static long lean_uint64_to_usize(long a) { return a; }
    public static double lean_uint64_to_float(long a) { return asBigInteger(unsigned(a)).doubleValue(); }
    public static float lean_uint64_to_float32(long a) { return asBigInteger(unsigned(a)).floatValue(); }

    public static long lean_usize_add(long a, long b) { return a + b; }
    public static long lean_usize_sub(long a, long b) { return a - b; }
    public static long lean_usize_mul(long a, long b) { return a * b; }
    public static long lean_usize_land(long a, long b) { return a & b; }
    public static long lean_usize_lor(long a, long b) { return a | b; }
    public static long lean_usize_xor(long a, long b) { return a ^ b; }
    public static long lean_usize_neg(long a) { return -a; }
    public static long lean_usize_complement(long a) { return ~a; }
    public static long lean_usize_shift_left(long a, long b) { return a << b; }
    public static long lean_usize_shift_right(long a, long b) { return a >>> b; }
    public static long lean_usize_div(long a, long b) { return b == 0 ? 0 : Long.divideUnsigned(a, b); }
    public static long lean_usize_mod(long a, long b) { return b == 0 ? a : Long.remainderUnsigned(a, b); }
    public static int lean_usize_dec_eq(long a, long b) { return bool(a == b); }
    public static int lean_usize_dec_le(long a, long b) { return bool(Long.compareUnsigned(a, b) <= 0); }
    public static int lean_usize_dec_lt(long a, long b) { return bool(Long.compareUnsigned(a, b) < 0); }
    public static long lean_usize_of_nat(Object a) { return lowBits(a); }
    public static long lean_usize_of_nat_mk(Object a) { return lean_usize_of_nat(a); }
    public static long lean_usize_log2(long a) { return Math.max(0, 63 - Long.numberOfLeadingZeros(a)); }
    public static Object lean_usize_to_nat(long a) { return unsigned(a); }
    public static int lean_usize_to_uint8(long a) { return (int) a & 0xff; }
    public static int lean_usize_to_uint16(long a) { return (int) a & 0xffff; }
    public static int lean_usize_to_uint32(long a) { return (int) (a); }
    public static long lean_usize_to_uint64(long a) { return a; }
    public static double lean_usize_to_float(long a) { return asBigInteger(unsigned(a)).doubleValue(); }
    public static float lean_usize_to_float32(long a) { return asBigInteger(unsigned(a)).floatValue(); }

    public static int lean_int8_add(int a, int b) { return (a + b) & 0xff; }
    public static int lean_int8_sub(int a, int b) { return (a - b) & 0xff; }
    public static int lean_int8_mul(int a, int b) { return (a * b) & 0xff; }
    public static int lean_int8_land(int a, int b) { return (a & b) & 0xff; }
    public static int lean_int8_lor(int a, int b) { return (a | b) & 0xff; }
    public static int lean_int8_xor(int a, int b) { return (a ^ b) & 0xff; }
    public static int lean_int8_neg(int a) { return (-a) & 0xff; }
    public static int lean_int8_complement(int a) { return (~a) & 0xff; }
    public static int lean_int8_shift_left(int a, int b) { return (a << (b & 7)) & 0xff; }
    public static int lean_int8_shift_right(int a, int b) { return ((byte) a >> (b & 7)) & 0xff; }
    public static int lean_int8_div(int a, int b) { return b == 0 ? 0 : ((byte) a / (byte) b) & 0xff; }
    public static int lean_int8_mod(int a, int b) { return b == 0 ? a : ((byte) a % (byte) b) & 0xff; }
    public static int lean_int8_dec_eq(int a, int b) { return bool(a == b); }
    public static int lean_int8_dec_le(int a, int b) { return bool((byte) a <= (byte) b); }
    public static int lean_int8_dec_lt(int a, int b) { return bool((byte) a < (byte) b); }
    public static int lean_int8_of_nat(Object a) { return (int) lowBits(a) & 0xff; }
    public static int lean_int8_of_int(Object a) { return lean_int8_of_nat(a); }
    public static int lean_int8_abs(int a) { return (Math.abs((byte) a)) & 0xff; }
    public static Object lean_int8_to_int(int a) { return box((byte) a); }
    public static int lean_int8_to_uint8(int a) { return a; }
    public static int lean_int8_to_uint16(int a) { return (byte) a & 0xffff; }
    public static int lean_int8_to_uint32(int a) { return (byte) a; }
    public static long lean_int8_to_uint64(int a) { return (byte) a; }
    public static long lean_int8_to_usize(int a) { return (byte) a; }
    public static int lean_int8_to_int16(int a) { return (byte) a & 0xffff; }
    public static int lean_int8_to_int32(int a) { return (byte) a; }
    public static long lean_int8_to_int64(int a) { return (byte) a; }
    public static long lean_int8_to_isize(int a) { return (byte) a; }
    public static double lean_int8_to_float(int a) { return (byte) a; }
    public static float lean_int8_to_float32(int a) { return (byte) a; }

    public static int lean_int16_add(int a, int b) { return (a + b) & 0xffff; }
    public static int lean_int16_sub(int a, int b) { return (a - b) & 0xffff; }
    public static int lean_int16_mul(int a, int b) { return (a * b) & 0xffff; }
    public static int lean_int16_land(int a, int b) { return (a & b) & 0xffff; }
    public static int lean_int16_lor(int a, int b) { return (a | b) & 0xffff; }
    public static int lean_int16_xor(int a, int b) { return (a ^ b) & 0xffff; }
    public static int lean_int16_neg(int a) { return (-a) & 0xffff; }
    public static int lean_int16_complement(int a) { return (~a) & 0xffff; }
    public static int lean_int16_shift_left(int a, int b) { return (a << (b & 15)) & 0xffff; }
    public static int lean_int16_shift_right(int a, int b) { return ((short) a >> (b & 15)) & 0xffff; }
    public static int lean_int16_div(int a, int b) { return b == 0 ? 0 : ((short) a / (short) b) & 0xffff; }
    public static int lean_int16_mod(int a, int b) { return b == 0 ? a : ((short) a % (short) b) & 0xffff; }
    public static int lean_int16_dec_eq(int a, int b) { return bool(a == b); }
    public static int lean_int16_dec_le(int a, int b) { return bool((short) a <= (short) b); }
    public static int lean_int16_dec_lt(int a, int b) { return bool((short) a < (short) b); }
    public static int lean_int16_of_nat(Object a) { return (int) lowBits(a) & 0xffff; }
    public static int lean_int16_of_int(Object a) { return lean_int16_of_nat(a); }
    public static int lean_int16_abs(int a) { return (Math.abs((short) a)) & 0xffff; }
    public static Object lean_int16_to_int(int a) { return box((short) a); }
    public static int lean_int16_to_uint8(int a) { return (a) & 0xff; }
    public static int lean_int16_to_uint16(int a) { return a; }
    public static int lean_int16_to_uint32(int a) { return (short) a; }
    public static long lean_int16_to_uint64(int a) { return (short) a; }
    public static long lean_int16_to_usize(int a) { return (short) a; }
    public static int lean_int16_to_int8(int a) { return (a) & 0xff; }
    public static int lean_int16_to_int32(int a) { return (short) a; }
    public static long lean_int16_to_int64(int a) { return (short) a; }
    public static long lean_int16_to_isize(int a) { return (short) a; }
    public static double lean_int16_to_float(int a) { return (short) a; }
    public static float lean_int16_to_float32(int a) { return (short) a; }

    public static int lean_int32_add(int a, int b) { return a + b; }
    public static int lean_int32_sub(int a, int b) { return a - b; }
    public static int lean_int32_mul(int a, int b) { return a * b; }
    public static int lean_int32_land(int a, int b) { return a & b; }
    public static int lean_int32_lor(int a, int b) { return a | b; }
    public static int lean_int32_xor(int a, int b) { return a ^ b; }
    public static int lean_int32_neg(int a) { return -a; }
    public static int lean_int32_complement(int a) { return ~a; }
    public static int lean_int32_shift_left(int a, int b) { return a << b; }
    public static int lean_int32_shift_right(int a, int b) { return a >> b; }
    public static int lean_int32_div(int a, int b) { return b == 0 ? 0 : a / b; }
    public static int lean_int32_mod(int a, int b) { return b == 0 ? a : a % b; }
    public static int lean_int32_dec_eq(int a, int b) { return bool(a == b); }
    public static int lean_int32_dec_le(int a, int b) { return bool(a <= b); }
    public static int lean_int32_dec_lt(int a, int b) { return bool(a < b); }
    public static int lean_int32_of_nat(Object a) { return (int) (lowBits(a)); }
    public static int lean_int32_of_int(Object a) { return lean_int32_of_nat(a); }
    public static int lean_int32_abs(int a) { return Math.abs(a); }
    public static Object lean_int32_to_int(int a) { return box(a); }
    public static int lean_int32_to_uint8(int a) { return (a) & 0xff; }
    public static int lean_int32_to_uint16(int a) { return (a) & 0xffff; }
    public static int lean_int32_to_uint32(int a) { return a; }
    public static long lean_int32_to_uint64(int a) { return a; }
    public static long lean_int32_to_usize(int a) { return a; }
    public static int lean_int32_to_int8(int a) { return (a) & 0xff; }
    public static int lean_int32_to_int16(int a) { return (a) & 0xffff; }
    public static long lean_int32_to_int64(int a) { return a; }
    public static long lean_int32_to_isize(int a) { return a; }
    public static double lean_int32_to_float(int a) { return a; }
    public static float lean_int32_to_float32(int a) { return a; }

    public static long lean_int64_add(long a, long b) { return a + b; }
    public static long lean_int64_sub(long a, long b) { return a - b; }
    public static long lean_int64_mul(long a, long b) { return a * b; }
    public static long lean_int64_land(long a, long b) { return a & b; }
    public static long lean_int64_lor(long a, long b) { return a | b; }
    public static long lean_int64_xor(long a, long b) { return a ^ b; }
    public static long lean_int64_neg(long a) { return -a; }
    public static long lean_int64_complement(long a) { return ~a; }
    public static long lean_int64_shift_left(long a, long b) { return a << b; }
    public static long lean_int64_shift_right(long a, long b) { return a >> b; }
    public static long lean_int64_div(long a, long b) { return b == 0 ? 0 : a / b; }
    public static long lean_int64_mod(long a, long b) { return b == 0 ? a : a % b; }
    public static int lean_int64_dec_eq(long a, long b) { return bool(a == b); }
    public static int lean_int64_dec_le(long a, long b) { return bool(a <= b); }
    public static int lean_int64_dec_lt(long a, long b) { return bool(a < b); }
    public static long lean_int64_of_nat(Object a) { return lowBits(a); }
    public static long lean_int64_of_int(Object a) { return lean_int64_of_nat(a); }
    public static long lean_int64_abs(long a) { return Math.abs(a); }
    public static Object lean_int64_to_int_sint(long a) { return box(a); }
    public static int lean_int64_to_uint8(long a) { return (int) a & 0xff; }
    public static int lean_int64_to_uint16(long a) { return (int) a & 0xffff; }
    public static int lean_int64_to_uint32(long a) { return (int) (a); }
    public static long lean_int64_to_uint64(long a) { return a; }
    public static long lean_int64_to_usize(long a) { return a; }
    public static int lean_int64_to_int8(long a) { return (int) a & 0xff; }
    public static int lean_int64_to_int16(long a) { return (int) a & 0xffff; }
    public static int lean_int64_to_int32(long a) { return (int) (a); }
    public static long lean_int64_to_isize(long a) { return a; }
    public static double lean_int64_to_float(long a) { return a; }
    public static float lean_int64_to_float32(long a) { return a; }

    public static long lean_isize_add(long a, long b) { return a + b; }
    public static long lean_isize_sub(long a, long b) { return a - b; }
    public static long lean_isize_mul(long a, long b) { return a * b; }
    public static long lean_isize_land(long a, long b) { return a & b; }
    public static long lean_isize_lor(long a, long b) { return a | b; }
    public static long lean_isize_xor(long a, long b) { return a ^ b; }
    public static long lean_isize_neg(long a) { return -a; }
    public static long lean_isize_complement(long a) { return ~a; }
    public static long lean_isize_shift_left(long a, long b) { return a << b; }
    public static long lean_isize_shift_right(long a, long b) { return a >> b; }
    public static long lean_isize_div(long a, long b) { return b == 0 ? 0 : a / b; }
    public static long lean_isize_mod(long a, long b) { return b == 0 ? a : a % b; }
    public static int lean_isize_dec_eq(long a, long b) { return bool(a == b); }
    public static int lean_isize_dec_le(long a, long b) { return bool(a <= b); }
    public static int lean_isize_dec_lt(long a, long b) { return bool(a < b); }
    public static long lean_isize_of_nat(Object a) { return lowBits(a); }
    public static long lean_isize_of_int(Object a) { return lean_isize_of_nat(a); }
    public static long lean_isize_abs(long a) { return Math.abs(a); }
    public static Object lean_isize_to_int(long a) { return box(a); }
    public static int lean_isize_to_uint8(long a) { return (int) a & 0xff; }
    public static int lean_isize_to_uint16(long a) { return (int) a & 0xffff; }
    public static int lean_isize_to_uint32(long a) { return (int) (a); }
    public static long lean_isize_to_uint64(long a) { return a; }
    public static long lean_isize_to_usize(long a) { return a; }
    public static int lean_isize_to_int8(long a) { return (int) a & 0xff; }
    public static int lean_isize_to_int16(long a) { return (int) a & 0xffff; }
    public static int lean_isize_to_int32(long a) { return (int) (a); }
    public static long lean_isize_to_int64(long a) { return a; }
    public static double lean_isize_to_float(long a) { return a; }
    public static float lean_isize_to_float32(long a) { return a; }

    public static int lean_bool_to_uint8(int a) { return a; }
    public static int lean_bool_to_uint16(int a) { return a; }
    public static int lean_bool_to_uint32(int a) { return a; }
    public static long lean_bool_to_uint64(int a) { return a; }
    public static long lean_bool_to_usize(int a) { return a; }
    public static int lean_bool_to_int8(int a) { return a; }
    public static int lean_bool_to_int16(int a) { return a; }
    public static int lean_bool_to_int32(int a) { return a; }
    public static long lean_bool_to_int64(int a) { return a; }
    public static long lean_bool_to_isize(int a) { return a; }
}
