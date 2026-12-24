import 'package:leanfran/leanfran.dart';

import 'boundaries.dart';

// The analyzer reports an error with the code of its comment for each marked line, and no other one.
class Smaller extends Small { // INVALID_USE_OF_TYPE_OUTSIDE_LIBRARY
  Smaller() : super._(BigInt.from(100)); // UNDEFINED_CONSTRUCTOR_IN_INITIALIZER
}

class Fake implements Small { // INVALID_USE_OF_TYPE_OUTSIDE_LIBRARY
  @override
  Object? noSuchMethod(Invocation invocation) => null;
}

class Bush extends Tree {} // INVALID_USE_OF_TYPE_OUTSIDE_LIBRARY

class Shrub implements Tree { // INVALID_USE_OF_TYPE_OUTSIDE_LIBRARY
  @override
  Object? noSuchMethod(Invocation invocation) => null;
}

class Blue implements Color { // IMPLEMENTS_NON_CLASS
  @override
  Object? noSuchMethod(Invocation invocation) => null;
}

class Char implements LeanChar { // INVALID_USE_OF_TYPE_OUTSIDE_LIBRARY
  @override
  int get codePoint => 0xd800;
}

class Functions extends Boundaries {} // INVALID_USE_OF_TYPE_OUTSIDE_LIBRARY

Object small() => Small._(BigInt.from(100)); // NEW_WITH_UNDEFINED_CONSTRUCTOR
Object limits() => Limits._(3, 'abcd', [], [], BigInt.zero, null); // NEW_WITH_UNDEFINED_CONSTRUCTOR
Object leaf() => TreeLeaf._(LeanBytes.fromList([])); // NEW_WITH_UNDEFINED_CONSTRUCTOR
Object made() => Small._make([BigInt.from(100)]); // UNDEFINED_METHOD
Object variant() => Small.$codec._variants; // UNDEFINED_GETTER
Object facade() => Boundaries(); // INSTANTIATE_ABSTRACT_CLASS

void assign(Small x, Limits y) {
  x.value = BigInt.from(100); // ASSIGNMENT_TO_FINAL
  y.xs = []; // ASSIGNMENT_TO_FINAL
}

int size(Tree tree) => switch (tree) { // NON_EXHAUSTIVE_SWITCH_EXPRESSION
  TreeLeaf() => 0,
};
