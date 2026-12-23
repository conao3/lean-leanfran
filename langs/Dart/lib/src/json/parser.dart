import 'dart:typed_data';

import '../utf8.dart';
import '../validation.dart';

/// The deepest nesting of arrays and objects.
const int maxDepth = 128;

/// The most characters of a number.
const int maxNumberLength = 4096;

/// A number as it is in the text, so that no digit is lost and `1` differs from `1.0`.
final class JsonNumber {
  const JsonNumber(this.raw, this.hasFractionOrExponent);

  final String raw;
  final bool hasFractionOrExponent;

  /// The integer, or `null` for a number with a fraction or an exponent.
  BigInt? get integer => hasFractionOrExponent ? null : BigInt.parse(raw);

  double toDouble() => double.parse(raw);

  @override
  bool operator ==(Object other) => other is JsonNumber && other.raw == raw;

  @override
  int get hashCode => raw.hashCode;

  @override
  String toString() => raw;
}

/// Parses one RFC 8259 text. A value is `null`, a [bool], a [String], a [JsonNumber], a
/// `List<Object?>` or a `Map<String, Object?>`.
Object? parseJson(String text) {
  validateScalarString(text, r'$');
  return _Parser(text).document();
}

final class _Parser {
  _Parser(this.text);

  final String text;
  final List<Object> path = [];
  int at = 0;

  Never fail(String message) {
    final place = StringBuffer(r'$');
    for (final step in path) {
      place.write(step is int ? '[$step]' : '.$step');
    }
    throw ValidationException(place.toString(), message);
  }

  Never invalid() => fail(
    at < text.length
        ? 'invalid JSON at offset $at'
        : 'invalid JSON: unexpected end',
  );

  /// The code unit at the position, or -1 at the end.
  int get unit => at < text.length ? text.codeUnitAt(at) : -1;

  void space() {
    while (unit == 0x20 || unit == 0x0A || unit == 0x0D || unit == 0x09) {
      at++;
    }
  }

  bool take(int expected) {
    if (unit != expected) return false;
    at++;
    return true;
  }

  Object? document() {
    final result = value();
    if (at < text.length) fail('unexpected text after the value at offset $at');
    return result;
  }

  Object? value() {
    space();
    final result = switch (unit) {
      0x7B => object(),
      0x5B => array(),
      0x22 => string(),
      0x74 => word('true', true),
      0x66 => word('false', false),
      0x6E => word('null', null),
      _ => number(),
    };
    space();
    return result;
  }

  Object? word(String name, Object? result) {
    if (!text.startsWith(name, at)) invalid();
    at += name.length;
    return result;
  }

  void enter() {
    if (path.length >= maxDepth) {
      fail('the value has more than $maxDepth levels');
    }
    at++;
  }

  List<Object?> array() {
    enter();
    final items = <Object?>[];
    space();
    if (take(0x5D)) return items;
    do {
      path.add(items.length);
      items.add(value());
      path.removeLast();
    } while (take(0x2C));
    if (!take(0x5D)) invalid();
    return items;
  }

  Map<String, Object?> object() {
    enter();
    final fields = <String, Object?>{};
    space();
    if (take(0x7D)) return fields;
    do {
      space();
      if (unit != 0x22) invalid();
      final name = string();
      path.add(name);
      if (fields.containsKey(name)) fail('duplicate key');
      space();
      if (!take(0x3A)) invalid();
      fields[name] = value();
      path.removeLast();
    } while (take(0x2C));
    if (!take(0x7D)) invalid();
    return fields;
  }

  int digits() {
    final start = at;
    while (unit >= 0x30 && unit <= 0x39) {
      at++;
    }
    return at - start;
  }

  JsonNumber number() {
    final start = at;
    var plain = true;
    take(0x2D);
    // A zero cannot have digits after it.
    if (!take(0x30) && digits() == 0) invalid();
    if (take(0x2E)) {
      plain = false;
      if (digits() == 0) invalid();
    }
    if (unit == 0x65 || unit == 0x45) {
      plain = false;
      at++;
      if (unit == 0x2B || unit == 0x2D) at++;
      if (digits() == 0) invalid();
    }
    if (at - start > maxNumberLength) fail('the number is too long');
    return JsonNumber(text.substring(start, at), !plain);
  }

  String string() {
    at++;
    final result = StringBuffer();
    var start = at;
    while (true) {
      final c = unit;
      if (c < 0x20) {
        if (c < 0) invalid();
        fail('the string has a control character at offset $at');
      }
      if (c != 0x22 && c != 0x5C) {
        at++;
        continue;
      }
      result.write(text.substring(start, at));
      at++;
      if (c == 0x22) break;
      final escape = unit;
      at++;
      result.writeCharCode(switch (escape) {
        0x22 || 0x5C || 0x2F => escape,
        0x62 => 0x08,
        0x66 => 0x0C,
        0x6E => 0x0A,
        0x72 => 0x0D,
        0x74 => 0x09,
        0x75 => escaped(),
        _ => fail('invalid escape in a string at offset ${at - 1}'),
      });
      start = at;
    }
    return result.toString();
  }

  /// The value after `\u`. A pair of surrogates is one character.
  int escaped() {
    final first = hex();
    if (first & 0xF800 != 0xD800) return first;
    if (first < 0xDC00 && text.startsWith(r'\u', at)) {
      at += 2;
      final second = hex();
      if (second & 0xFC00 == 0xDC00) {
        return 0x10000 + ((first & 0x3FF) << 10) + (second & 0x3FF);
      }
    }
    fail('the string has an unpaired surrogate');
  }

  int hex() {
    var result = 0;
    for (var i = 0; i < 4; i++) {
      final c = unit;
      final digit = c >= 0x30 && c <= 0x39
          ? c - 0x30
          : c | 0x20 >= 0x61 && c | 0x20 <= 0x66
          ? (c | 0x20) - 0x57
          : -1;
      if (digit < 0) fail('invalid escape in a string at offset $at');
      result = result << 4 | digit;
      at++;
    }
    return result;
  }
}

const String _alphabet =
    'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/';

/// The Base64 text of [bytes] with padding.
String encodeBase64(List<int> bytes) {
  final result = StringBuffer();
  for (var i = 0; i < bytes.length; i += 3) {
    final count = bytes.length - i;
    final group =
        bytes[i] << 16 |
        (count > 1 ? bytes[i + 1] << 8 : 0) |
        (count > 2 ? bytes[i + 2] : 0);
    result
      ..write(_alphabet[group >> 18])
      ..write(_alphabet[group >> 12 & 63])
      ..write(count > 1 ? _alphabet[group >> 6 & 63] : '=')
      ..write(count > 2 ? _alphabet[group & 63] : '=');
  }
  return result.toString();
}

/// The bytes of a Base64 text, which must be the one that [encodeBase64] gives for them.
Uint8List decodeBase64Strict(String text, String path) {
  Never fail() =>
      throw ValidationException(path, 'expected Base64 with padding');
  if (text.length % 4 != 0) fail();
  final padding = text.endsWith('==')
      ? 2
      : text.endsWith('=')
      ? 1
      : 0;
  final bytes = Uint8List(text.length ~/ 4 * 3 - padding);
  var bits = 0;
  var at = 0;
  for (var i = 0; i < text.length; i++) {
    final digit = i >= text.length - padding ? 0 : _alphabet.indexOf(text[i]);
    if (digit < 0) fail();
    bits = bits << 6 | digit;
    if (i % 4 != 3) continue;
    for (var shift = 16; shift >= 0 && at < bytes.length; shift -= 8) {
      bytes[at++] = bits >> shift & 0xFF;
    }
    bits = 0;
  }
  // The unused bits of the last digit must be zero.
  if (encodeBase64(bytes) != text) fail();
  return bytes;
}
