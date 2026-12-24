import 'dart:typed_data';

import '../utf8.dart';
import 'protocol.dart';

/// A Dart source. Lines and columns start at 1, and a column counts UTF-16 code units.
final class SourceFile {
  SourceFile(this.path, this.text) : _lines = _starts(text);

  /// Reads the bytes of a source. A byte order mark is not a part of its text.
  factory SourceFile.decode(String path, Uint8List bytes) {
    final marked =
        bytes.length >= 3 &&
        bytes[0] == 0xEF &&
        bytes[1] == 0xBB &&
        bytes[2] == 0xBF;
    final content = marked ? Uint8List.sublistView(bytes, 3) : bytes;
    final invalid = invalidUtf8Offset(content);
    if (invalid < 0) return SourceFile(path, decodeUtf8Strict(content));
    final before = decodeUtf8Strict(Uint8List.sublistView(content, 0, invalid));
    throw SourceFile(path, before).error(before.length, 'invalid UTF-8');
  }

  /// The path from the root of the project, with `/`.
  final String path;
  final String text;
  final List<int> _lines;

  static List<int> _starts(String text) {
    final starts = [0];
    for (var i = 0; i < text.length; i++) {
      final c = text.codeUnitAt(i);
      if (c == 0x0A || c == 0x0D && !text.startsWith('\n', i + 1)) {
        starts.add(i + 1);
      }
    }
    return starts;
  }

  (int line, int column) locate(int offset) {
    var low = 0;
    var high = _lines.length;
    while (high - low > 1) {
      final middle = (low + high) >> 1;
      if (_lines[middle] <= offset) {
        low = middle;
      } else {
        high = middle;
      }
    }
    return (low + 1, offset - _lines[low] + 1);
  }

  CliException error(int offset, String message) {
    final (line, column) = locate(offset);
    return CliException(exitContent, '$path:$line:$column: error: $message');
  }
}

/// An entry of the source map of a Lean block: the character at the UTF-8 [offset] of the text of
/// the block is at [line] and [column] of the Dart source.
final class MapEntry {
  const MapEntry(this.offset, this.line, this.column);

  final int offset;
  final int line;
  final int column;

  List<int> toJson() => [offset, line, column];
}

enum TokenKind { identifier, number, string, punctuation }

base class Token {
  Token(this.source, this.kind, this.start, this.end);

  final SourceFile source;
  final TokenKind kind;
  final int start;
  final int end;

  late final String text = source.text.substring(start, end);

  bool isPunctuation(String expected) =>
      kind == TokenKind.punctuation && text == expected;

  bool isIdentifier(String expected) =>
      kind == TokenKind.identifier && text == expected;

  CliException error(String message) => source.error(start, message);
}

/// A string literal with its value and the source position of each code unit of the value.
final class StringToken extends Token {
  StringToken(
    SourceFile source,
    int start,
    int end,
    this.closing,
    this._units,
    this._positions,
    this.isInterpolated,
    this.inner,
  ) : super(source, TokenKind.string, start, end);

  /// The position of the closing quotation marks.
  final int closing;
  final List<int> _units;
  final List<int> _positions;
  final bool isInterpolated;

  /// The tokens of the interpolated expressions.
  final List<Token> inner;

  /// The value that the Dart VM gives the literal, without the interpolated expressions.
  late final String value = String.fromCharCodes(_units);

  /// The value with `\n` for each line break, and its source map.
  ///
  /// Every line has an entry, and so has every character that does not follow the previous one in the
  /// source. The last entry is the end of the literal.
  (String, List<MapEntry>) mapped() {
    final text = StringBuffer();
    final map = <MapEntry>[];
    var offset = 0;
    (int, int)? next;
    for (var i = 0; i < _units.length; i++) {
      final position = _positions[i];
      var rune = _units[i];
      var width = 1;
      if (rune & 0xF800 == 0xD800) {
        final low = i + 1 < _units.length ? _units[i + 1] : 0;
        if (rune >= 0xDC00 || low & 0xFC00 != 0xDC00) {
          throw source.error(position, 'the string has an unpaired surrogate');
        }
        rune = 0x10000 + ((rune & 0x3FF) << 10) + (low & 0x3FF);
        width = 2;
        i++;
      } else if (rune == 0x0D) {
        rune = 0x0A;
        if (i + 1 < _units.length && _units[i + 1] == 0x0A) i++;
      }
      final (line, column) = source.locate(position);
      if ((line, column) != next) map.add(MapEntry(offset, line, column));
      next = rune == 0x0A ? null : (line, column + width);
      offset += utf8Length(rune);
      text.writeCharCode(rune);
    }
    final (line, column) = source.locate(closing);
    map.add(MapEntry(offset, line, column));
    return (text.toString(), map);
  }
}

/// The tokens of [source] without comments.
List<Token> tokenize(SourceFile source) => _Lexer(source).tokens(false);

bool _isDigit(int c) => c >= 0x30 && c <= 0x39;

bool _isLetter(int c) => c | 0x20 >= 0x61 && c | 0x20 <= 0x7A || c == 0x5F;

int _hexDigit(int c) => _isDigit(c)
    ? c - 0x30
    : c | 0x20 >= 0x61 && c | 0x20 <= 0x66
    ? (c | 0x20) - 0x57
    : -1;

final class _Lexer {
  _Lexer(this.source) : text = source.text;

  static const int _maxNesting = 256;

  final SourceFile source;
  final String text;
  int at = 0;
  int nesting = 0;

  int peek([int ahead = 0]) =>
      at + ahead < text.length ? text.codeUnitAt(at + ahead) : -1;

  /// Reads to the end, or to the `}` after an interpolated expression.
  List<Token> tokens(bool nested) {
    final result = <Token>[];
    var braces = 0;
    while (at < text.length) {
      final start = at;
      final c = peek();
      if (c == 0x20 || c >= 0x09 && c <= 0x0D || c == 0xFEFF || c == 0xA0) {
        at++;
      } else if (c == 0x2F && peek(1) == 0x2F ||
          start == 0 && text.startsWith('#!')) {
        while (at < text.length && peek() != 0x0A && peek() != 0x0D) {
          at++;
        }
      } else if (c == 0x2F && peek(1) == 0x2A) {
        comment();
      } else if (c == 0x27 || c == 0x22) {
        result.add(string(raw: false));
      } else if (c == 0x72 && (peek(1) == 0x27 || peek(1) == 0x22)) {
        result.add(string(raw: true));
      } else if (_isLetter(c) || c == 0x24) {
        while (_isLetter(peek()) || _isDigit(peek()) || peek() == 0x24) {
          at++;
        }
        result.add(Token(source, TokenKind.identifier, start, at));
      } else if (_isDigit(c) || c == 0x2E && _isDigit(peek(1))) {
        number();
        result.add(Token(source, TokenKind.number, start, at));
      } else {
        if (nested && c == 0x7B) braces++;
        if (nested && c == 0x7D && braces-- == 0) return result;
        at += const ['=>', '==', '!=', '<='].any((o) => text.startsWith(o, at))
            ? 2
            : 1;
        result.add(Token(source, TokenKind.punctuation, start, at));
      }
    }
    if (nested) throw source.error(at, 'an interpolation has no end');
    return result;
  }

  void comment() {
    final start = at;
    var depth = 0;
    do {
      if (at >= text.length) throw source.error(start, 'a comment has no end');
      if (text.startsWith('/*', at)) {
        depth++;
        at += 2;
      } else if (text.startsWith('*/', at)) {
        depth--;
        at += 2;
      } else {
        at++;
      }
    } while (depth > 0);
  }

  void number() {
    final hexadecimal = peek() == 0x30 && peek(1) | 0x20 == 0x78;
    while (true) {
      final c = peek();
      if (!hexadecimal &&
          c | 0x20 == 0x65 &&
          (peek(1) == 0x2B || peek(1) == 0x2D)) {
        at += 2;
      } else if (_isDigit(c) ||
          _isLetter(c) ||
          c == 0x2E && _isDigit(peek(1))) {
        at++;
      } else {
        return;
      }
    }
  }

  /// The position after the first line of a multiline string, if the line has only white space.
  /// The white space can have a `\` before it, also in a raw string.
  int contentStart(int start) {
    int unit(int i) => i < text.length ? text.codeUnitAt(i) : -1;
    for (var i = start; ; i++) {
      if (unit(i) == 0x5C) i++;
      switch (unit(i)) {
        case 0x20 || 0x09:
          continue;
        case 0x0D:
          return unit(i + 1) == 0x0A ? i + 2 : i + 1;
        case 0x0A:
          return i + 1;
        default:
          return start;
      }
    }
  }

  StringToken string({required bool raw}) {
    final start = at;
    if (raw) at++;
    final quote = text[at];
    final multiline = text.startsWith(quote * 3, at);
    final quotes = multiline ? quote * 3 : quote;
    at += quotes.length;
    if (multiline) at = contentStart(at);
    final units = <int>[];
    final positions = <int>[];
    final inner = <Token>[];
    var interpolated = false;
    void add(int unit, int position) {
      units.add(unit);
      positions.add(position);
    }

    while (!text.startsWith(quotes, at)) {
      final position = at;
      final c = peek();
      if (c < 0 || !multiline && (c == 0x0A || c == 0x0D)) {
        throw source.error(start, 'a string has no end');
      }
      at++;
      if (c == 0x0D) {
        if (peek() == 0x0A) at++;
        add(0x0A, position);
      } else if (raw || c != 0x5C && c != 0x24) {
        add(c, position);
      } else if (c == 0x5C) {
        final rune = escape(position);
        if (rune > 0xFFFF) {
          add(0xD7C0 + (rune >> 10), position);
          add(0xDC00 | rune & 0x3FF, position);
        } else {
          add(rune, position);
        }
      } else {
        interpolated = true;
        inner.addAll(interpolation(position));
      }
    }
    final closing = at;
    at += quotes.length;
    return StringToken(
      source,
      start,
      at,
      closing,
      units,
      positions,
      interpolated,
      inner,
    );
  }

  List<Token> interpolation(int position) {
    if (peek() == 0x7B) {
      if (++nesting > _maxNesting) {
        throw source.error(
          position,
          'the interpolations are nested too deeply',
        );
      }
      at++;
      final result = tokens(true);
      at++;
      nesting--;
      return result;
    }
    final start = at;
    if (!_isLetter(peek())) {
      throw source.error(position, r"expected an identifier or '{' after '$'");
    }
    while (_isLetter(peek()) || _isDigit(peek())) {
      at++;
    }
    return [Token(source, TokenKind.identifier, start, at)];
  }

  /// The value of the escape whose `\` is at [position].
  int escape(int position) {
    final c = peek();
    if (c < 0) throw source.error(position, 'a string has no end');
    at++;
    switch (c) {
      case 0x6E:
        return 0x0A;
      case 0x72:
        return 0x0D;
      case 0x66:
        return 0x0C;
      case 0x62:
        return 0x08;
      case 0x74:
        return 0x09;
      case 0x76:
        return 0x0B;
      case 0x78:
        return hex(position, 2, 2);
      case 0x75:
        if (peek() != 0x7B) return hex(position, 4, 4);
        at++;
        final rune = hex(position, 1, 6);
        if (peek() != 0x7D || rune > 0x10FFFF) {
          throw source.error(position, 'invalid escape in a string');
        }
        at++;
        return rune;
      default:
        return c;
    }
  }

  int hex(int position, int least, int most) {
    var result = 0;
    var count = 0;
    while (count < most && _hexDigit(peek()) >= 0) {
      result = result << 4 | _hexDigit(peek());
      at++;
      count++;
    }
    if (count < least) {
      throw source.error(position, 'invalid escape in a string');
    }
    return result;
  }
}
