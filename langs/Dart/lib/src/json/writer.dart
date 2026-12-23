import '../utf8.dart';
import '../validation.dart';
import 'parser.dart';

/// The JSON text of [value], without white space.
///
/// A value is `null`, a [bool], an [int], a [BigInt], a [double], a [JsonNumber], a [String], a
/// [Iterable] or a [Map] with strings as keys. The keys keep their order.
String writeJson(Object? value) {
  final output = StringBuffer();
  _write(value, output, r'$');
  return output.toString();
}

void _write(Object? value, StringBuffer output, String path) {
  switch (value) {
    case null || bool() || BigInt() || JsonNumber():
      output.write(value);
    // On the web a double without a fraction is also an int, and has the text of one.
    case double():
      writeJsonDouble(value, output, path);
    case int():
      output.write(value);
    case String():
      writeJsonString(value, output, path);
    case Map<Object?, Object?>():
      output.write('{');
      var first = true;
      for (final MapEntry(:key, value: field) in value.entries) {
        if (key is! String) {
          throw ValidationException(path, 'an object needs strings as keys');
        }
        if (!first) output.write(',');
        first = false;
        writeJsonString(key, output, path);
        output.write(':');
        _write(field, output, '$path.$key');
      }
      output.write('}');
    case Iterable<Object?>():
      output.write('[');
      for (final (i, item) in value.indexed) {
        if (i > 0) output.write(',');
        _write(item, output, '$path[$i]');
      }
      output.write(']');
    default:
      throw ValidationException(path, 'JSON has no ${value.runtimeType}');
  }
}

/// Writes the shortest decimal number that reads as [value]. A negative zero keeps its sign.
void writeJsonDouble(double value, StringBuffer output, String path) {
  if (!value.isFinite) {
    throw ValidationException(
      path,
      'JSON has no number for a non-finite value',
    );
  }
  output.write(value == 0 && value.isNegative ? '-0.0' : value);
}

/// Writes [text] with quotation marks.
void writeJsonString(String text, StringBuffer output, String path) {
  validateScalarString(text, path);
  output.write('"');
  var start = 0;
  for (var i = 0; i < text.length; i++) {
    final c = text.codeUnitAt(i);
    if (c >= 0x20 && c != 0x22 && c != 0x5C) continue;
    output.write(text.substring(start, i));
    output.write(
      c < 0x20 ? '\\u${c.toRadixString(16).padLeft(4, '0')}' : '\\${text[i]}',
    );
    start = i + 1;
  }
  output
    ..write(text.substring(start))
    ..write('"');
}
