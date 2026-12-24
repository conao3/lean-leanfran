import 'lexer.dart';
import 'types.dart';

/// Reads a closed part of the syntax of Dart. Whatever this file does not name is [Unsupported], so
/// that a new syntax of Dart cannot change the meaning of a translated function without notice.

// ---------------------------------------------------------------------------------------------
// The syntax tree of a function
// ---------------------------------------------------------------------------------------------

/// A parameter or a local variable. Two variables with one name are two objects.
final class Variable {
  Variable(this.name, this.type);

  final String name;

  /// The declared type, or `null` for `var` and `final` without one.
  final DartType? type;

  /// Whether a statement assigns the variable after its declaration.
  bool isAssigned = false;
}

sealed class Expr {
  Expr(this.line, [List<Expr> operands = const []])
    : depth =
          1 +
          operands.fold(0, (depth, e) => e.depth > depth ? e.depth : depth) {
    if (depth > maxDepth) throw tooDeep;
  }

  final int line;
  final int depth;
}

final class IntLiteral extends Expr {
  IntLiteral(super.line, this.value);
  final BigInt value;
}

final class BoolLiteral extends Expr {
  BoolLiteral(super.line, this.value);
  final bool value;
}

final class StringLiteral extends Expr {
  StringLiteral(super.line, this.value);
  final String value;
}

final class NullLiteral extends Expr {
  NullLiteral(super.line);
}

/// `LeanUnit.unit`.
final class UnitLiteral extends Expr {
  UnitLiteral(super.line);
}

final class ListLiteral extends Expr {
  ListLiteral(int line, this.item, this.items) : super(line, items);
  final DartType? item;
  final List<Expr> items;
}

final class PairLiteral extends Expr {
  PairLiteral(int line, this.type, this.first, this.second)
    : super(line, [first, second]);
  final DartType? type;
  final Expr first;
  final Expr second;
}

final class Local extends Expr {
  Local(super.line, this.variable);
  final Variable variable;
}

/// `-`, `~` or `!` before [operand].
final class Unary extends Expr {
  Unary(int line, this.operator, this.operand) : super(line, [operand]);
  final String operator;
  final Expr operand;
}

final class Binary extends Expr {
  Binary(int line, this.operator, this.left, this.right)
    : super(line, [left, right]);
  final String operator;
  final Expr left;
  final Expr right;
}

final class Conditional extends Expr {
  Conditional(int line, this.condition, this.yes, this.no)
    : super(line, [condition, yes, no]);
  final Expr condition;
  final Expr yes;
  final Expr no;
}

/// A call of a function of the same file.
final class Call extends Expr {
  Call(int line, this.name, this.arguments) : super(line, arguments);
  final String name;
  final List<Expr> arguments;
}

/// A static member of `BigInt`. The [arguments] of a getter are `null`.
final class BigIntMember extends Expr {
  BigIntMember(int line, this.name, this.arguments)
    : super(line, arguments ?? const []);
  final String name;
  final List<Expr>? arguments;
}

/// A member of a value. The [arguments] of a getter are `null`.
final class Member extends Expr {
  Member(int line, this.receiver, this.name, this.arguments)
    : super(line, [receiver, ...?arguments]);
  final Expr receiver;
  final String name;
  final List<Expr>? arguments;
}

final class Index extends Expr {
  Index(int line, this.receiver, this.index) : super(line, [receiver, index]);
  final Expr receiver;
  final Expr index;
}

/// `!` after [operand].
final class Bang extends Expr {
  Bang(int line, this.operand) : super(line, [operand]);
  final Expr operand;
}

/// The value of [receiver] in the selectors after `?.`, which a `null` skips all together.
final class Hole extends Expr {
  Hole(super.line);
}

final class NullAware extends Expr {
  NullAware(int line, this.receiver, this.hole, this.selected)
    : super(line, [receiver, selected]);
  final Expr receiver;
  final Hole hole;
  final Expr selected;
}

/// What a statement does to the statements after it.
final class Effects {
  final Set<Variable> writes = {};
  bool returns = false;

  /// Whether a `break` or `continue` leaves the statement.
  bool leaves = false;
  bool throws = false;

  /// Whether the statements after it may be skipped.
  bool get jumps => returns || leaves || throws;
}

sealed class Statement {
  Statement(this.line);
  final int line;

  late final Effects effects = _effects();

  Effects _effects() => Effects();

  Effects _all(Iterable<Statement> statements) {
    final result = Effects();
    for (final statement in statements) {
      final next = statement.effects;
      result
        ..writes.addAll(next.writes)
        ..returns |= next.returns
        ..leaves |= next.leaves
        ..throws |= next.throws;
    }
    return result;
  }
}

final class Block extends Statement {
  Block(super.line, this.statements);
  final List<Statement> statements;

  @override
  Effects _effects() => _all(statements);
}

final class Declare extends Statement {
  Declare(super.line, this.variable, this.value);
  final Variable variable;
  final Expr? value;
}

final class Assign extends Statement {
  Assign(super.line, this.variable, this.value);
  final Variable variable;
  final Expr value;

  @override
  Effects _effects() => Effects()..writes.add(variable);
}

final class Evaluate extends Statement {
  Evaluate(super.line, this.value);
  final Expr value;
}

final class If extends Statement {
  If(super.line, this.condition, this.yes, this.no);
  final Expr condition;
  final Statement yes;
  final Statement? no;

  @override
  Effects _effects() => _all([yes, ?no]);
}

/// `while`, `do` and the loops of `for` with a condition, whose [update] follows each step.
final class Loop extends Statement {
  Loop(super.line, this.condition, this.body, this.update, this.testsFirst);
  final Expr condition;
  final Statement body;
  final List<Statement> update;
  final bool testsFirst;

  @override
  Effects _effects() => _all([body, ...update])..leaves = false;
}

final class ForIn extends Statement {
  ForIn(super.line, this.variable, this.list, this.body);
  final Variable variable;
  final Expr list;
  final Statement body;

  @override
  Effects _effects() => _all([body])..leaves = false;
}

final class Return extends Statement {
  Return(super.line, this.value);
  final Expr value;

  @override
  Effects _effects() => Effects()..returns = true;
}

final class Jump extends Statement {
  Jump(super.line, this.isBreak);
  final bool isBreak;

  @override
  Effects _effects() => Effects()..leaves = true;
}

final class Throw extends Statement {
  Throw(super.line, this.value);
  final Expr value;

  @override
  Effects _effects() => Effects()..throws = true;
}

final class Parameter {
  const Parameter(this.variable, this.type, this.isNat);

  final Variable variable;
  final DartType type;

  /// Whether the parameter has `@leanNat`.
  final bool isNat;
}

final class FunctionBody {
  const FunctionBody(this.result, this.parameters, this.body);

  final DartType result;
  final List<Parameter> parameters;
  final Statement body;
}

// ---------------------------------------------------------------------------------------------
// The declarations of a file
// ---------------------------------------------------------------------------------------------

/// A top-level function, whose types and body are read when a model needs them.
final class FunctionDeclaration {
  FunctionDeclaration._(
    this._library,
    this.name,
    this._start,
    this._nameAt,
    this._open,
    this._close,
    this._end,
    this._problem,
  );

  final Library _library;
  final String name;

  /// The indexes of the first token of the return type, of the name, and of the parentheses.
  final int _start;
  final int _nameAt;
  final int _open;
  final int _close;

  /// The index after the body.
  final int _end;
  final String? _problem;

  /// Reads the function, or throws [Unsupported].
  FunctionBody read() {
    if (_problem case final problem?) throw Unsupported(problem);
    return _BodyParser(_library, _library._tokens).function(this);
  }
}

/// The declarations of a file. A file outside the closed syntax has an [error] and no functions.
final class Library {
  Library(this.source, Set<String> generated) : _tokens = tokenize(source) {
    try {
      _Declarations(this, generated).read();
    } on Unsupported catch (e) {
      error = e.message;
    }
  }

  final SourceFile source;
  final List<Token> _tokens;

  String? error;

  /// Whether the file imports the generated code of a block.
  bool importsGenerated = false;

  final Map<String, List<FunctionDeclaration>> functions = {};
}

/// Reads tokens. The operators are read here, since the tokens have at most two characters.
base class _Reader {
  _Reader(this.library, this.tokens) : end = tokens.length;

  /// The longer ones first.
  static const List<String> _operators = [
    ...['>>>=', '...?'],
    ...['>>>', '<<=', '>>=', '~/=', '??=', '...', '?..'],
    ...['==', '!=', '<=', '>=', '=>', '&&', '||', '??', '?.', '..'],
    ...['<<', '>>', '~/', '++', '--', '+=', '-=', '*=', '/=', '%='],
    ...['&=', '|=', '^='],
  ];

  final Library library;
  final List<Token> tokens;
  int at = 0;
  int end;

  Token? token([int ahead = 0]) => at + ahead < end ? tokens[at + ahead] : null;

  int get line => _line(at < tokens.length ? tokens[at] : tokens.lastOrNull);

  int _line(Token? token) =>
      token == null ? 1 : library.source.locate(token.start).$1;

  Never fail(String message, [Token? token]) =>
      throw Unsupported('$message at line ${_line(token ?? this.token())}');

  Never unexpected() {
    final found = token();
    fail(
      found == null
          ? 'unsupported syntax before the end'
          : "unsupported syntax '${found is StringToken ? 'string' : found.text}'",
    );
  }

  bool isMark(String text, [int ahead = 0]) =>
      token(ahead)?.isPunctuation(text) ?? false;

  bool isWord(String text, [int ahead = 0]) =>
      token(ahead)?.isIdentifier(text) ?? false;

  bool isIdentifier([int ahead = 0]) =>
      token(ahead)?.kind == TokenKind.identifier;

  bool takeMark(String text) => _take(isMark(text));

  bool takeWord(String text) => _take(isWord(text));

  bool _take(bool found) {
    if (found) at++;
    return found;
  }

  void expect(String text) {
    if (!takeMark(text)) unexpected();
  }

  /// The operator at the next token, which is the longest one of the characters without a space.
  (String, int)? operator() {
    final first = token();
    if (first == null || first.kind != TokenKind.punctuation) return null;
    final text = StringBuffer(first.text);
    final ends = {first.text.length: 1};
    for (var i = 1; i < 4; i++) {
      final next = token(i);
      if (next == null ||
          next.kind != TokenKind.punctuation ||
          next.start != tokens[at + i - 1].end) {
        break;
      }
      text.write(next.text);
      ends[text.length] = i + 1;
    }
    final found = '$text';
    for (final operator in _operators) {
      if (found.startsWith(operator)) {
        if (ends[operator.length] case final count?) return (operator, count);
      }
    }
    return (first.text, 1);
  }

  bool isOperator(String text) => operator()?.$1 == text;

  bool takeOperator(String text) {
    final found = operator();
    if (found == null || found.$1 != text) return false;
    at += found.$2;
    return true;
  }

  /// The index after the bracket that closes the one at [open].
  int closing(int open) {
    final brackets = <String>[];
    for (var i = open; i < end; i++) {
      final token = tokens[i];
      if (token.kind != TokenKind.punctuation) continue;
      switch (token.text) {
        case '(':
          brackets.add(')');
        case '[':
          brackets.add(']');
        case '{':
          brackets.add('}');
        case ')' || ']' || '}':
          if (brackets.removeLast() != token.text) {
            fail("unexpected '${token.text}'", token);
          }
          if (brackets.isEmpty) return i + 1;
      }
    }
    fail("the '${tokens[open].text}' has no end", tokens[open]);
  }

  /// The index after the type at [start], or -1. It reads every form of a type, also those without a model.
  int typeEnd(int start) {
    bool mark(int i, String text) => i < end && tokens[i].isPunctuation(text);
    bool word(int i) => i < end && tokens[i].kind == TokenKind.identifier;
    var i = start;
    // The parameters of a function type.
    int function(int i) {
      var next = i;
      if (mark(next, '<')) next = angle(next);
      return next >= 0 && mark(next, '(') ? closing(next) : -1;
    }

    if (mark(i, '(')) {
      i = closing(i);
    } else if (word(i) &&
        tokens[i].text == 'Function' &&
        (mark(i + 1, '(') || mark(i + 1, '<'))) {
      i = function(i + 1);
    } else if (word(i) &&
        (tokens[i].text == 'void' || !reservedWords.contains(tokens[i].text))) {
      i++;
      if (mark(i, '.') && word(i + 1)) i += 2;
      if (mark(i, '<')) i = angle(i);
    } else {
      return -1;
    }
    while (i >= 0) {
      if (mark(i, '?')) i++;
      if (!word(i) ||
          tokens[i].text != 'Function' ||
          !mark(i + 1, '(') && !mark(i + 1, '<')) {
        return i;
      }
      i = function(i + 1);
    }
    return -1;
  }

  /// The index after the `>` of the type arguments or parameters at [open], or -1.
  int angle(int open) {
    var depth = 0;
    for (var i = open; i < end;) {
      final token = tokens[i];
      if (token.kind == TokenKind.identifier) {
        i++;
        continue;
      }
      if (token.kind != TokenKind.punctuation) return -1;
      switch (token.text) {
        case '<':
          depth++;
        case '>':
          if (--depth == 0) return i + 1;
        case '(':
          i = closing(i);
          continue;
        case ',' || '.' || '?' || '@':
          break;
        default:
          return -1;
      }
      i++;
    }
    return -1;
  }
}

/// Splits a file in declarations of known kinds, so that no declaration can hide the names that the
/// translation interprets.
final class _Declarations extends _Reader {
  _Declarations(Library library, this.generated)
    : super(library, library._tokens);

  static const Set<String> _modifiers = {
    'abstract',
    'base',
    'interface',
    'final',
    'sealed',
    'mixin',
  };

  final Set<String> generated;

  void read() {
    // A comment has no token. The text in a string is rejected, too.
    if (RegExp(r'@dart\s*=').hasMatch(library.source.text)) {
      throw const Unsupported('the file selects a language version');
    }
    while (at < end) {
      while (isMark('@')) {
        _annotation();
      }
      final start = at;
      if (!_directive()) _declaration();
      if (at == start) unexpected();
    }
    library.functions.forEach((name, functions) {
      if (functions.length > 1) {
        throw Unsupported('the file declares $name more than once');
      }
    });
  }

  void _annotation() {
    at++;
    if (!isIdentifier()) unexpected();
    at++;
    while (isMark('.') && isIdentifier(1)) {
      at += 2;
    }
    if (isMark('(') && token()!.start == tokens[at - 1].end) at = closing(at);
  }

  void _declare(Token name) {
    if (interpretedNames.contains(name.text)) {
      fail('the file declares ${name.text}', name);
    }
  }

  bool _directive() {
    if (isWord('library') && (isMark(';', 1) || isIdentifier(1))) {
      at++;
      while (isIdentifier() || isMark('.')) {
        at++;
      }
      expect(';');
      return true;
    }
    if (isWord('part') && (token(1) is StringToken || isWord('of', 1))) {
      fail('the file has a part');
    }
    final isImport = isWord('import');
    if (!isImport && !isWord('export') || token(1) is! StringToken) {
      return false;
    }
    final uri = token(1)! as StringToken;
    at += 2;
    if (token() is StringToken || uri.isInterpolated) {
      fail('unsupported URI', uri);
    }
    if (isWord('if')) fail('the file has a conditional import');
    if (isWord('deferred')) fail('the file has a deferred import');
    if (isImport) {
      _import(uri);
      if (takeWord('as')) {
        if (!isIdentifier()) unexpected();
        _declare(tokens[at++]);
      }
    }
    while (isWord('show') || isWord('hide')) {
      do {
        at++;
        if (!isIdentifier()) unexpected();
        at++;
      } while (isMark(','));
    }
    expect(';');
    return true;
  }

  void _import(StringToken token) {
    final uri = token.value;
    if (uri == 'package:leanfran/leanfran.dart' ||
        uri == 'package:leanfran/testing.dart') {
      return;
    }
    if (RegExp(r'^[A-Za-z0-9_./-]+$').hasMatch(uri) && !uri.startsWith('/')) {
      final path = library.source.path.split('/')..removeLast();
      var isInside = true;
      for (final part in uri.split('/')) {
        if (part == '..') {
          if (path.isEmpty) {
            isInside = false;
          } else {
            path.removeLast();
          }
        } else if (part != '.') {
          path.add(part);
        }
      }
      if (isInside && generated.contains(path.join('/'))) {
        library.importsGenerated = true;
        return;
      }
    }
    fail('the file imports $uri', token);
  }

  void _declaration() {
    var next = 0;
    while (isIdentifier(next) && _modifiers.contains(token(next)!.text)) {
      next++;
    }
    if (isWord('class', next)) {
      at += next + 1;
      takeWord('const');
      return _type();
    }
    if (next > 0 &&
        isWord('mixin', next - 1) &&
        isIdentifier(next) &&
        (next == 1 || isWord('base'))) {
      at += next;
      return _type();
    }
    if (isWord('enum')) {
      at++;
      return _type();
    }
    if (isWord('extension') && (isIdentifier(1) || isMark('<', 1))) {
      at++;
      return _extension();
    }
    if (isWord('typedef')) return _typedef();
    final isExternal = takeWord('external');
    if (isWord('late') || isWord('final') || isWord('const') || isWord('var')) {
      do {
        at++;
      } while (isWord('final') || isWord('var'));
      // A type is not there if a name follows directly.
      if (!(isIdentifier() && _endsName(1))) {
        final type = typeEnd(at);
        if (type < 0) unexpected();
        at = type;
      }
      return _variables();
    }
    if ((isWord('get') || isWord('set')) && isIdentifier(1)) {
      return _accessor();
    }
    final start = at;
    final type = typeEnd(at);
    if (type >= 0 && type < end && tokens[type].kind == TokenKind.identifier) {
      at = type;
      if ((isWord('get') || isWord('set')) && isIdentifier(1)) {
        return _accessor();
      }
      if (_endsName(1)) return _variables();
    }
    if (!isIdentifier() || !isMark('(', 1) && !isMark('<', 1)) unexpected();
    _function(start, isExternal);
  }

  bool _endsName(int ahead) =>
      isMark('=', ahead) || isMark(';', ahead) || isMark(',', ahead);

  /// The name and the rest of a class, a mixin or an enum.
  void _type() {
    if (!isIdentifier()) unexpected();
    _declare(tokens[at++]);
    _members();
  }

  /// Skips to the end of the members, or to the `;` of a type without them.
  void _members() {
    while (at < end) {
      if (takeMark(';')) return;
      final isBody = isMark('{');
      if (isMark('(') || isMark('[') || isBody) {
        at = closing(at);
        if (isBody) return;
      } else {
        at++;
      }
    }
    unexpected();
  }

  void _extension() {
    // `type`, `const` and the name, which `on`, a type parameter or a parameter follows.
    while (isIdentifier() && !isWord('on')) {
      _declare(tokens[at++]);
    }
    _members();
  }

  void _typedef() {
    at++;
    if (isIdentifier() && (isMark('=', 1) || isMark('<', 1))) {
      final after = isMark('=', 1) ? at + 1 : angle(at + 1);
      if (after >= 0 && after < end && tokens[after].isPunctuation('=')) {
        _declare(tokens[at]);
        at = after + 1;
        final type = typeEnd(at);
        if (type < 0) unexpected();
        at = type;
        return expect(';');
      }
    }
    final type = typeEnd(at);
    if (type >= 0 && type < end && tokens[type].kind == TokenKind.identifier) {
      at = type;
    }
    if (!isIdentifier()) unexpected();
    _declare(tokens[at++]);
    _parameters();
    expect(';');
  }

  /// Skips type parameters and parameters. The result is whether there are type parameters, and the index
  /// of the parenthesis of the parameters.
  (bool, int) _parameters() {
    final isGeneric = isMark('<');
    if (isGeneric) {
      final after = angle(at);
      if (after < 0) unexpected();
      at = after;
    }
    if (!isMark('(')) unexpected();
    final open = at;
    at = closing(at);
    return (isGeneric, open);
  }

  void _variables() {
    while (true) {
      if (!isIdentifier()) unexpected();
      _declare(tokens[at++]);
      if (takeMark('=')) _expression(untilName: true);
      if (takeMark(';')) return;
      expect(',');
    }
  }

  /// Skips to the `;` of an expression, or to the comma before the next variable. A comma between type
  /// arguments can look like one, and then only more names are checked.
  void _expression({bool untilName = false}) {
    while (at < end && !isMark(';')) {
      if (untilName && isMark(',') && isIdentifier(1) && _endsName(2)) return;
      if (isMark('(') || isMark('[') || isMark('{')) {
        at = closing(at);
      } else if (isMark(')') || isMark(']') || isMark('}')) {
        unexpected();
      } else {
        at++;
      }
    }
  }

  void _accessor() {
    final isSetter = isWord('set');
    at++;
    _declare(tokens[at++]);
    if (isSetter) {
      if (!isMark('(')) unexpected();
      at = closing(at);
    }
    _body();
  }

  /// Skips the body. The result is the word before it, `;` for no body, or `null`.
  String? _body() {
    String? marker;
    if (isWord('async') || isWord('sync')) {
      marker = tokens[at++].text;
      if (takeMark('*')) marker = '$marker*';
    }
    if (takeMark(';')) return ';';
    if (isMark('{')) {
      at = closing(at);
    } else {
      expect('=>');
      _expression();
      expect(';');
    }
    return marker;
  }

  void _function(int start, bool isExternal) {
    final name = tokens[at];
    _declare(name);
    final nameAt = at++;
    final (isGeneric, open) = _parameters();
    final close = at - 1;
    final marker = _body();
    final problem = isExternal
        ? 'external function'
        : isGeneric
        ? 'generic function'
        : marker == ';'
        ? 'function without a body'
        : marker != null
        ? '$marker function'
        : start == nameAt
        ? 'function without a return type'
        : null;
    (library.functions[name.text] ??= []).add(
      FunctionDeclaration._(
        library,
        name.text,
        start,
        nameAt,
        open,
        close,
        at,
        problem,
      ),
    );
  }
}

// ---------------------------------------------------------------------------------------------
// The body of a function
// ---------------------------------------------------------------------------------------------

final class _BodyParser extends _Reader {
  _BodyParser(super.library, super.tokens);

  static const Map<String, int> _precedence = {
    '??': 1,
    '||': 2,
    '&&': 3,
    '==': 4,
    '!=': 4,
    '<': 5,
    '>': 5,
    '<=': 5,
    '>=': 5,
    '|': 6,
    '^': 7,
    '&': 8,
    '<<': 9,
    '>>': 9,
    '>>>': 9,
    '+': 10,
    '-': 10,
    '*': 11,
    '/': 11,
    '~/': 11,
    '%': 11,
  };

  static const Set<String> _assignments = {
    ...{'+=', '-=', '*=', '/=', '~/=', '%=', '<<=', '>>=', '>>>='},
    ...{'&=', '|=', '^=', '??='},
  };

  static final BigInt _two63 = BigInt.one << 63;

  final List<Map<String, Variable>> _scopes = [{}];
  int _nesting = 0;

  T _nested<T>(T Function() read) {
    if (++_nesting > maxDepth) throw tooDeep;
    final result = read();
    _nesting--;
    return result;
  }

  T _scoped<T>(T Function() read) {
    _scopes.add({});
    final result = read();
    _scopes.removeLast();
    return result;
  }

  void _checkName(Token name) {
    final text = name.text;
    if (name.kind != TokenKind.identifier || reservedWords.contains(text)) {
      fail("unsupported syntax '$text'", name);
    }
    if (interpretedNames.contains(text)) {
      fail('the function declares $text', name);
    }
    // `_` does not declare a variable.
    if (text == '_') fail('unsupported variable _', name);
  }

  Variable _variable(Token name, DartType? type) {
    _checkName(name);
    return _scopes.last[name.text] = Variable(name.text, type);
  }

  Variable? _find(String name) {
    for (final scope in _scopes.reversed) {
      if (scope[name] case final variable?) return variable;
    }
    return null;
  }

  FunctionBody function(FunctionDeclaration function) {
    at = function._start;
    end = function._nameAt;
    final result = _type();
    if (at != end) unexpected();
    at = function._open + 1;
    end = function._close;
    final parameters = <Parameter>[];
    while (at < end) {
      parameters.add(_parameter());
      if (at < end) expect(',');
    }
    at = function._close + 1;
    end = function._end;
    final Statement body;
    if (takeMark('=>')) {
      body = Return(line, _expression());
      expect(';');
    } else {
      body = _block();
    }
    if (at != end) unexpected();
    return FunctionBody(result, parameters, body);
  }

  Parameter _parameter() {
    if (isMark('[') || isMark('{')) {
      fail('optional or named parameter');
    }
    var isNat = false;
    while (takeMark('@')) {
      if (isNat || !takeWord('leanNat')) unexpected();
      isNat = true;
    }
    takeWord('final');
    final first = token();
    if (isIdentifier() && (isMark(',', 1) || at + 1 == end)) {
      fail('parameter without a type');
    }
    final type = _type();
    if (!isIdentifier()) unexpected();
    final variable = _variable(tokens[at++], type);
    if (isNat && type != DartType.big && type != DartType.integer) {
      fail('@leanNat parameter of type $type', first);
    }
    return Parameter(variable, type, isNat);
  }

  DartType _type() => _nested(() {
    final first = token();
    if (first == null || first.kind != TokenKind.identifier) unexpected();
    at++;
    List<DartType> arguments(int count) {
      expect('<');
      final types = [_type()];
      while (takeMark(',')) {
        types.add(_type());
      }
      expect('>');
      if (types.length != count) fail('unsupported type', first);
      return types;
    }

    final type = switch (first.text) {
      'int' => DartType.integer,
      'BigInt' => DartType.big,
      'bool' => DartType.boolean,
      'String' => DartType.string,
      'LeanUnit' => DartType.unit,
      'List' when isMark('<') => DartType.list(arguments(1).single),
      'LeanPair' when isMark('<') => _pair(arguments(2)),
      final name => fail('unsupported type $name', first),
    };
    return takeMark('?') ? type.nullable : type;
  });

  static DartType _pair(List<DartType> types) =>
      DartType.pair(types[0], types[1]);

  Block _block() => _nested(
    () => _scoped(() {
      final start = line;
      expect('{');
      final statements = <Statement>[];
      while (!takeMark('}')) {
        statements.addAll(_statement());
      }
      return Block(start, statements);
    }),
  );

  /// A statement as the body of another one.
  Statement _single() => _nested(
    () => _scoped(() {
      final start = line;
      final statements = _statement();
      return statements.length == 1
          ? statements.single
          : Block(start, statements);
    }),
  );

  /// A declaration of several variables has several statements.
  List<Statement> _statement() {
    final start = line;
    if (isMark('{')) return [_block()];
    if (takeMark(';')) return const [];
    if (takeWord('if')) {
      final condition = _condition();
      final yes = _single();
      return [If(start, condition, yes, takeWord('else') ? _single() : null)];
    }
    if (takeWord('while')) {
      final condition = _condition();
      return [Loop(start, condition, _single(), const [], true)];
    }
    if (takeWord('do')) {
      final body = _single();
      if (!takeWord('while')) unexpected();
      final condition = _condition();
      expect(';');
      return [Loop(start, condition, body, const [], false)];
    }
    if (takeWord('for')) return [_scoped(() => _for(start))];
    if (takeWord('return')) {
      if (isMark(';')) fail('return without a value');
      final value = _expression();
      expect(';');
      return [Return(start, value)];
    }
    if (isWord('break') || isWord('continue')) {
      final isBreak = isWord('break');
      at++;
      expect(';');
      return [Jump(start, isBreak)];
    }
    if (takeWord('throw')) {
      final value = _expression();
      expect(';');
      return [Throw(start, value)];
    }
    final declared = _declaration();
    if (declared != null) {
      expect(';');
      return declared;
    }
    final statement = _simple();
    expect(';');
    return [statement];
  }

  Expr _condition() {
    expect('(');
    final condition = _expression();
    expect(')');
    return condition;
  }

  /// `var x`, `final x` or a type and a name, or `null`.
  (DartType?, Token)? _declared() {
    final isFinal = takeWord('final') || takeWord('const');
    if (!isFinal && takeWord('var')) {
      if (!isIdentifier()) unexpected();
      return (null, tokens[at++]);
    }
    if (isFinal &&
        isIdentifier() &&
        (isMark('=', 1) || isMark(';', 1) || isWord('in', 1))) {
      return (null, tokens[at++]);
    }
    final type = typeEnd(at);
    if (type >= 0 &&
        type < end &&
        tokens[type].kind == TokenKind.identifier &&
        !reservedWords.contains(tokens[type].text)) {
      final next = type + 1 < end ? tokens[type + 1] : null;
      if (next != null &&
          (const {'=', ';', ',', '('}.contains(next.text) ||
              next.isIdentifier('in'))) {
        if (next.isPunctuation('(')) fail('local function');
        final read = _type();
        if (at != type) unexpected();
        return (read, tokens[at++]);
      }
    }
    if (isFinal) unexpected();
    return null;
  }

  List<Statement>? _declaration() {
    final start = line;
    final declared = _declared();
    if (declared == null) return null;
    final type = declared.$1;
    var name = declared.$2;
    final result = <Statement>[];
    while (true) {
      _checkName(name);
      final value = takeMark('=') ? _expression() : null;
      if (value == null && type == null) {
        fail('variable without a type and a value', name);
      }
      // The initializer cannot use the variable.
      result.add(Declare(start, _variable(name, type), value));
      if (!takeMark(',')) return result;
      if (!isIdentifier()) unexpected();
      name = tokens[at++];
    }
  }

  Statement _for(int start) {
    expect('(');
    final open = at;
    final declared = _declared();
    if (declared != null && takeWord('in')) {
      final list = _expression();
      expect(')');
      return _scoped(() {
        final variable = _variable(declared.$2, declared.$1);
        return ForIn(start, variable, list, _single());
      });
    }
    at = open;
    final first = <Statement>[];
    if (!isMark(';')) {
      first.addAll(_declaration() ?? _simples(';'));
    }
    expect(';');
    final condition = isMark(';') ? BoolLiteral(line, true) : _expression();
    expect(';');
    final update = isMark(')') ? const <Statement>[] : _simples(')');
    expect(')');
    final loop = Loop(start, condition, _single(), update, true);
    return Block(start, [...first, loop]);
  }

  List<Statement> _simples(String last) {
    final result = [_simple()];
    while (!isMark(last)) {
      expect(',');
      result.add(_simple());
    }
    return result;
  }

  /// An assignment or an expression.
  Statement _simple() {
    final start = line;
    if (takeOperator('++')) return _step(start, tokens[at++], '+');
    if (takeOperator('--')) return _step(start, tokens[at++], '-');
    final name = token();
    if (name != null && name.kind == TokenKind.identifier) {
      at++;
      if (takeOperator('++')) return _step(start, name, '+');
      if (takeOperator('--')) return _step(start, name, '-');
      final operator = this.operator();
      if (operator != null &&
          (operator.$1 == '=' || _assignments.contains(operator.$1))) {
        final variable = _target(name);
        at += operator.$2;
        final value = _expression();
        final compound = operator.$1.substring(0, operator.$1.length - 1);
        return Assign(
          start,
          variable,
          compound.isEmpty
              ? value
              : Binary(start, compound, Local(start, variable), value),
        );
      }
      at--;
    }
    return Evaluate(start, _expression());
  }

  Variable _target(Token name) {
    final variable = _find(name.text);
    if (variable == null) {
      fail('assignment to ${name.text}, which is not a local variable', name);
    }
    return variable..isAssigned = true;
  }

  Statement _step(int start, Token name, String operator) {
    final variable = _target(name);
    return Assign(
      start,
      variable,
      Binary(
        start,
        operator,
        Local(start, variable),
        IntLiteral(start, BigInt.one),
      ),
    );
  }

  Expr _expression() => _nested(() {
    final start = line;
    final condition = _binary(1);
    if (!isOperator('?')) return condition;
    at++;
    final yes = _expression();
    expect(':');
    return Conditional(start, condition, yes, _expression());
  });

  Expr _binary(int least) {
    var left = _unary();
    while (true) {
      final found = operator();
      final precedence = found == null ? null : _precedence[found.$1];
      if (precedence == null || precedence < least) return left;
      final start = line;
      at += found!.$2;
      left = Binary(start, found.$1, left, _binary(precedence + 1));
    }
  }

  Expr _unary() => _nested(() {
    final start = line;
    if (isOperator('-')) {
      at++;
      final number = token();
      if (number?.kind == TokenKind.number) {
        at++;
        final isAlone = !const {'.', '?.', '[', '!'}.contains(operator()?.$1);
        if (isAlone) {
          return IntLiteral(
            start,
            (-_number(number!, least: true)).toSigned(64),
          );
        }
        at--;
      }
      return Unary(start, '-', _unary());
    }
    for (final operator in const ['~', '!']) {
      if (isOperator(operator)) {
        at++;
        return Unary(start, operator, _unary());
      }
    }
    return _postfix();
  });

  /// The value of an integer. The magnitude of the smallest one is allowed only after `-`.
  BigInt _number(Token token, {bool least = false}) {
    final text = token.text.replaceAll('_', '');
    if (RegExp(r'^0[xX][0-9a-fA-F]+$').hasMatch(text)) {
      final value = BigInt.parse(text.substring(2), radix: 16);
      if (value.bitLength <= 64) return value.toSigned(64);
    } else if (RegExp(r'^[0-9]+$').hasMatch(text)) {
      final value = BigInt.parse(text);
      if (value < _two63 || least && value == _two63) return value;
    }
    fail('unsupported number ${token.text}', token);
  }

  Expr _postfix() {
    var value = _primary();
    // The receiver of the first `?.` and its place in the selectors after it.
    (Expr, Hole, int)? shorted;
    Expr finish(Expr value) => switch (shorted) {
      (final receiver, final hole, final start) => NullAware(
        start,
        receiver,
        hole,
        value,
      ),
      null => value,
    };
    while (true) {
      final start = line;
      if (takeOperator('?.')) {
        final receiver = finish(value);
        // A second `?.` would skip the selectors of the first one, too.
        if (shorted != null) fail('several ?. in a chain');
        final hole = Hole(start);
        shorted = (receiver, hole, start);
        value = _member(hole, start);
      } else if (takeOperator('.')) {
        value = _member(value, start);
      } else if (takeMark('[')) {
        value = Index(start, value, _expression());
        expect(']');
      } else if (isOperator('!')) {
        // Dart skips it together with the selectors.
        if (shorted != null) fail('! after ?. without parentheses');
        at++;
        value = Bang(start, value);
      } else {
        return finish(value);
      }
    }
  }

  Expr _member(Expr receiver, int start) {
    if (!isIdentifier()) unexpected();
    final name = tokens[at++].text;
    return Member(start, receiver, name, isMark('(') ? _arguments() : null);
  }

  List<Expr> _arguments() {
    expect('(');
    return _items(')');
  }

  List<Expr> _items(String last) {
    final result = <Expr>[];
    while (!takeMark(last)) {
      result.add(_expression());
      if (!isMark(last)) expect(',');
    }
    return result;
  }

  Expr _primary() {
    final first = token();
    final start = line;
    if (first == null) unexpected();
    if (first is StringToken) return _string(start);
    if (first.kind == TokenKind.number) {
      at++;
      return IntLiteral(start, _number(first));
    }
    if (takeMark('(')) {
      final value = _expression();
      expect(')');
      return value;
    }
    if (takeMark('[')) return ListLiteral(start, null, _items(']'));
    if (takeMark('<')) {
      final item = _type();
      expect('>');
      expect('[');
      return ListLiteral(start, item, _items(']'));
    }
    if (first.kind != TokenKind.identifier) unexpected();
    final name = first.text;
    switch (name) {
      case 'true' || 'false':
        at++;
        return BoolLiteral(start, name == 'true');
      case 'null':
        at++;
        return NullLiteral(start);
      case 'BigInt' when isMark('.', 1) && isIdentifier(2):
        at += 3;
        final member = tokens[at - 1].text;
        return BigIntMember(start, member, isMark('(') ? _arguments() : null);
      case 'LeanUnit' when isMark('.', 1) && isWord('unit', 2):
        at += 3;
        return UnitLiteral(start);
      case 'LeanPair':
        final type = isMark('<', 1) ? _type() : null;
        if (type == null) at++;
        final arguments = _arguments();
        if (arguments.length != 2) unexpected();
        return PairLiteral(start, type, arguments[0], arguments[1]);
    }
    if (reservedWords.contains(name) || interpretedNames.contains(name)) {
      unexpected();
    }
    if (_find(name) case final variable?) {
      at++;
      if (isMark('(')) fail('call of the variable $name', first);
      return Local(start, variable);
    }
    if (library.functions.containsKey(name) && isMark('(', 1)) {
      at++;
      return Call(start, name, _arguments());
    }
    if (library.importsGenerated &&
        !library.functions.containsKey(name) &&
        (isMark('.', 1) || isMark('(', 1))) {
      fail('calls generated code or another library: $name', first);
    }
    fail('unsupported name $name', first);
  }

  Expr _string(int start) {
    final value = StringBuffer();
    for (var part = token(); part is StringToken; part = token()) {
      if (part.isInterpolated) fail('string with an interpolation', part);
      value.write(part.value);
      at++;
    }
    final text = '$value';
    for (final rune in text.runes) {
      if (rune & 0xFFFFF800 == 0xD800) fail('unpaired surrogate in a string');
    }
    return StringLiteral(start, text);
  }
}
