import 'dart:io';
import 'dart:typed_data';

import '../json/parser.dart';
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
  ).firstMatch(String.fromCharCodes(file.readAsBytesSync()))?[2];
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
