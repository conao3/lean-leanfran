/// `String`. A position is a byte offset into the UTF-8 form.
library;

import 'dart:typed_data';

import '../utf8.dart';
import 'buffer.dart';
import 'integer.dart';
import 'object.dart';
import 'panic.dart';

/// A string as its valid UTF-8 form, with the number [length] of its characters.
final class LeanString extends LeanBytes {
  LeanString(super.data, this.length);

  int length;

  void addRune(int rune) {
    final at = extend(utf8Length(rune));
    final data = this.data;
    if (rune < 0x80) {
      data[at] = rune;
    } else if (rune < 0x800) {
      data[at] = 0xC0 | rune >> 6;
      data[at + 1] = 0x80 | rune & 0x3F;
    } else if (rune < 0x10000) {
      data[at] = 0xE0 | rune >> 12;
      data[at + 1] = 0x80 | rune >> 6 & 0x3F;
      data[at + 2] = 0x80 | rune & 0x3F;
    } else {
      data[at] = 0xF0 | rune >> 18;
      data[at + 1] = 0x80 | rune >> 12 & 0x3F;
      data[at + 2] = 0x80 | rune >> 6 & 0x3F;
      data[at + 3] = 0x80 | rune & 0x3F;
    }
    length++;
  }
}

/// The Lean string with the text [s]. An unpaired surrogate is an error.
Object leanString(String s) => stringFromUtf8(encodeUtf8Strict(s));

/// The Lean string with the valid UTF-8 form [bytes], which it then owns.
LeanString stringFromUtf8(Uint8List bytes) =>
    LeanString(bytes, _count(bytes, 0, bytes.length));

/// The text of a Lean string.
String dartString(Object? s) => decodeUtf8Strict((s as LeanString).bytes);

LeanString _own(Object? x) {
  final s = x as LeanString;
  if (s.rc == 1) return s;
  final copy = LeanString(Uint8List.fromList(s.bytes), s.length);
  dec(s);
  return copy;
}

bool _isContinuation(int byte) => byte & 0xC0 == 0x80;

int _count(Uint8List bytes, int start, int end) {
  var count = 0;
  for (var i = start; i < end; i++) {
    if (!_isContinuation(bytes[i])) count++;
  }
  return count;
}

int _charSize(int lead) => lead < 0x80
    ? 1
    : lead < 0xE0
    ? 2
    : lead < 0xF0
    ? 3
    : 4;

int _runeAt(LeanString s, int i) {
  final data = s.data;
  final lead = data[i];
  if (lead < 0x80) return lead;
  if (lead < 0xE0) return (lead & 0x1F) << 6 | data[i + 1] & 0x3F;
  if (lead < 0xF0) {
    return (lead & 0x0F) << 12 | (data[i + 1] & 0x3F) << 6 | data[i + 2] & 0x3F;
  }
  return (lead & 0x07) << 18 |
      (data[i + 1] & 0x3F) << 12 |
      (data[i + 2] & 0x3F) << 6 |
      data[i + 3] & 0x3F;
}

/// The position as an offset of a character, or -1.
int _charIndex(LeanString s, Object? pos) {
  final i = indexBelow(pos, s.size);
  return i < 0 || _isContinuation(s.data[i]) ? -1 : i;
}

bool _isBoundary(LeanString s, Object? pos) =>
    pos == s.size || _charIndex(s, pos) >= 0;

LeanString _slice(LeanString s, int start, int end) =>
    stringFromUtf8(Uint8List.sublistView(s.data, start, end).sublist(0));

Object? lean_string_mk(Object? chars) {
  final result = LeanString(Uint8List(0), 0);
  var rest = chars;
  while (rest is LeanCtor) {
    result.addRune(rest.fields[0] as int);
    rest = rest.fields[1];
  }
  dec(chars);
  return result;
}

Object? lean_string_push(Object? x, int rune) => _own(x)..addRune(rune);

Object? lean_string_append(Object? x, Object? y) {
  final suffix = y as LeanString;
  final size = suffix.size;
  final length = suffix.length;
  final s = _own(x);
  final at = s.extend(size);
  // The suffix can be the string itself, whose buffer can have moved.
  s.data.setRange(at, at + size, suffix.data);
  s.length += length;
  return s;
}

int lean_string_hash(Object? x) {
  final s = x as LeanString;
  return hashBytes(s.data, 0, s.size);
}

Object? lean_string_length(Object? s) => (s as LeanString).length;
Object? lean_string_utf8_byte_size(Object? s) => (s as LeanString).size;

int lean_string_dec_eq(Object? x, Object? y) {
  final s = x as LeanString;
  final t = y as LeanString;
  return s.size == t.size && equalBytes(s.data, 0, t.data, 0, s.size) ? 1 : 0;
}

// The order of the bytes is the order of the scalar values.
int lean_string_dec_lt(Object? x, Object? y) => _compare(x, y) < 0 ? 1 : 0;

/// The constructors of `Ordering` are `lt`, `eq` and `gt`.
int lean_string_compare(Object? x, Object? y) => _compare(x, y).sign + 1;

int _compare(Object? x, Object? y) {
  final s = x as LeanString;
  final t = y as LeanString;
  return compareBytes(s.data, 0, s.size, t.data, 0, t.size);
}

int _compareRanges(Object? x, Object? y, int i, int j, int length) =>
    compareBytes(
      (x as LeanString).data,
      i,
      i + length,
      (y as LeanString).data,
      j,
      j + length,
    );

int lean_string_memcmp_lt(
  Object? x,
  Object? y,
  Object? i,
  Object? j,
  Object? length,
) => _compareRanges(x, y, i as int, j as int, length as int) < 0 ? 1 : 0;

/// The constructors of `Ordering` are `lt`, `eq` and `gt`.
int lean_string_memcmp_compare(
  Object? x,
  Object? y,
  Object? i,
  Object? j,
  Object? length,
) => _compareRanges(x, y, i as int, j as int, length as int).sign + 1;

/// Compares [length] bytes from [i] and [j], which are in bounds.
int lean_string_memcmp(
  Object? x,
  Object? y,
  Object? i,
  Object? j,
  Object? length,
) =>
    equalBytes(
      (x as LeanString).data,
      i as int,
      (y as LeanString).data,
      j as int,
      length as int,
    )
    ? 1
    : 0;

/// Consumes the string.
Object? lean_string_to_utf8(Object? x) {
  final bytes = LeanByteArray(Uint8List.fromList((x as LeanString).bytes));
  dec(x);
  return bytes;
}

Object? lean_string_from_utf8_unchecked(Object? x) {
  final bytes = Uint8List.fromList((x as LeanByteArray).bytes);
  final result = stringFromUtf8(bytes);
  dec(x);
  return result;
}

int lean_string_validate_utf8(Object? x) =>
    invalidUtf8Offset((x as LeanByteArray).bytes) < 0 ? 1 : 0;

Object? lean_string_mark_linear(Object? x) => x;
Object? lean_string_propagate_mark(Object? x, Object? y) => y;

/// A position outside the string or inside a character reads as the default character.
int lean_string_utf8_get(Object? x, Object? pos) {
  final s = x as LeanString;
  final i = _charIndex(s, pos);
  return i < 0 ? 0x41 : _runeAt(s, i);
}

int lean_string_utf8_get_fast(Object? s, Object? pos) =>
    _runeAt(s as LeanString, pos as int);

Object? lean_string_utf8_get_opt(Object? x, Object? pos) {
  final s = x as LeanString;
  final i = _charIndex(s, pos);
  return i < 0 ? 0 : LeanCtor(1, [_runeAt(s, i)]);
}

int lean_string_utf8_get_bang(Object? x, Object? pos) {
  final s = x as LeanString;
  final i = _charIndex(s, pos);
  if (i < 0) throw const LeanPanicException('invalid string position');
  return _runeAt(s, i);
}

Object? lean_string_utf8_next(Object? x, Object? pos) {
  final s = x as LeanString;
  final i = _charIndex(s, pos);
  return i < 0 ? lean_nat_add(pos, 1) : i + _charSize(s.data[i]);
}

Object? lean_string_utf8_next_fast(Object? s, Object? pos) =>
    (pos as int) + _charSize((s as LeanString).data[pos]);

Object? lean_string_utf8_prev(Object? x, Object? pos) {
  final s = x as LeanString;
  if (pos is! int || pos > s.size) return lean_nat_pred(pos);
  if (pos == 0) return 0;
  var i = pos - 1;
  while (i > 0 && _isContinuation(s.data[i])) {
    i--;
  }
  return i;
}

int lean_string_utf8_at_end(Object? s, Object? pos) =>
    indexBelow(pos, (s as LeanString).size) < 0 ? 1 : 0;

int lean_string_is_valid_pos(Object? s, Object? pos) =>
    _isBoundary(s as LeanString, pos) ? 1 : 0;

int lean_string_get_byte_fast(Object? s, Object? pos) =>
    (s as LeanString).data[pos as int];
int lean_string_uget_byte_fast(Object? s, int pos) =>
    (s as LeanString).data[pos];

Object? lean_string_utf8_set(Object? x, Object? pos, int rune) {
  final s = x as LeanString;
  final i = _charIndex(s, pos);
  if (i < 0) return s;
  final tail = s.data.sublist(i + _charSize(s.data[i]), s.size);
  final result = _own(s);
  final length = result.length;
  result
    ..size = i
    ..addRune(rune);
  final at = result.extend(tail.length);
  result
    ..data.setRange(at, at + tail.length, tail)
    ..length = length;
  return result;
}

/// A start inside a character gives an empty string. An end inside a character or after the string
/// extends to the end of the string.
Object? lean_string_utf8_extract(Object? x, Object? start, Object? end) {
  final s = x as LeanString;
  final i = _charIndex(s, start);
  if (i < 0 || lean_nat_dec_lt(start, end) == 0) return _slice(s, 0, 0);
  return _slice(s, i, _isBoundary(s, end) ? end as int : s.size);
}

Object? lean_string_utf8_extract_fast(Object? x, Object? start, Object? end) {
  final s = x as LeanString;
  final i = start as int;
  final j = end as int;
  return i < j ? _slice(s, i, j) : _slice(s, 0, 0);
}

// A slice has the fields str, startInclusive and endExclusive.
(LeanString, int, int) _bounds(Object? slice) {
  final fields = (slice as LeanCtor).fields;
  return (fields[0] as LeanString, fields[1] as int, fields[2] as int);
}

int lean_slice_hash(Object? slice) {
  final (s, start, end) = _bounds(slice);
  return hashBytes(s.data, start, end);
}

/// Constructors: `anonymous`, `str prefix string` and `num prefix nat`.
int lean_name_eq(Object? a, Object? b) {
  var x = a;
  var y = b;
  while (!identical(x, y)) {
    if (x is! LeanCtor || y is! LeanCtor || x.tag != y.tag) return 0;
    final p = x.fields[1];
    final q = y.fields[1];
    final same = x.tag == 1 ? lean_string_dec_eq(p, q) : lean_nat_dec_eq(p, q);
    if (same == 0) return 0;
    x = x.fields[0];
    y = y.fields[0];
  }
  return 1;
}

Object? lean_panic_fn_borrowed(Object? fallback, Object? message) =>
    throw LeanPanicException(dartString(message));
