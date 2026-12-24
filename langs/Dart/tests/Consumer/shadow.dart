/// Declarations with the names that generated code uses. No name of a generated library resolves to them.
library;

/// Hides the `int` of `dart:core`.
class int {}

/// Hides the `String` of `dart:core`.
class String {}

/// Hides the `List` of `dart:core`.
class List<T> {}

/// Hides the `Object` of `dart:core`.
class Object {}

/// Hides the `bool` of `dart:core`.
class bool {}

/// Hides the `BigInt` of `dart:core`.
class BigInt {}

/// Hides the `Type` of `dart:core`.
class Type {}

/// Hides the `LeanCodec` of the runtime.
class LeanCodec<T> {}
