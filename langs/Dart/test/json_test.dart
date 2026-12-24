import 'dart:io';

import '../lib/src/json/parser.dart';
import '../lib/src/json/schema.dart';
import '../lib/src/json/writer.dart';
import '../lib/src/validation.dart';

int _failures = 0;

void check(String name, Object? actual, Object? expected) {
  if ('$actual' == '$expected') return;
  _failures++;
  print('FAILED $name:\n  found    $actual\n  expected $expected');
}

void rejects(String name, void Function() run, String message) {
  try {
    run();
    check(name, 'no error', message);
  } on ValidationException catch (e) {
    if (!'$e'.contains(message)) check(name, e, message);
  }
}

void parser() {
  void fails(String text, String message) =>
      rejects(text, () => parseJson(text), message);

  const text = '{"b":[1,-0,2.50,true,false,null],"a":{"":"x\\u000a"}}';
  check('round trip', writeJson(parseJson(text)), text);
  check(
    'white space',
    writeJson(parseJson(' \t\r\n[ 1 , { "a" : 2 } ] \n')),
    '[1,{"a":2}]',
  );

  fails('{"a":1,"a":2}', r'$.a: duplicate key');
  fails(r'{"a":1,"\u0061":2}', r'$.a: duplicate key');
  fails('[0,{"x":[1,{"k":0,"k":0}]}]', r'$[1].x[1].k: duplicate key');
  // Names that a prototype or a hash table could treat specially.
  check('keys', (parseJson('{"__proto__":1,"hashCode":2}') as Map).length, 2);

  const huge = '9223372036854775808';
  final number = parseJson(huge) as JsonNumber;
  check('2^63', number.integer, BigInt.one << 63);
  check('2^63 text', writeJson(number), huge);
  final numbers = [
    for (final n in ['1', '1.0', '1e2']) parseJson(n) as JsonNumber,
  ];
  check('integers', [for (final n in numbers) n.integer], [1, null, null]);
  check(
    'fractions',
    [for (final n in numbers) n.hasFractionOrExponent],
    [false, true, true],
  );
  check('distinct', numbers.toSet().length, 3);
  check('double', numbers[2].toDouble(), 100.0);
  check('-0', (parseJson('-0') as JsonNumber).raw, '-0');

  check('4096 digits', (parseJson('1' * 4096) as JsonNumber).raw.length, 4096);
  fails('1' * 4097, 'too long');
  fails('-${'1' * 4096}', 'too long');
  parseJson('[' * 128 + ']' * 128);
  fails('[' * 129 + ']' * 129, '128 levels');
  parseJson('{"a":' * 128 + '0' + '}' * 128);
  fails('{"a":' * 129 + '0' + '}' * 129, '128 levels');
  fails('[' * 1000000, '128 levels');
  // The nesting counts arrays and objects together.
  parseJson('${'[{"a":' * 64}0${'}]' * 64}');
  fails('${'[{"a":' * 64}[]${'}]' * 64}', '128 levels');
  fails('${'{"a":[' * 64}{}${']}' * 64}', '128 levels');
  parseJson('[${List.filled(1000, '[{}]').join(',')}]');
  fails('[1,{"b":[0,${'1' * 4097}]}]', r'$[1].b[1]: the number is too long');
  check(
    '4096 characters of a number',
    (parseJson('{"a":[-1.${'0' * 4090}e+1]}') as Map).length,
    1,
  );
  fails('-1.${'0' * 4091}e+1', 'too long');
  check(
    'siblings after nested values',
    writeJson(parseJson('[[],{},[[1],2],{"a":{"b":[]},"c":[{}]},3]')),
    '[[],{},[[1],2],{"a":{"b":[]},"c":[{}]},3]',
  );
  fails('[0,[1,2,],3]', r'$[1][2]: invalid JSON at offset 8');
  fails('{"a":{"b":1,}}', r'$.a: invalid JSON at offset 12');
  fails('{"a":[{"b":1,"b":2}]}', r'$.a[0].b: duplicate key');
  fails(r'{"a":["\udc00\ud800"]}', r'$.a[0]: the string has an unpaired');
  fails(r'{"\ud800":1}', r'$: the string has an unpaired surrogate');

  check('pair', parseJson(r'"\ud83d\uDE00"'), '😀');
  check(
    'escapes',
    (parseJson(r'"\"\\\/\b\f\n\r\t\u0000"') as String).codeUnits,
    [
      34, 92, 47, 8, 12, 10, 13, 9, 0, //
    ],
  );
  for (final s in [
    r'"\ud800"',
    r'"\udc00"',
    r'"\ud800x"',
    r'"\ud800\n"',
    r'"\ud800\u0041"',
    r'"\ud800\ud800"',
    '"\uD800"',
  ]) {
    fails(s, 'unpaired surrogate');
  }
  fails('{"a":["\u0001"]}', r'$.a[0]: the string has a control character');
  fails('"\n"', 'control character');
  for (final s in [
    '',
    ' ',
    '[1,]',
    '[,1]',
    '{"a":1,}',
    '{,}',
    '{a:1}',
    "'a'",
    '01',
    '-01',
    '+1',
    '.5',
    '1.',
    '1e',
    '1e+',
    '-', //
    'tru',
    'NaN',
    'Infinity',
    '-Infinity',
    '"a',
    r'"\x41"',
    r'"\u12G4"',
    r'"\u123',
    '[1 2]',
    '{"a" 1}',
    '{"a":}', //
    '[',
    '{',
    '{"a"',
    '1 2',
    '[] x',
    'nullx',
    '//\n1',
    '\uFEFF1',
    '\u00A01',
    '[1}',
  ]) {
    fails(s, r'$');
  }
}

void base64() {
  for (var length = 0; length < 260; length++) {
    final bytes = [for (var i = 0; i < length; i++) (i * 151 + length) & 255];
    final text = encodeBase64(bytes);
    check('Base64 of $length bytes', decodeBase64Strict(text, r'$'), bytes);
  }
  check('RFC 4648', encodeBase64('foobar'.codeUnits), 'Zm9vYmFy');
  check('RFC 4648', encodeBase64('fooba'.codeUnits), 'Zm9vYmE=');
  check('RFC 4648', encodeBase64('foob'.codeUnits), 'Zm9vYg==');
  for (final s in [
    'Zg',
    'Zg=',
    'Zh==',
    'Zm9=',
    'Z===',
    '====',
    '=',
    'Zg==Zg==',
    'Zm9v\n',
    ' Zm9',
    'Zm-_',
    'Zm9vZ',
    'Zg=a',
    'Zmé=',
  ]) {
    rejects(
      'Base64 $s',
      () => decodeBase64Strict(s, r'$.b'),
      r'$.b: expected Base64',
    );
  }
}

void writer() {
  check(
    'string',
    writeJson('"\\/\n\u0000\u007Fé😀'),
    r'"\"\\/\u000a\u0000'
        '\u007Fé😀"',
  );
  rejects(
    'surrogate',
    () => writeJson({
      'a': ['\uD800'],
    }),
    r'$.a[0]: ',
  );
  rejects('key', () => writeJson({'\uDC00': 1}), 'unpaired surrogate');
  for (final d in [double.nan, double.infinity, double.negativeInfinity]) {
    rejects('$d', () => writeJson([d]), r'$[0]: JSON has no number');
  }
  check('zeros', writeJson([-0.0, 0.0, 0]), '[-0.0,0.0,0]');
  check(
    'zero',
    (parseJson(writeJson(-0.0)) as JsonNumber).toDouble().isNegative,
    true,
  );
  for (final d in [5e-324, double.maxFinite, 1e21, 0.1, -1e-7, 123456789.125]) {
    check('$d', (parseJson(writeJson(d)) as JsonNumber).toDouble(), d);
  }
  check('BigInt', writeJson(-(BigInt.one << 200)), '-${BigInt.two.pow(200)}');
  check(
    'empty',
    writeJson(<Object?>[<Object?>[], <String, Object?>{}]),
    '[[],{}]',
  );
  rejects('object', () => writeJson(Object()), 'JSON has no');
}

void schema() {
  const targets = ['draft-2020-12', 'draft-07', 'openapi-3.0'];
  // A list whose tail has the type itself.
  String recursive(String target) {
    final s = JsonSchema(target);
    Schema list() => s.named(
      'M.List',
      () => s.oneOf([
        s.variant('nil', {}),
        s.variant('cons', {'head': s.unit(), 'tail': list()}),
      ]),
    );
    return s.render(list());
  }

  String body(String unit, String reference) =>
      '{"M.List":{"oneOf":[{"type":"object","properties":{"ctor":{"type":"string","enum":["nil"]},'
      '"fields":{"type":"object","properties":{},"additionalProperties":false}},"required":["ctor","fields"],'
      '"additionalProperties":false},{"type":"object","properties":{"ctor":{"type":"string","enum":["cons"]},'
      '"fields":{"type":"object","properties":{"head":$unit,"tail":{"\$ref":"$reference"}},'
      '"required":["head","tail"],"additionalProperties":false}},"required":["ctor","fields"],"additionalProperties":false}]}}';
  const type = '{"type":"null"}';
  check(
    targets[0],
    recursive(targets[0]),
    '{"\$schema":"https://json-schema.org/draft/2020-12/schema","\$ref":"#/\$defs/M.List",'
    '"\$defs":${body(type, r'#/$defs/M.List')}}',
  );
  check(
    targets[1],
    recursive(targets[1]),
    '{"\$schema":"http://json-schema.org/draft-07/schema#","allOf":[{"\$ref":"#/definitions/M.List"}],'
    '"definitions":${body(type, '#/definitions/M.List')}}',
  );
  check(
    targets[2],
    recursive(targets[2]),
    '{"allOf":[{"\$ref":"#/components/schemas/M.List"}],"components":{"schemas":'
    '${body('{"type":"string","nullable":true,"enum":[null]}', '#/components/schemas/M.List')}}}',
  );

  final latest = JsonSchema(targets[0]);
  final openApi = JsonSchema(targets[2]);
  check('not recursive', latest.named('A', () => latest.boolean()), {
    'type': 'boolean',
  });
  check('bytes', latest.bytes()['contentEncoding'], 'base64');
  check('OpenAPI bytes', openApi.bytes()['format'], 'byte');
  // The pattern accepts what the decoder accepts.
  final pattern = RegExp(latest.bytes()['pattern']! as String);
  for (final s in [
    '',
    'Zg==',
    'Zm8=',
    'Zm9v',
    'Zh==',
    'Zm9=',
    'Zg',
    'Zm9v\n',
  ]) {
    var accepted = true;
    try {
      decodeBase64Strict(s, r'$');
    } on ValidationException {
      accepted = false;
    }
    check('pattern of $s', pattern.hasMatch(s), accepted);
  }
  check(
    'UInt64',
    writeJson(latest.word(64, signed: false)),
    '{"type":"integer","minimum":0,"maximum":18446744073709551615}',
  );
  check(
    'Int8',
    writeJson(latest.word(8, signed: true)),
    '{"type":"integer","minimum":-128,"maximum":127}',
  );
  check(
    'Nat',
    writeJson(latest.integer(min: BigInt.zero)),
    '{"type":"integer","minimum":0}',
  );
  check(
    'Float',
    writeJson(latest.floating(64)),
    '{"type":"number","minimum":-1.7976931348623157e+308,"maximum":1.7976931348623157e+308}',
  );
  check(
    'Option',
    writeJson(latest.option(latest.string())),
    '{"oneOf":[${writeJson(latest.object({}))},${writeJson(latest.object({'value': latest.string()}))}]}',
  );

  final nat = latest.integer(min: BigInt.zero);
  String bound(JsonSchema s, List<(String, int)> bounds) => writeJson(
    bounds.fold<Schema>(
      nat,
      (schema, b) => s.bounded(schema, b.$1, .from(b.$2)),
    ),
  );
  check(
    'tighter',
    bound(latest, [('minimum', 3), ('minimum', 2)]),
    '{"type":"integer","minimum":3}',
  );
  check(
    'exclusive',
    bound(latest, [('exclusiveMinimum', 3)]),
    '{"type":"integer","minimum":0,"exclusiveMinimum":3}',
  );
  check(
    'OpenAPI exclusive',
    bound(openApi, [('exclusiveMinimum', 3), ('minimum', 3)]),
    '{"type":"integer","minimum":3,"exclusiveMinimum":true}',
  );
  check(
    'OpenAPI inclusive',
    bound(openApi, [('exclusiveMinimum', 3), ('minimum', 4)]),
    '{"type":"integer","minimum":4}',
  );
  check(
    'no length',
    bound(latest, [('maxItems', -1)]),
    '{"type":"integer","minimum":0,"not":{}}',
  );
  try {
    JsonSchema('draft-04');
    check('unknown target', 'no error', 'an ArgumentError');
  } on ArgumentError catch (e) {
    check('unknown target', '$e'.contains("'draft-04'"), true);
  }
}

void main() {
  parser();
  base64();
  writer();
  schema();
  if (_failures == 0) print('json_test.dart: passed');
  exitCode = _failures == 0 ? 0 : 1;
}
