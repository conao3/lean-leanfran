/// The conversions between the public Dart types and Lean values, with the checks of what enters
/// Lean. Generated code uses this library. A path of an error starts at the value of the codec, and
/// the public methods add the place of that value.
library;

import 'dart:typed_data';

import 'json/parser.dart';
import 'json/schema.dart';
import 'json/writer.dart';
import 'rt/buffer.dart' as rt show LeanArray, LeanByteArray;
import 'rt/floating.dart' show single;
import 'rt/integer.dart' show integer;
import 'rt/object.dart';
import 'rt/text.dart';
import 'rt/vm_guard.dart';
import 'types.dart';
import 'utf8.dart';
import 'validation.dart';

Never _fail(String message) => throw ValidationException('', message);

/// Runs [action], and adds [step] in front of the path of a rejected value.
R _inside<R>(String step, R Function() action) {
  try {
    return action();
  } on ValidationException catch (e) {
    throw ValidationException('$step${e.path}', e.message);
  }
}

/// The way from the result of a function to the part that [LeanCodec._open] converts: the steps of a
/// path, and the index of an item. A deep value has less room on the stack with an exception handler
/// at each level.
List<Object> _trail = [];

/// The items of [source] after [convert], in a list that never changes. One pass reads each item
/// once, so a list that gives other items at the next read cannot replace a checked one.
List<T> _items<S, T>(Iterable<S> source, T Function(S item) convert) {
  final result = <T>[];
  try {
    for (final item in source) {
      result.add(convert(item));
    }
  } on ValidationException catch (e) {
    throw ValidationException('[${result.length}]${e.path}', e.message);
  }
  return List<T>.unmodifiable(result);
}

/// The object [value] with exactly the keys [names].
Map<String, Object?> _object(Object? value, List<String> names) {
  if (value is! Map<String, Object?>) _fail('expected an object');
  for (final key in value.keys) {
    if (!names.contains(key)) {
      throw ValidationException('.$key', 'unknown field');
    }
  }
  for (final name in names) {
    if (!value.containsKey(name)) {
      throw ValidationException('.$name', 'missing field');
    }
  }
  return value;
}

T _parseField<T>(
  Map<String, Object?> fields,
  String name,
  LeanCodec<T> codec,
) => _inside('.$name', () => codec._parse(fields[name]));

Object? _sealField<T>(String step, LeanCodec<T> codec, T value) {
  _trail.add(step);
  final result = codec._seal(value);
  _trail.removeLast();
  return result;
}

/// The constructor [value] with the index [tag], [size] objects and [scalars] bytes. The parameters of a
/// public method can be any object, so the shape is checked.
LeanCtor _ctor(Object? value, int tag, int size, [int scalars = 0]) =>
    value is LeanCtor &&
        value.tag == tag &&
        value.fields.length == size &&
        (value.scalars?.lengthInBytes ?? 0) == scalars
    ? value
    : _malformed();

Never _malformed() => _fail('not a Lean value of the type');

/// The field [index] of the constructor [value] with the index [tag] and [size] objects.
T _decodeField<T>(
  String step,
  LeanCodec<T> codec,
  Object? value,
  int tag,
  int index, [
  int size = 1,
]) {
  final field = _ctor(value, tag, size).fields[index];
  _trail.add(step);
  final result = codec._decode(field);
  _trail.removeLast();
  return result;
}

/// The integer [value] of a scalar or a small number.
int _word(Object? value) => value is int ? value : _malformed();

/// The content of the result of a function in `EIO`.
Object? _content(Object? result) =>
    result is LeanCtor && result.fields.isNotEmpty
    ? result.fields[0]
    : _malformed();

Object? _writeField<T>(String name, LeanCodec<T> codec, T value) =>
    _inside('.$name', () => codec._write(value));

/// Converts between the Dart type [T] and Lean values.
abstract final class LeanCodec<T> {
  LeanCodec._();

  /// Checks a value of a caller, and copies what the caller can still change.
  T _normalize(T value);

  /// Converts a normalized value to an owned Lean value.
  Object? _encode(T value);

  /// Converts a borrowed Lean value, and checks its shape and the ranges of its scalars. The invariants
  /// are not checked before [_seal].
  T _decode(Object? value);

  /// Checks the invariants of the decoded [value] and of its parts, and returns the same as [_encode].
  /// Each part is encoded once, and the deciders read these copies, not the objects of the caller.
  Object? _seal(T value) => _encode(value);

  /// Whether the type has an invariant. [seen] has the types whose search runs.
  bool _hasProofs(Set<Object> seen) => false;

  late final bool _isRefined = _hasProofs(Set.identity());

  /// Checks that the generated code of the type is not out of date.
  void _use() {}

  /// Converts and checks a borrowed Lean value.
  T _open(Object? value) {
    final outer = _trail;
    final trail = _trail = [];
    try {
      final result = _decode(value);
      if (_isRefined) _seal(result);
      return result;
    } on ValidationException catch (e) {
      final path = [for (final step in trail) step is int ? '[$step]' : step];
      throw ValidationException('\$${path.join()}${e.path}', e.message);
    } finally {
      _trail = outer;
    }
  }

  /// The tree of the JSON text.
  Object? _write(T value);

  /// Reads a value of the tree of [parseJson].
  T _parse(Object? value);

  Schema _schema(JsonSchema schema);

  /// Converts an argument of a public function to an owned Lean value. The path of an error starts
  /// with [path].
  Object? box(T value, String path) =>
      _inside(path, () => _encode(_normalize(value)));

  /// Converts the owned result of a function, and releases it. Throws a [ValidationException] if it is not
  /// a value of the type.
  T take(Object? result) {
    try {
      _use();
      return _open(result);
    } finally {
      dec(result);
    }
  }

  /// Converts the owned result of a function in `EIO Empty`, and releases it.
  T takeInfallible(Object? result) {
    try {
      _use();
      return _open(_content(result));
    } finally {
      dec(result);
    }
  }

  /// Converts the owned result of a function in `IO`, and releases it. An error becomes a
  /// [LeanIOException] with the text of [describe], the compiled `IO.Error.toString`, which leaves
  /// its argument to the caller if [borrows].
  T takeIo(
    Object? result,
    Object? Function(Object? error) describe, {
    required bool borrows,
  }) {
    try {
      _use();
      final content = _content(result);
      if (tag(result) == 0) return _open(content);
      if (!borrows) inc(content);
      final text = describe(content);
      final message = dartString(text);
      dec(text);
      throw LeanIOException(message);
    } finally {
      dec(result);
    }
  }

  /// The JSON text of [value].
  String toJson(T value) =>
      _inside(r'$', () => writeJson(_write(_normalize(value))));

  /// The value of a JSON text. Throws a [ValidationException] if a value of the type has no such text.
  T fromJson(String text) {
    vm64Ready;
    _use();
    final tree = parseJson(text);
    return _inside(r'$', () => _parse(tree));
  }

  /// The JSON Schema of the type for `draft-2020-12`, `draft-07` or `openapi-3.0`.
  String jsonSchema(String target) {
    final schema = JsonSchema(target);
    return schema.render(_schema(schema));
  }

  static final LeanCodec<BigInt> nat = _IntegerCodec(BigInt.zero, null);
  static final LeanCodec<BigInt> int_ = _IntegerCodec(null, null);
  static final LeanCodec<bool> bool_ = _BoolCodec();
  static final LeanCodec<String> string = _StringCodec();
  static final LeanCodec<LeanChar> char = _CharCodec();
  static final LeanCodec<double> float = _FloatCodec(64);
  static final LeanCodec<double> float32 = _FloatCodec(32);
  static final LeanCodec<LeanUnit> unit = _UnitCodec();
  static final LeanCodec<LeanBytes> bytes = _BytesCodec();
  static final LeanCodec<int> uint8 = _WordCodec(8, signed: false);
  static final LeanCodec<int> uint16 = _WordCodec(16, signed: false);
  static final LeanCodec<int> uint32 = _WordCodec(32, signed: false);
  static final LeanCodec<BigInt> uint64 = _Uint64Codec();
  static final LeanCodec<int> int8 = _WordCodec(8, signed: true);
  static final LeanCodec<int> int16 = _WordCodec(16, signed: true);
  static final LeanCodec<int> int32 = _WordCodec(32, signed: true);
  static final LeanCodec<int> int64 = _WordCodec(64, signed: true);

  /// `Fin` of the decimal number [bound].
  static LeanCodec<BigInt> fin(String bound) =>
      _IntegerCodec(BigInt.zero, BigInt.parse(bound));

  static LeanCodec<List<T>> list<T>(LeanCodec<T> item) =>
      _SequenceCodec<T>(item, linked: true);

  static LeanCodec<List<T>> array<T>(LeanCodec<T> item) =>
      _SequenceCodec<T>(item, linked: false);

  /// `Option` of a type whose values are not `null`.
  static LeanCodec<T?> option<T extends Object>(LeanCodec<T> item) =>
      _OptionCodec<T>(item);

  /// `Option` of a type for which `null` is a value.
  static LeanCodec<LeanSome<T>?> nested<T>(LeanCodec<T> item) =>
      _NestedCodec<T>(item);

  static LeanCodec<LeanPair<A, B>> pair<A, B>(
    LeanCodec<A> fst,
    LeanCodec<B> snd,
  ) => _PairCodec<A, B>(fst, snd);

  static LeanCodec<LeanExcept<E, A>> except<E, A>(
    LeanCodec<E> error,
    LeanCodec<A> value,
  ) => _ExceptCodec<E, A>(error, value);

  /// A subtype without a name: the values of [item] that satisfy [proof].
  static LeanCodec<T> refined<T>(
    LeanCodec<T> item,
    LeanProof proof,
    List<(String, String)> bounds,
  ) => _RefinedCodec<T>(item, proof, bounds);
}

Schema _bounded(
  JsonSchema schema,
  Schema result,
  List<(String, String)> bounds,
) {
  for (final (name, value) in bounds) {
    result = schema.bounded(result, name, BigInt.parse(value));
  }
  return result;
}

/// A caller can implement [BigInt]. The arithmetic of the VM rejects such an object.
BigInt _genuine(BigInt value) {
  try {
    return BigInt.zero + value;
  } on ArgumentError {
    _fail('expected a BigInt of dart:core');
  }
}

/// The value of a `Nat` or an `Int`.
BigInt _number(Object? value) => switch (value) {
  final int value => BigInt.from(value),
  final BigInt value => _genuine(value),
  _ => _malformed(),
};

BigInt _parseInteger(Object? value) =>
    (value is JsonNumber ? value.integer : null) ??
    _fail('expected an integer');

/// `Nat`, `Int` and `Fin`.
final class _IntegerCodec extends LeanCodec<BigInt> {
  _IntegerCodec(this.min, this.bound) : super._();

  final BigInt? min;
  final BigInt? bound;

  BigInt _check(BigInt value) {
    final min = this.min;
    final bound = this.bound;
    if (min != null && value < min) _fail('must not be negative');
    if (bound != null && value >= bound) _fail('must be less than $bound');
    return value;
  }

  @override
  BigInt _normalize(BigInt value) => _check(_genuine(value));

  @override
  Object? _encode(BigInt value) => integer(value);

  @override
  BigInt _decode(Object? value) => _check(_number(value));

  @override
  Object? _write(BigInt value) => value;

  @override
  BigInt _parse(Object? value) => _check(_parseInteger(value));

  @override
  Schema _schema(JsonSchema schema) {
    final result = schema.integer(min: min);
    final bound = this.bound;
    return bound == null
        ? result
        : schema.bounded(result, 'exclusiveMaximum', bound);
  }
}

/// `UInt64` and `USize`, which Lean keeps as the bits of an `int`.
final class _Uint64Codec extends LeanCodec<BigInt> {
  _Uint64Codec() : super._();

  BigInt _check(BigInt value) {
    if (value.isNegative || value.bitLength > 64) {
      _fail('must be from 0 to 2^64 - 1');
    }
    return value;
  }

  @override
  BigInt _normalize(BigInt value) => _check(_genuine(value));

  @override
  Object? _encode(BigInt value) => value.toSigned(64).toInt();

  @override
  BigInt _decode(Object? value) => BigInt.from(_word(value)).toUnsigned(64);

  @override
  Object? _write(BigInt value) => value;

  @override
  BigInt _parse(Object? value) => _check(_parseInteger(value));

  @override
  Schema _schema(JsonSchema schema) => schema.word(64, signed: false);
}

/// The other integers of a fixed width, which Lean keeps as zero-extended bits.
final class _WordCodec extends LeanCodec<int> {
  _WordCodec(this.bits, {required this.signed}) : super._();

  final int bits;
  final bool signed;

  int _signed(int value) => value << (64 - bits) >> (64 - bits);

  int _bits(int value) => bits == 64 ? value : value & ((1 << bits) - 1);

  @override
  int _normalize(int value) {
    if ((signed ? _signed(value) : _bits(value)) != value) {
      _fail('out of the range of ${signed ? 'Int' : 'UInt'}$bits');
    }
    return value;
  }

  @override
  Object? _encode(int value) => _bits(value);

  @override
  int _decode(Object? value) {
    final word = _word(value);
    if (_bits(word) != word) _malformed();
    return signed ? _signed(word) : word;
  }

  @override
  Object? _write(int value) => value;

  @override
  int _parse(Object? value) {
    final result = _parseInteger(value);
    if (!result.isValidInt) {
      _fail('out of the range of ${signed ? 'Int' : 'UInt'}$bits');
    }
    return _normalize(result.toInt());
  }

  @override
  Schema _schema(JsonSchema schema) => schema.word(bits, signed: signed);
}

final class _BoolCodec extends LeanCodec<bool> {
  _BoolCodec() : super._();

  @override
  bool _normalize(bool value) => value;

  @override
  Object? _encode(bool value) => value ? 1 : 0;

  @override
  bool _decode(Object? value) => switch (value) {
    0 => false,
    1 => true,
    _ => _malformed(),
  };

  @override
  Object? _write(bool value) => value;

  @override
  bool _parse(Object? value) =>
      value is bool ? value : _fail('expected a boolean');

  @override
  Schema _schema(JsonSchema schema) => schema.boolean();
}

String _parseText(Object? value) =>
    value is String ? value : _fail('expected a string');

final class _StringCodec extends LeanCodec<String> {
  _StringCodec() : super._();

  @override
  String _normalize(String value) {
    validateScalarString(value, '');
    return value;
  }

  @override
  Object? _encode(String value) => leanString(value);

  @override
  String _decode(Object? value) =>
      value is LeanString ? dartString(value) : _malformed();

  @override
  Object? _write(String value) => value;

  @override
  String _parse(Object? value) => _parseText(value);

  @override
  Schema _schema(JsonSchema schema) => schema.string();
}

final class _CharCodec extends LeanCodec<LeanChar> {
  _CharCodec() : super._();

  @override
  LeanChar _normalize(LeanChar value) => value;

  @override
  Object? _encode(LeanChar value) => value.codePoint;

  @override
  LeanChar _decode(Object? value) {
    final code = _word(value);
    if (code < 0 || code > 0x10FFFF || code & ~0x7FF == 0xD800) _malformed();
    return LeanChar(code);
  }

  @override
  Object? _write(LeanChar value) => value.toString();

  @override
  LeanChar _parse(Object? value) {
    final runes = _parseText(value).runes.toList();
    if (runes.length != 1) _fail('expected exactly one character');
    return LeanChar(runes.single);
  }

  @override
  Schema _schema(JsonSchema schema) => schema.char();
}

/// The nearest `Float32` of the text of a number. Rounding first to a `double` rounds twice, which
/// matters when that `double` is halfway between two `Float32` values.
double parseSingle(String text) {
  final near = double.parse(text);
  final result = single(near);
  if (near == result || !near.isFinite) return result;
  final low = result.abs() < near.abs();
  final size = near.abs();
  // The two neighbors of the size, and 2^128 in place of the infinity.
  final bits = ByteData(4)..setFloat32(0, result.abs());
  final other = ByteData(4)..setUint32(0, bits.getUint32(0) + (low ? 1 : -1));
  double finite(double x) => x.isFinite ? x : 3.402823669209385e38;
  final below = low ? result.abs() : other.getFloat32(0);
  final above = low ? other.getFloat32(0) : result.abs();
  if (size != (below + finite(above)) / 2) return result;
  final order = _compareDecimal(text, size);
  if (order == 0) return result;
  final rounded = order < 0 ? below : above;
  return near.isNegative ? -rounded : rounded;
}

/// Compares the size of the number [text] with the positive [value], exactly.
int _compareDecimal(String text, double value) {
  final size = text.startsWith('-') ? text.substring(1) : text;
  final parts = size.toLowerCase().split('e');
  final point = parts[0].indexOf('.');
  final digits = BigInt.parse(parts[0].replaceFirst('.', ''));
  final scale =
      (parts.length > 1 ? int.parse(parts[1]) : 0) -
      (point < 0 ? 0 : parts[0].length - point - 1);
  final bits = (ByteData(8)..setFloat64(0, value)).getInt64(0);
  // The value is halfway between two Float32 values, so it is a normal double.
  final significand = BigInt.from(bits & 0xfffffffffffff | 0x10000000000000);
  final exponent = (bits >> 52) - 1075;
  var left = digits;
  var right = significand;
  if (scale < 0) {
    right *= BigInt.from(10).pow(-scale);
  } else {
    left *= BigInt.from(10).pow(scale);
  }
  if (exponent < 0) {
    left <<= -exponent;
  } else {
    right <<= exponent;
  }
  return left.compareTo(right);
}

/// `Float` and `Float32`. Both are a [double].
final class _FloatCodec extends LeanCodec<double> {
  _FloatCodec(this.bits) : super._();

  final int bits;

  @override
  double _normalize(double value) => bits == 32 ? single(value) : value;

  @override
  Object? _encode(double value) => value;

  @override
  double _decode(Object? value) =>
      value is double && (bits == 64 || value.isNaN || single(value) == value)
      ? value
      : _malformed();

  @override
  Object? _write(double value) => value.isFinite
      ? value
      : _fail('JSON has no number for a non-finite value');

  @override
  double _parse(Object? value) {
    if (value is! JsonNumber) _fail('expected a number');
    final result = bits == 32 ? parseSingle(value.raw) : value.toDouble();
    if (!result.isFinite) {
      _fail('out of the range of ${bits == 32 ? 'Float32' : 'Float'}');
    }
    return result;
  }

  @override
  Schema _schema(JsonSchema schema) => schema.floating(bits);
}

final class _UnitCodec extends LeanCodec<LeanUnit> {
  _UnitCodec() : super._();

  @override
  LeanUnit _normalize(LeanUnit value) => value;

  @override
  Object? _encode(LeanUnit value) => 0;

  @override
  LeanUnit _decode(Object? value) => value == 0 ? LeanUnit.unit : _malformed();

  @override
  Object? _write(LeanUnit value) => null;

  @override
  LeanUnit _parse(Object? value) =>
      value == null ? LeanUnit.unit : _fail('expected null');

  @override
  Schema _schema(JsonSchema schema) => schema.unit();
}

final class _BytesCodec extends LeanCodec<LeanBytes> {
  _BytesCodec() : super._();

  @override
  LeanBytes _normalize(LeanBytes value) => value;

  @override
  Object? _encode(LeanBytes value) => rt.LeanByteArray(value.asUint8List());

  @override
  LeanBytes _decode(Object? value) => value is rt.LeanByteArray
      ? LeanBytes.fromList(value.bytes)
      : _malformed();

  @override
  Object? _write(LeanBytes value) => value.toBase64();

  @override
  LeanBytes _parse(Object? value) =>
      LeanBytes.fromList(decodeBase64Strict(_parseText(value), ''));

  @override
  Schema _schema(JsonSchema schema) => schema.bytes();
}

/// `List` and `Array`.
final class _SequenceCodec<T> extends LeanCodec<List<T>> {
  _SequenceCodec(this.item, {required this.linked}) : super._();

  final LeanCodec<T> item;

  /// Whether the Lean value is a `List`.
  final bool linked;

  @override
  List<T> _normalize(List<T> value) => _items(value, item._normalize);

  @override
  Object? _encode(List<T> value) {
    if (!linked) return rt.LeanArray([for (final x in value) item._encode(x)]);
    Object? result = 0;
    for (final x in value.reversed) {
      result = LeanCtor(1, [item._encode(x), result]);
    }
    return result;
  }

  @override
  List<T> _decode(Object? value) {
    final source = linked
        ? _cells(value)
        : value is rt.LeanArray
        ? value.items
        : _malformed();
    final result = <T>[];
    // Each item is read once, as in [_items].
    while (result.length < source.length) {
      _trail.add(result.length);
      result.add(item._decode(source[result.length]));
      _trail.removeLast();
    }
    return List<T>.unmodifiable(result);
  }

  /// The items of a Lean `List`.
  static List<Object?> _cells(Object? value) {
    final result = <Object?>[];
    var rest = value;
    while (rest is LeanCtor) {
      final cell = _ctor(rest, 1, 2);
      result.add(cell.fields[0]);
      rest = cell.fields[1];
    }
    if (rest != 0) _malformed();
    return result;
  }

  @override
  Object? _seal(List<T> value) {
    if (!item._isRefined) return _encode(value);
    final items = <Object?>[];
    while (items.length < value.length) {
      _trail.add(items.length);
      items.add(item._seal(value[items.length]));
      _trail.removeLast();
    }
    if (!linked) return rt.LeanArray(items);
    Object? result = 0;
    for (final x in items.reversed) {
      result = LeanCtor(1, [x, result]);
    }
    return result;
  }

  @override
  bool _hasProofs(Set<Object> seen) => item._hasProofs(seen);

  @override
  Object? _write(List<T> value) => _items(value, item._write);

  @override
  List<T> _parse(Object? value) => value is List<Object?>
      ? _items(value, item._parse)
      : _fail('expected an array');

  @override
  Schema _schema(JsonSchema schema) => schema.array(item._schema(schema));
}

Object? _some(Object? content) => LeanCtor(1, [content]);

/// The content of the JSON of an option. The result is `null` for `none`.
Map<String, Object?>? _parseOption(Object? value) {
  if (value is Map<String, Object?> && value.isEmpty) return null;
  return _object(value, const ['value']);
}

final class _OptionCodec<T extends Object> extends LeanCodec<T?> {
  _OptionCodec(this.item) : super._();

  final LeanCodec<T> item;

  @override
  T? _normalize(T? value) =>
      value == null ? null : _inside('.value', () => item._normalize(value));

  @override
  Object? _encode(T? value) => value == null ? 0 : _some(item._encode(value));

  @override
  T? _decode(Object? value) =>
      value == 0 ? null : _decodeField('.value', item, value, 1, 0);

  @override
  Object? _seal(T? value) =>
      value == null ? 0 : _some(_sealField('.value', item, value));

  @override
  bool _hasProofs(Set<Object> seen) => item._hasProofs(seen);

  @override
  Object? _write(T? value) => <String, Object?>{
    if (value != null) 'value': _writeField('value', item, value),
  };

  @override
  T? _parse(Object? value) {
    final fields = _parseOption(value);
    return fields == null ? null : _parseField(fields, 'value', item);
  }

  @override
  Schema _schema(JsonSchema schema) => schema.option(item._schema(schema));
}

final class _NestedCodec<T> extends LeanCodec<LeanSome<T>?> {
  _NestedCodec(this.item) : super._();

  final LeanCodec<T> item;

  // Each method creates a LeanSome<T>, since a caller can pass one of a subtype.
  @override
  LeanSome<T>? _normalize(LeanSome<T>? value) => value == null
      ? null
      : LeanSome<T>(_inside('.value', () => item._normalize(value.value)));

  @override
  Object? _encode(LeanSome<T>? value) =>
      value == null ? 0 : _some(item._encode(value.value));

  @override
  LeanSome<T>? _decode(Object? value) => value == 0
      ? null
      : LeanSome<T>(_decodeField('.value', item, value, 1, 0));

  @override
  Object? _seal(LeanSome<T>? value) =>
      value == null ? 0 : _some(_sealField('.value', item, value.value));

  @override
  bool _hasProofs(Set<Object> seen) => item._hasProofs(seen);

  @override
  Object? _write(LeanSome<T>? value) => <String, Object?>{
    if (value != null) 'value': _writeField('value', item, value.value),
  };

  @override
  LeanSome<T>? _parse(Object? value) {
    final fields = _parseOption(value);
    return fields == null
        ? null
        : LeanSome<T>(_parseField(fields, 'value', item));
  }

  @override
  Schema _schema(JsonSchema schema) => schema.option(item._schema(schema));
}

final class _PairCodec<A, B> extends LeanCodec<LeanPair<A, B>> {
  _PairCodec(this.fst, this.snd) : super._();

  final LeanCodec<A> fst;
  final LeanCodec<B> snd;

  @override
  LeanPair<A, B> _normalize(LeanPair<A, B> value) => LeanPair<A, B>(
    _inside('.fst', () => fst._normalize(value.fst)),
    _inside('.snd', () => snd._normalize(value.snd)),
  );

  @override
  Object? _encode(LeanPair<A, B> value) =>
      LeanCtor(0, [fst._encode(value.fst), snd._encode(value.snd)]);

  @override
  LeanPair<A, B> _decode(Object? value) {
    return LeanPair<A, B>(
      _decodeField('.fst', fst, value, 0, 0, 2),
      _decodeField('.snd', snd, value, 0, 1, 2),
    );
  }

  @override
  Object? _seal(LeanPair<A, B> value) => LeanCtor(0, [
    _sealField('.fst', fst, value.fst),
    _sealField('.snd', snd, value.snd),
  ]);

  @override
  bool _hasProofs(Set<Object> seen) =>
      fst._hasProofs(seen) || snd._hasProofs(seen);

  @override
  Object? _write(LeanPair<A, B> value) => <String, Object?>{
    'fst': _writeField('fst', fst, value.fst),
    'snd': _writeField('snd', snd, value.snd),
  };

  @override
  LeanPair<A, B> _parse(Object? value) {
    final fields = _object(value, const ['fst', 'snd']);
    return LeanPair<A, B>(
      _parseField(fields, 'fst', fst),
      _parseField(fields, 'snd', snd),
    );
  }

  @override
  Schema _schema(JsonSchema schema) =>
      schema.pair(fst._schema(schema), snd._schema(schema));
}

final class _ExceptCodec<E, A> extends LeanCodec<LeanExcept<E, A>> {
  _ExceptCodec(this.error, this.ok) : super._();

  final LeanCodec<E> error;
  final LeanCodec<A> ok;

  @override
  LeanExcept<E, A> _normalize(LeanExcept<E, A> value) => switch (value) {
    LeanOk(value: final x) => LeanOk<E, A>(
      _inside('.value', () => ok._normalize(x)),
    ),
    LeanErr(error: final x) => LeanErr<E, A>(
      _inside('.error', () => error._normalize(x)),
    ),
  };

  @override
  Object? _encode(LeanExcept<E, A> value) => switch (value) {
    LeanOk(value: final x) => LeanCtor(1, [ok._encode(x)]),
    LeanErr(error: final x) => LeanCtor(0, [error._encode(x)]),
  };

  @override
  LeanExcept<E, A> _decode(Object? value) => value is LeanCtor && value.tag == 0
      ? LeanErr<E, A>(_decodeField('.error', error, value, 0, 0))
      : LeanOk<E, A>(_decodeField('.value', ok, value, 1, 0));

  @override
  Object? _seal(LeanExcept<E, A> value) => switch (value) {
    LeanOk(value: final x) => LeanCtor(1, [_sealField('.value', ok, x)]),
    LeanErr(error: final x) => LeanCtor(0, [_sealField('.error', error, x)]),
  };

  @override
  bool _hasProofs(Set<Object> seen) =>
      error._hasProofs(seen) || ok._hasProofs(seen);

  @override
  Object? _write(LeanExcept<E, A> value) => switch (value) {
    LeanOk(value: final x) => <String, Object?>{
      'value': _writeField('value', ok, x),
    },
    LeanErr(error: final x) => <String, Object?>{
      'error': _writeField('error', error, x),
    },
  };

  @override
  LeanExcept<E, A> _parse(Object? value) {
    if (value is Map<String, Object?> && value.containsKey('error')) {
      final fields = _object(value, const ['error']);
      return LeanErr<E, A>(_parseField(fields, 'error', error));
    }
    final fields = _object(value, const ['value']);
    return LeanOk<E, A>(_parseField(fields, 'value', ok));
  }

  @override
  Schema _schema(JsonSchema schema) =>
      schema.except(error._schema(schema), ok._schema(schema));
}

/// An invariant that a compiled `Decidable` instance checks.
final class LeanProof {
  /// [field] is the name of the proof field, or empty for a subtype without a name, and [message]
  /// the proposition. [decide] takes the values of the fields before the proof, and consumes those
  /// at the positions [owned].
  LeanProof(this.field, this.message, this.owned, this.decide);

  final String field;
  final String message;
  final List<int> owned;
  final int Function(List<Object?> values) decide;

  void _check(List<Object?> values) {
    for (final i in owned) {
      inc(values[i]);
    }
    if (decide(values) == 0) {
      throw ValidationException(field.isEmpty ? '' : '.$field', message);
    }
  }
}

final class _RefinedCodec<T> extends LeanCodec<T> {
  _RefinedCodec(this.item, this.proof, this.bounds) : super._();

  final LeanCodec<T> item;
  final LeanProof proof;
  final List<(String, String)> bounds;

  T _check(T value) {
    proof._check([item._encode(value)]);
    return value;
  }

  @override
  T _normalize(T value) => _check(item._normalize(value));

  @override
  Object? _encode(T value) => item._encode(value);

  @override
  T _decode(Object? value) => item._decode(value);

  @override
  Object? _seal(T value) {
    final result = item._seal(value);
    proof._check([result]);
    return result;
  }

  @override
  bool _hasProofs(Set<Object> seen) => true;

  @override
  Object? _write(T value) => item._write(value);

  @override
  T _parse(Object? value) => _check(item._parse(value));

  @override
  Schema _schema(JsonSchema schema) =>
      _bounded(schema, item._schema(schema), bounds);
}

/// The codec of an inductive type whose constructors have no fields.
final class LeanEnum<T extends Enum> extends LeanCodec<T> {
  /// [name] identifies the type in a schema. [names] has the name in JSON of each of [values].
  /// [onUse] throws if the generated code of the type is out of date.
  LeanEnum(this.name, this.values, this.names, {this.onUse}) : super._();

  final String name;
  final List<T> values;
  final List<String> names;
  final void Function()? onUse;

  @override
  void _use() => onUse?.call();

  @override
  T _normalize(T value) => value;

  @override
  Object? _encode(T value) => value.index;

  @override
  T _decode(Object? value) {
    _use();
    final index = _word(value);
    return index >= 0 && index < values.length ? values[index] : _malformed();
  }

  @override
  Object? _write(T value) => names[value.index];

  @override
  T _parse(Object? value) {
    _use();
    final index = names.indexOf(_parseText(value));
    return index < 0 ? _fail('unknown constructor') : values[index];
  }

  @override
  Schema _schema(JsonSchema schema) =>
      schema.named(name, () => schema.enumeration(names));
}

/// A field of a constructor.
final class LeanField<T> {
  /// [name] is the name in Lean and JSON. [offset] is the index of an object, or the byte offset of
  /// a scalar of [size] bytes. The size of an object is 0, and that of a field without a value -1.
  LeanField(this.name, this.codec, this.offset, this.size, this.bounds);

  final String name;
  final LeanCodec<T> codec;
  final int offset;
  final int size;
  final List<(String, String)> bounds;

  Object? _normalize(Object? value) =>
      _inside('.$name', () => codec._normalize(value as T));

  Object? _encode(Object? value) => codec._encode(value as T);

  Object? _seal(Object? value) => codec._seal(value as T);

  bool _hasProofs(Set<Object> seen) => codec._hasProofs(seen);

  Object? _write(Object? value) => _writeField(name, codec, value as T);

  Object? _parse(Map<String, Object?> fields) =>
      _parseField(fields, name, codec);

  Schema _schema(JsonSchema schema) =>
      _bounded(schema, codec._schema(schema), bounds);

  void _store(LeanCtor target, Object? value) {
    final at = 8 * target.fields.length + offset;
    switch (size) {
      case 0:
        target.fields[offset] = value;
      case 1:
        setUint8(target, at, value as int);
      case 2:
        setUint16(target, at, value as int);
      case 4 when value is double:
        setFloat32(target, at, value);
      case 4:
        setUint32(target, at, value as int);
      case 8 when value is double:
        setFloat64(target, at, value);
      case 8:
        setUint64(target, at, value as int);
    }
  }

  Object? _load(LeanCtor source) {
    final at = 8 * source.fields.length + offset;
    final floating = codec is LeanCodec<double>;
    return switch (size) {
      0 => source.fields[offset],
      1 => getUint8(source, at),
      2 => getUint16(source, at),
      4 => floating ? getFloat32(source, at) : getUint32(source, at),
      8 => floating ? getFloat64(source, at) : getUint64(source, at),
      _ => 0,
    };
  }
}

/// A constructor and the class of its values.
final class LeanVariant<T extends LeanData> {
  /// [name] is the name in JSON. The Lean value has [objects] objects and [scalars] bytes, or it is
  /// the value of the field [trivial] unless that is -1. The last argument creates a value of checked
  /// fields.
  LeanVariant(
    this.shape,
    this.name,
    this.objects,
    this.scalars,
    this.trivial,
    this.fields,
    this.proofs,
    this._make,
  );

  final Type shape;
  final String name;
  final int objects;
  final int scalars;
  final int trivial;
  final List<LeanField<Object?>> fields;
  final List<LeanProof> proofs;
  // Private, since it creates a value without a check.
  final T Function(List<Object?> fields) _make;

  late final List<String> _names = [for (final f in fields) f.name];

  /// The step in a path from the value to the object with the fields.
  String _prefix = '';
  late final List<String> _steps = [
    for (final f in fields) '$_prefix.${f.name}',
  ];

  List<Object?> _prove(List<Object?> values) {
    if (proofs.isEmpty) return values;
    final encoded = [
      for (var i = 0; i < fields.length; i++) fields[i]._encode(values[i]),
    ];
    for (final proof in proofs) {
      proof._check(encoded);
    }
    return values;
  }

  List<Object?> _check(List<Object?> arguments) => _prove([
    for (var i = 0; i < fields.length; i++) fields[i]._normalize(arguments[i]),
  ]);

  Object? _encode(T value, int tag) {
    final content = value.$fields;
    if (trivial >= 0) return fields[trivial]._encode(content[trivial]);
    if (objects == 0 && scalars == 0) return tag;
    return _build(tag, [
      for (var i = 0; i < fields.length; i++) fields[i]._encode(content[i]),
    ]);
  }

  /// The Lean value with the encoded fields [values].
  Object? _build(int tag, List<Object?> values) {
    if (trivial >= 0) return values[trivial];
    if (objects == 0 && scalars == 0) return tag;
    final result = LeanCtor(tag, List<Object?>.filled(objects, 0), scalars);
    for (var i = 0; i < fields.length; i++) {
      fields[i]._store(result, values[i]);
    }
    return result;
  }

  Object? _seal(T value, int tag) {
    final content = value.$fields;
    final values = [...content];
    for (var i = 0; i < values.length; i++) {
      _trail.add(_steps[i]);
      values[i] = fields[i]._seal(values[i]);
      _trail.removeLast();
    }
    _trail.add(_prefix);
    for (final proof in proofs) {
      proof._check(values);
    }
    _trail.removeLast();
    return _build(tag, values);
  }

  bool _hasProofs(Set<Object> seen) =>
      proofs.isNotEmpty || fields.any((field) => field._hasProofs(seen));

  /// The Lean values of the fields.
  List<Object?> _load(Object? value, int tag) {
    LeanCtor? source;
    if (trivial < 0) {
      if (objects > 0 || scalars > 0) {
        source = _ctor(value, tag, objects, scalars);
      } else if (value != tag) {
        _malformed();
      }
    }
    return [
      for (final (i, field) in fields.indexed)
        i == trivial
            ? value
            : source == null
            ? 0
            : field._load(source),
    ];
  }

  T _decode(Object? value, int tag) {
    final values = _load(value, tag);
    for (var i = 0; i < values.length; i++) {
      _trail.add(_steps[i]);
      values[i] = fields[i].codec._decode(values[i]);
      _trail.removeLast();
    }
    return _make(values);
  }

  Map<String, Object?> _write(T value) {
    final content = value.$fields;
    return {
      for (var i = 0; i < fields.length; i++)
        fields[i].name: fields[i]._write(content[i]),
    };
  }

  T _parse(Object? value) {
    final object = _object(value, _names);
    return _make(_prove([for (final field in fields) field._parse(object)]));
  }

  Map<String, Schema> _schemas(JsonSchema schema) => {
    for (final field in fields) field.name: field._schema(schema),
  };
}

/// The codec of a structure, or of an inductive type if [sum].
final class LeanType<T extends LeanData> extends LeanCodec<T> {
  /// [name] identifies the type in a schema. [describe] gives the constructors in the order of
  /// Lean. It runs at the first use, so that types can refer to each other.
  /// [onUse] throws if the generated code of the type is out of date.
  LeanType(this.name, this.describe, {required this.sum, this.onUse})
    : super._();

  final String name;
  final bool sum;
  final List<LeanVariant<T>> Function() describe;
  final void Function()? onUse;

  @override
  void _use() => onUse?.call();

  late final List<LeanVariant<T>> _variants = [
    for (final variant in describe()) variant.._prefix = _step,
  ];
  late final Map<Type, int> _tags = {
    for (final (i, variant) in _variants.indexed) variant.shape: i,
  };

  /// The fields of an inductive type are inside of the key `fields`.
  String get _step => sum ? '.fields' : '';

  /// Checks the arguments of the constructor with the index [tag], and returns the values of the
  /// fields. The same values are in the lists that never change after the check.
  List<Object?> construct(int tag, List<Object?> arguments) {
    vm64Ready;
    return _inside(
      r'$',
      () => _inside(_step, () => _variants[tag]._check(arguments)),
    );
  }

  int _tag(T value) => _tags[value.$shape] ?? _fail('unknown constructor');

  /// The constructor checked and copied the content of [value], and no other class can extend T.
  @override
  T _normalize(T value) => value;

  @override
  Object? _encode(T value) {
    final tag = _tag(value);
    return _variants[tag]._encode(value, tag);
  }

  @override
  T _decode(Object? value) {
    _use();
    final index = _variants.length == 1
        ? 0
        : value is LeanCtor
        ? value.tag
        : _word(value);
    if (index < 0 || index >= _variants.length) _malformed();
    return _variants[index]._decode(value, index);
  }

  @override
  Object? _seal(T value) {
    if (!_isRefined) return _encode(value);
    final tag = _tag(value);
    return _variants[tag]._seal(value, tag);
  }

  @override
  bool _hasProofs(Set<Object> seen) =>
      seen.add(this) && _variants.any((variant) => variant._hasProofs(seen));

  @override
  Object? _write(T value) {
    final variant = _variants[_tag(value)];
    if (!sum) return variant._write(value);
    return <String, Object?>{
      'ctor': variant.name,
      'fields': _inside('.fields', () => variant._write(value)),
    };
  }

  @override
  T _parse(Object? value) {
    _use();
    if (!sum) return _variants.single._parse(value);
    final object = _object(value, const ['ctor', 'fields']);
    final name = _inside('.ctor', () => _parseText(object['ctor']));
    for (final variant in _variants) {
      if (variant.name == name) {
        return _inside('.fields', () => variant._parse(object['fields']));
      }
    }
    throw const ValidationException('.ctor', 'unknown constructor');
  }

  @override
  Schema _schema(JsonSchema schema) => schema.named(
    name,
    () => sum
        ? schema.oneOf([
            for (final variant in _variants)
              schema.variant(variant.name, variant._schemas(schema)),
          ])
        : schema.object(_variants.single._schemas(schema)),
  );

  /// The text of a value, for messages.
  String text(String type, T value) {
    final variant = _variants[_tag(value)];
    final content = value.$fields;
    if (content.isEmpty) return type;
    final fields = [
      for (final (i, name) in variant._names.indexed) '$name: ${content[i]}',
    ];
    return '$type(${fields.join(', ')})';
  }
}
