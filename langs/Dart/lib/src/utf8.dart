import 'dart:typed_data';

import 'validation.dart';

bool _isHigh(int unit) => unit >= 0xD800 && unit <= 0xDBFF;

bool _isLow(int unit) => unit >= 0xDC00 && unit <= 0xDFFF;

/// The index of the first unpaired surrogate, or -1.
int _unpaired(String s) {
  for (var i = 0; i < s.length; i++) {
    final unit = s.codeUnitAt(i);
    if (_isLow(unit)) return i;
    if (!_isHigh(unit)) continue;
    if (i + 1 == s.length || !_isLow(s.codeUnitAt(i + 1))) return i;
    i++;
  }
  return -1;
}

/// Whether [s] is a sequence of Unicode scalar values.
bool isValidScalarString(String s) => _unpaired(s) < 0;

/// Throws a [ValidationException] at [path] if [s] has an unpaired surrogate.
void validateScalarString(String s, String path) {
  if (!isValidScalarString(s)) {
    throw ValidationException(path, 'the string has an unpaired surrogate');
  }
}

/// The UTF-8 bytes of [s]. An unpaired surrogate is an error, not `U+FFFD`.
Uint8List encodeUtf8Strict(String s) {
  validateScalarString(s, r'$');
  var length = 0;
  for (final rune in s.runes) {
    length += utf8Length(rune);
  }
  final bytes = Uint8List(length);
  var at = 0;
  for (final rune in s.runes) {
    if (rune < 0x80) {
      bytes[at++] = rune;
    } else if (rune < 0x800) {
      bytes[at++] = 0xC0 | rune >> 6;
      bytes[at++] = 0x80 | rune & 0x3F;
    } else if (rune < 0x10000) {
      bytes[at++] = 0xE0 | rune >> 12;
      bytes[at++] = 0x80 | rune >> 6 & 0x3F;
      bytes[at++] = 0x80 | rune & 0x3F;
    } else {
      bytes[at++] = 0xF0 | rune >> 18;
      bytes[at++] = 0x80 | rune >> 12 & 0x3F;
      bytes[at++] = 0x80 | rune >> 6 & 0x3F;
      bytes[at++] = 0x80 | rune & 0x3F;
    }
  }
  return bytes;
}

/// The number of UTF-8 bytes of a scalar value.
int utf8Length(int rune) => rune < 0x80
    ? 1
    : rune < 0x800
    ? 2
    : rune < 0x10000
    ? 3
    : 4;

/// The number of bytes of the character at [i], or 0 if the bytes are invalid.
int _sequence(Uint8List bytes, int i) {
  final first = bytes[i];
  if (first < 0x80) return 1;
  final length = first >= 0xC2 && first <= 0xDF
      ? 2
      : first >= 0xE0 && first <= 0xEF
      ? 3
      : first >= 0xF0 && first <= 0xF4
      ? 4
      : 0;
  if (length == 0 || i + length > bytes.length) return 0;
  // The second byte excludes the overlong forms, the surrogates and the values after U+10FFFF.
  final low = switch (first) {
    0xE0 => 0xA0,
    0xF0 => 0x90,
    _ => 0x80,
  };
  final high = switch (first) {
    0xED => 0x9F,
    0xF4 => 0x8F,
    _ => 0xBF,
  };
  if (bytes[i + 1] < low || bytes[i + 1] > high) return 0;
  for (var k = i + 2; k < i + length; k++) {
    if (bytes[k] < 0x80 || bytes[k] > 0xBF) return 0;
  }
  return length;
}

/// The offset of the first byte that is not a part of valid UTF-8, or -1.
int invalidUtf8Offset(Uint8List bytes) {
  var i = 0;
  while (i < bytes.length) {
    final length = _sequence(bytes, i);
    if (length == 0) return i;
    i += length;
  }
  return -1;
}

/// The text of [bytes]. A byte order mark stays in the text as `U+FEFF`.
String decodeUtf8Strict(Uint8List bytes) {
  // The text never has more code units than bytes.
  final units = Uint16List(bytes.length);
  var count = 0;
  var i = 0;
  while (i < bytes.length) {
    final length = _sequence(bytes, i);
    if (length == 0) {
      throw ValidationException(r'$', 'invalid UTF-8 at byte $i');
    }
    var rune = length == 1 ? bytes[i] : bytes[i] & (0x7F >> length);
    for (var k = 1; k < length; k++) {
      rune = rune << 6 | bytes[i + k] & 0x3F;
    }
    if (rune < 0x10000) {
      units[count++] = rune;
    } else {
      units[count++] = 0xD7C0 + (rune >> 10);
      units[count++] = 0xDC00 | rune & 0x3FF;
    }
    i += length;
  }
  return String.fromCharCodes(units, 0, count);
}

/// Compares by Unicode scalar values, as Lean does. [String.compareTo] compares UTF-16 code units.
int compareScalarOrder(String a, String b) {
  final length = a.length < b.length ? a.length : b.length;
  for (var i = 0; i < length; i++) {
    final x = a.codeUnitAt(i);
    final y = b.codeUnitAt(i);
    if (x == y) continue;
    // The surrogates stand for the values after U+FFFF.
    int rank(int unit) => unit & 0xF800 == 0xD800 ? unit + 0x10000 : unit;
    return rank(x) < rank(y) ? -1 : 1;
  }
  return a.length.compareTo(b.length);
}
