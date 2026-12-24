#!/usr/bin/env bash
# Check that a loop changes an exclusive buffer in place, copies a shared one once, and takes linear time.
set -euo pipefail
source "$(dirname "$0")/env.sh"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
dart_generate Complexity "$work"
cat >"$work/complexity.dart" <<'DART'
import 'dart:typed_data';
import 'package:leanfran/rt.dart' as rt;
import 'Complexity_names.dart';

typedef Loop = (Object? Function(Object?, Object?) call, Object? Function(int size) initial, int added);

rt.LeanArray array(int size) => rt.LeanArray(List.filled(size, 0, growable: true));

int sizeOf(Object? x) => switch (x) {
  rt.LeanArray() => x.items.length,
  rt.LeanFloatArray() => x.size,
  rt.LeanBytes() => x.size,
  _ => -1,
};

void check(bool condition, String message) {
  if (!condition) throw StateError(message);
}

/// The least time of several runs, which other processes disturb the least.
int time(Loop loop, int n, int runs) {
  var least = 1 << 62;
  for (var i = 0; i < runs; i++) {
    final initial = loop.$2(n);
    final watch = Stopwatch()..start();
    loop.$1(n, initial);
    if (watch.elapsedMicroseconds < least) least = watch.elapsedMicroseconds;
  }
  return least;
}

void main() {
  final loops = <String, Loop>{
    'pushArray': (l_pushArray, (_) => array(0), 1),
    'setArray': (l_setArray, array, 0),
    'pushByte': (l_pushByte, (_) => rt.LeanByteArray(Uint8List(0)), 1),
    'setByte': (l_setByte, (n) => rt.LeanByteArray(Uint8List(n)), 0),
    'pushFloat': (l_pushFloat, (_) => rt.LeanFloatArray(Float64List(0)), 1),
    'pushString': (l_pushString, (_) => rt.leanString(''), 3),
    'appendString': (l_appendString, (_) => rt.leanString(''), 6),
    'pushRef': (l_pushRef, (_) => array(0), 1),
  };
  for (final MapEntry(key: name, value: loop) in loops.entries) {
    final (call, initial, added) = loop;
    const n = 2000;
    // The object itself comes back only if no step made a copy.
    final owned = initial(n);
    final before = sizeOf(owned);
    final result = call(n, owned);
    check(name == 'pushRef' || identical(result, owned), '$name copies an exclusive object');
    check(sizeOf(result) == before + n * added, '$name: ${sizeOf(result)} items');

    final shared = initial(n);
    rt.inc(shared);
    final copy = call(n, shared);
    check(!identical(copy, shared) && sizeOf(shared) == before, '$name changes a shared object');
    check((shared as rt.LeanObj).rc == 1, '$name keeps a reference to the shared object');

    // A copy in each step would take 100 times as long.
    time(loop, 10 * n, 5);
    final small = time(loop, 10 * n, 15);
    final large = time(loop, 100 * n, 5);
    check(large < 40 * small + 2000, '$name: $small us for ${10 * n} steps and $large us for ${100 * n}');
  }

  final entries = array(0);
  final buffer = rt.LeanCtor(0, [entries, 0]);
  final pushed = l_pushBuffer(2000, buffer) as rt.LeanCtor;
  check(identical(pushed, buffer), 'the loop uses the memory of the structure again');
  check(identical(pushed.fields[0], entries) && entries.items.length == 2000, 'the array in a structure');

  // The cells of an exclusive list become those of the result.
  Object? list = 0;
  final cells = Set<Object?>.identity();
  for (var i = 0; i < 100; i++) {
    cells.add(list = rt.LeanCtor(1, [i, list]));
  }
  for (var rest = l_increment(list, 0); rest is rt.LeanCtor; rest = rest.fields[1]) {
    check(cells.remove(rest), 'a cell of the result is new');
  }
  check(cells.isEmpty, 'the result has every cell');
  print('passed');
}
DART
dart_both "$work/complexity.dart"
[[ $(cat "$work/complexity.jit" "$work/complexity.aot") == $'passed\npassed' ]]
echo "test-complexity.sh: passed"
