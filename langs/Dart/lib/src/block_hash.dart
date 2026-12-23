import 'dart:typed_data';

import 'sha256.dart';
import 'utf8.dart';

/// [s] with `\n` for each line break.
String normalizeLf(String s) =>
    s.contains('\r') ? s.replaceAll('\r\n', '\n').replaceAll('\r', '\n') : s;

/// The hash of the content of a Lean block, which the scanner and the runtime compare.
///
/// The length before each part keeps its end unambiguous. The hash has no generator version.
String blockHash(String name, List<String> uses, String source) {
  final bytes = BytesBuilder(copy: false);
  for (final part in [name, ...uses, normalizeLf(source)]) {
    final encoded = encodeUtf8Strict(part);
    bytes
      ..add(encodeUtf8Strict('${encoded.length}:'))
      ..add(encoded);
  }
  return sha256Hex(bytes.takeBytes());
}
