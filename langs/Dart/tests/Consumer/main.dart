/// Calls the generated code from a library that also has the declarations of `shadow.dart`.
library;

import 'dart:core' as core;

import 'package:leanfran/leanfran.dart';

import 'boundaries.dart';
import 'shadow.dart';

/// Hides the `override` of `dart:core`.
const core.int override = 0;

/// A use of the types of `shadow.dart`.
core.String shadows(int a, String b, List<Object> c, bool d, BigInt e) =>
    '$a $b $c $d $e';

void main() {
  final bytes = LeanBytes.fromList([0, 255]);
  final packet = Packet(
    data: bytes,
    tree: TreeBranch([TreeLeaf(bytes)]),
    color: Color.green,
    nested: [null, const LeanSome(null), LeanSome(bytes)],
    pair: LeanPair(bytes, LeanErr(bytes)),
    small: Small(core.BigInt.one),
  );
  if (Boundaries.packet(packet).single != packet ||
      Packet.fromJson(packet.toJson()) != packet) {
    throw core.StateError('another packet');
  }
  // The switches need no default, since the types are closed.
  final size = switch (packet.tree) {
    TreeLeaf(:final data) => data.length,
    TreeBranch(:final children) => children.length,
  };
  final color = switch (packet.color) {
    Color.red => 'red',
    Color.green => 'green',
  };
  final texts = shadows(int(), String(), List<Object>(), bool(), BigInt());
  if (override != 0 || texts.split(' ').length < 5) {
    throw core.StateError(texts);
  }
  final unit = packet.copyWith(unit: const LeanSome(LeanUnit.unit)).unit;
  core.print('$size $color ${Boundaries.text('é猫🌱')} $unit');
}
