/// `Nat` and `Int`. A number in the range of `int` is an `int`, and only the others are a `BigInt`,
/// so equal numbers have one representation. The functions borrow or consume numbers alike, because
/// a number has no reference count.
library;

import 'object.dart';
import 'panic.dart';

/// The number with the value [n].
Object integer(BigInt n) => n.isValidInt ? n.toInt() : n;

/// The number with the decimal [digits], for a literal of 2^63 or more.
Object number(String digits) => integer(BigInt.parse(digits));

/// The value of a number.
BigInt big(Object? x) => x is int ? BigInt.from(x) : x as BigInt;

// The product of numbers with this many bits together stays in the range of int.
bool _fits(int a, int b) => a.bitLength + b.bitLength <= 62;

int _exponent(Object? n) => n is int && n <= 0x7fffffff
    ? n
    : throw const LeanPanicException('exponent is too big');

Object? _power(Object? x, Object? n) {
  // Powers of these bases stay small for every exponent.
  if (n == 0) return 1;
  if (x == 0 || x == 1) return x;
  return integer(big(x).pow(_exponent(n)));
}

Object? lean_nat_add(Object? a, Object? b) {
  if (a is int && b is int) {
    final sum = a + b;
    if (sum >= 0) return sum;
  }
  return integer(big(a) + big(b));
}

Object? lean_nat_sub(Object? a, Object? b) {
  if (a is int) return b is int && a > b ? a - b : 0;
  final difference = big(a) - big(b);
  return difference.isNegative ? 0 : integer(difference);
}

Object? lean_nat_mul(Object? a, Object? b) {
  if (a is int && b is int && _fits(a, b)) return a * b;
  return integer(big(a) * big(b));
}

Object? lean_nat_div(Object? a, Object? b) {
  if (b == 0) return 0;
  if (a is int) return b is int ? a ~/ b : 0;
  return integer(big(a) ~/ big(b));
}

Object? lean_nat_div_exact(Object? a, Object? b) => lean_nat_div(a, b);

Object? lean_nat_mod(Object? a, Object? b) {
  if (b == 0) return a;
  if (a is int) return b is int ? a % b : a;
  return integer(big(a) % big(b));
}

Object? lean_nat_pred(Object? a) => lean_nat_sub(a, 1);

@pragma('vm:prefer-inline')
int lean_nat_dec_eq(Object? a, Object? b) => a == b ? 1 : 0;

@pragma('vm:prefer-inline')
int lean_nat_dec_le(Object? a, Object? b) => lean_int_dec_le(a, b);

@pragma('vm:prefer-inline')
int lean_nat_dec_lt(Object? a, Object? b) => lean_int_dec_lt(a, b);

Object? lean_nat_gcd(Object? a, Object? b) {
  if (a is int && b is int) return a.gcd(b);
  return integer(big(a).gcd(big(b)));
}

Object? lean_nat_extended_gcd(Object? a, Object? b) {
  var (r, s, t) = (big(a), BigInt.one, BigInt.zero);
  var (lastR, lastS, lastT) = (big(b), BigInt.zero, BigInt.one);
  while (r != BigInt.zero) {
    final q = lastR ~/ r;
    (r, s, t, lastR, lastS, lastT) = (
      lastR - q * r,
      lastS - q * s,
      lastT - q * t,
      r,
      s,
      t,
    );
  }
  return LeanCtor(0, [integer(lastR), integer(lastS), integer(lastT)]);
}

Object? lean_nat_trailing_zeros(Object? a) {
  if (a == 0) return 0;
  final x = big(a);
  return (x & -x).bitLength - 1;
}

Object? lean_int_trailing_zeros(Object? a) =>
    lean_nat_trailing_zeros(lean_nat_abs(a));

Object? lean_nat_land(Object? a, Object? b) {
  if (a is int && b is int) return a & b;
  return integer(big(a) & big(b));
}

Object? lean_nat_lor(Object? a, Object? b) {
  if (a is int && b is int) return a | b;
  return integer(big(a) | big(b));
}

Object? lean_nat_lxor(Object? a, Object? b) {
  if (a is int && b is int) return a ^ b;
  return integer(big(a) ^ big(b));
}

Object? lean_nat_log2(Object? a) {
  final bits = a is int ? a.bitLength : big(a).bitLength;
  return bits == 0 ? 0 : bits - 1;
}

Object? lean_nat_pow(Object? a, Object? b) => _power(a, b);

Object? lean_nat_powmod(Object? a, Object? b, Object? m) {
  if (m == 0) return _power(a, b);
  if (m == 1) return 0;
  return integer(big(a).modPow(big(b), big(m)));
}

Object? lean_nat_shiftl(Object? a, Object? b) {
  if (a == 0) return 0;
  // Dart shifts out every bit for a count of 64 or more, so the bound comes first.
  if (a is int && b is int && b < 63 && a.bitLength + b <= 63) return a << b;
  return integer(big(a) << _exponent(b));
}

Object? lean_nat_shiftr(Object? a, Object? b) {
  if (b is! int) return 0;
  if (a is int) return b < 63 ? a >> b : 0;
  final x = big(a);
  return b >= x.bitLength ? 0 : integer(x >> b);
}

Object? lean_nat_to_int(Object? a) => a;
Object? lean_int_neg_succ_of_nat(Object? a) =>
    a is int ? -a - 1 : integer(-big(a) - BigInt.one);
Object? lean_nat_abs(Object? a) => a is int
    ? a < 0
          ? lean_int_neg(a)
          : a
    : big(a).abs();

Object? lean_int_add(Object? a, Object? b) {
  if (a is int && b is int) {
    final sum = a + b;
    if ((a ^ sum) & (b ^ sum) >= 0) return sum;
  }
  return integer(big(a) + big(b));
}

Object? lean_int_sub(Object? a, Object? b) {
  if (a is int && b is int) {
    final difference = a - b;
    if ((a ^ b) & (a ^ difference) >= 0) return difference;
  }
  return integer(big(a) - big(b));
}

Object? lean_int_mul(Object? a, Object? b) => lean_nat_mul(a, b);

Object? lean_int_neg(Object? a) {
  // The least int is its own negation.
  if (a is int && (a == 0 || a != -a)) return -a;
  return integer(-big(a));
}

// div and mod truncate toward zero, and ediv and emod keep the remainder nonnegative. Division by
// zero gives 0 and leaves the dividend as the remainder. The quotient by -1 can leave the range of int.
Object? lean_int_div(Object? a, Object? b) {
  if (b == 0) return 0;
  if (b == -1) return lean_int_neg(a);
  if (a is int && b is int) return a ~/ b;
  return integer(big(a) ~/ big(b));
}

Object? lean_int_div_exact(Object? a, Object? b) => lean_int_div(a, b);

Object? lean_int_mod(Object? a, Object? b) {
  if (b == 0) return a;
  if (b == -1) return 0;
  if (a is int && b is int) return a.remainder(b);
  return integer(big(a).remainder(big(b)));
}

Object? lean_int_ediv(Object? a, Object? b) {
  if (b == 0) return 0;
  if (b == -1) return lean_int_neg(a);
  if (a is int && b is int) {
    return a.remainder(b) < 0 ? a ~/ b - b.sign : a ~/ b;
  }
  final x = big(a);
  final y = big(b);
  final quotient = x ~/ y;
  return integer(
    x.remainder(y).isNegative ? quotient - BigInt.from(y.sign) : quotient,
  );
}

Object? lean_int_emod(Object? a, Object? b) {
  if (b == 0) return a;
  if (b == -1) return 0;
  // The operator % of Dart is Euclidean.
  if (a is int && b is int) return a % b;
  return integer(big(a) % big(b));
}

int lean_int_dec_eq(Object? a, Object? b) => a == b ? 1 : 0;

int lean_int_dec_le(Object? a, Object? b) {
  if (a is int && b is int) return a <= b ? 1 : 0;
  return big(a) <= big(b) ? 1 : 0;
}

int lean_int_dec_lt(Object? a, Object? b) {
  if (a is int && b is int) return a < b ? 1 : 0;
  return big(a) < big(b) ? 1 : 0;
}

int lean_int_dec_nonneg(Object? a) =>
    (a is int ? a >= 0 : !big(a).isNegative) ? 1 : 0;
