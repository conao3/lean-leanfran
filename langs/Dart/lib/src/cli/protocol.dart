import 'dart:io';
import 'dart:typed_data';

import '../json/parser.dart';
import '../json/writer.dart';
import '../utf8.dart';
import '../validation.dart';
import '../version.dart';

/// The exit codes of docs/add-language.md.
const int exitUsage = 252;
const int exitContent = 254;
const int exitEnvironment = 255;

/// Ends the command with [code] after printing [message].
final class CliException implements Exception {
  const CliException(this.code, this.message);

  final int code;
  final String message;

  @override
  String toString() => message;
}

const String installHint =
    'install leanfran $leanfranVersion and the pub package leanfran of the same version';

/// Compares the versions of the compiler that started the command with those of the package.
void checkCompiler(Map<String, String> environment) {
  for (final (name, label, expected) in const [
    ('VERSION', 'release', leanfranVersion),
    ('GENERATOR_VERSION', 'generator', generatorVersion),
    ('LEAN_VERSION', 'Lean', leanVersion),
  ]) {
    final actual = environment['LEANFRAN_$name'];
    if (actual == null) {
      throw const CliException(
        exitEnvironment,
        'leanfran: run leanfran --lang dart sync, check or status in the Dart project',
      );
    }
    if (actual != expected) {
      throw CliException(
        exitEnvironment,
        'leanfran: compiler $label version "$actual", expected $expected; $installHint',
      );
    }
  }
}

/// The input of a command.
final class Request {
  const Request(this.root, this.config, this.fields);

  final Directory root;
  final Map<String, Object?> config;
  final Map<String, Object?> fields;
}

/// The name of the package in `pubspec.yaml`, or `null`.
String? packageName(Request request) {
  final file = File('${request.root.path}/pubspec.yaml');
  if (!file.existsSync()) return null;
  return RegExp(
    '^name:[ \\t]*(["\']?)([A-Za-z_][A-Za-z0-9_]*)\\1[ \\t]*(?:#.*)?\\r?\$',
    multiLine: true,
  ).firstMatch(_latin(file))?[2];
}

/// What selects the version of the language for the sources of the project: the constraint of the SDK in
/// `pubspec.yaml`, and the version of the package in the nearest `.dart_tool/package_config.json`. `dart
/// pub get` takes that version from the constraint, so a project without the file has the same text.
String languageInputs(Request request, String? package) {
  final constraint = _sdkConstraint(request);
  final version = RegExp(r'(?:\^|>=?|^)\s*([0-9]+\.[0-9]+)')
      .firstMatch(constraint ?? '')?[1];
  return writeJson({
    'sdk': constraint,
    'language': _languageVersion(request, package) ?? version,
  });
}

String _latin(File file) => String.fromCharCodes(file.readAsBytesSync());

/// The scalar `sdk` in the mapping `environment` of `pubspec.yaml`, or `null`.
String? _sdkConstraint(Request request) {
  final file = File('${request.root.path}/pubspec.yaml');
  if (!file.existsSync()) return null;
  const scalar = '("[^"\\n]*"|\'[^\'\\n]*\'|[^"\'\\s#,}][^#,}\\n]*)';
  final text = _latin(file).replaceAll('\r\n', '\n');
  // The lines below `environment:` with an indentation, or a mapping in braces.
  final block = RegExp(
    r'^environment[ \t]*:[ \t]*(\{[^}]*\}|(?:#.*)?(?:\n(?:[ \t]+.*|[ \t]*#.*|[ \t]*(?=\n)))*)',
    multiLine: true,
  ).firstMatch(text)?[1];
  final value = RegExp(
    '(?:^[ \\t]+|[{,]\\s*)["\']?sdk["\']?[ \\t]*:[ \\t]*$scalar',
    multiLine: true,
  ).firstMatch(block ?? '')?[1]?.trim();
  return value == null || !value.startsWith(RegExp('["\']'))
      ? value
      : value.substring(1, value.length - 1).trim();
}

/// The language version of [package] in the nearest configuration of pub, or `null`.
String? _languageVersion(Request request, String? package) {
  if (package == null) return null;
  for (var directory = request.root; ; directory = directory.parent) {
    final file = File('${directory.path}/.dart_tool/package_config.json');
    if (file.existsSync()) {
      try {
        if (parseJson(decodeUtf8Strict(file.readAsBytesSync())) case {
          'packages': final List<Object?> packages,
        }) {
          for (final row in packages) {
            if (row
                case {
                  'name': final String name,
                  'languageVersion': final String version,
                }
                when name == package) {
              return version;
            }
          }
        }
      } on ValidationException {
        // Dart does not read such a file either.
      }
      return null;
    }
    if (directory.parent.path == directory.path) return null;
  }
}

/// The name of a function in generated code: its library as `package:<package>/<path>`, or as the path
/// from the root of the project, then `#` and the function.
String functionUri(String? package, String path, String function) {
  final library = package != null && path.startsWith('lib/')
      ? 'package:$package/${path.substring('lib/'.length)}'
      : path;
  return '$library#$function';
}

Request readRequest(String command, Uint8List bytes) {
  Never fail(String message) =>
      throw CliException(exitUsage, 'leanfran: the input of $command $message');
  final Object? input;
  try {
    input = parseJson(decodeUtf8Strict(bytes));
  } on ValidationException catch (e) {
    fail('is not JSON: $e');
  }
  if (input is! Map<String, Object?>) {
    fail('must be an object with the string "root"');
  }
  final path = input['root'];
  if (path is! String) fail('must be an object with the string "root"');
  final config = input['config'] ?? const <String, Object?>{};
  if (config is! Map<String, Object?>) fail('must have an object as "config"');
  final root = Directory(path);
  if (path.isEmpty || !root.existsSync()) {
    throw CliException(exitContent, 'leanfran: not a directory: $path');
  }
  return Request(Directory(root.resolveSymbolicLinksSync()), config, input);
}
