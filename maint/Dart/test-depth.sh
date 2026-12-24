#!/usr/bin/env bash
# Check that tail calls and the release of a list need no stack, and that a deep recursion ends with an exception that
# the program can handle. The Dart VM has a stack of about 1 MB, which 100,000 nested calls exceed.
set -euo pipefail
source "$(dirname "$0")/env.sh"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
dart_generate Depth "$work"
cat >"$work/depth.dart" <<'DART'
import 'package:leanfran/rt.dart' as rt;
import 'Depth_names.dart';

void check(bool condition, String message) {
  if (!condition) throw StateError(message);
}

void overflows(String name, Object? Function() call) {
  try {
    call();
  } on StackOverflowError {
    return;
  }
  throw StateError('$name: expected a StackOverflowError');
}

void main() {
  const n = 1000000;
  final calls = <String, (Object? Function(Object?), int)>{
    'self': (l_self, n),
    'mutual': (l_mutualCount, 5 * n ~/ 2),
    'closure': (l_cps, n),
    'chain': (l_chain, 3 * n),
    'excess': (l_excessive, n + 5),
    'loop': (l_search, 1066667),
  };
  for (final MapEntry(key: name, value: (call, expected)) in calls.entries) {
    final found = call(n);
    check(found == expected, '$name: $found, expected $expected');
  }

  const length = 100000;
  overflows('a recursion for each element', () => l_nested(100 * length));
  final list = l_buildList(length, 0) as rt.LeanCtor;
  rt.inc(list);
  rt.dec(list);
  check(list.rc == 1 && list.fields.length == 2, 'the list has an owner');
  rt.dec(list);
  check(list.rc < 0 && list.fields.isEmpty, 'the last dec releases the list');
  final constant = rt.persistent(l_buildList(length, 0));
  var nodes = 0;
  for (var rest = constant; rest is rt.LeanCtor; rest = rest.fields[1]) {
    check(rest.rc == 0, 'a persistent list has persistent nodes');
    nodes++;
  }
  check(nodes == length, 'the persistent list has $nodes nodes');

  overflows('nestedClosure', () => l_nestedClosure(100 * length));
  check(l_nested(1000) == 1000 && l_nestedClosure(1000) == 1000, 'calls after an overflow');

  // Near the end of the stack the constant fails. It stays unset, and a later read computes it.
  var failures = 0;
  for (var depth = 1000; ; depth += 250) {
    try {
      l_readBelow(depth);
      if (failures == 0) continue;
    } on StackOverflowError {
      failures++;
    }
    break;
  }
  check(failures == 1, 'the constant did not reach the end of the stack');
  check(l_readBelow(0) == 1000, 'the constant after an overflow');
  print('passed');
}
DART
dart_both "$work/depth.dart"
[[ $(cat "$work/depth.jit" "$work/depth.aot") == $'passed\npassed' ]]
echo "test-depth.sh: passed"
