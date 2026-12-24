#!/usr/bin/env bash
# Compare the Lean models of Dart functions with their evaluation on the Dart VM, for the same arguments: the
# results and the kinds of the errors. SEED and EXPRESSIONS change the random functions.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
package=$root/langs/Dart
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
export HOME=$work/home
project=$work/project
lean=$work/lean
mkdir -p "$HOME" "$project/lib" "$project/.dart_tool" "$work/leanfran/lib" "$lean/LeanDartLib" "$lean/LeanDartEmbed"

# The annotations alone, so that the test does not need the runtime.
printf "export 'file://%s/lib/src/block.dart';\n" "$package" >"$work/leanfran/lib/leanfran.dart"
printf 'name: app\n' >"$project/pubspec.yaml"
printf '{"configVersion":2,"packages":[{"name":"leanfran","rootUri":"file://%s","packageUri":"lib/"},{"name":"app","rootUri":"file://%s","packageUri":"lib/"}]}\n' \
    "$work/leanfran" "$project" >"$project/.dart_tool/package_config.json"

cat >"$project/lib/fixed.dart" <<'DART'
import 'package:leanfran/leanfran.dart';

const spec = LeanBlock('spec', r'''
def any1 {α β : Type} (_ : α) (_ : β) : Bool := true
def any2 {α β γ : Type} (_ : α) (_ : β) (_ : γ) : Bool := true
def any3 {α β γ δ : Type} (_ : α) (_ : β) (_ : γ) (_ : δ) : Bool := true
def any7 {α : Type} (_ _ _ : Int64) (_ : Bool) (_ : Option Int64) (_ : String) (_ : List Int64) (_ : α) : Bool := true
''');

// int
@LeanEnsure('any', 'spec.any1') int intAbs(int a) => a.abs();
@LeanEnsure('any', 'spec.any1') int intNeg(int a) => -a;
@LeanEnsure('any', 'spec.any1') int intNot(int a) => ~a;
@LeanEnsure('any', 'spec.any1') int intSign(int a) => a.sign;
@LeanEnsure('any', 'spec.any1') bool intEven(int a) => a.isEven;
@LeanEnsure('any', 'spec.any1') bool intOdd(int a) => a.isOdd;
@LeanEnsure('any', 'spec.any1') bool intNegative(int a) => a.isNegative;
@LeanEnsure('any', 'spec.any2') int intAdd(int a, int b) => a + b;
@LeanEnsure('any', 'spec.any2') int intSub(int a, int b) => a - b;
@LeanEnsure('any', 'spec.any2') int intMul(int a, int b) => a * b;
@LeanEnsure('any', 'spec.any2') int intDiv(int a, int b) => a ~/ b;
@LeanEnsure('any', 'spec.any2') int intMod(int a, int b) => a % b;
@LeanEnsure('any', 'spec.any2') int intRem(int a, int b) => a.remainder(b);
@LeanEnsure('any', 'spec.any2') int intShl(int a, int b) => a << b;
@LeanEnsure('any', 'spec.any2') int intShr(int a, int b) => a >> b;
@LeanEnsure('any', 'spec.any2') int intUshr(int a, int b) => a >>> b;
@LeanEnsure('any', 'spec.any2') int intAnd(int a, int b) => a & b;
@LeanEnsure('any', 'spec.any2') int intOr(int a, int b) => a | b;
@LeanEnsure('any', 'spec.any2') int intXor(int a, int b) => a ^ b;
@LeanEnsure('any', 'spec.any2') bool intLt(int a, int b) => a < b;
@LeanEnsure('any', 'spec.any2') bool intLe(int a, int b) => a <= b;
@LeanEnsure('any', 'spec.any2') bool intGt(int a, int b) => a > b;
@LeanEnsure('any', 'spec.any2') bool intGe(int a, int b) => a >= b;
@LeanEnsure('any', 'spec.any2') bool intEq(int a, int b) => a == b;
@LeanEnsure('any', 'spec.any2') bool intNe(int a, int b) => a != b;
@LeanEnsure('any', 'spec.any1')
List<int> literals(int a) =>
    [-9223372036854775808, 9223372036854775807, 0xFFFFFFFFFFFFFFFF, 0x7f, 1_000, -0x10, -5.abs(), a];

// BigInt
@LeanEnsure('any', 'spec.any1') BigInt bigFrom(int a) => BigInt.from(a) * BigInt.from(a) - BigInt.one + BigInt.two;
@LeanEnsure('any', 'spec.any1') BigInt bigNeg(BigInt a) => -a;
@LeanEnsure('any', 'spec.any1') BigInt bigNot(BigInt a) => ~a;
@LeanEnsure('any', 'spec.any1') BigInt bigAbs(BigInt a) => a.abs();
@LeanEnsure('any', 'spec.any1') int bigSign(BigInt a) => a.sign;
@LeanEnsure('any', 'spec.any1') List<bool> bigFlags(BigInt a) => [a.isEven, a.isOdd, a.isNegative, a == BigInt.zero];
@LeanEnsure('any', 'spec.any2') BigInt bigAdd(BigInt a, BigInt b) => a + b;
@LeanEnsure('any', 'spec.any2') BigInt bigSub(BigInt a, BigInt b) => a - b;
@LeanEnsure('any', 'spec.any2') BigInt bigMul(BigInt a, BigInt b) => a * b;
@LeanEnsure('any', 'spec.any2') BigInt bigDiv(BigInt a, BigInt b) => a ~/ b;
@LeanEnsure('any', 'spec.any2') BigInt bigMod(BigInt a, BigInt b) => a % b;
@LeanEnsure('any', 'spec.any2') BigInt bigRem(BigInt a, BigInt b) => a.remainder(b);
@LeanEnsure('any', 'spec.any2') BigInt bigAnd(BigInt a, BigInt b) => a & b;
@LeanEnsure('any', 'spec.any2') BigInt bigOr(BigInt a, BigInt b) => a | b;
@LeanEnsure('any', 'spec.any2') BigInt bigXor(BigInt a, BigInt b) => a ^ b;
@LeanEnsure('any', 'spec.any2') BigInt bigShl(BigInt a, int distance) => a << distance;
@LeanEnsure('any', 'spec.any2') BigInt bigShr(BigInt a, int distance) => a >> distance;
@LeanEnsure('any', 'spec.any2')
List<bool> bigCompare(BigInt a, BigInt b) => [a < b, a <= b, a > b, a >= b, a == b, a != b];

// bool
@LeanEnsure('any', 'spec.any2')
List<bool> logic(bool a, bool b) => [a && b, a || b, a & b, a | b, a ^ b, !a, a == b, a != b];
@LeanEnsure('any', 'spec.any2') bool shortCircuit(int a, int b) => b != 0 && a ~/ b > 1 || a == 0 || a % b == 1;

// String
@LeanEnsure('any', 'spec.any1') int textLength(String a) => a.length;
@LeanEnsure('any', 'spec.any1') List<bool> textEmpty(String a) => [a.isEmpty, a.isNotEmpty];
@LeanEnsure('any', 'spec.any2') String textConcat(String a, String b) => a + '\u{1F600}\n"\\\x00\$' r'\x' + b;
@LeanEnsure('any', 'spec.any2') List<bool> textEqual(String a, String b) => [a == b, a != b, a + b == b + a];

// List
@LeanEnsure('any', 'spec.any1') List<bool> listEmpty(List<int> xs) => [xs.isEmpty, xs.isNotEmpty];
@LeanEnsure('any', 'spec.any1') int listLength(List<int> xs) => xs.length;
@LeanEnsure('any', 'spec.any2') int listGet(List<int> xs, int i) => xs[i];
@LeanEnsure('any', 'spec.any2') List<int?> listNullable(List<int> xs, int i) => [xs.isEmpty ? null : xs[i], null, i];
@LeanEnsure('any', 'spec.any2') List<int> listConcat(List<int> xs, List<int> ys) => xs + [1, 2] + ys + [];
@LeanEnsure('any', 'spec.any1')
int listSum(List<int> xs) {
  var sum = 0;
  for (final x in xs) {
    if (x == 5) continue;
    if (x == 13) break;
    if (x == 21) return -1;
    sum += x;
  }
  return sum;
}
@LeanEnsure('any', 'spec.any2')
int listNested(List<int> xs, List<int> ys) {
  int sum = 0;
  for (int x in xs) {
    for (var y in ys) {
      if (y > x) break;
      if (x == y) return sum;
      sum = sum + x * y;
    }
    sum++;
  }
  return sum;
}

// null
@LeanEnsure('any', 'spec.any1') int nullBang(int? a) => a!;
@LeanEnsure('any', 'spec.any2') int nullDefault(int? a, int b) => a ?? b;
@LeanEnsure('any', 'spec.any2') int? nullChain(int? a, int? b) => a ?? b;
@LeanEnsure('any', 'spec.any2') int nullThrow(int? a, int b) => a ?? 7 ~/ b;
@LeanEnsure('any', 'spec.any1') int? nullAware(int? a) => a?.abs();
@LeanEnsure('any', 'spec.any2') int? nullShort(int? a, int b) => a?.abs().remainder(b).sign;
@LeanEnsure('any', 'spec.any1') int nullLength(String? a) => (a?.length)! + (a?.length ?? 0);
@LeanEnsure('any', 'spec.any2') List<bool> nullEqual(int? a, int? b) => [a == b, a != b, a == null, null != b, a == 1];
@LeanEnsure('any', 'spec.any1') int? nullEnd(int a) { if (a > 0) return a; }
@LeanEnsure('any', 'spec.any2')
int promoted(int? a, int? b) {
  if (a == null) return -1;
  var sum = a;
  if (b != null) {
    sum += b;
  } else {
    sum -= 1;
  }
  return sum * a;
}
@LeanEnsure('any', 'spec.any1')
int assigned(int? a) {
  int? x;
  x ??= a;
  x ??= 3;
  x = x! + 1;
  return x!;
}

// Statements
@LeanEnsure('any', 'spec.any1')
int whileLoop(int small) {
  var n = small, steps = 0;
  while (n > 1) {
    n = n.isEven ? n ~/ 2 : 3 * n + 1;
    ++steps;
  }
  return steps;
}
@LeanEnsure('any', 'spec.any1')
int doLoop(int small) {
  var i = 0;
  do {
    i++;
    if (i == 3) continue;
    if (i > 20) break;
  } while (i < small);
  return i;
}
@LeanEnsure('any', 'spec.any2')
int forLoop(int small, int b) {
  final int limit;
  if (small > 10) {
    limit = 10;
  } else {
    limit = small;
  }
  int sum = 0;
  for (int i = 0, j = limit; i < j; i++, j -= 1) {
    if (i == 2) continue;
    for (;;) {
      if (sum > b) return sum;
      break;
    }
    sum += i * j;
  }
  return sum;
}
@LeanEnsure('any', 'spec.any1')
int compound(int a) {
  var x = a;
  x += 3; x -= 1; x *= 5; x ~/= 2; x %= 1000; x <<= 3; x >>= 1; x >>>= 1; x &= 0xff; x |= 0x100; x ^= 0x11; x++; --x;
  return x;
}
@LeanEnsure('any', 'spec.any1')
int shadow(int a) {
  var x = a;
  { final y = x + 1; x = y; }
  { final y = true; if (y) { final x = 5; if (x == a) return x; } }
  return x;
}
@LeanEnsure('any', 'spec.any1')
int thrown(int a) {
  if (a < 0) throw 'negative';
  if (a == 0) { throw a ~/ 0; }
  return a;
}
@LeanEnsure('any', 'spec.any1')
int factorial(int small) => small <= 1 ? 1 : small * factorial(small - 1);
@LeanEnsure('any', 'spec.any2')
BigInt power(BigInt a, int small) => small <= 0 ? BigInt.one : _square(power(a, small ~/ 2)) * (small.isOdd ? a : BigInt.one);
BigInt _square(BigInt a) => a * a;
@LeanEnsure('any', 'spec.any2')
int order(int a, int b) => [a ~/ b, a << b, _fail(a)][0];
int _fail(int a) { if (a == 1) throw 'one'; return a; }
@LeanEnsure('any', 'spec.any1') int natInt(@leanNat int natural) => natural + 1;
@LeanEnsure('any', 'spec.any1') @leanNat BigInt natBig(@leanNat BigInt natural) => natural + BigInt.one;
@LeanEnsure('any', 'spec.any3') int conditional(int a, int b, bool c) => c ? a : b > 0 ? b : a - b;
DART

cat >"$work/random.dart" <<'DART'
import 'dart:math';

/// Prints functions whose expressions have few parentheses, so that they compare the precedence of the operators.
void main(List<String> args) {
  final random = Random(int.parse(args[0]));
  T pick<T>(List<T> from) => from[random.nextInt(from.length)];
  late String Function(int) integer;
  late String Function(int) boolean;
  String operand(int depth) => switch (random.nextInt(depth > 0 ? 9 : 6)) {
    0 => 'a',
    1 => 'b',
    2 => 'c',
    3 => pick(['0', '1', '2', '3', '63', '0xFF', '9223372036854775807']),
    4 => pick(['-1', '-2', '-a', '~b', '- -c', '-~a', '-9223372036854775808']),
    5 => pick(['n! ', '(n?.sign ?? a)', '(n ?? b)', 'a.abs()', '-b.abs()', 'xs.length', 'xs[a & 1]', 's.length']),
    6 => '(${boolean(depth - 1)} ? ${integer(depth - 1)} : ${integer(depth - 1)})',
    _ => '(${integer(depth - 1)})',
  };
  integer = (depth) {
    final text = StringBuffer(operand(depth));
    for (var i = random.nextInt(4); i > 0; i--) {
      final operator = pick(['+', '-', '*', '~/', '%', '&', '|', '^', '+', '-', '*', '&', '|', '^', '<<', '>>', '>>>']);
      // Two signs without a space are another operator.
      text.write('${pick(['', ' ', '\n'])}$operator ${operand(depth)}');
    }
    return '$text';
  };
  boolean = (depth) {
    String term() => switch (random.nextInt(6)) {
      0 => pick(['p', '!p', 'n == null', 'n != c', 's.isEmpty', "s + 'x' == s", 'xs.isNotEmpty']),
      1 => '!(${depth > 0 ? boolean(depth - 1) : 'p'})',
      _ => '${integer(depth - 1)}${pick(['<', '<=', '>', '>=', '==', '!=', ' < ', ' == '])}${integer(depth - 1)}',
    };
    final text = StringBuffer(term());
    for (var i = random.nextInt(3); i > 0; i--) {
      text.write('${pick([' && ', '||', ' || ', '&&'])}${term()}');
    }
    return '$text';
  };
  print("import 'package:leanfran/leanfran.dart';\n");
  for (var i = 0; i < int.parse(args[1]); i++) {
    final (type, value) = i.isEven ? ('int', integer(2)) : ('bool', boolean(2));
    print("@LeanEnsure('any', 'spec.any7')");
    print('$type random$i(int a, int b, int c, bool p, int? n, String s, List<int> xs) => $value;');
  }
}
DART

cat >"$work/drive.dart" <<DART
import 'dart:io';
import 'dart:math';
import 'file://$package/lib/src/json/parser.dart';
DART
cat >>"$work/drive.dart" <<'DART'

typedef Json = Map<String, Object?>;
typedef Values = List<(String, String)>;

/// The values of each type in Dart and in Lean, and of the parameters with a name that limits them.
Values integers(List<String> values, [String type = 'Int64']) => [for (final v in values) (v, '($v : $type)')];
Values bigs(List<String> values, [String type = 'Int']) => [for (final v in values) ("BigInt.parse('$v')", '($v : $type)')];
Values nullable(Values values) => [('null', 'none'), for (final (d, l) in values) (d, '(some $l)')];
Values texts(List<String> values) => [
  for (final v in values)
    ('String.fromCharCodes([${v.codeUnits.join(', ')}])', '(String.ofList [${[for (final r in v.runes) 'Char.ofNat $r'].join(', ')}])'),
];
final Values ints = integers([
  '-9223372036854775808', '-9223372036854775807', '-4294967296', '-65', '-7', '-2', '-1', '0', '1', '2', '3', '7', '31',
  '63', '64', '65', '2147483648', '9223372036854775806', '9223372036854775807',
]);
final Map<String, Values> byType = {
  'int': ints,
  'BigInt': bigs([
    '-340282366920938463463374607431768211457', '-18446744073709551616', '-9223372036854775809', '-256', '-7', '-3', '-1',
    '0', '1', '2', '3', '255', '9223372036854775808', '18446744073709551615', '340282366920938463463374607431768211456',
  ]),
  'bool': [('true', 'true'), ('false', 'false')],
  'String': texts(['', 'a', 'é', '€', '\u{1F600}', 'a\u{1F600}b\u{10FFFF}', '\u0000"\\', 'e\u0301', '\uFFFF']),
  'List<int>': [
    ('<int>[]', '[]'), ('[7]', '[7]'), ('[3, -4]', '[3, -4]'), ('[1, 5, 13, 2]', '[1, 5, 13, 2]'), ('[4, 21, 1]', '[4, 21, 1]'),
    ('[9223372036854775807, 2]', '[9223372036854775807, 2]'),
  ],
  'int?': nullable(ints),
  'String?': nullable(texts(['', 'a\u{1F600}'])),
};
final Map<String, Values> byName = {
  'small': integers(['-9223372036854775808', '-1', '0', '1', '2', '3', '4', '7', '9', '20', '27']),
  'distance': integers(['-9223372036854775808', '-1', '0', '1', '63', '64', '65', '200']),
};

void main(List<String> args) {
  final random = Random(int.parse(args[1]));
  final result = parseJson(File(args[0]).readAsStringSync())! as Json;
  final dart = StringBuffer();
  final lean = StringBuffer();
  final tables = <String, String>{};
  final definitions = StringBuffer();
  final body = StringBuffer();
  String table(String key, Values values, String type) => tables.putIfAbsent('$key $type', () {
    final name = 'values${tables.length}';
    dart.writeln('final $name = [${values.map((v) => v.$1).join(', ')}];');
    definitions.writeln('def $name : Array ($type) := #[${values.map((v) => v.$2).join(', ')}]');
    return name;
  });
  String leanType(String type) => switch (type) {
    'int' => 'Int64',
    'BigInt' => 'Int',
    'bool' => 'Bool',
    'String' => 'String',
    'List<int>' => 'List Int64',
    'int?' => 'Option Int64',
    'String?' => 'Option String',
    _ => throw StateError('no values of type $type'),
  };
  for (final row in (result['functions']! as List<Object?>).cast<Json>()) {
    if (row['error'] != null) {
      stderr.writeln('test-model.sh: ${row['error']}');
      exit(1);
    }
    final name = (row['id']! as String).split(':').last;
    final parameters = ((row['data']! as Json)['parameters']! as List<Object?>).cast<Json>();
    final names = <String>[];
    final sizes = <int>[];
    for (final p in parameters) {
      final type = p['type']! as String;
      final values = p['nat'] == true
          ? (type == 'int' ? integers : bigs)(['0', '1', '9223372036854775806', '9223372036854775807'], 'Nat')
          : byName[p['name']] ?? byType[type]!;
      names.add(table('${byName.containsKey(p['name']) || p['nat'] == true ? p['name'] : ''} $type', values, p['nat'] == true ? 'Nat' : leanType(type)));
      sizes.add(values.length);
    }
    // Every combination, or some of them for many parameters.
    final count = sizes.fold(1, (a, b) => a * b);
    final rows = [
      if (parameters.length <= 3)
        for (var i = 0; i < count; i++) [for (var j = 0, n = i; j < sizes.length; n ~/= sizes[j], j++) n % sizes[j]]
      else
        for (var i = 0; i < 60; i++) [for (final size in sizes) random.nextInt(size)],
    ];
    final calls = [for (var j = 0; j < names.length; j++) '${names[j]}[t[$j]]'].join(', ');
    body.writeln("  for (final t in const <List<int>>$rows) {\n    show('$name \$t', () => $name($calls));\n  }");
    lean.writeln('def run_$name : IO Unit := do\n  for t in rows "${[for (final r in rows) r.join(' ')].join(',')}" do');
    lean.writeln('    IO.println s!"$name {t} {Show.text (_root_.${row['model']} ${[for (var j = 0; j < names.length; j++) '${names[j]}[t[$j]!]!'].join(' ')})}"');
    lean.writeln('#eval run_$name\n');
  }
  File(args[2]).writeAsStringSync("""
import 'package:app/fixed.dart';
import 'package:app/random.dart';
$dart
String text(Object? value) => switch (value) {
  final String s => '"\${s.runes.join(',')}"',
  final List<Object?> xs => '[\${xs.map(text).join(', ')}]',
  _ => '\$value',
};

// An index error is also an ArgumentError.
String kind(Object e) => switch (e) {
  IntegerDivisionByZeroException() => 'divisionByZero',
  RangeError() => 'indexOutOfRange',
  ArgumentError() => 'argumentError',
  TypeError() => 'nullCheck',
  String() || int() => 'thrown',
  _ => 'unexpected \$e',
};

void show(String call, Object? Function() run) {
  String result;
  try {
    result = text(run());
  } catch (e) {
    result = kind(e);
  }
  print('\$call \$result');
}

void main() {
$body}
""");
  File(args[3]).writeAsStringSync("""
import LeanDartModels
open LeanDartLib.Dart

class Show (α : Type) where
  text : α → String

instance : Show Int64 := ⟨toString⟩
instance : Show Int := ⟨toString⟩
instance : Show Bool := ⟨toString⟩
instance : Show String := ⟨fun s => "\\"" ++ ",".intercalate (s.toList.map fun c => toString c.toNat) ++ "\\""⟩
instance [Show α] : Show (Option α) := ⟨fun | some x => Show.text x | none => "null"⟩
instance [Show α] : Show (List α) := ⟨fun xs => "[" ++ ", ".intercalate (xs.map Show.text) ++ "]"⟩
instance [Show α] : Show (M α) := ⟨fun
  | .ok x => Show.text x
  | .error e => ((reprStr e).splitOn ".").getLast!⟩

-- Lean reads a string faster than a list of lists.
def rows (text : String) : List (List Nat) := (text.splitOn ",").map fun row => (row.splitOn " ").map String.toNat!

$definitions
$lean""");
}
DART

version() { sed -n "s/^const String $1 = '\(.*\)';/\1/p" "$package/lib/src/version.dart"; }
LEANFRAN_VERSION=$(version leanfranVersion)
LEANFRAN_GENERATOR_VERSION=$(version generatorVersion)
LEANFRAN_LEAN_VERSION=$(version leanVersion)
export LEANFRAN_VERSION LEANFRAN_GENERATOR_VERSION LEANFRAN_LEAN_VERSION
seed=${SEED:-1}
dart "$work/random.dart" "$seed" "${EXPRESSIONS:-120}" >"$project/lib/random.dart"
printf '{"format":1,"root":"%s","config":{},"require":[]}' "$project" |
    dart "$package/bin/leanfran.dart" scan >"$work/scan.json"
printf '{"format":1,"root":"%s","config":{},"blocks":{},"scan":%s}' "$project" "$(cat "$work/scan.json")" |
    dart "$package/bin/leanfran.dart" translate >"$work/translation.json"

# The workspace of the compiler: the support library, the blocks and the modules of the translation.
cat >"$work/write.dart" <<DART
import 'dart:io';
import 'file://$package/lib/src/json/parser.dart';
DART
cat >>"$work/write.dart" <<'DART'

typedef Json = Map<String, Object?>;

void main(List<String> args) {
  Json read(String path) => parseJson(File(path).readAsStringSync())! as Json;
  void write(Json module, String text) => File('${args[2]}/${module['path']}')
    ..createSync(recursive: true)
    ..writeAsStringSync(text);
  List<Json> list(Json json, String key) => ((json[key] ?? const <Object?>[]) as List<Object?>).cast();
  for (final block in list(read(args[0]), 'blocks')) {
    write(block, '${block['prelude']}${block['text']}${block['postlude']}');
  }
  final translation = read(args[1]);
  for (final module in [...list(translation, 'modules'), ...list(translation, 'aggregates')]) {
    write(module, '${module['text']}${[for (final p in list(module, 'parts')) p['text']].join()}${module['tail'] ?? ''}');
  }
}
DART
dart "$work/write.dart" "$work/scan.json" "$work/translation.json" "$lean"
dart "$work/drive.dart" "$work/translation.json" "$seed" "$project/lib/main.dart" "$lean/Main.lean"
cp "$package/lean/LeanDartLib/Dart.lean" "$lean/LeanDartLib/"
cp "$root/lean-toolchain" "$lean/"
printf 'name = "model"\ndefaultTargets = ["LeanDartModels"]\n' >"$lean/lakefile.toml"
for library in LeanDartEmbed LeanDartModels LeanDartLib LeanDartModel; do
    printf '\n[[lean_lib]]\nname = "%s"\n' "$library" >>"$lean/lakefile.toml"
done
(cd "$lean" && lake --no-ansi build LeanDartModels >"$work/build" 2>&1) || { cat "$work/build" >&2; exit 1; }

dart --packages="$project/.dart_tool/package_config.json" "$project/lib/main.dart" >"$work/dart.txt"
(cd "$lean" && lake env lean Main.lean) >"$work/lean.txt" || { grep -m 20 error "$work/lean.txt" >&2; exit 1; }
if ! diff "$work/dart.txt" "$work/lean.txt" >"$work/diff"; then
    head -n 40 "$work/diff" >&2
    echo "test-model.sh: Dart (<) and Lean (>) differ; SEED=$seed" >&2
    exit 1
fi
if grep -m 5 -E 'unexpected|exhausted' "$work/dart.txt" >&2; then exit 1; fi
for kind in divisionByZero argumentError indexOutOfRange nullCheck thrown; do
    printf 'test-model.sh: %s %s\n' "$(grep -c " $kind\$" "$work/dart.txt")" "$kind"
done
echo "test-model.sh: $(cut -d ' ' -f 1 "$work/dart.txt" | sort -u | wc -l | tr -d ' ') functions and $(wc -l <"$work/dart.txt" | tr -d ' ') calls agree"
