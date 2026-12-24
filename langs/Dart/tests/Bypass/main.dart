import 'dart:typed_data';

import 'package:leanfran/leanfran.dart';

import 'boundaries.dart';
import 'liar.dart';

void check(bool condition, String message) {
  if (!condition) throw StateError(message);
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
}

final Limits limits = Limits(
  jsonSchema2: 3,
  toJson2: 'a',
  fromJson2: [BigInt.one],
  xs: [true],
  big: BigInt.zero,
);

void copies() {
  final small = Small(BigInt.one);
  invalid(r'$.value', () => Small(BigInt.from(3)));
  invalid(r'$.value', () => Small(-small.value));
  invalid(r'$.lower', () => limits.copyWith(jsonSchema2: 0));
  invalid(r'$.someItems', () => limits.copyWith(xs: []));
  invalid(
    r'$.few',
    () => limits.copyWith(fromJson2: List.filled(3, BigInt.one)),
  );
  invalid(
    r'$.short',
    () => limits.copyWith(toJson2: 'ab').copyWith(toJson2: 'abcd'),
  );
}

void integers() {
  invalid(r'$.value', () => Small(Liar()));
  invalid(r'$.x', () => Boundaries.huge(Liar()));
  invalid(r'$.fromJson[0]', () => limits.copyWith(fromJson2: [Liar()]));
  invalid(r'$.x.value', () => Boundaries.errors(LeanOk(Liar())));
}

void buffers() {
  final xs = [true];
  final value = limits.copyWith(xs: xs);
  xs.clear();
  check(value.xs.length == 1, 'the caller changed the list of a value');
  throws<UnsupportedError>('clear', () => value.xs..clear());
  throws<UnsupportedError>('add', () => value.fromJson2..add(BigInt.one));

  final source = Uint8List.fromList([1]);
  final bytes = LeanBytes.fromList(source);
  source[0] = 2;
  bytes.asUint8List()[0] = 3;
  check(bytes[0] == 1, 'the caller changed the bytes of a value');
  check(Boundaries.append(bytes).length == 2 && bytes.length == 1, 'the bytes');

  final leaf = TreeLeaf(LeanBytes.fromList([1]));
  final children = <Tree>[leaf];
  final result = Boundaries.trees(children, BigInt.zero);
  children.clear();
  check(result.length == 1, 'the caller changed a result');
  throws<UnsupportedError>('add', () => result..add(leaf));

  // The list in an immutable pair can still change, until the function copies it.
  final pair = LeanPair(xs, 1);
  xs.add(false);
  check(pair.fst.length == 1, 'the pair keeps the list of the caller');
}

/// A cast has no item of another type.
void casts() {
  final Object? foreign = [1, 2];
  throws<TypeError>(
    'cast',
    () => TreeBranch((foreign! as List<int>).cast<Tree>()),
  );
  throws<TypeError>('covariance', () => Small.$codec.construct(0, ['1']));
}

void main() {
  copies();
  integers();
  buffers();
  casts();
  print('no way around the checks');
}
