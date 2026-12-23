import 'dart:io';
import 'dart:math';
import 'dart:typed_data';

import 'package:leanfran/leanfran.dart';
import 'package:leanfran/rt.dart' hide LeanBytes;

/// Checks the public types, the rounding of `Float32`, and the files of an IO scope. SEED and CASES change the
/// random numbers.
const int seed = int.fromEnvironment('SEED', defaultValue: 1);
const int cases = int.fromEnvironment('CASES', defaultValue: 20000);

int checks = 0;

void expect(Object? found, Object? expected, String label) {
  checks++;
  if (!Lean.deepEquals(found, expected)) {
    throw StateError('$label: found $found, expected $expected');
  }
}

void expectThrows<E>(void Function() call, String label) {
  checks++;
  try {
    call();
  } catch (e) {
    if (e is E) return;
    rethrow;
  }
  throw StateError('$label: expected $E');
}

double single(int bits) => (ByteData(4)..setUint32(0, bits)).getFloat32(0);

/// The exact decimal text of a finite positive double.
String exact(double value) {
  final bits = (ByteData(8)..setFloat64(0, value)).getInt64(0);
  final exponent = (bits >> 52) - 1075;
  final significand = BigInt.from(bits & 0xfffffffffffff | 1 << 52);
  if (exponent >= 0) return '${significand << exponent}.0';
  final scale = -exponent;
  final digits = '${significand * BigInt.from(5).pow(scale)}'.padLeft(
    scale + 1,
    '0',
  );
  final point = digits.length - scale;
  final fraction = digits.substring(point).replaceFirst(RegExp(r'0+$'), '');
  return '${digits.substring(0, point)}.${fraction.isEmpty ? '0' : fraction}';
}

/// The numbers next to the middle of two neighbors, which the rounding of a double cannot tell apart.
void rounding() {
  final random = Random(seed);
  for (var i = 0; i < cases; i++) {
    // From the least positive value to the last pair of finite ones.
    final low = switch (i) {
      0 => 1,
      1 => 0x7fffff,
      2 => 0x7f7ffffe,
      _ => 1 + random.nextInt(0x7f7ffffe),
    };
    final below = single(low);
    final above = single(low + 1);
    final middle = exact((below + above) / 2);
    final even = low.isEven ? below : above;
    // The digits before the last one stay, so the change is smaller than the distance of two doubles.
    final less = '${middle.substring(0, middle.length - 1)}4999';
    final cases = middle.endsWith('5')
        ? [(middle, even), ('${middle}001', above), (less, below)]
        : [(middle, even), ('${middle}001', above)];
    for (final (text, expected) in cases) {
      expect(parseSingle(text), expected, text);
      expect(parseSingle('-$text'), -expected, '-$text');
    }
  }
  const infinity = double.infinity;
  final limit = '${(BigInt.one << 128) - (BigInt.one << 103)}';
  for (final (text, expected) in [
    (limit, infinity),
    ('$limit.001', infinity),
    ('${BigInt.parse(limit) - BigInt.one}.999', 3.4028234663852886e38),
    ('1e39', infinity),
    ('1e-400', 0.0),
    ('-1e-400', -0.0),
    ('7.00649232162408535461864791644958065640130970938257885878534e-46', 0.0),
    (
      '7.00649232162408535461864791644958065640130970938257885878535e-46',
      1.401298464324817e-45,
    ),
    ('1.00000005960464477540E+0', 1.0000001192092896),
    ('0.100000005960464477540e1', 1.0000001192092896),
  ]) {
    expect(parseSingle(text), expected, text);
  }
}

void equality() {
  final nan = (ByteData(8)..setInt64(0, 0x7ff8000000000001)).getFloat64(0);
  final values = <Object?>[
    null,
    0,
    0.0,
    -0.0,
    double.nan,
    '',
    false,
    LeanUnit.unit,
    LeanChar(0),
    LeanBytes.fromList([0]),
    const LeanSome<Object?>(null),
    const LeanSome<Object?>(LeanSome<Object?>(null)),
    const LeanPair<Object?, Object?>(null, null),
    const LeanOk<Object?, Object?>(null),
    const LeanErr<Object?, Object?>(null),
    BigInt.zero,
    <Object?>[],
    <Object?>[null],
    <Object?>[<Object?>[]],
    <Object?>[null, null],
  ];
  for (final (i, x) in values.indexed) {
    for (final (j, y) in values.indexed) {
      expect(Lean.deepEquals(x, y), i == j, '$x and $y');
    }
  }
  expect(nan, double.nan, 'two NaN');
  expect(Lean.deepHash(nan), Lean.deepHash(double.nan), 'the hash of a NaN');
  // The type arguments and the kind of a list make no difference.
  final typed = LeanSome<List<int>>(List.unmodifiable([1]));
  const untyped = LeanSome<List<Object?>>([1]);
  expect(typed, untyped, 'the type of a list');
  expect(typed.hashCode, untyped.hashCode, 'the hash of a list');
}

/// The JSON of each codec of the runtime reads back, and a value of another codec does not.
void codecs() {
  void check<T>(LeanCodec<T> codec, T value, String json) {
    expect(codec.toJson(value), json, 'the JSON of $value');
    expect(codec.fromJson(json), value, json);
    expect(codec.take(codec.box(value, r'$')), value, 'the value $value');
  }

  final nat = LeanCodec.option(LeanCodec.nat);
  check(nat, null, '{}');
  check(nat, BigInt.one, '{"value":1}');
  check(LeanCodec.nested(nat), const LeanSome(null), '{"value":{}}');
  check(LeanCodec.unit, LeanUnit.unit, 'null');
  check(LeanCodec.char, LeanChar(0x1f34e), '"🍎"');
  check(LeanCodec.float32, 0.10000000149011612, '0.10000000149011612');
  check(LeanCodec.fin('5'), BigInt.from(4), '4');
  final list = LeanCodec.list(LeanCodec.uint8);
  check(list, [1, 2], '[1,2]');
  check(
    LeanCodec.pair(list, LeanCodec.bool_),
    const LeanPair([3], true),
    '{"fst":[3],"snd":true}',
  );
  final except = LeanCodec.except(LeanCodec.string, LeanCodec.int64);
  check(except, const LeanOk<String, int>(-1), '{"value":-1}');
  check(except, const LeanErr<String, int>('e'), '{"error":"e"}');
  for (final codec in <LeanCodec<Object?>>[
    LeanCodec.fin('0'),
    LeanCodec.uint64,
    list,
    except,
    LeanCodec.string,
  ]) {
    for (final json in ['true', '0.5', '-1', '{}', '[""]', '{"value":""}']) {
      expectThrows<ValidationException>(() => codec.fromJson(json), json);
    }
  }
}

/// A scope closes its files after a result and after an exception, the last one first.
void scopes() {
  final order = <String>[];
  LeanHandle open(String name) => LeanHandle(_Recorded(name, order));
  ioScope(() {
    open('a');
    ioScope(() => open('b'));
    expect(order, <String>[], 'the inner scope');
    open('c').close();
    expect(order, ['c'], 'a file that the code closes');
  });
  expect(order, ['c', 'b', 'a'], 'the outer scope');
  order.clear();
  expectThrows<StateError>(
    () => ioScope<void>(() {
      open('a');
      open('b');
      throw StateError('expected');
    }),
    'an exception',
  );
  expect(order, ['b', 'a'], 'the files after an exception');
  order.clear();
  open('a');
  ioScope(() => open('b'));
  expect(order, ['b'], 'a file from outside of the scope');
}

final class _Recorded implements RandomAccessFile {
  _Recorded(this.path, this.order);

  @override
  final String path;
  final List<String> order;

  @override
  void closeSync() => order.add(path);

  @override
  Object? noSuchMethod(Invocation invocation) => null;
}

void main() {
  rounding();
  equality();
  codecs();
  scopes();
  print('codec_test.dart: $checks checks, seed $seed');
}
