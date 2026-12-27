/// `Array`, `ByteArray` and `FloatArray`. An exclusive buffer changes in place, and its capacity
/// doubles, so that a push takes amortized constant time.
library;

import 'dart:typed_data';

import 'object.dart';
import 'panic.dart';

final class LeanArray extends LeanObj {
  /// The array owns [items], which must be growable.
  LeanArray(this.items);

  List<Object?> items;

  @override
  void children(List<Object?> out) => out.addAll(items);

  @override
  void clear() => items = [];
}

int _capacity(int wanted, int current) =>
    wanted > 2 * current ? wanted : 2 * current;

/// The bytes of a string or a byte array: the first [size] bytes of [data].
abstract class LeanBytes extends LeanObj {
  LeanBytes(this.data) : size = data.length;

  Uint8List data;
  int size;

  /// A view of the bytes, until the next change.
  Uint8List get bytes => Uint8List.sublistView(data, 0, size);

  /// Adds [count] bytes at the end and returns the offset of the first one.
  int extend(int count) {
    final at = size;
    final wanted = at + count;
    if (wanted > data.length) {
      data = Uint8List(_capacity(wanted, data.length))..setRange(0, at, data);
    }
    size = wanted;
    return at;
  }
}

final class LeanByteArray extends LeanBytes {
  /// The array owns the bytes.
  LeanByteArray(super.data);
}

final class LeanFloatArray extends LeanObj {
  LeanFloatArray(this.data) : size = data.length;

  Float64List data;
  int size;
}

/// The index as an `int`, or -1 if it is not below [size].
@pragma('vm:prefer-inline')
int indexBelow(Object? i, int size) => i is int && i < size ? i : -1;

int _clamp(Object? i, int size) => i is int && i < size ? i : size;

int _checked(Object? i, int size) {
  final index = indexBelow(i, size);
  return index < 0 ? outOfBounds() : index;
}

bool equalBytes(Uint8List a, int i, Uint8List b, int j, int length) {
  for (var k = 0; k < length; k++) {
    if (a[i + k] != b[j + k]) return false;
  }
  return true;
}

/// Compares `a[i:iEnd]` with `b[j:jEnd]`.
int compareBytes(Uint8List a, int i, int iEnd, Uint8List b, int j, int jEnd) {
  final m = iEnd - i;
  final n = jEnd - j;
  for (var k = 0; k < m && k < n; k++) {
    final difference = a[i + k] - b[j + k];
    if (difference != 0) return difference;
  }
  return m - n;
}

/// MurmurHash64A with the seed 11, as Lean hashes strings and byte arrays.
int hashBytes(Uint8List bytes, int start, int end) {
  const m = 0xc6a4a7935bd1e995;
  var h = 11 ^ (end - start) * m;
  var at = start;
  while (at < end) {
    final count = end - at < 8 ? end - at : 8;
    var k = 0;
    for (var i = count - 1; i >= 0; i--) {
      k = k << 8 | bytes[at + i];
    }
    if (count == 8) {
      k *= m;
      k = (k ^ k >>> 47) * m;
    }
    h = (h ^ k) * m;
    at += count;
  }
  h = (h ^ h >>> 47) * m;
  return h ^ h >>> 47;
}

/// The array itself if it is exclusive, or a copy. Consumes the reference.
LeanArray _own(Object? x) {
  final a = x as LeanArray;
  if (a.rc == 1) return a;
  for (final item in a.items) {
    inc(item);
  }
  final copy = LeanArray(List.of(a.items));
  dec(a);
  return copy;
}

Object? lean_array_push(Object? a, Object? value) {
  final array = _own(a);
  array.items.add(value);
  return array;
}

Object? lean_array_pop(Object? a) {
  final array = _own(a);
  if (array.items.isNotEmpty) dec(array.items.removeLast());
  return array;
}

Object? _set(Object? a, int i, Object? value) {
  final array = _own(a);
  final old = array.items[i];
  array.items[i] = value;
  dec(old);
  return array;
}

Object? lean_array_fset(Object? a, Object? i, Object? value) =>
    _set(a, i as int, value);
Object? lean_array_uset(Object? a, int i, Object? value) => _set(a, i, value);
Object? lean_array_set(Object? a, Object? i, Object? value) =>
    _set(a, _checked(i, (a as LeanArray).items.length), value);

Object? lean_array_fswap(Object? a, Object? i, Object? j) {
  final items = _own(a);
  final old = items.items[i as int];
  items.items[i] = items.items[j as int];
  items.items[j] = old;
  return items;
}

Object? lean_array_swap(Object? a, Object? i, Object? j) {
  final size = (a as LeanArray).items.length;
  return indexBelow(i, size) < 0 || indexBelow(j, size) < 0
      ? a
      : lean_array_fswap(a, i, j);
}

Object? lean_array_fget_borrowed(Object? a, Object? i) =>
    (a as LeanArray).items[i as int];
Object? lean_array_fget(Object? a, Object? i) =>
    inc((a as LeanArray).items[i as int]);
Object? lean_array_uget_borrowed(Object? a, int i) => (a as LeanArray).items[i];
Object? lean_array_uget(Object? a, int i) => inc((a as LeanArray).items[i]);
Object? lean_array_get_borrowed(Object? fallback, Object? a, Object? i) {
  final items = (a as LeanArray).items;
  return items[_checked(i, items.length)];
}

Object? lean_array_get(Object? fallback, Object? a, Object? i) =>
    inc(lean_array_get_borrowed(fallback, a, i));

int lean_array_size(Object? a) => (a as LeanArray).items.length;
Object? lean_array_get_size(Object? a) => (a as LeanArray).items.length;
Object? lean_array_mk(Object? list) {
  final items = <Object?>[];
  var rest = list;
  while (rest is LeanCtor) {
    items.add(inc(rest.fields[0]));
    rest = rest.fields[1];
  }
  dec(list);
  return LeanArray(items);
}

Object? lean_array_to_list(Object? a) {
  final items = (a as LeanArray).items;
  Object? list = 0;
  for (var i = items.length - 1; i >= 0; i--) {
    list = LeanCtor(1, [inc(items[i]), list]);
  }
  dec(a);
  return list;
}

Object? lean_mk_array(Object? size, Object? value) {
  // Dart cannot allocate more, and the panic is an exception that the caller can handle.
  if (size is! int || size > 0xffffffff) {
    throw const LeanPanicException('the array is too large');
  }
  if (size == 0) {
    dec(value);
  } else if (size > 1) {
    inc(value, size - 1);
  }
  return LeanArray(List.filled(size, value, growable: true));
}

Object? lean_mk_empty_array_with_capacity(Object? capacity) => LeanArray([]);
Object? lean_array_mark_linear(Object? a) => a;
Object? lean_array_propagate_mark(Object? a, Object? b) => b;

LeanFloatArray _ownFloats(Object? x) {
  final a = x as LeanFloatArray;
  if (a.rc == 1) return a;
  final copy = LeanFloatArray(a.data.sublist(0, a.size));
  dec(a);
  return copy;
}

Object? _setFloat(Object? a, int i, double value) =>
    _ownFloats(a)..data[i] = value;

Object? lean_mk_empty_float_array(Object? capacity) =>
    LeanFloatArray(Float64List(0));
Object? lean_float_array_mk(Object? a) {
  final items = (a as LeanArray).items;
  final data = Float64List(items.length);
  for (var i = 0; i < data.length; i++) {
    data[i] = items[i] as double;
  }
  dec(a);
  return LeanFloatArray(data);
}

Object? lean_float_array_data(Object? x) {
  final a = x as LeanFloatArray;
  final items = <Object?>[for (var i = 0; i < a.size; i++) a.data[i]];
  dec(a);
  return LeanArray(items);
}

Object? lean_float_array_size(Object? a) => (a as LeanFloatArray).size;
Object? lean_float_array_push(Object? x, double value) {
  final a = _ownFloats(x);
  if (a.size == a.data.length) {
    a.data = Float64List(_capacity(a.size + 1, a.size))
      ..setRange(0, a.size, a.data);
  }
  a.data[a.size++] = value;
  return a;
}

double lean_float_array_fget(Object? a, Object? i) =>
    (a as LeanFloatArray).data[i as int];
double lean_float_array_uget(Object? a, int i) => (a as LeanFloatArray).data[i];
double lean_float_array_get(Object? x, Object? i) {
  final a = x as LeanFloatArray;
  final index = indexBelow(i, a.size);
  return index < 0 ? 0.0 : a.data[index];
}

Object? lean_float_array_fset(Object? a, Object? i, double value) =>
    _setFloat(a, i as int, value);
Object? lean_float_array_uset(Object? a, int i, double value) =>
    _setFloat(a, i, value);
Object? lean_float_array_set(Object? a, Object? i, double value) =>
    indexBelow(i, (a as LeanFloatArray).size) < 0
    ? a
    : _setFloat(a, i as int, value);

LeanByteArray _ownBytes(Object? x) {
  final a = x as LeanByteArray;
  if (a.rc == 1) return a;
  final copy = LeanByteArray(a.data.sublist(0, a.size));
  dec(a);
  return copy;
}

Object? _setByte(Object? a, int i, int value) => _ownBytes(a)..data[i] = value;

Object? lean_mk_empty_byte_array(Object? capacity) =>
    LeanByteArray(Uint8List(0));
Object? lean_byte_array_mk(Object? a) {
  final items = (a as LeanArray).items;
  final data = Uint8List(items.length);
  for (var i = 0; i < data.length; i++) {
    data[i] = items[i] as int;
  }
  dec(a);
  return LeanByteArray(data);
}

Object? lean_byte_array_data(Object? a) {
  final items = List<Object?>.of((a as LeanByteArray).bytes);
  dec(a);
  return LeanArray(items);
}

Object? lean_byte_array_push(Object? x, int value) {
  final a = _ownBytes(x);
  final at = a.extend(1);
  a.data[at] = value;
  return a;
}

Object? lean_byte_array_size(Object? a) => (a as LeanByteArray).size;

int _compareByteArrays(Object? x, Object? y) {
  final a = x as LeanByteArray;
  final b = y as LeanByteArray;
  return compareBytes(a.data, 0, a.size, b.data, 0, b.size);
}

int lean_byte_array_dec_lt(Object? x, Object? y) =>
    _compareByteArrays(x, y) < 0 ? 1 : 0;

/// The constructors of `Ordering` are `lt`, `eq` and `gt`.
int lean_byte_array_compare(Object? x, Object? y) =>
    _compareByteArrays(x, y).sign + 1;

/// The size of a `ByteArray` or a `FloatArray`.
int lean_sarray_size(Object? a) =>
    a is LeanFloatArray ? a.size : (a as LeanByteArray).size;

int lean_byte_array_fget(Object? a, Object? i) =>
    (a as LeanByteArray).data[i as int];
int lean_byte_array_uget(Object? a, int i) => (a as LeanByteArray).data[i];
// Unlike those of Array, the functions of ByteArray and FloatArray for every index do not panic.
int lean_byte_array_get(Object? x, Object? i) {
  final a = x as LeanByteArray;
  final index = indexBelow(i, a.size);
  return index < 0 ? 0 : a.data[index];
}

Object? lean_byte_array_fset(Object? a, Object? i, int value) =>
    _setByte(a, i as int, value);
Object? lean_byte_array_uset(Object? a, int i, int value) =>
    _setByte(a, i, value);
Object? lean_byte_array_set(Object? a, Object? i, int value) =>
    indexBelow(i, (a as LeanByteArray).size) < 0
    ? a
    : _setByte(a, i as int, value);

int lean_byte_array_hash(Object? x) {
  final a = x as LeanByteArray;
  return hashBytes(a.data, 0, a.size);
}

int lean_sarray_dec_eq(Object? x, Object? y) {
  final a = x as LeanByteArray;
  final b = y as LeanByteArray;
  return a.size == b.size && equalBytes(a.data, 0, b.data, 0, a.size) ? 1 : 0;
}

Object? lean_sarray_mark_linear(Object? a) => a;
Object? lean_sarray_propagate_mark(Object? a, Object? b) => b;

/// Copies [length] bytes at [from] of [source] to [to] of [target]. An offset after the end of
/// [target] appends.
Object? lean_byte_array_copy_slice(
  Object? source,
  Object? from,
  Object? target,
  Object? to,
  Object? length,
  int exact,
) {
  final src = source as LeanByteArray;
  final start = _clamp(from, src.size);
  final size = _clamp(length, src.size - start);
  if (size == 0) return target;
  // The source can be the target itself, so its bytes are read before the write.
  final slice = src.data.sublist(start, start + size);
  final result = _ownBytes(target);
  final at = _clamp(to, result.size);
  if (at + size > result.size) result.extend(at + size - result.size);
  result.data.setRange(at, at + size, slice);
  return result;
}
