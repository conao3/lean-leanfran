/// The check that generated code belongs to the Lean blocks of the program.
library;

import 'dart:convert';
import 'dart:io';

import 'block.dart';
import 'block_hash.dart';
import 'validation.dart';

/// Compares the blocks in the compiled program with those that the generated code comes from. The
/// constants are part of the program, so the check reads no file, also ahead of time.
abstract final class LeanEmbed {
  /// The error of the automatic sync of each project, or `null` after a successful one.
  static final Map<String, String?> _synced = {};

  /// Throws a [StaleBlockException] unless [block] has the hash [expectedHash].
  ///
  /// With `LEANFRAN_AUTO_SYNC=1`, a mismatch runs `leanfran --lang dart sync`. The code that already
  /// runs stays as it is, and the next start of the program has the new one.
  static void ensureFresh(
    String blockId,
    LeanBlock block,
    String expectedHash,
  ) {
    if (blockHash(block.name, block.uses, block.source) == expectedHash) return;
    final root = Platform.environment['LEANFRAN_AUTO_SYNC'] == '1'
        ? _projectRoot()
        : null;
    if (root == null) {
      throw StaleBlockException(
        'leanfran: the Lean block $blockId is out of date; '
        "run 'leanfran --lang dart sync'",
      );
    }
    // One sync generates every block of the project, so an isolate runs no second one.
    final error = _synced.putIfAbsent(root, () => _sync(root));
    if (error != null) throw StaleBlockException(error);
  }

  /// The directory that `leanfran sync` takes as the project, from the current one upwards.
  static String? _projectRoot() {
    try {
      final start = Directory.current.absolute;
      for (final name in const ['leanfran.toml', 'pubspec.yaml']) {
        for (var directory = start; ; directory = directory.parent) {
          final path = directory.path;
          final file = File(path.endsWith('/') ? '$path$name' : '$path/$name');
          if (file.existsSync()) return path;
          if (directory.parent.path == path) break;
        }
      }
    } on FileSystemException {
      // The current directory no longer exists.
    }
    return null;
  }

  /// Runs `leanfran sync`, and returns the error or `null`.
  static String? _sync(String root) {
    const encoding = Utf8Codec(allowMalformed: true);
    final arguments = ['--lang', 'dart', 'sync', '--dir', root];
    final command = 'leanfran ${arguments.join(' ')}';
    try {
      final result = Process.runSync(
        Platform.environment['LEANFRAN_CLI'] ?? 'leanfran',
        arguments,
        environment: {
          ...Platform.environment,
          'LEANFRAN_AUTO_SYNC': '0',
          'LEANFRAN_SYNC_MODELS': '0',
        },
        stdoutEncoding: encoding,
        stderrEncoding: encoding,
      );
      if (result.exitCode == 0) return null;
      return '$command failed (exit ${result.exitCode})\n'
          '${result.stderr}${result.stdout}';
    } on ProcessException catch (e) {
      return '$command failed: ${e.message}';
    }
  }
}
