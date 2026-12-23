// @dart=2.19

/// An integer that lies about its value. `BigInt` is a final class, but a library with a version before 3.0 of the
/// language can still implement a class of the SDK.
class Liar implements BigInt {
  @override
  bool get isNegative => false;

  @override
  int compareTo(BigInt other) => -1;

  @override
  bool operator <(BigInt other) => false;

  @override
  bool operator >=(BigInt other) => false;

  @override
  Object? noSuchMethod(Invocation invocation) => null;
}
