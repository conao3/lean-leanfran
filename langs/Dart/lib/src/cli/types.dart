/// The names that a translated file cannot declare, so that they have the meaning of `dart:core` and
/// the package in it. They equal `interpretedNames` of `LeanDart/Names.lean`.
const Set<String> interpretedNames = {
  'int',
  'BigInt',
  'bool',
  'String',
  'List',
  'Object',
  'Null',
  'identical',
  'LeanModel',
  'LeanEnsure',
  'leanNat',
  'LeanBlock',
  'LeanPair',
  'LeanSome',
  'LeanUnit',
  'LeanChar',
  'LeanBytes',
  'LeanExcept',
  'LeanOk',
  'LeanErr',
  'Lean',
  'ValidationException',
  'StaleBlockException',
  'LeanIOException',
  'LeanPanicException',
};

/// The words that are never identifiers.
const Set<String> reservedWords = {
  'assert',
  'break',
  'case',
  'catch',
  'class',
  'const',
  'continue',
  'default',
  'do',
  'else',
  'enum',
  'extends',
  'false',
  'final',
  'finally',
  'for',
  'if',
  'in',
  'is',
  'new',
  'null',
  'rethrow',
  'return',
  'super',
  'switch',
  'this',
  'throw',
  'true',
  'try',
  'var',
  'void',
  'while',
  'with',
};

/// A reason for which a function has no model.
final class Unsupported implements Exception {
  const Unsupported(this.message);

  final String message;

  @override
  String toString() => message;
}

/// The nesting of expressions and statements that a function can have.
const int maxDepth = 256;

const Unsupported tooDeep = Unsupported('expression too deep');

/// A type that a model can have. [DartType.nothing] is the type of `null` alone.
final class DartType {
  const DartType._(this.name, this.lean, [this.arguments = const []]);

  static const DartType integer = DartType._('int', '_root_.Int64');
  static const DartType big = DartType._('BigInt', '_root_.Int');
  static const DartType boolean = DartType._('bool', '_root_.Bool');
  static const DartType string = DartType._('String', '_root_.String');
  static const DartType unit = DartType._('LeanUnit', '_root_.Unit');
  static const DartType nothing = DartType._('Null', '');

  static DartType list(DartType item) =>
      DartType._('List<$item>', '(_root_.List ${_value(item).lean})', [item]);

  static DartType pair(DartType first, DartType second) => DartType._(
    'LeanPair<$first, $second>',
    '(_root_.Prod ${_value(first).lean} ${_value(second).lean})',
    [first, second],
  );

  static DartType _value(DartType type) => type == nothing
      ? throw const Unsupported('unsupported type of null alone')
      : type;

  final String name;
  final String lean;

  /// The item of a list, the components of a pair or the type without `?`.
  final List<DartType> arguments;

  bool get isNullable => name.endsWith('?');
  bool get isList => name.startsWith('List<') && !isNullable;
  bool get isPair => name.startsWith('LeanPair<') && !isNullable;

  /// Whether `==` compares the values, not the identity of objects.
  bool get hasEquality =>
      this == integer ||
      this == big ||
      this == boolean ||
      this == string ||
      this == unit;

  /// Whether the type is `LeanUnit` or has it. Compiled Lean code drops such arguments.
  bool get hasUnit => this == unit || arguments.any((type) => type.hasUnit);

  DartType get nullable => isNullable
      ? this
      : DartType._('$name?', '(_root_.Option ${_value(this).lean})', [this]);

  DartType get required => isNullable ? arguments.single : this;

  @override
  bool operator ==(Object other) => other is DartType && other.name == name;

  @override
  int get hashCode => name.hashCode;

  @override
  String toString() => name;
}
