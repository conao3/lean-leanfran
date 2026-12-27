/// `Float` and `Float32`. Both are a `double`, and a `Float32` has a value of single precision.
library;

import 'dart:math' as math;
import 'dart:typed_data';

import 'integer.dart';
import 'object.dart';
import 'text.dart';

final ByteData _bits = ByteData(8);
final Float32List _single = Float32List(1);

/// Rounds [x] to single precision, with ties to even.
@pragma('vm:prefer-inline')
double single(double x) {
  _single[0] = x;
  return _single[0];
}

double _fromBits(int bits) {
  _bits.setInt64(0, bits);
  return _bits.getFloat64(0);
}

int _toBits(double x) {
  _bits.setFloat64(0, x);
  return _bits.getInt64(0);
}

/// The nearest `double` of an unsigned 64-bit integer.
double unsignedToDouble(int a) => a >= 0
    ? a.toDouble()
    // Half of the number is signed. Its last bit also stands for the lost one, so only the
    // conversion rounds.
    : ((a >>> 1) | (a & 1)).toDouble() * 2.0;

/// The nearest `Float32` of a signed 64-bit integer.
double signedToSingle(int a) => a.bitLength <= 53
    // The conversion to double is exact, so only one step rounds.
    ? single(a.toDouble())
    : integerToSingle(BigInt.from(a));

/// The nearest `Float32` of an unsigned 64-bit integer.
double unsignedToSingle(int a) =>
    a >= 0 ? signedToSingle(a) : integerToSingle(BigInt.from(a).toUnsigned(64));

/// The nearest `Float32` of [n], with ties to even. Rounding through `double` would round twice.
double integerToSingle(BigInt n) {
  final magnitude = n.abs();
  final shift = magnitude.bitLength - 24;
  double result;
  if (shift <= 0) {
    result = magnitude.toInt().toDouble();
  } else if (shift > 104) {
    result = double.infinity;
  } else {
    // 24 bits, then the guard bit. The sticky bit tells whether a later bit is set.
    final kept = (magnitude >> (shift - 1)).toInt();
    final sticky = magnitude & ((BigInt.one << (shift - 1)) - BigInt.one);
    final guard = kept & 1 != 0;
    var significand = kept >> 1;
    if (guard && (sticky != BigInt.zero || significand.isOdd)) significand++;
    result = single(significand * _powerOfTwo(shift));
  }
  return n.isNegative ? -result : result;
}

/// 2^[e] for the exponent of a normal number.
double _powerOfTwo(int e) => _fromBits((e + 1023) << 52);

/// The pair of the significand in `[1/2, 1)` and the exponent. Zero, infinities and NaN have the
/// exponent 0.
(double, int) splitFloat(double x) {
  if (x == 0 || !x.isFinite) return (x, 0);
  var bits = _toBits(x);
  var adjust = 1022;
  if ((bits >>> 52) & 0x7ff == 0) {
    // A subnormal number becomes normal without a loss.
    bits = _toBits(x * _powerOfTwo(54));
    adjust += 54;
  }
  final exponent = ((bits >>> 52) & 0x7ff) - adjust;
  return (_fromBits((bits & 0x800fffffffffffff) | (1022 << 52)), exponent);
}

/// [x] * 2^[e], rounded once.
double scaleFloat(double x, int e) {
  if (x == 0 || !x.isFinite) return x;
  final (significand, exponent) = splitFloat(x);
  final target = exponent + e;
  if (target > 1024) return significand * double.infinity;
  if (target < -1080) return significand * 0.0;
  if (target > -1022) return significand * 2.0 * _powerOfTwo(target - 1);
  // The first product is exact, so only the step to a subnormal number rounds.
  return significand * _powerOfTwo(-1021) * _powerOfTwo(target + 1021);
}

/// The result of `scaleB` for an exponent outside the range of a C `int`, or null. Every number,
/// infinity and NaN becomes +0 below the range, and each zero becomes +0 above it.
double? _outside(double x, Object? e) {
  if (lean_int_dec_lt(e, -0x80000000) == 1) return 0;
  return x == 0 && lean_int_dec_lt(0x7fffffff, e) == 1 ? 0 : null;
}

// Every larger exponent has the same result as this limit.
int _scale(Object? e) => e is int ? e.clamp(-100000, 100000) : 100000;

double lean_float_scaleb(double x, Object? e) =>
    _outside(x, e) ?? scaleFloat(x, _scale(e));

/// The product is exact in double precision, which has a larger range of exponents.
double lean_float32_scaleb(double x, Object? e) =>
    _outside(x, e) ?? single(scaleFloat(x, _scale(e).clamp(-400, 400)));

Object? lean_float_frexp(double x) {
  final (significand, exponent) = splitFloat(x);
  return LeanCtor(0, [significand, exponent]);
}

Object? lean_float32_frexp(double x) => lean_float_frexp(x);

double lean_float_to_float32(double x) => single(x);
double lean_float32_to_float(double x) => x;

double lean_float_of_bits(int bits) => _fromBits(bits);
int lean_float_to_bits(double x) => x.isNaN ? 0x7ff8000000000000 : _toBits(x);

double lean_float32_of_bits(int bits) {
  _bits.setUint32(0, bits);
  return _bits.getFloat32(0);
}

int lean_float32_to_bits(double x) {
  if (x.isNaN) return 0x7fc00000;
  _bits.setFloat32(0, x);
  return _bits.getUint32(0);
}

double lean_float_add(double a, double b) => a + b;
double lean_float_sub(double a, double b) => a - b;
double lean_float_mul(double a, double b) => a * b;
double lean_float_div(double a, double b) => a / b;
double lean_float_negate(double a) => -a;
double lean_float_minimum(double a, double b) => math.min(a, b);
double lean_float_minimum_number(double a, double b) => a.isNaN
    ? b
    : b.isNaN
    ? a
    : math.min(a, b);
double lean_float_maximum(double a, double b) => math.max(a, b);
double lean_float_maximum_number(double a, double b) => a.isNaN
    ? b
    : b.isNaN
    ? a
    : math.max(a, b);
int lean_float_beq(double a, double b) => a == b ? 1 : 0;
int lean_float_decLe(double a, double b) => a <= b ? 1 : 0;
int lean_float_decLt(double a, double b) => a < b ? 1 : 0;
int lean_float_isnan(double a) => a.isNaN ? 1 : 0;
int lean_float_isfinite(double a) => a.isFinite ? 1 : 0;
int lean_float_isinf(double a) => a.isInfinite ? 1 : 0;

// A double has more than twice the digits of a Float32, so rounding its result again gives the
// nearest Float32 for these operations and the square root.
double lean_float32_add(double a, double b) => single(a + b);
double lean_float32_sub(double a, double b) => single(a - b);
double lean_float32_mul(double a, double b) => single(a * b);
double lean_float32_div(double a, double b) => single(a / b);
double lean_float32_negate(double a) => -a;
double lean_float32_minimum(double a, double b) => math.min(a, b);
double lean_float32_minimum_number(double a, double b) => a.isNaN
    ? b
    : b.isNaN
    ? a
    : math.min(a, b);
double lean_float32_maximum(double a, double b) => math.max(a, b);
double lean_float32_maximum_number(double a, double b) => a.isNaN
    ? b
    : b.isNaN
    ? a
    : math.max(a, b);
int lean_float32_beq(double a, double b) => a == b ? 1 : 0;
int lean_float32_decLe(double a, double b) => a <= b ? 1 : 0;
int lean_float32_decLt(double a, double b) => a < b ? 1 : 0;
int lean_float32_isnan(double a) => a.isNaN ? 1 : 0;
int lean_float32_isfinite(double a) => a.isFinite ? 1 : 0;
int lean_float32_isinf(double a) => a.isInfinite ? 1 : 0;

double sqrt(double x) => math.sqrt(x);
double floor(double x) => x.floorToDouble();
double ceil(double x) => x.ceilToDouble();
double round(double x) => x.roundToDouble();
double fabs(double x) => x.abs();
double sqrtf(double x) => single(math.sqrt(x));
double floorf(double x) => x.floorToDouble();
double ceilf(double x) => x.ceilToDouble();
double roundf(double x) => x.roundToDouble();
double fabsf(double x) => x.abs();

// The conversions to integers truncate and saturate, and NaN gives 0. The limits are exact.
int _unsigned(double x, int limit) =>
    x >= 0 ? (x < limit ? x.toInt() : limit - 1) : 0;

int _signed(double x, int limit) => x.isNaN
    ? 0
    : x >= limit
    ? limit - 1
    : x <= -limit
    ? -limit
    : x.toInt();

const double _two63 = 9223372036854775808.0;

int lean_float_to_uint8(double x) => _unsigned(x, 1 << 8);
int lean_float_to_uint16(double x) => _unsigned(x, 1 << 16);
int lean_float_to_uint32(double x) => _unsigned(x, 1 << 32);
int lean_float_to_uint64(double x) {
  if (!(x > 0)) return 0;
  if (x < _two63) return x.toInt();
  return x < 2 * _two63 ? (x - _two63).toInt() ^ -0x8000000000000000 : -1;
}

int lean_float_to_usize(double x) => lean_float_to_uint64(x);
int lean_float_to_int8(double x) => _signed(x, 1 << 7) & 0xff;
int lean_float_to_int16(double x) => _signed(x, 1 << 15) & 0xffff;
int lean_float_to_int32(double x) => _signed(x, 1 << 31) & 0xffffffff;
int lean_float_to_int64(double x) {
  if (x.isNaN) return 0;
  if (x >= _two63) return 0x7fffffffffffffff;
  return x <= -_two63 ? -0x8000000000000000 : x.toInt();
}

int lean_float_to_isize(double x) => lean_float_to_int64(x);

int lean_float32_to_uint8(double x) => lean_float_to_uint8(x);
int lean_float32_to_uint16(double x) => lean_float_to_uint16(x);
int lean_float32_to_uint32(double x) => lean_float_to_uint32(x);
int lean_float32_to_uint64(double x) => lean_float_to_uint64(x);
int lean_float32_to_usize(double x) => lean_float_to_uint64(x);
int lean_float32_to_int8(double x) => lean_float_to_int8(x);
int lean_float32_to_int16(double x) => lean_float_to_int16(x);
int lean_float32_to_int32(double x) => lean_float_to_int32(x);
int lean_float32_to_int64(double x) => lean_float_to_int64(x);
int lean_float32_to_isize(double x) => lean_float_to_int64(x);

/// The format `%f` of C: six decimals of the exact value, with ties to even.
String formatFloat(double x) {
  if (x.isNaN) return 'NaN';
  if (x.isInfinite) return x > 0 ? 'inf' : '-inf';
  final bits = _toBits(x);
  final field = (bits >>> 52) & 0x7ff;
  final fraction = bits & 0xfffffffffffff;
  final significand = field == 0 ? fraction : fraction | 1 << 52;
  final shift = (field == 0 ? 1 : field) - 1075;
  var scaled = BigInt.from(significand) * BigInt.from(1000000);
  if (shift >= 0) {
    scaled <<= shift;
  } else {
    final floor = scaled >> -shift;
    final rest = scaled - (floor << -shift);
    final half = (rest << 1).compareTo(BigInt.one << -shift);
    scaled = half > 0 || (half == 0 && floor.isOdd)
        ? floor + BigInt.one
        : floor;
  }
  final digits = scaled.toString().padLeft(7, '0');
  final point = digits.length - 6;
  return '${bits < 0 ? '-' : ''}${digits.substring(0, point)}.${digits.substring(point)}';
}

Object? lean_float_to_string(double x) => leanString(formatFloat(x));
Object? lean_float32_to_string(double x) => leanString(formatFloat(x));
