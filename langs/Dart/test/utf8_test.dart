import 'dart:io';
import 'dart:typed_data';

import '../lib/src/utf8.dart';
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

void main() {
  for (final s in ['\uD800', '\uDC00', 'a\uD83D', '\uDE00\uD83D', '\uD83Dx']) {
    final name = 'surrogate ${s.codeUnits}';
    check(name, isValidScalarString(s), false);
    rejects(name, () => validateScalarString(s, r'$.x'), r'$.x: ');
    rejects(name, () => encodeUtf8Strict(s), 'unpaired surrogate');
  }
  check('pair', isValidScalarString('a😀b'), true);

  // Every scalar value.
  final all = [
    for (var c = 0; c <= 0x10FFFF; c++)
      if (c < 0xD800 || c > 0xDFFF) c,
  ];
  final text = String.fromCharCodes(all);
  final bytes = encodeUtf8Strict(text);
  check('length', bytes.length, 0x80 + 0x780 * 2 + 0xF000 * 3 + 0x100000 * 4);
  check('round trip', decodeUtf8Strict(bytes) == text, true);
  check('bytes', encodeUtf8Strict('é€😀'), [
    0xC3, 0xA9, 0xE2, 0x82, 0xAC, 0xF0, 0x9F, 0x98, 0x80, //
  ]);

  // A byte order mark is a character.
  final marked = Uint8List.fromList([0xEF, 0xBB, 0xBF, 0x61]);
  check('byte order mark', decodeUtf8Strict(marked).codeUnits, [0xFEFF, 0x61]);
  check('its bytes', encodeUtf8Strict('\uFEFFa'), marked);

  for (final (invalid, offset) in const [
    ([0x80], 0),
    ([0x61, 0xFF], 1),
    ([0xC0, 0x80], 0),
    ([0xC1, 0xBF], 0),
    ([0xC3], 0),
    ([0xC3, 0x28], 0),
    ([0xE0, 0x9F, 0xBF], 0),
    ([0xE2, 0x82], 0),
    ([0xED, 0xA0, 0x80], 0),
    ([0xED, 0xBF, 0xBF], 0),
    ([0xF0, 0x8F, 0xBF, 0xBF], 0),
    ([0xF4, 0x90, 0x80, 0x80], 0),
    ([0xF5, 0x80, 0x80, 0x80], 0),
    ([0xC3, 0xA9, 0xF0, 0x9F, 0x98], 2),
  ]) {
    final data = Uint8List.fromList(invalid);
    rejects('$invalid', () => decodeUtf8Strict(data), 'invalid UTF-8');
    check('offset in $invalid', invalidUtf8Offset(data), offset);
  }

  const ordered = [
    '',
    'a',
    'a\u0000',
    'b',
    'é',
    '\uD7FF',
    '\uE000',
    '\uFFFF',
    '😀',
    '😀a',
    '\u{10FFFF}',
  ];
  for (final (i, a) in ordered.indexed) {
    for (final (j, b) in ordered.indexed) {
      check('$i and $j', compareScalarOrder(a, b), i.compareTo(j));
    }
  }
  check('UTF-16 order', '\uFFFF'.compareTo('😀') > 0, true);

  if (_failures == 0) print('utf8_test.dart: passed');
  exitCode = _failures == 0 ? 0 : 1;
}
