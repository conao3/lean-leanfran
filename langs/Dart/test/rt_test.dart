import 'dart:io';
import 'dart:math';
import 'dart:typed_data';

import 'package:leanfran/leanfran.dart' show LeanIOException;
import 'package:leanfran/rt.dart';

/// Compares the runtime with exact arithmetic on random numbers. SEED and CASES change them.
const int seed = int.fromEnvironment('SEED', defaultValue: 1);
const int cases = int.fromEnvironment('CASES', defaultValue: 100000);

final Random random = Random(seed);
final BigInt two64 = BigInt.one << 64;

int checks = 0;

void expect(Object? found, Object? expected, String Function() label) {
  checks++;
  if (found != expected || found.runtimeType != expected.runtimeType) {
    throw StateError('${label()}: found $found, expected $expected');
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

const List<int> edges = [
  0,
  1,
  2,
  3,
  -1,
  -2,
  -3,
  0x7fffffff,
  0x80000000,
  0xffffffff,
  0x100000000,
  0x7fffffffffffffff,
  0x7ffffffffffffffe,
  -0x8000000000000000,
  -0x7fffffffffffffff,
];

/// 64 bits with a random number of leading zeros or ones, or an edge.
int word() {
  if (random.nextInt(8) == 0) return edges[random.nextInt(edges.length)];
  final bits = random.nextInt(1 << 32) << 32 | random.nextInt(1 << 32);
  final shift = random.nextInt(64);
  return random.nextBool() ? bits >> shift : bits >>> shift;
}

/// A number of at most 192 bits, often next to the limits of `int`.
BigInt integerValue() {
  final x = BigInt.from(word());
  return switch (random.nextInt(4)) {
    0 => x * BigInt.from(word()) + BigInt.from(word()),
    1 => (x << random.nextInt(128)) + BigInt.from(random.nextInt(3) - 1),
    _ => x,
  };
}

BigInt unsigned(int x) => BigInt.from(x).toUnsigned(64);

void testWords() {
  for (var i = 0; i < cases; i++) {
    final a = word();
    final b = word();
    String label() => '$a, $b';
    final x = unsigned(a);
    final y = unsigned(b);
    int bits(BigInt n) => n.toSigned(64).toInt();
    final zero = b == 0;
    expect(udiv(a, b), zero ? 0 : bits(x ~/ y), label);
    expect(umod(a, b), zero ? a : bits(x % y), label);
    expect(unsignedLess(a, b), x < y, label);
    expect(big(unsignedNumber(a)), x, label);
    expect(lowBits(integer(x)), a, label);
    final p = BigInt.from(a);
    final q = BigInt.from(b);
    expect(lean_int64_div(a, b), zero ? 0 : bits(p ~/ q), label);
    expect(lean_int64_mod(a, b), zero ? a : bits(p.remainder(q)), label);
    final count = b & 63;
    expect(lean_uint64_shift_left(a, b), bits(x << count), label);
    expect(lean_uint64_shift_right(a, b), bits(x >> count), label);
    expect(lean_int64_shift_right(a, b), bits(p >> count), label);
    expect(lean_uint64_log2(a), a == 0 ? 0 : x.bitLength - 1, label);
    // The narrow words are zero-extended.
    final s = p.toSigned(8);
    final t = q.toSigned(8);
    final none = t == BigInt.zero;
    int low(BigInt n) => n.toUnsigned(8).toInt();
    final c = a & 0xff;
    final d = b & 0xff;
    expect(lean_int8_div(c, d), none ? 0 : low(s ~/ t), label);
    expect(lean_int8_mod(c, d), none ? c : low(s.remainder(t)), label);
    expect(lean_int8_mul(c, d), low(s * t), label);
    expect(lean_int8_shift_left(c, d), low(s << (d & 7)), label);
    expect(lean_int8_shift_right(c, d), low(s >> (d & 7)), label);
    expect(lean_int8_dec_lt(c, d), s < t ? 1 : 0, label);
  }
}

void testIntegers() {
  for (var i = 0; i < cases; i++) {
    final x = integerValue();
    final y = integerValue();
    final a = integer(x);
    final b = integer(y);
    String label() => '$x, $y';
    Object? value(BigInt n) => integer(n);
    final zero = y == BigInt.zero;
    expect(a is int, x.isValidInt, label);
    expect(lean_int_add(a, b), value(x + y), label);
    expect(lean_int_sub(a, b), value(x - y), label);
    expect(lean_int_mul(a, b), value(x * y), label);
    expect(lean_int_neg(a), value(-x), label);
    expect(lean_int_div(a, b), zero ? 0 : value(x ~/ y), label);
    expect(lean_int_mod(a, b), zero ? a : value(x.remainder(y)), label);
    // The remainder is in [0, |y|), which decides the quotient.
    final quotient = big(lean_int_ediv(a, b));
    final rest = big(lean_int_emod(a, b));
    expect(quotient * y + rest, x, label);
    expect(zero ? rest == x : !rest.isNegative && rest < y.abs(), true, label);
    expect(lean_int_dec_eq(a, b), x == y ? 1 : 0, label);
    expect(lean_int_dec_le(a, b), x <= y ? 1 : 0, label);
    expect(lean_int_dec_lt(a, b), x < y ? 1 : 0, label);

    final m = x.abs();
    final n = y.abs();
    final p = lean_nat_abs(a);
    final q = lean_nat_abs(b);
    expect(p, value(m), label);
    expect(lean_nat_add(p, q), value(m + n), label);
    expect(lean_nat_sub(p, q), m < n ? 0 : value(m - n), label);
    expect(lean_nat_mul(p, q), value(m * n), label);
    expect(lean_nat_div(p, q), zero ? 0 : value(m ~/ n), label);
    expect(lean_nat_mod(p, q), zero ? p : value(m % n), label);
    expect(lean_nat_land(p, q), value(m & n), label);
    expect(lean_nat_lor(p, q), value(m | n), label);
    expect(lean_nat_lxor(p, q), value(m ^ n), label);
    expect(lean_nat_gcd(p, q), value(m.gcd(n)), label);
    final shift = random.nextInt(140);
    expect(lean_nat_shiftl(p, shift), value(m << shift), label);
    expect(lean_nat_shiftr(p, shift), value(m >> shift), label);
  }
}

/// The bits of the nearest `Float32` of a number, from a comparison of the exact distances.
int nearestSingle(BigInt n) {
  final x = n.abs();
  final sign = n.isNegative ? 0x80000000 : 0;
  if (x == BigInt.zero) return 0;
  // The value of the bits: a Float32 of 1 or more with these numbers of bits is an integer or exact.
  BigInt value(int bits) {
    final exponent = (bits >> 23) - 150;
    final significand = BigInt.from(bits & 0x7fffff | 0x800000);
    // The scale 2^23 keeps the values below 2^23 integral.
    return significand << (exponent + 23);
  }

  final scaled = x << 23;
  var low = 127 << 23;
  // One more exponent stands for infinity, which is 2^128 here.
  var high = 255 << 23;
  if (scaled >= value(high)) return sign | high;
  while (high - low > 1) {
    final middle = (low + high) >> 1;
    if (value(middle) <= scaled) {
      low = middle;
    } else {
      high = middle;
    }
  }
  final below = scaled - value(low);
  final above = value(high) - scaled;
  final order = below.compareTo(above);
  return sign | (order < 0 || order == 0 && low.isEven ? low : high);
}

void testSingles() {
  int bits(double x) => lean_float32_to_bits(x);
  for (final text in [
    '9223372586610589697',
    '${unsigned(0x8000017FFFFFFC00)}',
  ]) {
    final n = lowBits(number(text));
    expect(bits(lean_uint64_to_float32(n)), 0x5f000001, () => text);
    expect(bits(lean_usize_to_float32(n)), 0x5f000001, () => text);
  }
  for (var i = 0; i < cases; i++) {
    var a = word();
    if (i.isEven) {
      // A number next to the middle of two values.
      final width = 25 + random.nextInt(39);
      final top = (random.nextInt(1 << 23) | 1 << 23) << 1 | 1;
      a = (top << (width - 25)) + random.nextInt(3) - 1;
      if (random.nextBool()) a = -a;
    }
    expect(
      bits(lean_uint64_to_float32(a)),
      nearestSingle(unsigned(a)),
      () => 'unsigned $a',
    );
    expect(
      bits(lean_int64_to_float32(a)),
      nearestSingle(BigInt.from(a)),
      () => 'signed $a',
    );
    final wide = BigInt.from(a) << random.nextInt(80);
    expect(bits(integerToSingle(wide)), nearestSingle(wide), () => '$wide');
    expect(
      lean_uint64_to_float(a),
      double.parse('${unsigned(a)}'),
      () => 'unsigned $a',
    );
  }
}

void testFloats() {
  for (var i = 0; i < cases; i++) {
    final x = lean_float_of_bits(word() ^ word());
    if (!x.isFinite || x == 0) continue;
    String label() => '$x';
    final (significand, exponent) = splitFloat(x);
    expect(significand.abs() >= 0.5 && significand.abs() < 1, true, label);
    expect(scaleFloat(significand, exponent), x, label);
    if (x.abs() < 1e15 && x.abs() > 1e-3) {
      final text = formatFloat(x);
      expect(
        (double.parse(text) - x).abs() <= 5.0000001e-7 + x.abs() * 2.3e-16,
        true,
        label,
      );
    }
  }
  const texts = [
    (0.0, '0.000000'),
    (0.5e-6, '0.000000'),
    (1.5e-6, '0.000002'),
    (0.0078125, '0.007812'),
    (0.0234375, '0.023438'),
    (1e21, '1000000000000000000000.000000'),
    (1e22, '10000000000000000000000.000000'),
    (-1.5, '-1.500000'),
    (double.infinity, 'inf'),
    (double.negativeInfinity, '-inf'),
  ];
  for (final (x, text) in texts) {
    expect(formatFloat(x), text, () => '$x');
  }
  expect(formatFloat(-0.0), '-0.000000', () => '-0.0');
  expect(formatFloat(double.nan), 'NaN', () => 'NaN');
  expect(splitFloat(5e-324), (0.5, -1073), () => 'the least number');
  expect(lean_float_to_bits(-double.nan), 0x7ff8000000000000, () => 'NaN');
  expect(lean_float32_to_bits(-double.nan), 0x7fc00000, () => 'NaN');
  expect(lean_float_to_bits(-0.0), -0x8000000000000000, () => '-0.0');
  expect(lean_float32_to_bits(-0.0), 0x80000000, () => '-0.0');
  bool negative(double x) => x.isNegative;
  expect(negative(lean_float_scaleb(-0.0, 0x7fffffff)), true, () => 'limit');
  expect(negative(lean_float_scaleb(-0.0, 0x80000000)), false, () => 'above');
  expect(negative(lean_float_scaleb(-0.0, -0x80000000)), true, () => 'limit');
  expect(lean_float_scaleb(double.nan, -0x80000001), 0.0, () => 'below');
}

void testStrings() {
  const runes = [0, 0x41, 0x7f, 0x80, 0x7ff, 0x800, 0xfeff, 0xffff, 0x10000];
  for (var i = 0; i < cases ~/ 100; i++) {
    final text = [
      for (var k = random.nextInt(9); k > 0; k--)
        runes[random.nextInt(runes.length)],
    ];
    final source = String.fromCharCodes(text);
    final s = leanString(source) as LeanString;
    expect(s.length, text.length, () => source);
    expect(dartString(s), source, () => source);
    Object? position = 0;
    for (final rune in text) {
      expect(lean_string_utf8_get(s, position), rune, () => source);
      final next = lean_string_utf8_next(s, position);
      expect(lean_string_utf8_prev(s, next), position, () => source);
      position = next;
    }
    expect(position, s.size, () => source);
  }
  final wide = leanString('猫');
  expect(lean_string_utf8_get(wide, 1), 0x41, () => 'inside a character');
  expect(lean_string_utf8_next(wide, 1), 2, () => 'inside a character');
  final s = leanString('a');
  expect(dartString(lean_string_append(inc(s), s)), 'aa', () => 'itself');
  expect(dartString(s), 'a', () => 'a shared string');
}

/// The code of a closure that adds up its three arguments.
Object? sum(List<Object?> args) =>
    lean_nat_add(lean_nat_add(args[0], args[1]), args[2]);

void testObjects() {
  final shared = LeanArray([1]);
  inc(shared);
  final copy = lean_array_push(shared, 2) as LeanArray;
  expect(identical(copy, shared), false, () => 'a push copies a shared array');
  expect(shared.items.length, 1, () => 'the shared array');
  expect(shared.rc, 1, () => 'the count of the shared array');

  final cell = LeanCtor(1, [leanString('test')], 8);
  setUint64(cell, 8, 7);
  final again = reuse(reset(cell, 1), 2, [3], 8);
  expect(identical(again, cell), true, () => 'reuse');
  expect(getUint64(again, 8), 0, () => 'reuse clears the scalar fields');
  inc(again);
  final other = reuse(reset(again, 1), 4, [3], 8);
  expect(identical(other, again), false, () => 'reuse of a shared object');

  final partial = apply(LeanClosure(sum, 3, []), [1, 2]);
  inc(partial);
  expect(apply(partial, [3]), 6, () => 'the first call');
  expect(apply(partial, [4]), 7, () => 'the second call');

  final constant = persistent(LeanArray([1])) as LeanArray;
  final changed = lean_array_fset(constant, 0, 5) as LeanArray;
  expect(constant.items[0], 1, () => 'a persistent array');
  expect(changed.items[0], 5, () => 'the copy of a persistent array');

  final thunk = LeanThunk(LeanClosure(fails, 1, []), forced: false);
  for (var i = 0; i < 2; i++) {
    expectThrows<LeanPanicException>(thunk.force, 'a thunk that fails');
  }
  final bytes = LeanByteArray(Uint8List.fromList([1, 2, 3]));
  final slice = lean_byte_array_copy_slice(bytes, 0, inc(bytes), 2, 3, 1);
  expect('${(slice as LeanByteArray).bytes}', '[1, 2, 1, 2, 3]', () => 'slice');
  expect('${bytes.bytes}', '[1, 2, 3]', () => 'the source of the slice');
}

Object? fails(List<Object?> args) => lean_sorry(0);

void testFailures() {
  expectThrows<LeanPanicException>(
    () => lean_array_get(0, LeanArray([]), 0),
    'an index',
  );
  expectThrows<LeanPanicException>(
    () => lean_nat_pow(2, number('18446744073709551616')),
    'an exponent',
  );
  expect(lean_nat_pow(1, number('18446744073709551616')), 1, () => '1^n');
  expect(lean_byte_array_get(LeanByteArray(Uint8List(0)), 0), 0, () => 'get!');
}

/// A stream whose operations fail as those of a closed terminal.
final class _ClosedStdin implements Stdin {
  const _ClosedStdin(this.error);

  final Exception error;

  @override
  Never readByteSync() => throw error;

  @override
  Never noSuchMethod(Invocation invocation) => throw UnsupportedError('stdin');
}

final class _ClosedStdout implements Stdout {
  const _ClosedStdout(this.error);

  final Exception error;

  @override
  Never add(List<int> data) => throw error;

  @override
  Never noSuchMethod(Invocation invocation) => throw UnsupportedError('stdout');
}

/// The errors of the standard streams are values of `IO.Error`, not exceptions of Dart.
void testStreams() {
  const bad = OSError('Bad file descriptor', 9);
  const denied = OSError('Permission denied', 13);
  String describe(Object? error) {
    final fields = (error! as LeanCtor).fields;
    return '${tag(error)} ${dartString(fields.last)}';
  }

  for (final (input, output, expected) in [
    (
      const StdinException('read', bad),
      const StdoutException('write', bad),
      ['18 Bad file descriptor', '18 Bad file descriptor'],
    ),
    (
      const StdinException('read'),
      const StdoutException('write'),
      ['18 read', '18 write'],
    ),
    (
      const StdinException('read', denied),
      const StdoutException('write', denied),
      ['13 Permission denied', '13 Permission denied'],
    ),
    (
      const SocketException('gone'),
      const SocketException('gone'),
      ['18 SocketException: gone', '18 SocketException: gone'],
    ),
  ]) {
    IOOverrides.runZoned(
      () {
        // The fields of a stream: flush, read, write, getLine, putStr and isTty.
        Object? call(Object? stream, int method, List<Object?> args) =>
            apply(inc((stream! as LeanCtor).fields[method]), [...args, 0]);
        final results = <(Object? Function(), String)>[
          (() => call(lean_get_stdin(), 1, [4]), expected[0]),
          (() => call(lean_get_stdin(), 3, []), expected[0]),
          (
            () => call(lean_get_stdout(), 2, [
              LeanByteArray(Uint8List.fromList([97])),
            ]),
            expected[1],
          ),
          (() => call(lean_get_stdout(), 4, [leanString('a')]), expected[1]),
        ];
        for (final (run, text) in results) {
          final result = run()! as LeanCtor;
          expect(result.tag, 1, () => 'the result of a failed stream');
          expect(describe(result.fields[0]), text, () => 'the error');
          // The way of a public function in IO.
          Object? caught;
          try {
            ioScope(
              () => LeanCodec.unit.takeIo(
                run(),
                (error) => leanString(describe(error)),
                borrows: true,
              ),
            );
          } on LeanIOException catch (e) {
            caught = e.message;
          }
          expect(caught, text, () => 'the exception');
        }
      },
      stdin: () => _ClosedStdin(input),
      stdout: () => _ClosedStdout(output),
    );
  }
}

/// A handle for reading and writing has one position, which each operation moves.
void testHandles() {
  final directory = Directory.systemTemp.createTempSync('leanfran');
  try {
    final file = File('${directory.path}/file.txt');
    const start = [195, 169, 36, 49, 10, 108];
    Object? value(Object? result) {
      final LeanCtor(:tag, :fields) = result! as LeanCtor;
      expect(tag, 0, () => 'the result of an operation on a file');
      return fields[0];
    }

    for (final (rewinds, text, expected) in [
      (true, r'é$X', [195, 169, 36, 88, 10]),
      (false, 'X', [195, 169, 36, 88, 10]),
      (false, 'XYZ', [195, 169, 36, 88, 89, 90]),
    ]) {
      file.writeAsBytesSync(start);
      String label() => '$text, $rewinds';
      final h = value(lean_io_prim_handle_mk(leanString(file.path), 3));
      final head = value(lean_io_prim_handle_read(h, 3))! as LeanByteArray;
      expect('${head.bytes}', '[195, 169, 36]', label);
      if (rewinds) value(lean_io_prim_handle_rewind(h));
      value(lean_io_prim_handle_put_str(h, leanString(text)));
      value(lean_io_prim_handle_rewind(h));
      final line = value(lean_io_prim_handle_get_line(h))! as LeanString;
      expect('${line.bytes}', '$expected', label);
      value(lean_io_prim_handle_truncate(h));
      dec(h);
      expect('${file.readAsBytesSync()}', '$expected', label);
    }
  } finally {
    directory.deleteSync(recursive: true);
  }
}

void main() {
  expect(vm64Ready, true, () => 'the VM');
  testWords();
  testIntegers();
  testSingles();
  testFloats();
  testStrings();
  testObjects();
  testFailures();
  testStreams();
  testHandles();
  print('rt_test: $checks checks passed');
}
