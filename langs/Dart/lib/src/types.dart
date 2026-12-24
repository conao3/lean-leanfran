/// The Dart values of the Lean types that `dart:core` has no type for, and structural equality.
library;

import 'dart:typed_data';

import 'json/parser.dart';
import 'utf8.dart';
import 'validation.dart';
import 'version.dart';

/// A value whose class and content [Lean.deepEquals] compares. Generated types implement it.
abstract interface class LeanData {
  /// The class of the value, without type arguments. It stands for the Lean constructor.
  Type get $shape;

  /// The values of the fields, in the order of the Lean constructor.
  List<Object?> get $fields;
}

/// The only value of Lean's `Unit`. Its JSON is `null`.
enum LeanUnit {
  /// Lean's `()`.
  unit,
}

/// Lean's `Char`: a Unicode scalar value. Its JSON is a string of one character.
final class LeanChar {
  /// Throws a [ValidationException] if [codePoint] is a surrogate or outside of Unicode.
  LeanChar(this.codePoint) {
    if (codePoint < 0 ||
        codePoint > 0x10FFFF ||
        (codePoint >= 0xD800 && codePoint <= 0xDFFF)) {
      throw ValidationException(
        r'$',
        '$codePoint is not a Unicode scalar value',
      );
    }
  }

  /// The only character of [text].
  factory LeanChar.fromString(String text) {
    validateScalarString(text, r'$');
    final runes = text.runes.iterator;
    if (runes.moveNext()) {
      final first = runes.current;
      if (!runes.moveNext()) return LeanChar(first);
    }
    throw const ValidationException(r'$', 'expected exactly one character');
  }

  /// The Unicode scalar value.
  final int codePoint;

  @override
  bool operator ==(Object other) =>
      other is LeanChar && other.codePoint == codePoint;

  @override
  int get hashCode => codePoint.hashCode;

  @override
  String toString() => String.fromCharCode(codePoint);
}

/// Lean's `ByteArray`. The value owns its bytes, which never change. Its JSON is Base64 with padding.
final class LeanBytes {
  /// Copies [bytes]. Throws a [ValidationException] if an item is not from 0 to 255.
  factory LeanBytes.fromList(List<int> bytes) {
    if (bytes is Uint8List) return LeanBytes._(Uint8List.fromList(bytes));
    // One pass reads each item once, also from a list that changes between two reads.
    final result = BytesBuilder(copy: false);
    var index = 0;
    for (final byte in bytes) {
      if (byte < 0 || byte > 255) {
        throw ValidationException('\$[$index]', '$byte is not a byte');
      }
      result.addByte(byte);
      index++;
    }
    return LeanBytes._(result.takeBytes());
  }

  /// Throws a [ValidationException] unless [text] is the text that [toBase64] gives for some bytes.
  factory LeanBytes.fromBase64(String text) =>
      LeanBytes._(decodeBase64Strict(text, r'$'));

  LeanBytes._(this._bytes);

  final Uint8List _bytes;

  /// The number of bytes.
  int get length => _bytes.length;

  /// The byte at [index].
  int operator [](int index) => _bytes[index];

  /// A new copy of the bytes.
  Uint8List asUint8List() => Uint8List.fromList(_bytes);

  /// The standard Base64 text with padding.
  String toBase64() => encodeBase64(_bytes);

  @override
  bool operator ==(Object other) {
    if (identical(this, other)) return true;
    if (other is! LeanBytes || other.length != length) return false;
    for (var i = 0; i < length; i++) {
      if (_bytes[i] != other._bytes[i]) return false;
    }
    return true;
  }

  @override
  int get hashCode => Object.hashAll(_bytes);

  @override
  String toString() => toBase64();
}

/// A present value of an `Option` whose content can itself be `null`, such as `Option (Option Nat)`.
final class LeanSome<T> implements LeanData {
  /// Lean's `some value`.
  const LeanSome(this.value);

  /// The content of the option.
  final T value;

  @override
  Type get $shape => LeanSome;

  @override
  List<Object?> get $fields => [value];

  @override
  bool operator ==(Object other) => Lean.deepEquals(this, other);

  @override
  int get hashCode => Lean.deepHash(this);

  @override
  String toString() => 'LeanSome($value)';
}

/// Lean's `Prod`. Its JSON is `{"fst":a,"snd":b}`.
final class LeanPair<A, B> implements LeanData {
  /// Lean's `(fst, snd)`.
  const LeanPair(this.fst, this.snd);

  /// The first component.
  final A fst;

  /// The second component.
  final B snd;

  @override
  Type get $shape => LeanPair;

  @override
  List<Object?> get $fields => [fst, snd];

  @override
  bool operator ==(Object other) => Lean.deepEquals(this, other);

  @override
  int get hashCode => Lean.deepHash(this);

  @override
  String toString() => 'LeanPair($fst, $snd)';
}

/// Lean's `Except`: a [LeanOk] or a [LeanErr].
sealed class LeanExcept<E, A> implements LeanData {
  const LeanExcept();

  @override
  bool operator ==(Object other) => Lean.deepEquals(this, other);

  @override
  int get hashCode => Lean.deepHash(this);
}

/// Lean's `Except.ok`. Its JSON is `{"value":a}`.
final class LeanOk<E, A> extends LeanExcept<E, A> {
  /// Lean's `.ok value`.
  const LeanOk(this.value);

  /// The result.
  final A value;

  @override
  Type get $shape => LeanOk;

  @override
  List<Object?> get $fields => [value];

  @override
  String toString() => 'LeanOk($value)';
}

/// Lean's `Except.error`. Its JSON is `{"error":e}`.
final class LeanErr<E, A> extends LeanExcept<E, A> {
  /// Lean's `.error error`.
  const LeanErr(this.error);

  /// The error.
  final E error;

  @override
  Type get $shape => LeanErr;

  @override
  List<Object?> get $fields => [error];

  @override
  String toString() => 'LeanErr($error)';
}

final ByteData _bits = ByteData(8);

/// The IEEE-754 bits, with one pattern for each NaN.
int _doubleBits(double x) {
  if (x.isNaN) return 0x7ff8000000000000;
  _bits.setFloat64(0, x);
  return _bits.getInt64(0);
}

/// The versions of the package, and the equality of the values of generated code.
abstract final class Lean {
  /// The release of the package.
  static const String version = leanfranVersion;

  /// The version of the generated code that the package runs.
  static const String generatorVersion = _generatorVersion;

  /// Whether [a] and [b] have the same structure. A NaN equals each NaN, and `0.0` differs from
  /// `-0.0`. A worklist holds the pairs to compare, so a deep value does not use up the stack.
  static bool deepEquals(Object? a, Object? b) {
    final left = <Object?>[a];
    final right = <Object?>[b];
    while (left.isNotEmpty) {
      final x = left.removeLast();
      final y = right.removeLast();
      if (x is double || y is double) {
        if (x is! double || y is! double || _doubleBits(x) != _doubleBits(y)) {
          return false;
        }
        continue;
      }
      if (identical(x, y)) continue;
      if (x is LeanData) {
        if (y is! LeanData || x.$shape != y.$shape) return false;
        left.addAll(x.$fields);
        right.addAll(y.$fields);
      } else if (x is List<Object?>) {
        if (y is! List<Object?> || x.length != y.length) return false;
        left.addAll(x);
        right.addAll(y);
      } else if (x != y) {
        return false;
      }
      // A list that changes while it is read can have another number of items.
      if (left.length != right.length) return false;
    }
    return true;
  }

  /// A hash code that is equal for values that [deepEquals] equates.
  static int deepHash(Object? a) {
    final pending = <Object?>[a];
    var hash = 17;
    while (pending.isNotEmpty) {
      final x = pending.removeLast();
      final int part;
      if (x is double) {
        part = _doubleBits(x).hashCode;
      } else if (x is LeanData) {
        part = x.$shape.hashCode;
        pending.addAll(x.$fields);
      } else if (x is List<Object?>) {
        part = x.length;
        pending.addAll(x);
      } else {
        part = x.hashCode;
      }
      hash = (hash * 31 + part) & 0x3fffffff;
    }
    return hash;
  }
}

const String _generatorVersion = generatorVersion;
