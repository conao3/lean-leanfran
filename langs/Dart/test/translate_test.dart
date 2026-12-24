import 'dart:io';

import '../lib/src/cli/types.dart';
import '../lib/src/json/parser.dart';
import '../lib/src/json/writer.dart';
import '../lib/src/utf8.dart';
import '../lib/src/version.dart';

typedef Row = Map<String, Object?>;

int _failures = 0;

void check(String name, Object? actual, Object? expected) {
  if ('$actual' == '$expected') return;
  _failures++;
  print('FAILED $name:\n  found    $actual\n  expected $expected');
}

final String _cli = Platform.script
    .resolve('../bin/leanfran.dart')
    .toFilePath();

Future<Row> run(String command, Row input) async {
  final process = await Process.start(
    Platform.resolvedExecutable,
    [_cli, command],
    environment: {
      'LEANFRAN_VERSION': leanfranVersion,
      'LEANFRAN_GENERATOR_VERSION': generatorVersion,
      'LEANFRAN_LEAN_VERSION': leanVersion,
    },
  );
  process.stdin.add(encodeUtf8Strict(writeJson(input)));
  process.stdin.close().ignore();
  final out = process.stdout.expand((bytes) => bytes).toList();
  final err = process.stderr.expand((bytes) => bytes).toList();
  final code = await process.exitCode;
  if (code != 0) {
    throw StateError('$command: $code ${String.fromCharCodes(await err)}');
  }
  return parseJson(decodeUtf8Strict(.fromList(await out)))! as Row;
}

/// The output of `translate` after `scan` for a project with [files], which [later] replaces between the
/// two commands.
Future<Row> translate(
  Map<String, String> files, [
  Map<String, String> later = const {},
]) async {
  final root = Directory.systemTemp.createTempSync('leanfran-translate');
  void write(Map<String, String> files) {
    for (final MapEntry(key: path, value: text) in files.entries) {
      File('${root.path}/$path')
        ..createSync(recursive: true)
        ..writeAsBytesSync(encodeUtf8Strict(text));
    }
  }

  try {
    write(files);
    final request = <String, Object?>{
      'format': 1,
      'root': root.path,
      'config': const <String, Object?>{},
    };
    final scan = await run('scan', {...request, 'require': const <Object?>[]});
    write(later);
    return await run('translate', {
      ...request,
      'scan': scan,
      'blocks': const <String, Object?>{},
    });
  } finally {
    root.deleteSync(recursive: true);
  }
}

List<Row> rows(Row output, String key) => (output[key]! as List).cast();

String? errorOf(Row function) => switch (function['error']) {
  {'message': final String message} => message,
  _ => null,
};

const String annotations = "import 'package:leanfran/leanfran.dart';\n";
const String marked = "@LeanEnsure('any', 'spec.any') ";

const String spec =
    '$annotations'
    "const spec = LeanBlock('spec', 'def any (_ : Int64) : Bool := true');\n";

/// The files of the cases, which one run translates, and the checks of their functions.
final Map<String, String> _files = {
  'lib/spec.dart': spec,
  'lib/other.dart': '',
};
final List<void Function(Map<String, Row> functions, Row output)> _checks = [];

String _add(String text) {
  final path = 'lib/case${_files.length}.dart';
  _files[path] = text;
  return path;
}

/// [text] is one function named `f` with the contract, and [error] its error without the line. `PATH` in
/// [error] is the file.
void isolates(String text, String error, {String rest = ''}) {
  final path = _add(
    '$annotations$rest\n$marked$text\n${marked}int ok(int x) => x;\n',
  );
  _checks.add((functions, _) {
    final found = errorOf(functions['$path:f']!);
    check(
      'the error of $rest$text',
      found?.replaceFirst(RegExp(r' at line \d+$'), ''),
      error.replaceFirst('PATH', path),
    );
    check(
      'the function after $rest$text',
      errorOf(functions['$path:ok']!),
      null,
    );
  });
}

/// A file with [text] has no model at all.
void rejects(String text, String error) {
  final path = _add(
    '$text\n${marked}int f(int x) => x;\n${marked}bool g(int x) => x == 1;\n',
  );
  _checks.add((functions, output) {
    for (final name in ['f', 'g']) {
      check(
        'the error of $name after $text',
        errorOf(functions['$path:$name']!)
            ?.replaceFirst(RegExp(r' at line \d+$'), ''),
        error,
      );
    }
    final module = rows(output, 'modules').singleWhere(
      (module) => (module['functions']! as List).contains('$path:f'),
    );
    check('the parts after $text', module['parts'], []);
  });
}

/// [rest] and [text] are inside of the closed subset.
void accepts(String text, {String rest = '', String import = annotations}) {
  final path = _add('$import$rest\n$marked$text\n');
  _checks.add((functions, _) {
    check('no error of $rest$text', errorOf(functions['$path:f']!), null);
  });
}

void fileRules() {
  // F1.
  rejects("${annotations}part 'other.dart';", 'the file has a part');
  rejects(
    "import 'package:leanfran/leanfran.dart' if (dart.library.io) 'other.dart';",
    'the file has a conditional import',
  );
  rejects(
    "${annotations}import 'package:leanfran/testing.dart' deferred as t;",
    'the file has a deferred import',
  );
  rejects(
    "${annotations}export 'other.dart' if (dart.library.io) 'spec.dart';",
    'the file has a conditional import',
  );
  accepts('int f(int x) => x;', rest: "export 'other.dart' show a hide b, c;");
  accepts('int f(int x) => x;', import: 'library a.b;\n$annotations');
  accepts(
    'int f(int x) => x;',
    import: '@Deprecated("x") library;\n$annotations',
  );
  // F2.
  for (final uri in [
    'shadow.dart',
    'spec.dart',
    'dart:core',
    'dart:math',
    'package:other/other.dart',
    'package:leanfran/src/block.dart',
    '_lean/other.dart',
    '../_lean/spec.dart',
    '/lib/_lean/spec.dart',
  ]) {
    rejects("${annotations}import '$uri';", 'the file imports $uri');
  }
  accepts('int f(int x) => x;', rest: "import '_lean/spec.dart' as l;");
  accepts(
    'int f(int x) => x;',
    rest: "import 'package:leanfran/testing.dart';",
  );
  // F3.
  for (final comment in ['// @dart=2.19', '// @dart = 3.0', '//@dart=3.0']) {
    rejects('$comment\n$annotations', 'the file selects a language version');
  }
  // F4: a name of each kind of declaration.
  for (final (declaration, name) in [
    ('class BigInt {}', 'BigInt'),
    ('abstract interface class List<T> {}', 'List'),
    ('sealed class Null {}', 'Null'),
    ('class bool = Object with M;', 'bool'),
    ('mixin class Object {}', 'Object'),
    ('mixin String {}', 'String'),
    ('base mixin int on Object {}', 'int'),
    ('enum LeanPair { a }', 'LeanPair'),
    ('extension BigInt on int {}', 'BigInt'),
    ('extension type int(num n) {}', 'int'),
    ('extension type const bool._(num n) {}', 'bool'),
    ('typedef int = num;', 'int'),
    ('typedef List<T> = Set<T>;', 'List'),
    ('typedef void String(num x);', 'String'),
    ('const leanNat = 1;', 'leanNat'),
    ('final a = 1, identical = 2;', 'identical'),
    ('late num a = f<num, num>(1), LeanOk;', 'LeanOk'),
    ('num get LeanSome => 1;', 'LeanSome'),
    ('get LeanUnit => 1;', 'LeanUnit'),
    ('set LeanErr(num x) {}', 'LeanErr'),
    ('num identical(a, b) => 1;', 'identical'),
    ('identical(a, b) => 1;', 'identical'),
    ('external num identical(a, b);', 'identical'),
    ("import 'package:leanfran/testing.dart' as int;", 'int'),
  ]) {
    rejects('$annotations$declaration', 'the file declares $name');
  }
  rejects(
    '${annotations}int g2() => 1; int g2() => 2;',
    'the file declares g2 more than once',
  );
  rejects('${annotations}augment class A {}', "unsupported syntax 'class'");
  rejects(
    '${annotations}import augment "a.dart";',
    "unsupported syntax 'augment'",
  );
  accepts(
    'int f(int x) => x;',
    rest: '''
@Deprecated("f(") abstract base class A<T extends List<int>> { int get int => 1; }
class B(var int x);
mixin class C {}
mixin D on A { void f() { class; } }
enum E { a(1), b(2); const E(num x); }
extension on A { bool get bool => true; }
extension F<T> on List<T> { int get twice => 2 * length; }
extension type G<T>(T value) {}
typedef H<T> = T Function(int, {required String? s})?;
typedef void I(int x);
const Map<String, List<int>> j = {"a": [1, 2]}, k = {};
late final l = () { return ';'; }();
int m = 1, n = 2;
get o => 1;
set p(int x) { m = x; }
(int, String) q<T>(T x, {int? y}) async* {}
int Function(int)? r(int x) => null;
external int s();
t() {}
''',
  );
}

void functionRules() {
  // N1.
  isolates('int f<T>(int x) => x;', 'generic function');
  isolates(
    'int f(int x) => g(x);',
    'calls PATH:g, which is unextracted',
    rest: 'external int g(int x);',
  );
  isolates('Future<int> f(int x) async => x;', 'async function');
  isolates('Iterable<int> f(int x) sync* {}', 'sync* function');
  isolates('Stream<int> f(int x) async* {}', 'async* function');
  isolates('int f([int x = 0]) => x;', 'optional or named parameter');
  isolates('int f(int x, {int? y}) => x;', 'optional or named parameter');
  isolates('int f(int x, y) => x;', 'parameter without a type');
  isolates('f(int x) => x;', 'function without a return type');
  // N2.
  isolates('int f(int int) => int;', 'the function declares int');
  isolates(
    'int f(int x) { final BigInt = x; return x; }',
    'the function declares BigInt',
  );
  isolates(
    'int f(List<int> x) { for (final List in x) {} return 1; }',
    'the function declares List',
  );
  isolates(
    'int f(int x) { int g(int y) => y; return g(x); }',
    'local function',
  );
  isolates(
    'int f(int x) { final g = (int y) => y; return x; }',
    "unsupported syntax 'int'",
  );
  isolates(
    'int f(int x) { final (a, b) = (x, x); return a; }',
    "unsupported syntax '('",
  );
  isolates(
    'int f(int x) => switch (x) { _ => 1 };',
    "unsupported syntax 'switch'",
  );
  isolates(
    'int f(int x) { if (x case 1) return 2; return x; }',
    "unsupported syntax 'case'",
  );
  isolates(
    'int f(int x) { try { return x; } finally {} }',
    "unsupported syntax 'try'",
  );
  accepts(r'int f(int a$) { final b$ = a$; return b$; }');
  // The keywords of Lean.
  accepts(
    'int f(int end) { var fun = end; for (final at in [fun]) { fun += at; } return fun + theorem(end); }',
    rest: 'int theorem(int x) => x;',
  );
  // N3.
  for (final type in [
    'double',
    'num',
    'Object',
    'void',
    'dynamic',
    'Set<int>',
    'List',
    'l.Tree',
  ]) {
    isolates(
      '$type f(int x) => x;',
      'unsupported type ${type.split(RegExp('[<.]')).first}',
    );
  }
  accepts(
    'int f(int x, BigInt b, bool c, String s, List<List<int?>> l, String? n) => x;',
  );
  accepts('LeanPair<int, String> f(int x) => LeanPair(x, "a");');
  accepts(
    'int f(LeanPair<int, bool>? p) { if (p == null) return 0; return p.fst; }',
  );
  accepts(
    'LeanUnit f(LeanUnit a, LeanUnit? b, List<LeanUnit> c) => b == null ? a : LeanUnit.unit;',
  );
  accepts('bool f(LeanUnit x) => x == LeanUnit.unit;');
  isolates('int f(int x) => LeanUnit.other;', "unsupported syntax 'LeanUnit'");
  isolates(
    'int f(@leanNat String x) => 1;',
    '@leanNat parameter of type String',
  );
  isolates('@leanNat int f(int x) => x;', '@leanNat result of type int');
  accepts('@leanNat BigInt f(@leanNat BigInt x, @leanNat int n) => x;');
  // N4: whatever the tables do not name. An extension cannot add a meaning, since its members are not
  // in the tables.
  isolates(
    'int f(int x) => x.twice;',
    'unsupported member twice of a value of type int',
    rest: 'extension E on int { int get twice => this * 2; }',
  );
  isolates('double f(int x) => x / 2;', 'unsupported type double');
  isolates(
    'bool f(int x) => x / 2 == 1;',
    'unsupported operator / of a value of type int',
  );
  isolates(
    'int f(int x) => x.hashCode;',
    'unsupported member hashCode of a value of type int',
  );
  isolates(r'String f(int x) => "$x";', 'string with an interpolation');
  isolates('int f(int x) { x + (x = 2); return x; }', "unsupported syntax '='");
  isolates(
    'bool f(List<int> x) => x == x;',
    'unsupported equality of values of type List<int>',
  );
  isolates(
    'int f(int x) => 9223372036854775808;',
    'unsupported number 9223372036854775808',
  );
  isolates('int f(int x) => x${' + x' * 3000};', 'expression too deep');
  isolates(
    'int f(int x) => ${'(' * 3000}x${')' * 3000};',
    'expression too deep',
  );
  isolates(
    'int f(int x) ${'{' * 3000}return x;${'}' * 3000}',
    'expression too deep',
  );
  accepts('int f(int x) => x${' + x' * 200};');
  // The limit is exact for a sum, whose terms are the levels.
  accepts('int f(int x) => x${' + x' * 255};');
  isolates('int f(int x) => x${' + x' * 256};', 'expression too deep');
  isolates(
    r"int f(int x) => '\uD800'.length;",
    'unpaired surrogate in a string',
  );
  accepts(r"int f(int x) => '\uD83D\uDE00'.length;");
  // N5.
  accepts('int f(int? x) { if (x != null) { return x; } else { return 0; } }');
  accepts('int f(int? x) { if (x == null) return 0; return x + 1; }');
  isolates(
    'int f(int? x) => x == null ? 0 : x;',
    'unsupported value of type int? as int',
  );
  isolates(
    'int f(int? x) { if (x != null) { x = x + 1; return 1; } return 0; }',
    'unsupported use of a value of type int? without ! or ??',
  );
  isolates(
    'int f(int? x) => x + 1;',
    'unsupported use of a value of type int? without ! or ??',
  );
  // N6.
  accepts(
    'int f(int x) => x <= 0 ? 0 : f(x - 1) + g(x);',
    rest: 'int g(int y) => y * 2;',
  );
  isolates('int f(int x) => max(x, 1);', 'unsupported name max');
  isolates(
    'int f(int x) => x == 0 ? 1 : g(x);',
    'calls PATH:g, which is unextracted',
    rest: 'int g(int x) => f(x - 1);',
  );
  isolates(
    'int f(int x) => g(x);',
    'calls PATH:g, which is unextracted',
    rest: 'int g(int x) => Spec.any(x);',
  );
}

/// The generated code is another library, so that its calls have no model.
void generatedCalls() {
  final path = _add('''
${annotations}import '_lean/spec.dart';
import '_lean/spec.dart' as l;
${marked}bool facade(int x) => Spec.any(x);
${marked}bool prefixed(int x) => l.Spec.any(x);
${marked}bool caller(int x) => facade(x);
${marked}bool other(int x) => x == 1;
''');
  _checks.add((functions, _) {
    String? error(String name) =>
        errorOf(functions['$path:$name']!)
            ?.replaceFirst(RegExp(r' at line \d+$'), '');
    check(
      'a facade',
      error('facade'),
      'calls generated code or another library: Spec',
    );
    check(
      'a prefix',
      error('prefixed'),
      'calls generated code or another library: l',
    );
    check(
      'the caller of a facade',
      error('caller'),
      'calls $path:facade, which is unextracted',
    );
    check('a function next to a facade', error('other'), null);
  });
}

/// The rows, the parts and the text of a file.
Future<void> model() async {
  final output = await translate({
    'pubspec.yaml': 'name: app # the name\n',
    'lib/src/calc.dart':
        '''
$annotations
const spec = LeanBlock('spec', 'def next (x : Int64) : Int64 := x + 1');
const other = LeanBlock('other', 'def P.pos (x r : Int64) : Bool := true');

int helper(int x) => x + 1;
int unused(int x) => x;

@LeanModel(refines: 'spec.next')
int next(int x) => helper(x);

@LeanModel(refines: 'spec.next', requires: 'other.P.pos')
@LeanEnsure('second', 'other.P.pos')
@LeanEnsure('first', 'other.P.pos')
int guarded(int x) => next(x) ~/ 2;

@LeanModel(refines: 'spec.next')
@leanNat BigInt natural(@leanNat BigInt x, @leanNat int n) => x + BigInt.from(n);

@LeanEnsure('Bad', 'other.P.pos')
int bad(int x) => x;
''',
  });
  final functions = {
    for (final row in rows(output, 'functions')) row['id']! as String: row,
  };
  const file = 'lib/src/calc.dart';
  check('the ids', functions.keys.toList(), [
    for (final name in ['next', 'guarded', 'natural', 'bad']) '$file:$name',
  ]);
  check(
    'a function with a csimp',
    writeJson(functions['$file:next']),
    writeJson({
      'id': '$file:next',
      'model': 'LeanDartModel.lib.src.calc.next',
      'dependencies': <Object?>[],
      'csimp': [
        {
          'label': 'refines',
          'spec': 'next',
          'extern': 'dart:package:app/src/calc.dart#next',
        },
      ],
      'data': {
        'parameters': [
          {'name': 'x', 'type': 'int', 'nat': false},
        ],
      },
    }),
  );
  final guarded = functions['$file:guarded']!;
  check('the dependencies', guarded['dependencies'], ['$file:next']);
  check('no csimp with a requires', guarded['csimp'], null);
  check(
    'the parameters',
    writeJson(functions['$file:natural']!['data']),
    writeJson({
      'parameters': [
        {'name': 'x', 'type': 'BigInt', 'nat': true},
        {
          'name': 'n',
          'type': 'int',
          'nat': true,
          'fallback': {'max': '9223372036854775807'},
        },
      ],
    }),
  );
  final bad = functions['$file:bad']!;
  check(
    'the model of an error',
    bad['model'],
    'LeanDartModel.lib.src.calc.bad',
  );
  check('a label', errorOf(bad)?.contains('Bad'), true);
  check('no data with an error', bad['data'], null);

  final module = rows(output, 'modules').single;
  check('the module', module['module'], 'LeanDartModel.lib.src.calc');
  check('the path', module['path'], 'LeanDartModel/lib/src/calc.lean');
  check(
    'the imports',
    RegExp(
      '^import .*',
      multiLine: true,
    ).allMatches(module['text']! as String).map((m) => m[0]).toList(),
    [
      'import LeanDartLib.Dart',
      'import LeanDartEmbed.Other',
      'import LeanDartEmbed.Spec',
    ],
  );
  final parts = rows(module, 'parts');
  check(
    'the users of the parts',
    [for (final part in parts) part['functions']],
    [
      ['$file:next', '$file:guarded'],
      ['$file:next', '$file:guarded'],
      ['$file:guarded'],
      ['$file:natural'],
    ],
  );
  String text(int part) => parts[part]['text']! as String;
  check('the part of next', text(1), '''
def LeanDartModel.lib.src.calc.next (x_0 : _root_.Int64) : _root_.Int64 :=
  (_root_.LeanDartModel.lib.src.calc.helper x_0)

def LeanDartModel.lib.src.calc.next.obligation.refines : Prop :=
  ∀ (x_0 : _root_.Int64), (_root_.LeanDartModel.lib.src.calc.next x_0) = (_root_.next x_0)

''');
  check('the part of guarded', text(2), '''
def LeanDartModel.lib.src.calc.guarded (x_0 : _root_.Int64) : _root_.LeanDartLib.Dart.M _root_.Int64 :=
  (_root_.LeanDartLib.Dart.tdiv (_root_.LeanDartModel.lib.src.calc.next x_0) (2 : _root_.Int64))

def LeanDartModel.lib.src.calc.guarded.obligation.refines : Prop :=
  ∀ (x_0 : _root_.Int64), (_root_.P.pos x_0) = _root_.Bool.true → (_root_.LeanDartModel.lib.src.calc.guarded x_0) = (_root_.Except.ok ((_root_.next x_0) : _root_.Int64))

def LeanDartModel.lib.src.calc.guarded.obligation.second : Prop :=
  ∀ (x_0 : _root_.Int64), (_root_.P.pos x_0) = _root_.Bool.true → _root_.LeanDartLib.Dart.Ensures (_root_.LeanDartModel.lib.src.calc.guarded x_0) (_root_.P.pos x_0)

def LeanDartModel.lib.src.calc.guarded.obligation.first : Prop :=
  ∀ (x_0 : _root_.Int64), (_root_.P.pos x_0) = _root_.Bool.true → _root_.LeanDartLib.Dart.Ensures (_root_.LeanDartModel.lib.src.calc.guarded x_0) (_root_.P.pos x_0)

''');
  check('the part of natural', text(3), '''
def LeanDartModel.lib.src.calc.natural (x_1 : _root_.Nat) (n_3 : _root_.Nat) : _root_.Int :=
  (let x_0 : _root_.Int := (_root_.Int.ofNat x_1); (let n_2 : _root_.Int64 := (_root_.Int64.ofNat n_3); (_root_.LeanDartLib.Dart.bigAdd x_0 (_root_.Int64.toInt n_2))))

def LeanDartModel.lib.src.calc.natural.obligation.refines : Prop :=
  ∀ (x_1 : _root_.Nat) (n_3 : _root_.Nat), (_root_.LeanDartModel.lib.src.calc.natural x_1 n_3) = (_root_.Int.ofNat (_root_.next x_1 n_3))

''');
  check(
    'the aggregate',
    writeJson(output['aggregates']),
    writeJson([
      {
        'module': 'LeanDartModels',
        'path': 'LeanDartModels.lean',
        'text': 'import LeanDartModel.lib.src.calc\n',
      },
    ]),
  );
}

/// `scan` stops at a contract in a part, and `translate` does not trust it.
Future<void> partOf() async {
  const text = '${marked}int f(int x) => x;\n';
  final output = await translate(
    {'lib/spec.dart': spec, 'lib/a.dart': '$annotations$text'},
    {'lib/a.dart': "part of 'spec.dart';\n$text"},
  );
  check(
    'the error of a part',
    errorOf(rows(output, 'functions').single),
    'the file has a part at line 1',
  );
}

/// The names that the translator interprets are those that the generator keeps for itself.
void names() {
  final text = File.fromUri(Platform.script.resolve('../LeanDart/Names.lean'))
      .readAsStringSync();
  final list = RegExp(r'def interpretedNames : List String :=\s*\[([^\]]*)\]')
      .firstMatch(text)![1]!;
  check('interpretedNames', {
    for (final match in RegExp('"([^"]+)"').allMatches(list)) match[1],
  }, interpretedNames);
  check('exports of leanfran.dart', <String>[], [
    for (final name in _exports())
      if (!interpretedNames.contains(name)) name,
  ]);
}

/// The names that `leanfran.dart` exports.
Set<String> _exports() {
  final library = Platform.script.resolve('../lib/leanfran.dart');
  String read(Uri uri) => File.fromUri(uri).readAsStringSync();
  Set<String> words(String text) => {
    for (final word in RegExp(r'\w+').allMatches(text)) word[0]!,
  };
  // A type, or else a variable or a function.
  final declaration = RegExp(
    r'^(?:\w+ )*?(?:class|enum|typedef|mixin(?! class)|extension type|extension(?! type)) (\w+)|^(?!import |export |library|part )\w[\w<>?, ]* (\w+)(?= =|;|\()',
    multiLine: true,
  );
  final names = <String>{};
  final export = RegExp(r"^export '([^']+)'([^;]*);", multiLine: true);
  for (final match in export.allMatches(read(library))) {
    final [uri, combinator] = [match[1]!, match[2]!];
    final listed = words(combinator);
    if (listed.remove('show')) {
      names.addAll(listed);
      continue;
    }
    final text = read(library.resolve(uri));
    names.addAll({
      for (final found in declaration.allMatches(text))
        if ((found[1] ?? found[2])! case final name
            when !name.startsWith('_') && !listed.contains(name))
          name,
    });
  }
  check('names of leanfran.dart', names.contains('LeanUnit'), true);
  return names;
}

Future<void> main() async {
  names();
  fileRules();
  functionRules();
  generatedCalls();
  final (output, _, _) = await (translate(_files), model(), partOf()).wait;
  final functions = {
    for (final row in rows(output, 'functions')) row['id']! as String: row,
  };
  for (final check in _checks) {
    check(functions, output);
  }
  print('translate_test.dart: ${_files.length - 2} files, $_failures failed');
  if (_failures > 0) throw StateError('$_failures checks failed');
}
