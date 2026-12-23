import 'dart:async';
import 'dart:io';
import 'dart:typed_data';

import '../json/writer.dart';
import '../utf8.dart';
import '../version.dart';
import 'protocol.dart';
import 'scan.dart';

const String _usage = 'usage: leanfran-dart <command>';

/// Runs the command line. The Dart VM ends with 254 or 255 for its own errors, so every error of a
/// command is caught here.
Future<void> main(List<String> args) async {
  final done = Completer<void>();
  unawaited(
    runZonedGuarded(
      () async {
        try {
          final output = await _run(args);
          stdout.add(encodeUtf8Strict('$output\n'));
          await stdout.flush();
        } on CliException catch (e) {
          await _fail(e.code, e.message);
        } catch (e) {
          await _fail(exitEnvironment, 'leanfran: $e');
        }
        if (!done.isCompleted) done.complete();
      },
      (error, _) {
        exitCode = exitEnvironment;
        if (!done.isCompleted) done.complete();
      },
    ),
  );
  await done.future;
}

Future<void> _fail(int code, String message) async {
  exitCode = code;
  // A file name can have bytes that are not a text.
  stderr.write('$message\n');
  await stderr.flush();
}

Future<String> _run(List<String> args) async {
  if (args.isEmpty) throw const CliException(exitUsage, _usage);
  final command = args.first;
  switch (command) {
    case '--version':
      return leanfranVersion;
    case '-h' || '--help':
      return _usage;
    case 'scan' || 'translate':
      break;
    case 'sync' || 'check' || 'status':
      throw const CliException(
        exitEnvironment,
        'leanfran: the leanfran compiler that ran this module tool is older than '
        'leanfran-dart $leanfranVersion; $installHint',
      );
    default:
      throw CliException(exitUsage, "leanfran: unknown command '$command'");
  }
  if (args case [_, '-h' || '--help']) return 'usage: leanfran-dart $command';
  checkCompiler(Platform.environment);
  if (args.length > 1) {
    throw CliException(
      exitUsage,
      "leanfran: unknown option '${args[1]}' for $command",
    );
  }
  final input = BytesBuilder(copy: false);
  await stdin.forEach(input.add);
  final request = readRequest(command, input.takeBytes());
  return writeJson(command == 'scan' ? scan(request) : _translate(request));
}

/// The translation of a project without functions to verify.
Map<String, Object?> _translate(Request request) {
  final scanned = request.fields['scan'];
  final functions = scanned is Map<String, Object?>
      ? scanned['functions']
      : null;
  if (functions is List<Object?> && functions.isNotEmpty) {
    final place = switch (functions.first) {
      {
        'origin': {
          'file': final String file,
          'line': final Object line,
          'column': final Object column,
        },
      } =>
        '$file:$line:$column: error',
      _ => 'leanfran',
    };
    throw CliException(
      exitContent,
      '$place: leanfran-dart $leanfranVersion cannot translate functions to Lean',
    );
  }
  return {
    'format': 1,
    'modules': const <Object?>[],
    'aggregates': const <Object?>[],
    'functions': const <Object?>[],
  };
}
