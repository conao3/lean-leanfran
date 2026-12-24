import 'dart:typed_data';

import 'package:app/_lean/facts.dart';
import 'package:leanfran/leanfran.dart';
import 'package:leanfran/rt.dart';

void rejects(String label, String path, Object? Function() call) {
  final Object? result;
  try {
    result = call();
  } on ValidationException catch (e) {
    if (e.path == path) return;
    throw StateError('$label: expected an error at $path, found $e');
  }
  throw StateError('$label: expected an error at $path, found $result');
}

void same(Object? found, Object? expected) {
  if (found != expected) throw StateError('expected $expected, found $found');
}

LeanCtor boxed<T>(LeanCodec<T> codec, T value) =>
    codec.box(value, r'$')! as LeanCtor;

final Interval interval = Interval(first: BigInt.one, last: BigInt.two);

/// The values of `take` have the invariants of their types.
void invariants() {
  final small = Small.$codec;
  same(small.take(small.box(Small(BigInt.two), r'$')), Small(BigInt.two));
  rejects('a subtype', r'$.value', () => small.take(99));
  rejects('an IO result', r'$.value', () {
    return small.takeIo(
      LeanCtor(0, [99]),
      (error) => leanString(''),
      borrows: false,
    );
  });
  rejects(
    'an infallible result',
    r'$.value',
    () => small.takeInfallible(LeanCtor(0, [99])),
  );

  final raw = boxed(Interval.$codec, interval);
  raw.fields[0] = 5;
  rejects('a changed structure', r'$.ordered', () => Interval.$codec.take(raw));
  final good = boxed(Interval.$codec, interval);
  same(Interval.$codec.take(good), interval);

  final spans = Spans(items: [interval], limit: Small(BigInt.one), byte: 7);
  final nested = boxed(Spans.$codec, spans);
  ((nested.fields[0]! as LeanCtor).fields[0]! as LeanCtor).fields[1] = 0;
  rejects(
    'a nested structure',
    r'$.items[0].ordered',
    () => Spans.$codec.take(nested),
  );
  final limit = boxed(Spans.$codec, spans);
  limit.fields[1] = 3;
  rejects('a nested subtype', r'$.limit.value', () => Spans.$codec.take(limit));
  same(Spans.$codec.take(boxed(Spans.$codec, spans)), spans);

  // The parts of a type of the runtime.
  rejects(
    'a list',
    r'$[1].value',
    () => LeanCodec.array(small).take(LeanArray([1, 99])),
  );
}

/// Objects that no compiled function returns.
void shapes() {
  final codec = Interval.$codec;
  for (final raw in <Object?>[
    null,
    0,
    'text',
    LeanCtor(1, [1, 2]),
    LeanCtor(0, [1]),
    LeanCtor(0, [1, 2, 3]),
    LeanArray([1, 2]),
  ]) {
    rejects('the shape $raw', r'$', () => codec.take(raw));
  }
  rejects('a field', r'$.first', () => codec.take(LeanCtor(0, ['1', 2])));
  rejects('a negative number', r'$.first', () => codec.take(LeanCtor(0, [-1, 2])));
  for (final raw in <Object?>[-1, 2, '0', BigInt.zero]) {
    rejects('the enum $raw', r'$', () => Color.$codec.take(raw));
  }
  for (final raw in <Object?>[-1, 256, BigInt.one, null]) {
    rejects('the byte $raw', r'$', () => LeanCodec.uint8.take(raw));
  }
  rejects('a list', r'$', () => LeanCodec.list(LeanCodec.nat).take(7));
  rejects('a string', r'$', () => LeanCodec.string.take('text'));
}

/// The values keep no list of the caller.
void copies() {
  final items = <Object?>[1, 2];
  final array = LeanCodec.array(LeanCodec.nat).take(LeanArray(items));
  items[0] = 9;
  same(array[0], BigInt.one);
  try {
    array.add(BigInt.one);
    throw StateError('a list of take can change');
  } on UnsupportedError {
    // The list is immutable.
  }
  final source = Uint8List.fromList([1]);
  final bytes = LeanCodec.bytes.take(LeanByteArray(source));
  source[0] = 2;
  same(bytes[0], 1);
}

/// Each way into a type of a block that is out of date.
void stale() {
  for (final (name, call) in <(String, Object? Function())>[
    ('fromJson', () => Interval.$codec.fromJson('{"first":1,"last":2}')),
    ('take', () => Interval.$codec.take(LeanCtor(0, [1, 2]))),
    ('takeInfallible', () => Small.$codec.takeInfallible(LeanCtor(0, [1]))),
    ('enum fromJson', () => Color.$codec.fromJson('"red"')),
    ('enum take', () => Color.$codec.take(0)),
    ('part fromJson', () => LeanCodec.list(Small.$codec).fromJson('[1]')),
    ('part take', () => LeanCodec.array(Small.$codec).take(LeanArray([1]))),
  ]) {
    try {
      call();
    } on StaleBlockException {
      continue;
    }
    throw StateError('$name: the block is out of date');
  }
}

void main(List<String> args) {
  if (args.contains('stale')) {
    stale();
    print('the codecs of a stale block reject each value');
    return;
  }
  invariants();
  shapes();
  copies();
  print('the codecs check each value');
}
