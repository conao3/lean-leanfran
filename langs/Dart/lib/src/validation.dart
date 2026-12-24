/// A value that Lean or the JSON form of a type does not accept.
final class ValidationException implements Exception {
  const ValidationException(this.path, this.message);

  /// The place of the value, such as `$.items[0]`.
  final String path;
  final String message;

  @override
  String toString() => '$path: $message';
}

/// The generated code of a Lean block is missing or out of date.
final class StaleBlockException implements Exception {
  const StaleBlockException(this.message);

  final String message;

  @override
  String toString() => message;
}

/// An error that a Lean `IO` action threw.
final class LeanIOException implements Exception {
  const LeanIOException(this.message);

  final String message;

  @override
  String toString() => message;
}
