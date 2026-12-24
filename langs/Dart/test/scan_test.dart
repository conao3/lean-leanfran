import 'dart:io';

import '../lib/src/block_hash.dart';
import '../lib/src/json/parser.dart';
import '../lib/src/json/writer.dart';
import '../lib/src/utf8.dart';
import '../lib/src/version.dart';

int _failures = 0;

void check(String name, Object? actual, Object? expected) {
  if ('$actual' == '$expected') return;
  _failures++;
  print('FAILED $name:\n  found    $actual\n  expected $expected');
}

typedef Result = ({int code, String out, String err});

const Map<String, String> compiler = {
  'LEANFRAN_VERSION': leanfranVersion,
  'LEANFRAN_GENERATOR_VERSION': generatorVersion,
  'LEANFRAN_LEAN_VERSION': leanVersion,
};

final String _source = Platform.script
    .resolve('../bin/leanfran.dart')
    .toFilePath();

/// The command. The tests compile it once, since the VM needs most of its time for that.
String _cli = _source;

Future<Result> run(
  List<String> args, {
  List<int> input = const [],
  Map<String, String> environment = compiler,
}) async {
  final process = await Process.start(
    Platform.resolvedExecutable,
    [_cli, ...args],
    environment: {
      for (final e in Platform.environment.entries)
        if (!e.key.startsWith('LEANFRAN_')) e.key: e.value,
      ...environment,
    },
    includeParentEnvironment: false,
  );
  // A command that rejects its arguments does not read the input.
  process.stdin.done.ignore();
  process.stdin.add(input);
  process.stdin.close().ignore();
  final out = process.stdout.expand((bytes) => bytes).toList();
  final err = process.stderr.expand((bytes) => bytes).toList();
  return (
    code: await process.exitCode,
    out: decodeUtf8Strict(.fromList(await out)),
    err: decodeUtf8Strict(.fromList(await err)),
  );
}

/// A project that is deleted after the test.
Future<T> project<T>(
  Map<String, String> files,
  Future<T> Function(Directory) body,
) async {
  final root = Directory.systemTemp.createTempSync('leanfran-scan');
  try {
    for (final MapEntry(key: path, value: text) in files.entries) {
      File('${root.path}/$path')
        ..createSync(recursive: true)
        ..writeAsBytesSync(encodeUtf8Strict(text));
    }
    return await body(root);
  } finally {
    root.deleteSync(recursive: true);
  }
}

Future<Result> scanAt(Directory root, [Object? config]) => run(
  ['scan'],
  input: encodeUtf8Strict(
    writeJson({
      'format': 1,
      'root': root.path,
      'config': config ?? const <String, Object?>{},
      'require': const <Object?>[],
    }),
  ),
);

Map<String, Object?> parsed(Result result) {
  if (result.code != 0) throw StateError('scan failed: $result');
  return parseJson(result.out)! as Map<String, Object?>;
}

Future<Map<String, Object?>> scan(Map<String, String> files) =>
    project(files, (root) async => parsed(await scanAt(root)));

List<Map<String, Object?>> rows(Map<String, Object?> scan, String key) =>
    (scan[key]! as List<Object?>).cast();

final List<Future<void> Function()> _tests = [];

void rejects(String text, String place, String message) {
  _tests.add(() async {
    final result = await project({'lib/a.dart': text}, scanAt);
    final ok =
        result.code == 254 &&
        result.out.isEmpty &&
        result.err.startsWith('lib/a.dart:$place: error: ') &&
        result.err.contains(message);
    check('error of $text', ok ? 'ok' : result, 'ok');
  });
}

void commands() {
  void exits(
    List<String> args,
    int code,
    String message, {
    String input = '',
    Map<String, String> environment = compiler,
  }) {
    _tests.add(() async {
      final result = await run(
        args,
        input: encodeUtf8Strict(input),
        environment: environment,
      );
      final text = code == 0 ? result.out : result.err;
      final other = code == 0 ? result.err : result.out;
      final ok =
          result.code == code &&
          other.isEmpty &&
          (message.endsWith('\n') ? text == message : text.startsWith(message));
      check('$args $input: $message', ok ? 'ok' : result, 'ok');
    });
  }

  Map<String, String> except(String name, [String? value]) => {
    for (final e in compiler.entries)
      if (e.key != name) e.key: e.value,
    name: ?value,
  };

  exits(['--version'], 0, '$leanfranVersion\n', environment: const {});
  exits([], 252, 'usage: leanfran-dart <command>\n');
  exits(['-h'], 0, 'usage: leanfran-dart <command>\n');
  exits(['--help'], 0, 'usage: leanfran-dart <command>\n');
  exits(['frobnicate'], 252, "leanfran: unknown command 'frobnicate'\n");
  exits(
    ['sync'],
    255,
    'leanfran: the leanfran compiler that ran this module tool is older than leanfran-dart $leanfranVersion; ',
  );
  for (final command in ['scan', 'translate']) {
    final input = 'leanfran: the input of $command';
    exits(
      [command, '--help'],
      0,
      'usage: leanfran-dart $command\n',
      environment: const {},
    );
    exits(
      [command, '--root', '.'],
      252,
      "leanfran: unknown option '--root' for $command\n",
    );
    for (final name in compiler.keys) {
      exits(
        [command],
        255,
        'leanfran: run leanfran --lang dart sync, check or status in the Dart project\n',
        environment: except(name),
      );
    }
    exits(
      [command, '--root'],
      255,
      'leanfran: compiler release version "0.0.0", expected $leanfranVersion; ',
      environment: except('LEANFRAN_VERSION', '0.0.0'),
    );
    exits(
      [command],
      255,
      'leanfran: compiler generator version "0", expected $generatorVersion; ',
      environment: except('LEANFRAN_GENERATOR_VERSION', '0'),
    );
    exits(
      [command],
      255,
      'leanfran: compiler Lean version "0", expected $leanVersion; ',
      environment: except('LEANFRAN_LEAN_VERSION', '0'),
    );
    for (final text in ['', '{', '{"root":"/","root":"/"}']) {
      exits([command], 252, '$input is not JSON: ', input: text);
    }
    for (final text in ['{}', '[]', '{"root": 1}', 'null']) {
      exits(
        [command],
        252,
        '$input must be an object with the string "root"\n',
        input: text,
      );
    }
    exits(
      [command],
      252,
      '$input must have an object as "config"\n',
      input: '{"root":"/","config":[]}',
    );
    exits(
      [command],
      254,
      'leanfran: not a directory: /nonexistent\n',
      input: '{"root":"/nonexistent"}',
    );
  }
  exits(
    ['translate'],
    0,
    '{"format":1,"modules":[],"aggregates":[],"functions":[]}\n',
    input: '{"root":"/","scan":{"functions":[]},"blocks":{}}',
  );
  exits(
    ['translate'],
    254,
    'lib/a.dart:2:3: error: ',
    input: '{"root":"/","scan":{"functions":[{"origin":{"file":"lib/a.dart","line":2,"column":3}}]}}',
  );
}

Future<void> blocks() async {
  const source = r'''
#!/usr/bin/env dart
/* one /* const no = LeanBlock('no1', ''); */ const no = LeanBlock('no2', ''); */
// const no = LeanBlock('no3', '');
import 'package:leanfran/leanfran.dart' as leanfran;
final text = "const no = LeanBlock('no4', ''); ${{'a': "}'${1 + 1}"}['a']} $text /*";
final more = """ ' " \""" LeanBlock('no5') // """ r'\' r"\" '\'' "\"" r"""\""" QQQ ' '' QQQ;
const LeanBlock second = leanfran.LeanBlock("second", 'theorem t : True := trivial\n', uses: const <String>['first', 'first'],);
/// A comment.
@Deprecated('x') const first = const LeanBlock('first', r"""  
def a := '$x' /* QQQ */
""");
class C { final LeanBlock block = first; }
''';
  final result = await scan({
    'lib/src/a.dart': source.replaceAll('QQQ', "'''"),
    'lib/src/_lean/first.dart': '',
    'lib/src/_lean/old.dart': '',
    'lib/_lean/second.dart': "const x = LeanBlock('generated', '');",
    'lib/test-out/x.dart': "const x = LeanBlock('x', '');",
    'lib/.dart_tool/x.dart': "const x = LeanBlock('x', '');",
    'lib/.leanfran/x.dart': "const x = LeanBlock('x', '');",
    'bin/x.dart': "const x = LeanBlock('x', '');",
    'lib/notes.txt': "const x = LeanBlock('x', '');",
  });
  final [second, first] = rows(result, 'blocks');
  check('scope', result['scope'], ['lib']);
  check('stray', result['stray'], [
    'lib/_lean/second.dart',
    'lib/src/_lean/old.dart',
  ]);
  check('functions', result['functions'], []);
  check('text', first['text'], "def a := '\$x' /* ''' */\n");
  check('map', first['map'], [
    [0, 10, 1],
    [24, 11, 1],
  ]);
  check('origin', first['origin'], {
    'file': 'lib/src/a.dart',
    'line': 9,
    'column': 18,
  });
  final hash = blockHash('second', [
    'first',
    'first',
  ], 'theorem t : True := trivial\n');
  check(
    'second',
    writeJson({
      for (final e in second.entries)
        if (e.key != 'map') e.key: e.value,
    }),
    writeJson({
      'name': 'second',
      'module': 'LeanDartEmbed.Second',
      'path': 'LeanDartEmbed/Second.lean',
      'prelude': 'import LeanDartEmbed.First\n',
      'text': 'theorem t : True := trivial\n',
      'postlude': '',
      'origin': {'file': 'lib/src/a.dart', 'line': 7, 'column': 1},
      'uses': ['first'],
      'hash': hash,
      'job': {
        'block': 'second',
        'block_hash': hash,
        'const_name': 'second',
        'source_rel': 'lib/src/a.dart',
        'uses_sources': [
          {
            'block': 'first',
            'block_hash': first['hash'],
            'module': 'LeanDartEmbed.First',
            'const_name': 'first',
            'source_rel': 'lib/src/a.dart',
          },
        ],
      },
      'output': {'file': 'lib/src/_lean/second.dart'},
      'needs_models': false,
    }),
  );

  final chain = await scan({
    'lib/a.dart':
        "const a = LeanBlock('a', '', uses: ['b', 'd']);\n"
        "const c = LeanBlock('c', '');",
    'lib/x/b.dart':
        "const b = LeanBlock('b', '', uses: ['c', 'd']);\n"
        "const e = LeanBlock('d', '', uses: ['c']);",
  });
  final byName = {
    for (final block in rows(chain, 'blocks')) block['name']: block,
  };
  check('uses', byName['a']!['uses'], ['b', 'd']);
  check(
    'transitive uses',
    [
      for (final row in rows(
        byName['a']!['job']! as Map<String, Object?>,
        'uses_sources',
      ))
        [
          row['block'],
          row['const_name'],
          row['source_rel'],
          row['block_hash'] == byName[row['block']]!['hash'],
        ],
    ],
    [
      ['c', 'c', 'lib/a.dart', true],
      ['d', 'e', 'lib/x/b.dart', true],
      ['b', 'b', 'lib/x/b.dart', true],
    ],
  );

  final models = await scan({
    'lib/a.dart': "const a = LeanBlock('a_b1', ' import LeanDartModels\\n');",
  });
  check('needs_models', rows(models, 'blocks').single['needs_models'], true);
  check('module', rows(models, 'blocks').single['module'], 'LeanDartEmbed.AB1');
  check('no lib', (await scan({'a.dart': ''}))['blocks'], []);
  // Another class with the name leaves the calls with the prefix of the package.
  const shadow =
      "import 'package:leanfran/leanfran.dart' as lf;\n"
      'class LeanBlock { const LeanBlock(String a); }\n';
  const prefixed =
      "const facts = lf.LeanBlock('facts', r'''def f : Nat := 1''');";
  for (final (name, text, expected) in [
    ('a prefix beside another class', '$shadow$prefixed', ['facts']),
    (
      'another class without a prefix',
      "${shadow}const own = LeanBlock('own');\n$prefixed",
      ['facts'],
    ),
    (
      'a prefix of another library',
      "${shadow}import 'other.dart' as o;\nconst own = o.LeanBlock('a', '');",
      <String>[],
    ),
  ]) {
    final found = rows(await scan({'lib/a.dart': text}), 'blocks');
    check(name, [for (final block in found) block['name']], expected);
  }
  // The source of the class itself has no block.
  final own = File.fromUri(Platform.script.resolve('../lib/src/block.dart'));
  check(
    'own class',
    (await scan({'lib/a.dart': own.readAsStringSync()}))['blocks'],
    [],
  );
}

Future<void> paths() async {
  await project(
    {
      'lib/a.dart': "const a = LeanBlock('a', '');",
      'other/b.dart': "const b = LeanBlock('b', '', uses: ['a']);",
    },
    (root) async {
      Link('${root.path}/lib/link').createSync('${root.path}/other');
      Link('${root.path}/lib/link.dart')
          .createSync('${root.path}/other/b.dart');
      Object? names(Map<String, Object?> scan) => [
        for (final b in rows(scan, 'blocks')) b['name'],
      ];
      check('links', names(parsed(await scanAt(root))), ['a']);
      final both = parsed(
        await scanAt(root, {
          'paths': ['./other/', 'lib', 'lib'],
        }),
      );
      check(
        'paths',
        [names(both), both['scope']],
        [
          ['a', 'b'],
          ['lib', 'other'],
        ],
      );
      check(
        'root',
        names(
          parsed(
            await scanAt(root, {
              'paths': ['.'],
            }),
          ),
        ),
        ['a', 'b'],
      );
      for (final path in [
        'missing',
        '../x',
        '/',
        'lib/a.dart',
        'lib/link',
        1,
      ]) {
        final result = await scanAt(root, {
          'paths': [path],
        });
        check(
          'path $path',
          [result.code, result.err.startsWith('leanfran.toml:1:1: error: ')],
          [254, true],
        );
      }
      Link('${root.path}/lib/link').deleteSync();
      Link('${root.path}/lib/link.dart').deleteSync();
      File('${root.path}/lib/a.dart')
          .writeAsBytesSync([0x0A, 0xC3, 0xA9, 0xFF]);
      check(
        'invalid UTF-8',
        (await scanAt(root)).err,
        'lib/a.dart:2:2: error: invalid UTF-8\n',
      );
    },
  );
}

void blockErrors() {
  rejects(
    "import 'package:leanfran/leanfran.dart' as lf;\nclass LeanBlock {}\nfinal a = lf.LeanBlock('a', '');",
    '3:14',
    'top-level constant',
  );
  const literal = 'string literal';
  for (final (arguments, column, message) in [
    ("name, ''", 21, literal),
    ("'x', source", 26, literal),
    (r"'x', '$s'", 26, 'interpolated'),
    (r"'x', '''${s}'''", 26, 'interpolated'),
    (r"'x$s', ''", 21, 'interpolated'),
    ("'x', 'a' 'b'", 30, 'adjacent'),
    ("'x', 'a' + 'b'", 30, literal),
    ("'x', ('a')", 26, literal),
    ("'x', '', uses: names", 36, 'list'),
    ("'x', '', uses: [name]", 37, literal),
    ("'x', '', uses: ['a' 'b']", 41, 'adjacent'),
    (r"'x', '', uses: ['$a']", 37, 'interpolated'),
    ("'x', '', uses: [...names]", 37, literal),
    ("'x', '', uses: ['y']", 37, 'unknown Lean block y'),
    ("'x', '', uses: ['x']", 37, 'x -> x'),
    ("'x', '', other: ''", 37, 'no argument other'),
    ("'x'", 20, 'a name and a source'),
    ("'X', ''", 21, 'lowercase'),
    ("'_x', ''", 21, 'lowercase'),
    ("'x-y', ''", 21, 'lowercase'),
    ("'', ''", 21, 'lowercase'),
    (r"'x', 'a\uD800'", 28, 'unpaired surrogate'),
    (r"'x', '\xZ1'", 27, 'invalid escape'),
    (r"'x', '\u{110000}'", 27, 'invalid escape'),
    ("'x', 'a", 26, 'a string has no end'),
    ("'x', '''a", 26, 'a string has no end'),
    ("'x', /* /* */", 26, 'a comment has no end'),
  ]) {
    rejects('const a = LeanBlock($arguments);', '1:$column', message);
  }
  rejects("const _a = LeanBlock('a', '');", '1:7', 'public');
  rejects("final a = LeanBlock('a', '');", '1:11', 'top-level constant');
  rejects("const a = [LeanBlock('a', '')];", '1:12', 'top-level constant');
  rejects("const a = p.LeanBlock.new('a', ''), b = 1;", '1:35', 'of its own');
  rejects(
    "class C {\n  static const a = LeanBlock('a', '');\n}",
    '2:20',
    'top-level constant',
  );
  rejects("final a = '\${LeanBlock('a', '')}';", '1:14', 'top-level constant');
  rejects("@A(LeanBlock('a', ''))\nvoid f() {}", '1:4', 'top-level constant');
  rejects(
    "part of 'b.dart';\nconst a = LeanBlock('a', '');",
    '2:11',
    'part of a library',
  );
  rejects(
    "const a = LeanBlock('a', '');\nconst b = LeanBlock('a', '');",
    '2:1',
    'duplicate Lean block a',
  );
  rejects(
    "const a = LeanBlock('a_b', '');\nconst b = LeanBlock('ab', '');",
    '2:1',
    'same module',
  );
  rejects(
    "const a = LeanBlock('a', '', uses: ['b']);\nconst b = LeanBlock('b', '', uses: ['a']);",
    '2:37',
    'a -> b -> a',
  );
  rejects(
    "const a = LeanBlock('a', '');\nvoid f() { (]",
    '2:13',
    "unexpected ']'",
  );
  rejects("const a = LeanBlock('a', '');\nvoid f() {", '2:10', 'has no end');
  // A column counts UTF-16 code units.
  rejects("/* 😀é */ const a = LeanBlock('X', '');", '1:31', 'lowercase');
}

Future<void> functions() async {
  const source = r'''
import 'package:leanfran/leanfran.dart';
const spec = LeanBlock('spec', 'def total (a b : Nat) : Nat := a + b');
int helper(int x) => x + one;
const one = 1;
int unrelated() => 2;
/// The total.
@LeanModel(refines: 'spec.total', requires: 'spec.pre')
@LeanEnsure('is_big', 'spec.Big.big')
@leanNat
int total(@leanNat int a, {required Map<int, int> b, int c = 1}) { return helper(a); }
@LeanModel()
(int, int) bad<T>((int, int) x) => x;
''';
  Future<List<Map<String, Object?>>> read(String text) async =>
      rows(await scan({'lib/a.dart': text}), 'functions');
  final [total, bad] = await read(source);
  check('id', total['id'], 'lib/a.dart:total');
  check('labels', total['labels'], ['refines', 'is_big']);
  check('origin', total['origin'], {
    'file': 'lib/a.dart',
    'line': 10,
    'column': 5,
  });
  check(
    'data',
    writeJson(total['data']),
    writeJson({
      'file': 'lib/a.dart',
      'name': 'total',
      'signature': 'int total ( @ leanNat int a , { required Map < int , int > b , int c = 1 } )',
      'parameters': [
        {'name': 'a', 'type': 'int', 'kind': 'positional', 'nat': true},
        {
          'name': 'b',
          'type': 'Map < int , int >',
          'kind': 'named',
          'nat': false,
        },
        {'name': 'c', 'type': 'int', 'kind': 'named', 'nat': false},
      ],
      'result': 'int',
      'result_nat': true,
      'contract': {
        'refines': 'spec.total',
        'requires': 'spec.pre',
        'ensures': [
          {'label': 'is_big', 'predicate': 'spec.Big.big'},
        ],
      },
    }),
  );
  check(
    'invalid contract',
    [bad['id'], bad['labels']],
    [
      'lib/a.dart:bad',
      ['model'],
    ],
  );

  // The generated code calls the Lean definition for a number that a `@leanNat int` does not hold.
  Future<Object?> narrow(Map<String, String> files) async =>
      (rows(await scan(files), 'blocks').first['job']! as Map)['narrow'];
  check('narrow', await narrow({'lib/a.dart': source}), ['lib/a.dart#total:0']);
  check(
    'narrow in a package',
    await narrow({'lib/x/a.dart': source, 'pubspec.yaml': 'name: app\n'}),
    ['package:app/x/a.dart#total:0'],
  );
  check(
    'no narrow parameter',
    await narrow({
      'lib/a.dart': source.replaceFirst('@leanNat int a', 'int a'),
    }),
    null,
  );

  // The random tests report a private function.
  final [private] = await read(
    "const a = LeanBlock('a', '');\n@LeanModel(refines: 'a.b')\nint _f() => 1;",
  );
  check(
    'private',
    [private['id'], private['labels']],
    [
      'lib/a.dart:_f',
      ['refines'],
    ],
  );

  // What changes the hash: the function, what it reaches and the block of its contract.
  for (final (from, to, changes) in [
    ('return helper(a)', 'return helper(a + 1)', true),
    ('const one = 1', 'const one = 2', true),
    ('=> x + one', '=> x - one', true),
    ('@leanNat int a', 'int a', true),
    ('is_big', 'is_large', true),
    (':= a + b', ':= b + a', true),
    ('=> 2', '=> 3', false),
    ('/// The total.', '/// Another comment.\n', false),
  ]) {
    final [changed, _] = await read(source.replaceFirst(from, to));
    check('hash after $from', changed['hash'] != total['hash'], changes);
  }
}

/// What else changes the hash of a function: the meaning of the names in its file.
Future<void> closedWorld() async {
  const package = 'package:leanfran/leanfran.dart';
  const model =
      "import '$package';\n"
      "const spec = LeanBlock('spec', '');\n"
      'int helper(int x) => x - -1;\n'
      'int unused(int x) => x;\n'
      "@LeanModel(refines: 'spec.f')\nint f(int x) => helper(x);\n";
  const pubspec = 'name: app\nenvironment:\n  sdk: ^3.14.3\n';
  const base = {
    'lib/a.dart': model,
    'lib/b.dart': 'int helper(int x) => x + 1;\n',
    'pubspec.yaml': pubspec,
  };
  Future<(Object?, Object?)> read(Map<String, String> changes) async {
    final result = await scan({...base, ...changes});
    return (result['proof_inputs'], rows(result, 'functions').single['hash']);
  }

  final (inputs, hash) = await read({});
  check(
    'the inputs of the proofs',
    inputs,
    '{"sdk":"^3.14.3","language":"3.14"}',
  );
  String config(String version, [String name = 'app']) => writeJson({
    'configVersion': 2,
    'packages': [
      {'name': name, 'rootUri': '../', 'languageVersion': version},
    ],
  });
  const configuration = '.dart_tool/package_config.json';
  // A change of the first group leaves the hash as it is.
  for (final (name, changes, isStale) in [
    (
      'a helper of another file',
      {'lib/b.dart': 'int helper(int x) => 0;\n'},
      false,
    ),
    (
      'the body of an unused function',
      {'lib/a.dart': model.replaceFirst('=> x;', '=> 0;')},
      false,
    ),
    ('the line breaks', {'lib/a.dart': model.replaceAll('\n', '\r\n')}, false),
    ('the configuration of pub', {configuration: config('3.14')}, false),
    ('another package', {configuration: config('3.5', 'other')}, false),
    (
      'another form of the pubspec',
      {
        'pubspec.yaml':
            "name: app\nenvironment: {flutter: any, sdk: '^3.14.3'} # sdk\n",
      },
      false,
    ),
    (
      'comments in the pubspec',
      {
        'pubspec.yaml': 'environment: # a\n\n# b\n  # sdk: 1\n  flutter: any\n  sdk: "^3.14.3" # c\nname: app\n',
      },
      false,
    ),
    (
      'another space in an operator',
      {'lib/a.dart': model.replaceFirst('- -1', '--1')},
      true,
    ),
    ('an import', {'lib/a.dart': "import 'b.dart';\n$model"}, true),
    ('an export', {'lib/a.dart': "export 'b.dart';\n$model"}, true),
    (
      'the names of an import',
      {'lib/a.dart': model.replaceFirst("dart';", "dart' hide leanNat;")},
      true,
    ),
    ('a language version', {'lib/a.dart': '// @dart=3.5\n$model'}, true),
    ('a class', {'lib/a.dart': '${model}class BigInt {}\n'}, true),
    ('a function', {'lib/a.dart': '${model}int other() => 1;\n'}, true),
    (
      'the constraint',
      {'pubspec.yaml': pubspec.replaceFirst('3.14.3', '3.14.4')},
      true,
    ),
    ('no constraint', {'pubspec.yaml': 'name: app\n'}, true),
    ('the version of the package', {configuration: config('3.5')}, true),
  ]) {
    final (_, found) = await read(changes);
    check('hash after $name', found != hash, isStale);
  }
}

void functionErrors() {
  const mark = "@LeanModel(refines: 'a.b')";
  const function = 'top-level function with a body';
  rejects('$mark\nint get f => 1;', '1:1', function);
  rejects('$mark\nfinal f = () => 1;', '1:1', function);
  rejects('$mark\nexternal int f();', '1:1', function);
  rejects('$mark\nclass C {}', '1:1', function);
  rejects('class C {\n  $mark\n  static int f() => 1;\n}', '2:3', function);
  rejects(
    "part of 'b.dart';\n$mark\nint f() => 1;",
    '3:5',
    'part of a library',
  );
  rejects(
    "@LeanModel(refines: 'a.\$b')\nint f() => 1;",
    '1:21',
    'interpolated',
  );
  rejects('@LeanModel(refines: name)\nint f() => 1;', '1:21', 'string literal');
  rejects("@LeanEnsure('a')\nint f() => 1;", '1:1', 'a label and a predicate');
}

Future<void> main() async {
  // The command also starts from its sources, without a package configuration.
  check('sources', (await run(['--version'])).out, '$leanfranVersion\n');
  final work = Directory.systemTemp.createTempSync('leanfran-cli');
  try {
    _cli = '${work.path}/leanfran.dill';
    final compiled = Process.runSync(Platform.resolvedExecutable, [
      '--snapshot-kind=kernel',
      '--snapshot=$_cli',
      _source,
    ]);
    if (compiled.exitCode != 0) throw StateError('${compiled.stderr}');
    await _runAll();
  } finally {
    work.deleteSync(recursive: true);
  }
  if (_failures == 0) print('scan_test.dart: ${_tests.length} tests passed');
  exitCode = _failures == 0 ? 0 : 1;
}

Future<void> _runAll() async {
  commands();
  blockErrors();
  functionErrors();
  _tests.addAll([blocks, paths, functions, closedWorld]);
  // Each test starts a VM or more, so they share the processors.
  final pending = _tests.iterator;
  Future<void> work() async {
    while (pending.moveNext()) {
      await pending.current();
    }
  }

  await Future.wait([
    for (var i = 0; i < Platform.numberOfProcessors; i++) work(),
  ]);
}
