/// The fixed-width integers.
///
/// A word is an `int`. The narrow types, signed ones too, are zero-extended bit patterns, and the
/// 64-bit types are the 64 bits of the `int`. The operations follow `lean.h`: arithmetic wraps,
/// division by zero gives 0 and leaves the dividend as the remainder, and shifts use the count modulo
/// the width. The shifts of Dart do not reduce the count, so each shift has a mask.
library;

import 'floating.dart';
import 'integer.dart';
import 'text.dart';

const int _min = -0x8000000000000000;

/// Whether [a] is less than [b] as unsigned 64-bit integers.
@pragma('vm:prefer-inline')
bool unsignedLess(int a, int b) => (a ^ _min) < (b ^ _min);

/// The quotient of unsigned 64-bit integers, or 0 for the divisor 0.
int udiv(int a, int b) {
  if (b == 0) return 0;
  if (b < 0) return unsignedLess(a, b) ? 0 : 1;
  if (a >= 0) return a ~/ b;
  // Half of the dividend is a signed number. The quotient of the half is at most one too small.
  final quotient = ((a >>> 1) ~/ b) << 1;
  return unsignedLess(a - quotient * b, b) ? quotient : quotient + 1;
}

/// The remainder of unsigned 64-bit integers, or [a] for the divisor 0.
int umod(int a, int b) => a - udiv(a, b) * b;

/// The number with the unsigned value of the bits of [a].
Object unsignedNumber(int a) => a >= 0 ? a : BigInt.from(a).toUnsigned(64);

/// The low 64 bits of a number.
int lowBits(Object? n) => n is int ? n : big(n).toSigned(64).toInt();

// Dart wraps the quotient of the least int and -1, as lean.h does.
int _div(int a, int b) => b == 0 ? 0 : a ~/ b;
int _mod(int a, int b) => b == 0 ? a : a.remainder(b);
int _log2(int a) => a == 0 ? 0 : (a < 0 ? 63 : a.bitLength - 1);

int lean_uint8_add(int a, int b) => (a + b) & 0xff;
int lean_uint8_sub(int a, int b) => (a - b) & 0xff;
int lean_uint8_mul(int a, int b) => (a * b) & 0xff;
int lean_uint8_div(int a, int b) => _div(a, b);
int lean_uint8_mod(int a, int b) => _mod(a, b);
int lean_uint8_neg(int a) => (-a) & 0xff;
int lean_uint8_complement(int a) => (~a) & 0xff;
int lean_uint8_land(int a, int b) => a & b;
int lean_uint8_lor(int a, int b) => a | b;
int lean_uint8_xor(int a, int b) => a ^ b;
int lean_uint8_shift_left(int a, int b) => (a << (b & 7)) & 0xff;
int lean_uint8_shift_right(int a, int b) => a >>> (b & 7);
int lean_uint8_dec_eq(int a, int b) => a == b ? 1 : 0;
int lean_uint8_dec_le(int a, int b) => a <= b ? 1 : 0;
int lean_uint8_dec_lt(int a, int b) => a < b ? 1 : 0;
double lean_uint8_to_float(int a) => a.toDouble();
double lean_uint8_to_float32(int a) => a.toDouble();
int lean_uint8_of_nat(Object? n) => (lowBits(n)) & 0xff;
int lean_uint8_of_nat_mk(Object? n) => lean_uint8_of_nat(n);
int lean_uint8_log2(int a) => _log2(a);
Object? lean_uint8_to_nat(int a) => a;
int lean_uint8_to_uint16(int a) => a;
int lean_uint8_to_uint32(int a) => a;
int lean_uint8_to_uint64(int a) => a;
int lean_uint8_to_usize(int a) => a;

int lean_uint16_add(int a, int b) => (a + b) & 0xffff;
int lean_uint16_sub(int a, int b) => (a - b) & 0xffff;
int lean_uint16_mul(int a, int b) => (a * b) & 0xffff;
int lean_uint16_div(int a, int b) => _div(a, b);
int lean_uint16_mod(int a, int b) => _mod(a, b);
int lean_uint16_neg(int a) => (-a) & 0xffff;
int lean_uint16_complement(int a) => (~a) & 0xffff;
int lean_uint16_land(int a, int b) => a & b;
int lean_uint16_lor(int a, int b) => a | b;
int lean_uint16_xor(int a, int b) => a ^ b;
int lean_uint16_shift_left(int a, int b) => (a << (b & 15)) & 0xffff;
int lean_uint16_shift_right(int a, int b) => a >>> (b & 15);
int lean_uint16_dec_eq(int a, int b) => a == b ? 1 : 0;
int lean_uint16_dec_le(int a, int b) => a <= b ? 1 : 0;
int lean_uint16_dec_lt(int a, int b) => a < b ? 1 : 0;
double lean_uint16_to_float(int a) => a.toDouble();
double lean_uint16_to_float32(int a) => a.toDouble();
int lean_uint16_of_nat(Object? n) => (lowBits(n)) & 0xffff;
int lean_uint16_of_nat_mk(Object? n) => lean_uint16_of_nat(n);
int lean_uint16_log2(int a) => _log2(a);
Object? lean_uint16_to_nat(int a) => a;
int lean_uint16_to_uint8(int a) => a & 0xff;
int lean_uint16_to_uint32(int a) => a;
int lean_uint16_to_uint64(int a) => a;
int lean_uint16_to_usize(int a) => a;

int lean_uint32_add(int a, int b) => (a + b) & 0xffffffff;
int lean_uint32_sub(int a, int b) => (a - b) & 0xffffffff;
int lean_uint32_mul(int a, int b) => (a * b) & 0xffffffff;
int lean_uint32_div(int a, int b) => _div(a, b);
int lean_uint32_mod(int a, int b) => _mod(a, b);
int lean_uint32_neg(int a) => (-a) & 0xffffffff;
int lean_uint32_complement(int a) => (~a) & 0xffffffff;
int lean_uint32_land(int a, int b) => a & b;
int lean_uint32_lor(int a, int b) => a | b;
int lean_uint32_xor(int a, int b) => a ^ b;
int lean_uint32_shift_left(int a, int b) => (a << (b & 31)) & 0xffffffff;
int lean_uint32_shift_right(int a, int b) => a >>> (b & 31);
int lean_uint32_dec_eq(int a, int b) => a == b ? 1 : 0;
int lean_uint32_dec_le(int a, int b) => a <= b ? 1 : 0;
int lean_uint32_dec_lt(int a, int b) => a < b ? 1 : 0;
double lean_uint32_to_float(int a) => a.toDouble();
double lean_uint32_to_float32(int a) => signedToSingle(a);
int lean_uint32_of_nat(Object? n) => (lowBits(n)) & 0xffffffff;
int lean_uint32_of_nat_mk(Object? n) => lean_uint32_of_nat(n);
int lean_uint32_log2(int a) => _log2(a);
Object? lean_uint32_to_nat(int a) => a;
int lean_uint32_to_uint8(int a) => a & 0xff;
int lean_uint32_to_uint16(int a) => a & 0xffff;
int lean_uint32_to_uint64(int a) => a;
int lean_uint32_to_usize(int a) => a;

int lean_uint64_add(int a, int b) => a + b;
int lean_uint64_sub(int a, int b) => a - b;
int lean_uint64_mul(int a, int b) => a * b;
int lean_uint64_div(int a, int b) => udiv(a, b);
int lean_uint64_mod(int a, int b) => umod(a, b);
int lean_uint64_neg(int a) => -a;
int lean_uint64_complement(int a) => ~a;
int lean_uint64_land(int a, int b) => a & b;
int lean_uint64_lor(int a, int b) => a | b;
int lean_uint64_xor(int a, int b) => a ^ b;
int lean_uint64_shift_left(int a, int b) => a << (b & 63);
int lean_uint64_shift_right(int a, int b) => a >>> (b & 63);
int lean_uint64_dec_eq(int a, int b) => a == b ? 1 : 0;
int lean_uint64_dec_le(int a, int b) => unsignedLess(b, a) ? 0 : 1;
int lean_uint64_dec_lt(int a, int b) => unsignedLess(a, b) ? 1 : 0;
double lean_uint64_to_float(int a) => unsignedToDouble(a);
double lean_uint64_to_float32(int a) => unsignedToSingle(a);
int lean_uint64_of_nat(Object? n) => lowBits(n);
int lean_uint64_of_nat_mk(Object? n) => lean_uint64_of_nat(n);
int lean_uint64_log2(int a) => _log2(a);
Object? lean_uint64_to_nat(int a) => unsignedNumber(a);
int lean_uint64_to_uint8(int a) => a & 0xff;
int lean_uint64_to_uint16(int a) => a & 0xffff;
int lean_uint64_to_uint32(int a) => a & 0xffffffff;
int lean_uint64_to_usize(int a) => a;

int lean_usize_add(int a, int b) => a + b;
int lean_usize_sub(int a, int b) => a - b;
int lean_usize_mul(int a, int b) => a * b;
int lean_usize_div(int a, int b) => udiv(a, b);
int lean_usize_mod(int a, int b) => umod(a, b);
int lean_usize_neg(int a) => -a;
int lean_usize_complement(int a) => ~a;
int lean_usize_land(int a, int b) => a & b;
int lean_usize_lor(int a, int b) => a | b;
int lean_usize_xor(int a, int b) => a ^ b;
int lean_usize_shift_left(int a, int b) => a << (b & 63);
int lean_usize_shift_right(int a, int b) => a >>> (b & 63);
int lean_usize_dec_eq(int a, int b) => a == b ? 1 : 0;
int lean_usize_dec_le(int a, int b) => unsignedLess(b, a) ? 0 : 1;
int lean_usize_dec_lt(int a, int b) => unsignedLess(a, b) ? 1 : 0;
double lean_usize_to_float(int a) => unsignedToDouble(a);
double lean_usize_to_float32(int a) => unsignedToSingle(a);
int lean_usize_of_nat(Object? n) => lowBits(n);
int lean_usize_of_nat_mk(Object? n) => lean_usize_of_nat(n);
int lean_usize_log2(int a) => _log2(a);
Object? lean_usize_to_nat(int a) => unsignedNumber(a);
int lean_usize_to_uint8(int a) => a & 0xff;
int lean_usize_to_uint16(int a) => a & 0xffff;
int lean_usize_to_uint32(int a) => a & 0xffffffff;
int lean_usize_to_uint64(int a) => a;

int lean_int8_add(int a, int b) => (a + b) & 0xff;
int lean_int8_sub(int a, int b) => (a - b) & 0xff;
int lean_int8_mul(int a, int b) => (a * b) & 0xff;
int lean_int8_div(int a, int b) => (_div(a.toSigned(8), b.toSigned(8))) & 0xff;
int lean_int8_mod(int a, int b) => (_mod(a.toSigned(8), b.toSigned(8))) & 0xff;
int lean_int8_neg(int a) => (-a) & 0xff;
int lean_int8_complement(int a) => (~a) & 0xff;
int lean_int8_land(int a, int b) => a & b;
int lean_int8_lor(int a, int b) => a | b;
int lean_int8_xor(int a, int b) => a ^ b;
int lean_int8_shift_left(int a, int b) => (a << (b & 7)) & 0xff;
int lean_int8_shift_right(int a, int b) => (a.toSigned(8) >> (b & 7)) & 0xff;
int lean_int8_dec_eq(int a, int b) => a == b ? 1 : 0;
int lean_int8_dec_le(int a, int b) => a.toSigned(8) <= b.toSigned(8) ? 1 : 0;
int lean_int8_dec_lt(int a, int b) => a.toSigned(8) < b.toSigned(8) ? 1 : 0;
double lean_int8_to_float(int a) => a.toSigned(8).toDouble();
double lean_int8_to_float32(int a) => a.toSigned(8).toDouble();
int lean_int8_of_nat(Object? n) => (lowBits(n)) & 0xff;
int lean_int8_of_int(Object? n) => (lowBits(n)) & 0xff;
int lean_int8_abs(int a) => a.toSigned(8) < 0 ? lean_int8_neg(a) : a;
Object? lean_int8_to_int(int a) => a.toSigned(8);
int lean_int8_to_int16(int a) => a.toSigned(8) & 0xffff;
int lean_int8_to_int32(int a) => a.toSigned(8) & 0xffffffff;
int lean_int8_to_int64(int a) => a.toSigned(8);
int lean_int8_to_isize(int a) => a.toSigned(8);

int lean_int16_add(int a, int b) => (a + b) & 0xffff;
int lean_int16_sub(int a, int b) => (a - b) & 0xffff;
int lean_int16_mul(int a, int b) => (a * b) & 0xffff;
int lean_int16_div(int a, int b) =>
    (_div(a.toSigned(16), b.toSigned(16))) & 0xffff;
int lean_int16_mod(int a, int b) =>
    (_mod(a.toSigned(16), b.toSigned(16))) & 0xffff;
int lean_int16_neg(int a) => (-a) & 0xffff;
int lean_int16_complement(int a) => (~a) & 0xffff;
int lean_int16_land(int a, int b) => a & b;
int lean_int16_lor(int a, int b) => a | b;
int lean_int16_xor(int a, int b) => a ^ b;
int lean_int16_shift_left(int a, int b) => (a << (b & 15)) & 0xffff;
int lean_int16_shift_right(int a, int b) =>
    (a.toSigned(16) >> (b & 15)) & 0xffff;
int lean_int16_dec_eq(int a, int b) => a == b ? 1 : 0;
int lean_int16_dec_le(int a, int b) => a.toSigned(16) <= b.toSigned(16) ? 1 : 0;
int lean_int16_dec_lt(int a, int b) => a.toSigned(16) < b.toSigned(16) ? 1 : 0;
double lean_int16_to_float(int a) => a.toSigned(16).toDouble();
double lean_int16_to_float32(int a) => a.toSigned(16).toDouble();
int lean_int16_of_nat(Object? n) => (lowBits(n)) & 0xffff;
int lean_int16_of_int(Object? n) => (lowBits(n)) & 0xffff;
int lean_int16_abs(int a) => a.toSigned(16) < 0 ? lean_int16_neg(a) : a;
Object? lean_int16_to_int(int a) => a.toSigned(16);
int lean_int16_to_int8(int a) => a & 0xff;
int lean_int16_to_int32(int a) => a.toSigned(16) & 0xffffffff;
int lean_int16_to_int64(int a) => a.toSigned(16);
int lean_int16_to_isize(int a) => a.toSigned(16);

int lean_int32_add(int a, int b) => (a + b) & 0xffffffff;
int lean_int32_sub(int a, int b) => (a - b) & 0xffffffff;
int lean_int32_mul(int a, int b) => (a * b) & 0xffffffff;
int lean_int32_div(int a, int b) =>
    (_div(a.toSigned(32), b.toSigned(32))) & 0xffffffff;
int lean_int32_mod(int a, int b) =>
    (_mod(a.toSigned(32), b.toSigned(32))) & 0xffffffff;
int lean_int32_neg(int a) => (-a) & 0xffffffff;
int lean_int32_complement(int a) => (~a) & 0xffffffff;
int lean_int32_land(int a, int b) => a & b;
int lean_int32_lor(int a, int b) => a | b;
int lean_int32_xor(int a, int b) => a ^ b;
int lean_int32_shift_left(int a, int b) => (a << (b & 31)) & 0xffffffff;
int lean_int32_shift_right(int a, int b) =>
    (a.toSigned(32) >> (b & 31)) & 0xffffffff;
int lean_int32_dec_eq(int a, int b) => a == b ? 1 : 0;
int lean_int32_dec_le(int a, int b) => a.toSigned(32) <= b.toSigned(32) ? 1 : 0;
int lean_int32_dec_lt(int a, int b) => a.toSigned(32) < b.toSigned(32) ? 1 : 0;
double lean_int32_to_float(int a) => a.toSigned(32).toDouble();
double lean_int32_to_float32(int a) => signedToSingle(a.toSigned(32));
int lean_int32_of_nat(Object? n) => (lowBits(n)) & 0xffffffff;
int lean_int32_of_int(Object? n) => (lowBits(n)) & 0xffffffff;
int lean_int32_abs(int a) => a.toSigned(32) < 0 ? lean_int32_neg(a) : a;
Object? lean_int32_to_int(int a) => a.toSigned(32);
int lean_int32_to_int8(int a) => a & 0xff;
int lean_int32_to_int16(int a) => a & 0xffff;
int lean_int32_to_int64(int a) => a.toSigned(32);
int lean_int32_to_isize(int a) => a.toSigned(32);

int lean_int64_add(int a, int b) => a + b;
int lean_int64_sub(int a, int b) => a - b;
int lean_int64_mul(int a, int b) => a * b;
int lean_int64_div(int a, int b) => _div(a, b);
int lean_int64_mod(int a, int b) => _mod(a, b);
int lean_int64_neg(int a) => -a;
int lean_int64_complement(int a) => ~a;
int lean_int64_land(int a, int b) => a & b;
int lean_int64_lor(int a, int b) => a | b;
int lean_int64_xor(int a, int b) => a ^ b;
int lean_int64_shift_left(int a, int b) => a << (b & 63);
int lean_int64_shift_right(int a, int b) => a >> (b & 63);
int lean_int64_dec_eq(int a, int b) => a == b ? 1 : 0;
int lean_int64_dec_le(int a, int b) => a <= b ? 1 : 0;
int lean_int64_dec_lt(int a, int b) => a < b ? 1 : 0;
double lean_int64_to_float(int a) => a.toDouble();
double lean_int64_to_float32(int a) => signedToSingle(a);
int lean_int64_of_nat(Object? n) => lowBits(n);
int lean_int64_of_int(Object? n) => lowBits(n);
int lean_int64_abs(int a) => a < 0 ? lean_int64_neg(a) : a;
Object? lean_int64_to_int_sint(int a) => a;
int lean_int64_to_int8(int a) => a & 0xff;
int lean_int64_to_int16(int a) => a & 0xffff;
int lean_int64_to_int32(int a) => a & 0xffffffff;
int lean_int64_to_isize(int a) => a;

int lean_isize_add(int a, int b) => a + b;
int lean_isize_sub(int a, int b) => a - b;
int lean_isize_mul(int a, int b) => a * b;
int lean_isize_div(int a, int b) => _div(a, b);
int lean_isize_mod(int a, int b) => _mod(a, b);
int lean_isize_neg(int a) => -a;
int lean_isize_complement(int a) => ~a;
int lean_isize_land(int a, int b) => a & b;
int lean_isize_lor(int a, int b) => a | b;
int lean_isize_xor(int a, int b) => a ^ b;
int lean_isize_shift_left(int a, int b) => a << (b & 63);
int lean_isize_shift_right(int a, int b) => a >> (b & 63);
int lean_isize_dec_eq(int a, int b) => a == b ? 1 : 0;
int lean_isize_dec_le(int a, int b) => a <= b ? 1 : 0;
int lean_isize_dec_lt(int a, int b) => a < b ? 1 : 0;
double lean_isize_to_float(int a) => a.toDouble();
double lean_isize_to_float32(int a) => signedToSingle(a);
int lean_isize_of_nat(Object? n) => lowBits(n);
int lean_isize_of_int(Object? n) => lowBits(n);
int lean_isize_abs(int a) => a < 0 ? lean_isize_neg(a) : a;
Object? lean_isize_to_int(int a) => a;
int lean_isize_to_int8(int a) => a & 0xff;
int lean_isize_to_int16(int a) => a & 0xffff;
int lean_isize_to_int32(int a) => a & 0xffffffff;
int lean_isize_to_int64(int a) => a;

int lean_bool_to_uint8(int a) => a;
int lean_bool_to_uint16(int a) => a;
int lean_bool_to_uint32(int a) => a;
int lean_bool_to_uint64(int a) => a;
int lean_bool_to_usize(int a) => a;
int lean_bool_to_int8(int a) => a;
int lean_bool_to_int16(int a) => a;
int lean_bool_to_int32(int a) => a;
int lean_bool_to_int64(int a) => a;
int lean_bool_to_isize(int a) => a;

int lean_uint32_mix_hash(int h, int k) {
  k = (k * 0xcc9e2d51) & 0xffffffff;
  h ^= ((k ^ (k >> 15)) * 0x1b873593) & 0xffffffff;
  h = ((h << 13) & 0xffffffff) | (h >> 19);
  return (h * 5 + 0xe6546b64) & 0xffffffff;
}

int lean_uint64_mul_mod(int a, int b, int m) {
  if (m == 0) return a * b;
  final product = big(lean_uint64_to_nat(a)) * big(lean_uint64_to_nat(b));
  return lean_uint64_of_nat(integer(product % big(lean_uint64_to_nat(m))));
}

int lean_uint64_mix_hash(int h, int k) {
  // The product of 64-bit integers keeps the low bits, as in C.
  const m = 0xc6a4a7935bd1e995;
  final mixed = k * m;
  return (h ^ mixed ^ (mixed >>> 47) ^ m) * m;
}

Object? lean_string_of_usize(int n) => leanString(unsignedNumber(n).toString());
