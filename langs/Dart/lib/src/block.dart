/// Lean code in a Dart library. The scanner reads it from a public top-level constant:
///
/// ```dart
/// const pricing = LeanBlock('pricing', r'''
/// def total (price quantity : Nat) : Nat := price * quantity
/// ''');
/// ```
final class LeanBlock {
  const LeanBlock(this.name, this.source, {this.uses = const <String>[]});

  final String name;
  final String source;

  /// The names of the blocks that [source] imports.
  final List<String> uses;
}

/// Marks a public top-level function to verify against the definitions of a Lean block.
final class LeanModel {
  const LeanModel({this.refines, this.requires});

  /// The Lean function that the function must equal, as `<block>.<definition>`.
  final String? refines;

  /// The Lean precondition of the arguments, as `<block>.<definition>`.
  final String? requires;
}

/// A postcondition of a function. The Lean predicate takes the arguments and the result.
final class LeanEnsure {
  const LeanEnsure(this.label, this.predicate);

  final String label;
  final String predicate;
}

final class _LeanNat {
  const _LeanNat();
}

/// Marks an integer parameter or result that is a Lean `Nat`.
const _LeanNat leanNat = _LeanNat();
