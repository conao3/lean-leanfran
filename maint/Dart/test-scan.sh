#!/usr/bin/env bash
# Compare the blocks of the scan command with the constants that the Dart VM evaluates: the text, the
# hash and the UTF-16 positions, for LF, CRLF and CR sources. SEED and LITERALS change the random literals.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
package=$root/langs/Dart
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
export HOME=$work/home
mkdir -p "$HOME" "$work/project/lib"

cat >"$work/literals.dart" <<'DART'
import 'dart:io';
import 'dart:math';

/// Prints literals of every kind. The text of a multiline string starts after a first line of white space.
void main(List<String> args) {
  final random = Random(int.parse(args[0]));
  T pick<T>(List<T> from) => from[random.nextInt(from.length)];
  final literals = <String>[
    "'''\nx'''", "''' \t \nx'''", '""" \t\nx"""', "r''' \t\nx'''", 'r"""\t \nx"""',
    "''' x\ny'''", "'''\n\nx'''", "'''\n \n x'''", "''''x'''", '""""x"""', "''''''", "r''''''", "''", 'r""',
    r"'''\''''", "'''\\\nx'''", "''' \\ \\\t\nx'''", "r''' \\ \nx'''", "''' \\\\\nx'''", "'''a\\\nb'''",
    r"'\u{1F600}\u{41}\uD83D\uDE00\x41\q\$\'\\'", "'\u00A0\u2028\uFEFF\u0085'", "'''\u000B\nx'''", "'''\u00A0\nx'''",
  ];
  final count = int.parse(args[1]);
  while (literals.length < count) {
    final raw = random.nextBool();
    final multiline = random.nextInt(4) > 0;
    final quote = pick(["'", '"']);
    final other = quote == "'" ? '"' : "'";
    final body = StringBuffer();
    for (var i = random.nextInt(4); multiline && i > 0; i--) {
      body.write(pick([' ', '\t', '\n', '\\ ', '\\\t', '\\\n']));
    }
    for (var i = random.nextInt(12); i > 0; i--) {
      body.write(pick([
        'a', ' ', '\t', 'é', '€', '😀', other, '/*', '//', '{', '}', '(', ',',
        if (multiline) ...['\n', '\n', ' \n', '${quote}b', '$quote${quote}b'],
        if (raw) ...[r'$x', r'${', r'\n'],
        if (!raw) ...[r'\n', r'\r', r'\t', r'\b', r'\f', r'\v', r'\\', r'\$', '\\$quote', r'\x7f', r'\u20AC', r'\u{1F600}', r'\uD83D\uDE00', r'\z', '\\😀'],
        if (!raw && multiline) '\\\n',
      ]));
    }
    final marks = multiline ? quote * 3 : quote;
    literals.add('${raw ? 'r' : ''}$marks$body$marks');
  }
  final output = StringBuffer("import '${args[2]}';\n");
  for (final (i, literal) in literals.indexed) {
    // Characters before the literal, which a column in bytes or code points would count otherwise.
    output.writeln("/* 😀é /* */ */ const b$i = LeanBlock('b$i', $literal${i > 0 ? ", uses: ['b${i - 1}']" : ''}); // end");
  }
  output.writeln('const blocks = [${[for (var i = 0; i < literals.length; i++) 'b$i'].join(', ')}];');
  stdout.write(output);
}
DART

cat >"$work/check.dart" <<DART
import 'dart:io';
import 'file://$package/lib/src/block_hash.dart';
import 'file://$package/lib/src/json/parser.dart';
import 'file://$package/lib/src/utf8.dart';
import 'project/lib/a.dart' as a;
DART
cat >>"$work/check.dart" <<'DART'

Never fail(String message) {
  print('FAILED $message');
  exit(1);
}

void main(List<String> args) {
  final scan = parseJson(File(args[0]).readAsStringSync()) as Map<String, Object?>;
  final blocks = scan['blocks'] as List<Object?>;
  if (blocks.length != a.blocks.length) fail('${blocks.length} blocks, expected ${a.blocks.length}');
  final lines = <String>[''];
  final source = File(args[1]).readAsStringSync();
  for (final m in RegExp(r'([^\r\n]*)(\r\n|\r|\n|$)').allMatches(source)) {
    lines.add('${m[1]}\n');
  }
  var characters = 0;
  for (final (i, block) in a.blocks.indexed) {
    final found = blocks[i] as Map<String, Object?>;
    final text = found['text'] as String;
    // Only `\` before a carriage return keeps one in the value. The text of a block has LF.
    final expected = normalizeLf(block.source);
    if (args[2] == 'lf' && !block.source.contains('\r') && '${block.source.codeUnits}' != '${text.codeUnits}' ||
        '${expected.codeUnits}' != '${text.codeUnits}') {
      fail('${block.name}: ${text.codeUnits}, expected ${block.source.codeUnits}');
    }
    if (found['hash'] != blockHash(block.name, block.uses, block.source)) fail('${block.name}: hash');
    final map = [
      for (final entry in found['map'] as List<Object?>)
        [for (final n in entry as List<Object?>) (n as JsonNumber).integer!.toInt()],
    ];
    var entry = 0;
    var offset = 0;
    var column = 0;
    for (final rune in text.runes) {
      if (entry < map.length && map[entry][0] == offset) column = map[entry++][2];
      final line = lines[map[entry - 1][1]];
      final at = line.codeUnitAt(column - 1);
      final character = String.fromCharCode(rune);
      // An escape is at its backslash.
      if (at != 0x5C && !line.startsWith(character, column - 1)) {
        fail('${block.name}: offset $offset is at ${map[entry - 1][1]}:$column');
      }
      column += character.length;
      offset += encodeUtf8Strict(character).length;
      characters++;
    }
    final [end, line, last] = map.last;
    if (end != offset || !'\'"'.contains(lines[line][last - 1])) fail('${block.name}: end ${map.last}');
  }
  print('${args[2]}: ${a.blocks.length} blocks and $characters positions agree');
}
DART

dart "$work/literals.dart" "${SEED:-1}" "${LITERALS:-1000}" "file://$package/lib/src/block.dart" >"$work/lf.dart"
version() { sed -n "s/^const String $1 = '\(.*\)';/\1/p" "$package/lib/src/version.dart"; }
LEANFRAN_VERSION=$(version leanfranVersion)
LEANFRAN_GENERATOR_VERSION=$(version generatorVersion)
LEANFRAN_LEAN_VERSION=$(version leanVersion)
export LEANFRAN_VERSION LEANFRAN_GENERATOR_VERSION LEANFRAN_LEAN_VERSION

compare() {
    local source=$work/project/lib/a.dart
    case $1 in
        lf) cp "$work/lf.dart" "$source" ;;
        crlf) sed 's/$/\r/' "$work/lf.dart" >"$source" ;;
        cr) tr '\n' '\r' <"$work/lf.dart" >"$source" ;;
    esac
    printf '{"format":1,"root":"%s","config":{},"require":[]}' "$work/project" |
        dart "$package/bin/leanfran.dart" scan >"$work/scan.json"
    dart "$work/check.dart" "$work/scan.json" "$source" "$1"
}
compare lf
compare crlf
compare cr
echo "test-scan.sh: passed"
