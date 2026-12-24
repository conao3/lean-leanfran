/// Lean code reached a panic, a `sorry` or an unreachable branch.
final class LeanPanicException implements Exception {
  const LeanPanicException(this.message);

  final String message;

  @override
  String toString() => message;
}

/// The error of a branch that the compiler proved unreachable.
LeanPanicException unreachable() =>
    const LeanPanicException('unreachable code has been reached');

/// The panic of an access outside a buffer.
Never outOfBounds() => throw const LeanPanicException('index out of bounds');

Object? lean_sorry(int synthetic) =>
    throw const LeanPanicException("executed 'sorry'");
