import 'dart:collection';
import 'dart:io';
import 'dart:math';
import 'dart:typed_data';

import 'package:leanfran/leanfran.dart';

import 'boundaries.dart';

final LeanBytes data = LeanBytes.fromList([0, 255]);
final BigInt two63 = BigInt.one << 63;
final BigInt two64 = BigInt.one << 64;
const int minInt = -1 << 63;
const int maxInt = ~minInt;

BigInt n(int value) => BigInt.from(value);

void check(bool condition, String message) {
  if (!condition) throw StateError(message);
}

void equal(Object? found, Object? expected) {
  check(Lean.deepEquals(found, expected), 'expected $expected, found $found');
  check(
    Lean.deepHash(found) == Lean.deepHash(expected),
    'the hash codes of $expected differ',
  );
}

E throws<E>(String label, Object? Function() call) {
  final Object? result;
  try {
    result = call();
  } catch (e) {
    if (e is E) return e as E;
    rethrow;
  }
  throw StateError('$label: expected $E, found $result');
}

void invalid(String path, Object? Function() call) {
  final e = throws<ValidationException>(path, call);
  check(e.path == path, 'expected an error at $path, found $e');
  check(e.message.isNotEmpty, 'no message at $path');
}

/// Replaces the only occurrence of [from].
String change(String text, String from, String to) {
  check(from.allMatches(text).length == 1, '$from in $text');
  return text.replaceFirst(from, to);
}

Packet packetOf(List<Tree> children) => Packet(
  data: data,
  tree: TreeBranch(children),
  color: Color.red,
  nested: [null, const LeanSome(null), LeanSome(data)],
  unit: LeanUnit.unit,
  pair: LeanPair(data, LeanOk(data)),
  small: Small(n(1)),
);

Mixed mixed({double f = 1.5, double f32 = -2}) => Mixed(
  obj: n(5),
  size: two64 - BigInt.one,
  idx: minInt,
  f: f,
  f32: f32,
  flag: true,
  cp: LeanChar(0x1f34e),
  signed: -128,
);

final Limits limits = Limits(
  jsonSchema2: 3,
  toJson2: '猫',
  fromJson2: [n(1), n(2)],
  xs: [true],
  big: two64,
  inlineValue: n(3),
);

final Widths widths = Widths(
  u8: 0xff,
  u16: 0xffff,
  u32: 0xffffffff,
  u64: two64 - BigInt.one,
  i8: -1 << 7,
  i16: -1 << 15,
  i32: -1 << 31,
  i64: minInt,
  signed: n(-1),
  bound: n(4),
);

/// A list whose items differ between two reads. The first ones are valid.
final class Changing<T> extends ListBase<T> {
  Changing(this.before, this.later);

  final List<T> before;
  final List<T> later;
  int reads = 0;

  List<T> get _now => reads == 0 ? before : later;

  @override
  int get length => before.length;

  @override
  set length(int value) => throw UnsupportedError('length');

  @override
  T operator [](int index) => (reads++ < before.length ? before : later)[index];

  @override
  void operator []=(int index, T value) => throw UnsupportedError('[]=');

  @override
  Iterator<T> get iterator {
    final result = _now.iterator;
    reads++;
    return result;
  }
}

void characters() {
  equal(LeanChar(0x10ffff).codePoint, 0x10ffff);
  equal(LeanChar(0x1f34e).toString(), '🍎');
  equal(LeanChar.fromString('🍎'), LeanChar(0x1f34e));
  for (final code in [0, 0xd7ff, 0xe000, 0x10ffff]) {
    equal(Boundaries.character(LeanChar(code)), LeanChar(code));
  }
  for (final code in [-1, 0xd800, 0xdfff, 0x110000]) {
    invalid(r'$', () => LeanChar(code));
  }
  for (final text in ['', 'ab', '🍎🍎', '\ud83c', 'e\u0301']) {
    invalid(r'$', () => LeanChar.fromString(text));
  }
}

void bytes() {
  final source = Uint8List.fromList([1, 2, 3]);
  final value = LeanBytes.fromList(source);
  source[0] = 9;
  value.asUint8List()[1] = 9;
  equal(value.asUint8List(), [1, 2, 3]);
  equal(value, LeanBytes.fromBase64('AQID'));
  equal(value.toBase64(), 'AQID');
  equal(Boundaries.bytes(value), value);
  equal(Boundaries.append(data), LeanBytes.fromList([0, 255, 255]));
  equal(Boundaries.append(data).length, 3);
  check(value != LeanBytes.fromList([1, 2, 4]), 'the bytes differ');
  invalid(r'$[1]', () => LeanBytes.fromList([0, 256]));
  invalid(r'$[0]', () => LeanBytes.fromList([-1]));
  for (final text in [
    'AP8',
    'AP8=\n',
    ' AP8=',
    '_w==',
    'AA=A',
    '====',
    'AP9=',
  ]) {
    invalid(r'$', () => LeanBytes.fromBase64(text));
  }
}

void options() {
  final levels = <LeanSome<LeanSome<LeanUnit?>?>?>[
    null,
    const LeanSome(null),
    const LeanSome(LeanSome(null)),
    const LeanSome(LeanSome(LeanUnit.unit)),
  ];
  equal(levels.toSet().length, 4);
  for (final x in levels) {
    equal(Boundaries.options(x), x);
  }
  equal('${levels[2]}', 'LeanSome(LeanSome(null))');
  equal(Boundaries.optionalText(null), null);
  equal(Boundaries.optionalText('a'), 'a');
  final bytes = [null, const LeanSome<LeanBytes?>(null), LeanSome(data)];
  equal(Boundaries.optionalBytes(bytes), bytes);
  for (final x in [null, const LeanSome<BigInt?>(null), LeanSome(n(1))]) {
    equal(Boundaries.optionalSmall(x), x);
  }
  invalid(r'$.x.value', () => Boundaries.optionalSmall(LeanSome(n(0))));
  invalid(r'$.x.value.value', () => Boundaries.optionalSmall(LeanSome(n(-1))));
  invalid(r'$.x.value', () => Boundaries.optionalText('\udc00'));
}

void constructors() {
  final children = <Tree>[TreeLeaf(data)];
  final value = packetOf(children);
  children.clear();
  equal((value.tree as TreeBranch).children.length, 1);
  equal(
    value,
    packetOf([
      TreeLeaf(LeanBytes.fromList([0, 255])),
    ]),
  );
  check(value == value.copyWith(), 'copyWith without arguments');
  check(value.hashCode == value.copyWith().hashCode, 'the hash code of a copy');
  check(value != packetOf([]), 'two packets are equal');
  equal('${TreeBranch([])}', 'TreeBranch(children: [])');

  // copyWith keeps a field without an argument, and LeanSome(null) removes the value.
  equal(value.copyWith(color: Color.green).unit, LeanUnit.unit);
  equal(value.copyWith(unit: const LeanSome(null)).unit, null);
  equal(value.copyWith(unit: const LeanSome(null)).copyWith().unit, null);
  equal(limits.copyWith(inlineValue: const LeanSome(null)).inlineValue, null);
  equal(limits.copyWith(inlineValue: LeanSome(n(2))).inlineValue, n(2));

  const nan = double.nan;
  check(mixed(f: nan, f32: nan) == mixed(f: -nan, f32: -nan), 'NaN = NaN');
  check(mixed(f: 0) != mixed(f: -0.0), '0.0 and -0.0 are equal');
  check(mixed(f32: 0) != mixed(f32: -0.0), '0.0 and -0.0 are equal');
  check(Lean.deepEquals([nan], [nan]), 'NaN = NaN in a list');
  check(!Lean.deepEquals([0.0], [-0.0]), '0.0 and -0.0 are equal in a list');
  check(!Lean.deepEquals([1], [1, 1]), 'two lists are equal');
  check(
    !Lean.deepEquals(const LeanErr<int, int>(1), const LeanOk<int, int>(1)),
    'error 1 = ok 1',
  );
  // The nearest Float32 of the argument is the value of the field.
  equal(mixed(f32: 0.1).f32, 0.10000000149011612);

  invalid(r'$.value', () => Small(n(3)));
  invalid(r'$.lower', () => limits.copyWith(jsonSchema2: 2));
  invalid(r'$.jsonSchema', () => limits.copyWith(jsonSchema2: 256));
  invalid(r'$.short', () => limits.copyWith(toJson2: 'abcd'));
  invalid(r'$.nonempty', () => limits.copyWith(toJson2: ''));
  invalid(r'$.few', () => limits.copyWith(fromJson2: [n(1), n(2), n(3)]));
  invalid(r'$.fromJson[1]', () => limits.copyWith(fromJson2: [n(1), n(-1)]));
  invalid(
    r'$.inlineValue.value',
    () => limits.copyWith(inlineValue: LeanSome(n(4))),
  );
  invalid(r'$.big', () => limits.copyWith(big: two64 + BigInt.one));
  invalid(r'$.toJson', () => limits.copyWith(toJson2: '\ud83c'));
  invalid(r'$.bound', () => widths.copyWith(bound: n(5)));
}

/// Each width accepts its first and last value, and rejects the next ones.
void words() {
  final cases = <(String, int, int, int Function(int))>[
    ('u8', 0, 0xff, (x) => widths.copyWith(u8: x).u8),
    ('u16', 0, 0xffff, (x) => widths.copyWith(u16: x).u16),
    ('u32', 0, 0xffffffff, (x) => widths.copyWith(u32: x).u32),
    ('i8', -0x80, 0x7f, (x) => widths.copyWith(i8: x).i8),
    ('i16', -0x8000, 0x7fff, (x) => widths.copyWith(i16: x).i16),
    ('i32', -0x80000000, 0x7fffffff, (x) => widths.copyWith(i32: x).i32),
  ];
  for (final (name, first, last, call) in cases) {
    for (final x in [first, 0, last]) {
      equal(call(x), x);
    }
    for (final x in [first - 1, last + 1, minInt, maxInt]) {
      invalid('\$.$name', () => call(x));
    }
  }
  for (final x in [minInt, -1, 0, maxInt]) {
    equal(Widths.fromJson(widths.copyWith(i64: x).toJson()).i64, x);
    equal(Boundaries.project(mixed().copyWith(idx: x)).snd.fst, x);
  }
  for (final x in [
    BigInt.zero,
    two63 - BigInt.one,
    two63,
    two64 - BigInt.one,
  ]) {
    equal(widths.copyWith(u64: x).u64, x);
    equal(Boundaries.errors(LeanOk(x)), LeanOk<BigInt, BigInt>(x));
  }
  for (final x in [n(-1), two64]) {
    invalid(r'$.u64', () => widths.copyWith(u64: x));
    invalid(r'$.x.value', () => Boundaries.errors(LeanOk(x)));
  }
  final pair = Boundaries.words([0, 128, 255], [-0x80000000, 0x7fffffff]);
  equal(pair.fst, [0, 128, 255]);
  equal(pair.snd, [-0x80000000, 0x7fffffff]);
  invalid(r'$.y[1]', () => Boundaries.words([], [0, 0x80000000]));
}

void functions() {
  final value = packetOf([TreeLeaf(data)]);
  for (var i = 0; i < 2; i++) {
    equal(Boundaries.packet(value), [value]);
  }
  final trees = [TreeLeaf(data), TreeBranch([])];
  equal(Boundaries.trees(trees, n(1)), trees.reversed.toList());
  equal(Boundaries.trees(trees, n(0)), trees);
  invalid(r'$.f1', () => Boundaries.trees(trees, n(-1)));
  invalid(r'$.x', () => Boundaries.refined(data));
  invalid(r'$.x', () => Boundaries.zeroBound(n(0)));
  invalid(r'$.x', () => Boundaries.unused(n(4), n(1)));
  equal(Boundaries.unused(n(3), n(1)), n(1));
  invalid(r'$.s', () => Boundaries.text('a\udc00'));
  // Lean counts Unicode scalars and UTF-8 bytes, and Dart counts UTF-16 units.
  equal(Boundaries.text('é猫🌱'), LeanPair(n(3), n(9)));
  equal('é猫🌱'.length, 4);
  equal(Boundaries.echo(mixed()), mixed());
  equal(
    Boundaries.project(mixed()),
    LeanPair(
      two64 - BigInt.one,
      LeanPair(minInt, LeanPair(LeanChar(0x1f34e), true)),
    ),
  );
  const infinity = double.infinity;
  equal(Boundaries.negate(infinity, -0.0), const LeanPair(-infinity, 0.0));
  final none = Boundaries.negate(double.nan, double.nan);
  check(none.fst.isNaN && none.snd.isNaN, 'the opposite of NaN');
  equal(Boundaries.floats([0.1, 1e39, 1e-50]), [
    0.10000000149011612,
    infinity,
    0.0,
  ]);
  equal(Boundaries.fitInt(n(0x7fffffff)), n(0x7fffffff));
  invalid(r'$.x', () => Boundaries.fitInt(n(0x80000000)));
  invalid(r'$.x', () => Boundaries.fitInt(n(-1)));
  equal(Boundaries.fitLongs([n(1 << 31)]), [n(1 << 31)]);
  invalid(r'$.x[1]', () => Boundaries.fitLongs([n(0), n((1 << 31) + 1)]));
  equal(Boundaries.fitLong(n(maxInt)), n(maxInt));
  invalid(r'$.x', () => Boundaries.fitLong(two63));
  equal(Boundaries.huge(two63), two63);
  invalid(r'$.x', () => Boundaries.huge(two63 + BigInt.one));
  for (final x in <LeanExcept<BigInt, BigInt>>[LeanErr(n(3)), LeanOk(n(4))]) {
    equal(Boundaries.errors(x), x);
  }
  // Lean keeps small and large integers in two forms.
  final numbers = [
    for (final size in [0, 1, 62, 63, 64, 65, 400])
      for (final step in [-1, 0, 1]) (BigInt.one << size) + n(step),
  ];
  final pairs = [for (final x in numbers) LeanPair(x, -x)];
  equal(Boundaries.ints(pairs), pairs);
  invalid(r'$.x[0].fst', () => Boundaries.ints([LeanPair(n(-1), n(0))]));
  final characters = <LeanPair<LeanChar, LeanExcept<String, double?>>>[
    LeanPair(LeanChar(0), const LeanErr('猫')),
    LeanPair(LeanChar(0xffff), const LeanOk(null)),
    LeanPair(LeanChar(97), const LeanOk(-0.0)),
  ];
  equal(Boundaries.pairs(characters), characters);
  invalid(
    r'$.x[0].snd.error',
    () => Boundaries.pairs([LeanPair(LeanChar(0), const LeanErr('\ud800'))]),
  );
  equal(Boundaries.nothing(LeanUnit.unit), LeanUnit.unit);
  equal(Boundaries.constant(), n(5));

  final Single single = SingleWrap(n(77));
  equal(Boundaries.unwrap(single), n(77));
  equal(Single.fromJson(single.toJson()), single);
  final collision = CollisionCollision(n(1), n(2), n(3));
  equal(
    collision.toJson(),
    '{"ctor":"Collision","fields":{"toString":1,"equals":2,"collision":3}}',
  );
  for (final x in <Collision>[
    collision,
    CollisionToJson(),
    CollisionClass(n(1), n(2), n(3)),
    CollisionOther(n(4)),
  ]) {
    equal(Boundaries.collision(x), x);
    equal(Collision.fromJson(x.toJson()), x);
  }
  equal(Boundaries.codec(n(3), n(2)), n(1));
  final hidden = Codecs0(
    ir: Ir0(c0: n(1)),
    companion: Proofs(codec: n(2)),
  );
  equal(Boundaries.private0(hidden), n(3));
  for (final x in Members.values) {
    equal(Boundaries.members(x), x);
    equal(Members.fromJson(x.toJson()), x);
  }
  equal(Members.switch2.toJson(), '"Switch"');
  equal(Boundaries.class2(n(1), n(2)), n(3));
  equal(Boundaries.get(n(1)), n(1));
  equal(Boundaries.operator(n(2)), n(2));
  equal(Boundaries.dynamic(n(3), n(4)), n(7));
  equal(Boundaries.hashCode2(n(5)), n(5));
  equal(Boundaries.noSuchMethod2(n(6)), n(6));
}

/// A list that gives other items at a second read gets neither past a check nor into a value.
void changingLists() {
  final good = [Small(n(1)), Small(n(2))];
  equal(Boundaries.smalls(Changing(good, [])), good);
  final bools = Changing<bool>([true], []);
  final value = limits.copyWith(xs: bools);
  equal(bools.reads, 1);
  equal(value.xs, [true]);
  final numbers = Changing<BigInt>([n(1), n(2)], [n(-1), n(-2)]);
  equal(limits.copyWith(fromJson2: numbers).fromJson2, [n(1), n(2)]);
  equal(Limits.fromJson(value.toJson()), value);
  invalid(
    r'$.fromJson[0]',
    () => limits.copyWith(fromJson2: Changing([n(-1)], [n(1)])),
  );
  for (final list in <List<Object?>>[value.xs, value.fromJson2]) {
    throws<UnsupportedError>('a change of a list', () => list..clear());
    throws<UnsupportedError>('a change of a list', () => list..[0] = list[0]);
  }
  final result = Boundaries.trees([TreeBranch([])], n(0));
  throws<UnsupportedError>('a change of a result', () => result..clear());
}

/// The conversions of a deep value use the stack. The failure leaves the types usable.
void depth() {
  Tree build(int depth) {
    Tree tree = TreeLeaf(data);
    for (var i = 0; i < depth; i++) {
      tree = TreeBranch([tree]);
    }
    return tree;
  }

  final tree = build(200000);
  check(tree == build(200000), 'two deep trees differ');
  check(tree.hashCode == build(200000).hashCode, 'the hash codes differ');
  check(tree != build(199999), 'two trees are equal');
  throws<StackOverflowError>('a deep argument', () => Boundaries.tree(tree));
  equal(Boundaries.tree(build(500)), build(500));
  equal(Tree.fromJson(build(30).toJson()), build(30));
}

void json() {
  final packet = packetOf([TreeLeaf(data)]);
  final text = packet.toJson();
  equal(Packet.fromJson(text), packet);
  check(
    text.contains(
      '"tree":{"ctor":"Branch","fields":{"children":[{"ctor":"Leaf","fields":'
      '{"data":"AP8="}}]}},"color":"Red","nested":[{},{"value":{}},'
      '{"value":{"value":"AP8="}}],"unit":{"value":null},"pair":'
      '{"fst":"AP8=","snd":{"value":"AP8="}}',
    ),
    text,
  );
  void rejected(String path, String from, String to) =>
      invalid(path, () => Packet.fromJson(change(text, from, to)));
  for (final base64 in ['AP8', r'AP8=\n', ' AP8=', '_w==', 'AA=A', 'AP9=']) {
    rejected(r'$.data', '{"data":"AP8=","tree"', '{"data":"$base64","tree"');
  }
  rejected(r'$.color', 'Red', 'Blue');
  rejected(r'$.tree.ctor', 'Branch', 'Twig');
  const fields = '"fields":{"data"';
  rejected(
    r'$.tree.fields.children[0].fields.data',
    fields,
    '"fields":{"data":0,"data"',
  );
  rejected(
    r'$.tree.fields.children[0].fields.x',
    fields,
    '"fields":{"x":0,"data"',
  );
  rejected(r'$.nested[1].value', '{"value":{}}', '{"value":null}');
  rejected(r'$.nested[1].value', '{"value":{}}', '{"value":{},"value":{}}');
  rejected(r'$.unit.value', '{"value":null}', '{"value":{}}');
  rejected(r'$.pair.snd.value', '"snd":{', '"snd":{"error":"",');
  rejected(r'$.small.value', '"small":{"value":1}', '"small":{"value":3}');

  final words = widths.toJson();
  equal(Widths.fromJson(words), widths);
  for (final (name, from, to) in [
    ('u8', '255', '256'),
    ('u8', '255', 'null'),
    ('u16', '65535', '65536'),
    ('u32', '4294967295', '4294967296'),
    ('u64', '18446744073709551615', '18446744073709551616'),
    ('u64', '18446744073709551615', '-1'),
    ('i8', '-128', '-129'),
    ('i16', '-32768', '-32769'),
    ('i32', '-2147483648', '2147483648'),
    ('i64', '-9223372036854775808', '9223372036854775808'),
    ('signed', '-1', '-1.0'),
    ('signed', '-1', '-1e0'),
    ('signed', '-1', '"-1"'),
    ('bound', '4', '5'),
    ('bound', '4', '-1'),
  ]) {
    final changed = change(words, '"$name":$from', '"$name":$to');
    invalid('\$.$name', () => Widths.fromJson(changed));
  }
  equal(Limits.fromJson(limits.toJson()), limits);
  final absent = limits.copyWith(inlineValue: const LeanSome(null));
  equal(Limits.fromJson(absent.toJson()), absent);

  for (final (f, f32) in [
    (1.5, -2.0),
    (-0.0, 0.1),
    (1e100, 1e-20),
    (double.maxFinite, 3.4028234663852886e38),
    (double.minPositive, 1.401298464324817e-45),
  ]) {
    final value = mixed(f: f, f32: f32);
    equal(Mixed.fromJson(value.toJson()), value);
  }
  final number = mixed().toJson();
  for (final (text, expected) in [
    // Just above the middle of 1 and the next Float32. The nearest double is the middle itself.
    ('1.00000005960464477540', 1.0000001192092896),
    ('1.00000005960464477539', 1.0),
    ('1', 1.0),
    ('16777217', 16777216.0),
    ('-0', -0.0),
  ]) {
    final changed = change(number, '"f32":-2.0', '"f32":$text');
    equal(Mixed.fromJson(changed).f32, expected);
  }
  for (final (path, from, to) in [
    (r'$.f', '1.5', '1e999'),
    (r'$.f', '1.5', '"NaN"'),
    (r'$.f32', '-2.0', '1e39'),
    (r'$.f32', '-2.0', '340282356779733661637539395458142568448'),
    (r'$.f32', '-2.0', '"-Infinity"'),
    (r'$.cp', '🍎', '🍎🍎'),
    (r'$.cp', '🍎', ''),
    (r'$.cp', '🍎', r'\ud83c'),
    (r'$.cp', '"🍎"', '127822'),
    (r'$.flag', 'true', '1'),
  ]) {
    invalid(path, () => Mixed.fromJson(change(number, from, to)));
  }
  throws<ValidationException>(
    'NaN',
    () => Mixed.fromJson(change(number, '1.5', 'NaN')),
  );
  for (final f in [double.nan, double.infinity, double.negativeInfinity]) {
    invalid(r'$.f', () => mixed(f: f).toJson());
    invalid(r'$.f32', () => mixed(f32: f).toJson());
  }

  for (final document in [
    '',
    ' ',
    '{"value":1} 1',
    '/**/{"value":1}',
    "{'value':1}",
    '{"value":1}//',
    '\ufeff{"value":1}',
    '[1]',
    '1',
    'null',
  ]) {
    invalid(r'$', () => Small.fromJson(document));
  }
  for (final value in [
    ...['01', '+1', '.5', '1.', '-', '0x1', '1e0', '1.0', 'true', '[1]'],
    ...['{}', '"1"', 'null', '1,'],
  ]) {
    final e = throws<ValidationException>(
      value,
      () => Small.fromJson('{"value":$value}'),
    );
    check(e.path == r'$' || e.path == r'$.value', '$e for $value');
  }
  invalid(r'$.value', () => Small.fromJson('{}'));
  equal(Small.fromJson(r' { "va\u006cue" : 1 } '), Small(n(1)));
  equal(Names.fromJson('"ToJson"').toJson(), '"ToJson"');
  invalid(r'$', () => Color.fromJson('"red"'));
  equal(
    Reserved(
      hash: n(1),
      class2: n(2),
      toH: n(3),
      deconstructKeys: n(4),
    ).toJson(),
    '{"hash":1,"class":2,"to_h":3,"deconstruct_keys":4}',
  );
  final words2 = Words(
    copyWith2: n(1),
    runtimeType2: n(2),
    noSuchMethod2: n(3),
    class2: n(4),
    required: n(5),
    hidden: n(7),
    other: n(8),
    value: n(9),
  );
  equal(Boundaries.words2(words2), words2);
  equal(
    words2.copyWith(late: LeanSome(n(6)), other: n(0)).toJson(),
    '{"copyWith":1,"runtimeType":2,"noSuchMethod":3,"class":4,"required":5,'
    '"late":{"value":6},"_hidden":7,"other":0,"value":9}',
  );
}

/// The random values of each type agree after a call and after JSON.
void randomValues() {
  final random = Random(7);
  final bits = ByteData(8);
  int word() => random.nextInt(1 << 32) << 32 | random.nextInt(1 << 32);
  double float() {
    bits.setInt64(0, word());
    final x = bits.getFloat64(0);
    return x.isFinite ? x : 0;
  }

  double single() {
    bits.setInt32(0, word());
    final x = bits.getFloat32(0);
    return x.isFinite ? x : 0;
  }

  for (var i = 0; i < 3000; i++) {
    final value = Mixed(
      obj: BigInt.from(word()).toUnsigned(1 + random.nextInt(64)),
      size: BigInt.from(word()).toUnsigned(64),
      idx: word(),
      f: float(),
      f32: single(),
      flag: random.nextBool(),
      cp: LeanChar(random.nextInt(0xd800)),
      signed: word() >> 48,
    );
    equal(Boundaries.echo(value), value);
    equal(Mixed.fromJson(value.toJson()), value);
  }
}

/// The descriptors of this process that refer to [path], on systems that list them.
int descriptors(String path) {
  final directory = Directory('/proc/self/fd');
  if (!directory.existsSync()) return 0;
  var count = 0;
  for (final entry in directory.listSync(followLinks: false)) {
    try {
      if (Link(entry.path).targetSync() == path) count++;
    } on FileSystemException {
      // The descriptor of the directory itself is closed by now.
      continue;
    }
  }
  return count;
}

void effects(Directory folder) {
  final path = '${folder.resolveSymbolicLinksSync()}/file';
  equal(Boundaries.base(n(8)), n(8));
  equal(Boundaries.infallible(n(9)), n(9));
  final start = Boundaries.clock();
  check(Boundaries.clock() >= start, 'the clock');
  equal(Boundaries.bump(n(7)), n(8));
  equal(Boundaries.effect(n(3)), n(3));
  equal(Boundaries.env('LEANFRAN_DART_TEST'), 'works');
  equal(Boundaries.env('LEANFRAN_MISSING'), null);
  equal(
    throws<LeanIOException>(
      'userError',
      () => Boundaries.failWith('expected'),
    ).message,
    'expected',
  );
  final large = [for (var i = 0; i < 200000; i++) i * 31 & 0xff];
  for (final bytes in [
    data,
    LeanBytes.fromList([]),
    LeanBytes.fromList(large),
  ]) {
    Boundaries.writeBytes(path, bytes);
    equal(Boundaries.readBytes(path), bytes);
  }
  Boundaries.writeText(path, '猫\n');
  equal(Boundaries.readText(path), '猫\n');
  equal(Boundaries.appendLines(path, ['a', 'b']), '猫\na\nb\n');
  check(!Boundaries.createNew(path), 'the file exists');
  check(Boundaries.createNew('$path.new'), 'the file does not exist');
  final missing = throws<LeanIOException>(
    'a missing file',
    () => Boundaries.readText('$path.missing'),
  );
  check(missing.message.contains('$path.missing'), missing.message);
  Boundaries.writeBytes(path, LeanBytes.fromList([255]));
  final encoding = throws<LeanIOException>(
    'invalid UTF-8',
    () => Boundaries.readText(path),
  );
  check(encoding.message.isNotEmpty, 'no message');
  equal(descriptors(path), 0);

  // The exceptions leave the code with an open file.
  final open = File(path).openSync();
  check(!Platform.isLinux || descriptors(path) == 1, 'the open file');
  for (var i = 0; i < 3; i++) {
    equal(
      throws<LeanIOException>(
        'failOpen',
        () => Boundaries.failOpen(path),
      ).message,
      'after opening',
    );
    throws<StackOverflowError>(
      'overflowWith',
      () => Boundaries.overflowWith(path, n(10000000)),
    );
    throws<LeanPanicException>(
      'panicWith',
      () => Boundaries.panicWith(path, []),
    );
    check(!Platform.isLinux || descriptors(path) == 1, 'a file stays open');
  }
  open.closeSync();
  equal(Boundaries.overflowWith(path, n(10)), n(10));
  equal(File(path).readAsStringSync(), '10\n');
  Boundaries.say('dart-io');
}

void schemas() {
  final forest = ForestMore(GroveToJson(ForestEmpty()));
  final empty = widths.copyWith(u8: 0, i8: 0, bound: n(0));
  final packet = packetOf([TreeLeaf(data)]);
  for (final target in ['draft-2020-12', 'draft-07', 'openapi-3.0']) {
    for (final (name, schema, value) in [
      ('Packet', Packet.jsonSchema(target), packet.toJson()),
      ('Limits', Limits.jsonSchema(target), limits.toJson()),
      ('Mixed', Mixed.jsonSchema(target), mixed().toJson()),
      ('Widths', Widths.jsonSchema(target), empty.toJson()),
      ('Forest', Forest.jsonSchema(target), forest.toJson()),
      ('Color', Color.jsonSchema(target), Color.green.toJson()),
    ]) {
      print('$name\t$target\t$schema\t$value');
    }
  }
  equal(Packet.jsonSchema(), Packet.jsonSchema('draft-2020-12'));
  for (final target in ['', 'draft-04', 'openapi-3.1']) {
    final e = throws<ArgumentError>(target, () => Packet.jsonSchema(target));
    check('$e'.contains("'$target'"), '$e');
  }
}

void main() {
  check(Lean.version.isNotEmpty && Lean.generatorVersion == '1', 'Lean');
  characters();
  bytes();
  options();
  constructors();
  words();
  functions();
  changingLists();
  depth();
  json();
  randomValues();
  final folder = Directory('files')..createSync();
  effects(folder);
  schemas();
}
