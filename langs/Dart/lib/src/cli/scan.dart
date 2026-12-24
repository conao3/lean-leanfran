import 'dart:io';

import '../block_hash.dart';
import '../json/writer.dart';
import '../sha256.dart';
import '../utf8.dart';
import '../version.dart';
import 'lexer.dart';
import 'parser.dart' show Library;
import 'protocol.dart';

const String _library = 'LeanDartEmbed';

/// Finds the Lean blocks and the functions to verify of a project, without running its code.
Map<String, Object?> scan(Request request) {
  final project = _Project(request);
  final blocks = _Blocks();
  for (final file in project.files) {
    blocks.read(file);
  }
  blocks.resolve();
  final outputs = {for (final block in blocks.found) block.output};
  final package = packageName(request);
  final proofInputs = languageInputs(request, package);
  final functions = _Functions(
    project.files,
    blocks.byName,
    outputs,
    proofInputs,
  );
  final rows = functions.rows();
  final narrow = functions.narrow(package);
  return {
    'format': 1,
    'scope': project.paths,
    'inputs': '',
    'proof_inputs': proofInputs,
    'blocks': [
      for (final block in blocks.found) block.toJson(blocks.byName, narrow),
    ],
    'workspace': const <Object?>[],
    'files': const <Object?>[],
    'stray': [
      for (final path in project.generated)
        if (!outputs.contains(path)) path,
    ],
    'functions': rows,
    'data': {'translator_version': translatorVersion},
  };
}

/// The sources of a project.
final class _Project {
  _Project(Request request) : _root = request.root.path {
    paths = _paths(request.config);
    final sources = <String>{};
    final found = <String>{};
    for (final path in paths) {
      if (_type(path) == FileSystemEntityType.directory) {
        _collect(path, sources, found);
      }
    }
    generated = found.toList()..sort();
    for (final path in sources.toList()..sort()) {
      files.add(_File(path, File('$_root/$path').readAsBytesSync()));
    }
  }

  static const Set<String> _skipped = {'test-out', '.dart_tool', '.leanfran'};

  final String _root;
  late final List<String> paths;
  late final List<String> generated;
  final List<_File> files = [];

  FileSystemEntityType _type(String path) =>
      FileSystemEntity.typeSync('$_root/$path', followLinks: false);

  /// The directories to read. A project without `lib` has no blocks, but a path of the settings must
  /// exist.
  List<String> _paths(Map<String, Object?> config) {
    final configured = config['paths'];
    if (configured == null) return const ['lib'];
    Never fail(Object? path) => throw CliException(
      exitContent,
      'leanfran.toml:1:1: error: expected a directory of the project in "paths": '
      '${path is String ? path : writeJson(path)}',
    );
    if (configured is! List<Object?>) fail(configured);
    final result = <String>{};
    for (final path in configured) {
      if (path is! String || path.startsWith('/')) fail(path);
      final parts = [
        for (final part in path.split('/'))
          if (part.isNotEmpty && part != '.') part,
      ];
      if (parts.contains('..')) fail(path);
      // A link could lead out of the project.
      for (var i = 1; i <= parts.length; i++) {
        if (_type(parts.take(i).join('/')) != FileSystemEntityType.directory) {
          fail(path);
        }
      }
      result.add(parts.isEmpty ? '.' : parts.join('/'));
    }
    return result.toList()..sort();
  }

  void _collect(String directory, Set<String> sources, Set<String> generated) {
    final prefix = directory == '.' ? '' : '$directory/';
    final inGenerated = '/$directory'.endsWith('/_lean');
    final entries = Directory(directory == '.' ? _root : '$_root/$directory')
        .listSync(followLinks: false);
    for (final entry in entries) {
      final name = entry.path.substring(entry.path.lastIndexOf('/') + 1);
      final path = '$prefix$name';
      if (entry is Directory) {
        if (!inGenerated && !name.startsWith('.') && !_skipped.contains(name)) {
          _collect(path, sources, generated);
        }
      } else if (entry is File && name.endsWith('.dart')) {
        (inGenerated ? generated : sources).add(path);
      }
    }
  }
}

/// A source, whose tokens are read when it can have a block or a function to verify.
final class _File {
  _File(String path, List<int> bytes)
    : source = SourceFile.decode(path, .fromList(bytes));

  final SourceFile source;

  String get path => source.path;

  /// The directory with a `/`, or nothing for the root.
  String get directory => path.substring(0, path.lastIndexOf('/') + 1);

  bool get hasBlocks => source.text.contains('LeanBlock');

  bool get hasModels =>
      source.text.contains('LeanModel') || source.text.contains('LeanEnsure');

  late final List<Token> tokens = tokenize(source);
  late final List<_Declaration> declarations = _declarations(tokens);

  /// The declarations of each name. A marked function reaches only those of its own file.
  late final Map<String, List<_Declaration>> byName = _byName();

  Map<String, List<_Declaration>> _byName() {
    final result = <String, List<_Declaration>>{};
    for (final declaration in declarations) {
      for (final name in declaration.names) {
        (result[name] ??= []).add(declaration);
      }
    }
    return result;
  }

  /// The prefixes of the imports of the package.
  late final Set<String> packagePrefixes = {
    for (final declaration in declarations)
      if (declaration.tokens
          case [
            final word,
            StringToken(value: 'package:leanfran/leanfran.dart'),
            final keyword,
            final prefix,
            ...,
          ]
          when word.isIdentifier('import') && keyword.isIdentifier('as'))
        prefix.text,
  };

  /// What decides the meaning of the names in the file, apart from the bodies of its declarations: the
  /// rule of the closed subset that it breaks, its directives and the names that it declares.
  /// [generated] has the generated libraries.
  Object fingerprint(Set<String> generated) => _fingerprint ??= [
    Library(source, generated).error ?? '',
    [
      for (final declaration in declarations)
        if (declaration.isDirective) writeJson(declaration.row),
    ]..sort(),
    [for (final declaration in declarations) ...declaration.names]..sort(),
  ];

  Object? _fingerprint;

  late final bool isPart = declarations.any(
    (d) =>
        d.tokens.length > 1 &&
        d.tokens[0].isIdentifier('part') &&
        d.tokens[1].isIdentifier('of'),
  );
}

/// An annotation of a declaration, with the tokens between its parentheses.
final class _Annotation {
  const _Annotation(this.at, this.name, this.arguments);

  final Token at;
  final String name;
  final List<Token>? arguments;
}

/// A top-level declaration or directive.
final class _Declaration {
  _Declaration(this.annotations, this.tokens);

  final List<_Annotation> annotations;
  final List<Token> tokens;

  static const Set<String> _types = {
    'class',
    'enum',
    'mixin',
    'extension',
    'typedef',
  };

  /// The function that this declares, or `null`.
  late final _Function? function = _Function.read(this);

  late final Set<String> names = _names();

  bool get isDirective =>
      tokens.isNotEmpty &&
      tokens.first.kind == TokenKind.identifier &&
      const {'import', 'export', 'part', 'library'}.contains(tokens.first.text);

  /// The content without comments and white space.
  late final Object row = [
    [...names],
    for (final annotation in annotations)
      [annotation.name, ..._texts(annotation.arguments ?? const [])],
    _texts(tokens),
  ];

  /// The texts of [tokens]. A space goes before a mark that does not continue an operator, since `--`
  /// differs from `- -`.
  static List<String> _texts(List<Token> tokens) => [
    for (final (i, token) in tokens.indexed)
      i > 0 &&
              _isOperator(token) &&
              _isOperator(tokens[i - 1]) &&
              token.start > tokens[i - 1].end
          ? ' ${token.text}'
          : token.text,
  ];

  static bool _isOperator(Token token) =>
      token.kind == TokenKind.punctuation &&
      !const {
        '(',
        ')',
        '[',
        ']',
        '{',
        '}',
        ',',
        ';',
        ':',
        '@',
      }.contains(token.text);

  Set<String> _names() {
    final top = _topLevel(tokens);
    for (final (i, token) in top.indexed) {
      if (token.kind != TokenKind.identifier) break;
      if (!_types.contains(token.text)) continue;
      for (final next in top.skip(i + 1)) {
        if (next.kind != TokenKind.identifier || next.text == 'on') break;
        if (!const {'class', 'type', 'const'}.contains(next.text)) {
          return {next.text};
        }
      }
      return const {};
    }
    if (function case final function?) return {function.name.text};
    return {
      for (var i = 1; i < top.length; i++)
        if (top[i - 1].kind == TokenKind.identifier &&
            const {'=', ',', ';', '=>', '{'}.contains(top[i].text))
          top[i - 1].text,
    };
  }
}

/// The tokens outside brackets, with the opening brackets.
List<Token> _topLevel(List<Token> tokens) {
  final result = <Token>[];
  var depth = 0;
  for (final token in tokens) {
    if (_isClosing(token)) {
      depth--;
      continue;
    }
    if (depth == 0) result.add(token);
    if (_isOpening(token)) depth++;
  }
  return result;
}

bool _isOpening(Token token) =>
    token.kind == TokenKind.punctuation &&
    const {'(', '[', '{'}.contains(token.text);

bool _isClosing(Token token) =>
    token.kind == TokenKind.punctuation &&
    const {')', ']', '}'}.contains(token.text);

/// The index of the bracket that closes the one at [open]. The brackets are balanced.
int _closing(List<Token> tokens, int open) {
  var depth = 0;
  for (var i = open; ; i++) {
    if (_isOpening(tokens[i])) depth++;
    if (_isClosing(tokens[i]) && --depth == 0) return i;
  }
}

void _checkBrackets(List<Token> tokens) {
  final open = <Token>[];
  for (final token in tokens) {
    if (_isOpening(token)) {
      open.add(token);
    } else if (_isClosing(token)) {
      if (open.isEmpty ||
          '([{'.indexOf(open.last.text) != ')]}'.indexOf(token.text)) {
        throw token.error("unexpected '${token.text}'");
      }
      open.removeLast();
    }
  }
  if (open.isNotEmpty) {
    throw open.last.error("the '${open.last.text}' has no end");
  }
}

List<_Declaration> _declarations(List<Token> tokens) {
  // A block after an error could be lost, and `sync` would then remove its code.
  _checkBrackets(tokens);
  final result = <_Declaration>[];
  var i = 0;
  while (i < tokens.length) {
    final annotations = <_Annotation>[];
    while (i + 1 < tokens.length && tokens[i].isPunctuation('@')) {
      final at = tokens[i++];
      while (i + 2 < tokens.length && tokens[i + 1].isPunctuation('.')) {
        i += 2;
      }
      final name = tokens[i++];
      List<Token>? arguments;
      // A parenthesis after white space starts the type of the declaration.
      if (i < tokens.length &&
          tokens[i].isPunctuation('(') &&
          tokens[i].start == name.end) {
        final end = _closing(tokens, i);
        arguments = tokens.sublist(i + 1, end);
        i = end + 1;
      }
      annotations.add(_Annotation(at, name.text, arguments));
    }
    final start = i;
    var isExpression = false;
    while (i < tokens.length) {
      final token = tokens[i];
      if (_isOpening(token)) {
        i = _closing(tokens, i) + 1;
        if (token.text == '{' && !isExpression) break;
        continue;
      }
      i++;
      if (token.isPunctuation(';')) break;
      if (token.isPunctuation('=') || token.isPunctuation('=>')) {
        isExpression = true;
      }
    }
    result.add(_Declaration(annotations, tokens.sublist(start, i)));
  }
  return result;
}

/// Splits at the commas outside brackets. A comma after the last element is allowed.
List<List<Token>> _split(List<Token> tokens, {bool types = false}) {
  final result = <List<Token>>[];
  var current = <Token>[];
  var depth = 0;
  for (final token in tokens) {
    if (depth == 0 && token.isPunctuation(',')) {
      result.add(current);
      current = [];
      continue;
    }
    if (_isOpening(token) || types && token.isPunctuation('<')) depth++;
    if (_isClosing(token) || types && depth > 0 && token.isPunctuation('>')) {
      depth--;
    }
    current.add(token);
  }
  if (current.isNotEmpty) result.add(current);
  return result;
}

/// The one string literal of an argument.
StringToken _literal(Token at, List<Token> argument, String owner) {
  final first = argument.isEmpty ? at : argument.first;
  if (first is! StringToken) throw first.error('$owner needs a string literal');
  if (first.isInterpolated) {
    throw first.error('$owner cannot have an interpolated string');
  }
  if (argument.length > 1) {
    throw argument[1].error(
      argument[1] is StringToken
          ? '$owner cannot have adjacent strings; write one string literal'
          : '$owner needs a string literal',
    );
  }
  return first;
}

/// The arguments of a call: those without a name, and those with one.
(List<List<Token>>, Map<String, List<Token>>) _arguments(
  List<Token> tokens,
  String owner,
) {
  final positional = <List<Token>>[];
  final named = <String, List<Token>>{};
  for (final argument in _split(tokens, types: true)) {
    if (argument
        case [
          Token(kind: TokenKind.identifier, text: final name),
          final colon,
          ...final value,
        ]
        when colon.isPunctuation(':')) {
      if (named.containsKey(name)) {
        throw argument.first.error('$owner has the argument $name twice');
      }
      named[name] = value.isEmpty ? [colon] : value;
    } else {
      positional.add(argument);
    }
  }
  return (positional, named);
}

final class _Block {
  _Block(
    this.file,
    this.origin,
    this.constant,
    this.name,
    this.source,
    this.uses,
  );

  final _File file;
  final Token origin;
  final String constant;
  final String name;
  final StringToken source;
  final List<StringToken> uses;

  late final (String, List<MapEntry>) _mapped = source.mapped();

  String get text => _mapped.$1;

  late final String hash = blockHash(name, [
    for (final use in uses) use.value,
  ], text);

  String get pascalName => [
    for (final part in name.split('_'))
      if (part.isNotEmpty) part[0].toUpperCase() + part.substring(1),
  ].join();

  String get module => '$_library.$pascalName';

  String get output => '${file.directory}_lean/$name.dart';

  Set<String> get used => {for (final use in uses) use.value};

  /// The blocks that this one reaches by its uses. Each comes after the blocks that it uses.
  List<_Block> reached(Map<String, _Block> blocks) {
    final done = <String>{};
    final result = <_Block>[];
    final pending = [(this, false)];
    while (pending.isNotEmpty) {
      final (block, visited) = pending.removeLast();
      if (visited) {
        if (block != this) result.add(block);
      } else if (done.add(block.name)) {
        pending
          ..add((block, true))
          ..addAll([
            for (final name in block.used.toList().reversed)
              (blocks[name]!, false),
          ]);
      }
    }
    return result;
  }

  Map<String, Object?> toJson(Map<String, _Block> blocks, List<String> narrow) {
    final (line, column) = file.source.locate(origin.start);
    final imports = [for (final name in used) blocks[name]!];
    return {
      'name': name,
      'module': module,
      'path': '${module.replaceAll('.', '/')}.lean',
      'prelude': [for (final b in imports) 'import ${b.module}\n'].join(),
      'text': text,
      'postlude': '',
      'map': [for (final entry in _mapped.$2) entry.toJson()],
      'origin': {'file': file.path, 'line': line, 'column': column},
      'uses': [...used],
      'hash': hash,
      'job': {
        'block': name,
        'block_hash': hash,
        'const_name': constant,
        'source_rel': file.path,
        'uses_sources': [
          for (final b in reached(blocks))
            {
              'block': b.name,
              'block_hash': b.hash,
              'module': b.module,
              'const_name': b.constant,
              'source_rel': b.file.path,
            },
        ],
        if (narrow.isNotEmpty) 'narrow': narrow,
      },
      'output': {'file': output},
      'needs_models': RegExp(
        r'^\s*import\s+LeanDartModels?\b',
        multiLine: true,
      ).hasMatch(text),
    };
  }
}

final class _Blocks {
  static const String _owner = 'a Lean block';

  final List<_Block> found = [];
  final Map<String, _Block> byName = {};
  final Map<String, _Block> _modules = {};

  void read(_File file) {
    if (!file.hasBlocks) return;
    final declarations = file.declarations;
    // In the package itself, or beside another class of the same name, only the prefix of an import
    // gives the class of the package.
    final isShadowed = declarations.any(
      (d) =>
          d.names.contains('LeanBlock') &&
          d.tokens.any((t) => t.isIdentifier('class')),
    );
    final prefixes = isShadowed ? file.packagePrefixes : null;
    for (final declaration in declarations) {
      final calls = _calls(declaration.tokens, prefixes).toList();
      for (final annotation in declaration.annotations) {
        calls.addAll(_calls(annotation.arguments ?? const [], prefixes));
      }
      if (calls.isNotEmpty) _add(_block(file, declaration, calls));
    }
  }

  /// The names in `LeanBlock(` and `LeanBlock.new(`, also in interpolated expressions. They need one of
  /// the [prefixes] unless that is `null`.
  static Iterable<Token> _calls(
    List<Token> tokens,
    Set<String>? prefixes,
  ) sync* {
    for (final (i, token) in tokens.indexed) {
      if (token is StringToken) yield* _calls(token.inner, prefixes);
      if (!token.isIdentifier('LeanBlock') || i + 1 == tokens.length) continue;
      if (prefixes != null &&
          !(i > 1 &&
              tokens[i - 1].isPunctuation('.') &&
              prefixes.contains(tokens[i - 2].text))) {
        continue;
      }
      if (tokens[i + 1].isPunctuation('(') ||
          i + 2 < tokens.length &&
              tokens[i + 1].isPunctuation('.') &&
              tokens[i + 2].isIdentifier('new')) {
        yield token;
      }
    }
  }

  _Block _block(_File file, _Declaration declaration, List<Token> calls) {
    final call = calls.first;
    final tokens = declaration.tokens;
    Never misplaced() => throw call.error(
      "a Lean block must be the value of a top-level constant: const <name> = LeanBlock('<name>', r'''...''');",
    );

    var i = 0;
    bool take(bool Function(Token) accepts) {
      if (i >= tokens.length || !accepts(tokens[i])) return false;
      i++;
      return true;
    }

    bool word(String text) => take((t) => t.isIdentifier(text));
    bool mark(String text) => take((t) => t.isPunctuation(text));
    // LeanBlock, or the same name with the prefix of an import.
    bool type() {
      if (i + 2 < tokens.length &&
          tokens[i].kind == TokenKind.identifier &&
          tokens[i + 1].isPunctuation('.') &&
          tokens[i + 2].isIdentifier('LeanBlock')) {
        i += 3;
        return true;
      }
      return word('LeanBlock');
    }

    if (!word('const')) misplaced();
    type();
    if (i >= tokens.length || tokens[i].kind != TokenKind.identifier) {
      misplaced();
    }
    final constant = tokens[i++];
    if (!mark('=')) misplaced();
    word('const');
    if (!type()) misplaced();
    if (mark('.')) word('new');
    if (i >= tokens.length || !tokens[i].isPunctuation('(')) misplaced();
    final open = tokens[i];
    final end = _closing(tokens, i);
    final arguments = tokens.sublist(i + 1, end);
    i = end + 1;
    if (i < tokens.length && tokens[i].isPunctuation(',')) {
      throw tokens[i].error('a Lean block needs a declaration of its own');
    }
    if (!mark(';') || calls.length > 1) misplaced();
    if (file.isPart) {
      throw call.error(
        'a Lean block cannot be in a part of a library; move it to a library',
      );
    }
    if (constant.text.startsWith('_')) {
      throw constant.error('the constant of a Lean block must be public');
    }

    final (positional, named) = _arguments(arguments, _owner);
    for (final key in named.keys) {
      final value = named[key]!;
      if (key != 'uses') {
        throw value.first.error('a Lean block has no argument $key');
      }
    }
    if (positional.length != 2) {
      throw open.error('a Lean block needs a name and a source');
    }
    final name = _literal(open, positional[0], _owner);
    if (!RegExp(r'^[a-z][a-z0-9_]*$').hasMatch(name.value)) {
      throw name.error(
        'the name of a Lean block needs a lowercase letter, then lowercase letters, digits and underscores',
      );
    }
    final source = _literal(open, positional[1], _owner);
    final uses = named['uses'];
    return _Block(
      file,
      declaration.tokens.first,
      constant.text,
      name.value,
      source,
      uses == null ? const [] : _uses(uses),
    );
  }

  static List<StringToken> _uses(List<Token> tokens) {
    var i = 0;
    if (tokens[i].isIdentifier('const')) i++;
    if (i + 2 < tokens.length &&
        tokens[i].isPunctuation('<') &&
        tokens[i + 1].isIdentifier('String') &&
        tokens[i + 2].isPunctuation('>')) {
      i += 3;
    }
    if (i >= tokens.length ||
        !tokens[i].isPunctuation('[') ||
        _closing(tokens, i) != tokens.length - 1) {
      throw tokens.first.error(
        'the uses of a Lean block need a list of string literals',
      );
    }
    return [
      for (final item in _split(tokens.sublist(i + 1, tokens.length - 1)))
        _literal(tokens[i], item, 'the uses of a Lean block'),
    ];
  }

  void _add(_Block block) {
    if (byName[block.name] case final other?) {
      throw block.origin.error(
        'duplicate Lean block ${block.name}, which ${other.file.path} also has',
      );
    }
    // Two names can differ only in the case of their modules, which some file systems ignore.
    if (_modules[block.module.toLowerCase()] case final other?) {
      throw block.origin.error(
        'the Lean blocks ${other.name} and ${block.name} have the same module ${block.module}',
      );
    }
    byName[block.name] = block;
    _modules[block.module.toLowerCase()] = block;
    found.add(block);
  }

  /// Every use must name a block, and no block may reach itself.
  void resolve() {
    for (final block in found) {
      for (final use in block.uses) {
        if (!byName.containsKey(use.value)) {
          throw use.error('unknown Lean block ${use.value}');
        }
      }
    }
    final done = <String>{};
    for (final root in found) {
      if (done.contains(root.name)) continue;
      final path = [root];
      final next = [0];
      while (path.isNotEmpty) {
        final block = path.last;
        if (next.last == block.uses.length) {
          done.add(block.name);
          path.removeLast();
          next.removeLast();
          continue;
        }
        final use = block.uses[next.last++];
        final start = path.indexWhere((b) => b.name == use.value);
        if (start >= 0) {
          final cycle = [for (final b in path.skip(start)) b.name, use.value];
          throw use.error(
            'the Lean blocks use each other: ${cycle.join(' -> ')}',
          );
        }
        if (!done.contains(use.value)) {
          path.add(byName[use.value]!);
          next.add(0);
        }
      }
    }
  }
}

/// A parameter of a function.
final class _Parameter {
  const _Parameter(this.name, this.type, this.kind, this.isNat);

  final String name;
  final String type;

  /// `positional`, `optional` or `named`.
  final String kind;
  final bool isNat;

  Map<String, Object?> toJson() => {
    'name': name,
    'type': type,
    'kind': kind,
    'nat': isNat,
  };
}

/// A top-level function, but not a getter, a setter or a variable.
final class _Function {
  _Function._(this._tokens, this._nameAt, this._open, this._end);

  final List<Token> _tokens;
  final int _nameAt;
  final int _open;
  final int _end;

  static _Function? read(_Declaration declaration) {
    final tokens = declaration.tokens;
    for (var i = 0; i < tokens.length; i++) {
      final token = tokens[i];
      if (const {'=', '=>', ';', '{'}.contains(token.text)) return null;
      if (!token.isPunctuation('(')) continue;
      final end = _closing(tokens, i);
      var name = i - 1;
      if (name >= 0 && tokens[name].isPunctuation('>')) {
        var depth = 0;
        do {
          if (tokens[name].isPunctuation('>')) depth++;
          if (tokens[name].isPunctuation('<')) depth--;
          name--;
        } while (depth > 0 && name >= 0);
      }
      // The parentheses of a record type have no name, and those of a function type have `Function`.
      if (name >= 0 &&
          tokens[name].kind == TokenKind.identifier &&
          tokens[name].text != 'Function') {
        if (name > 0 && tokens[name - 1].isIdentifier('set')) return null;
        return _Function._(tokens, name, i, end);
      }
      i = end;
    }
    return null;
  }

  Token get name => _tokens[_nameAt];

  bool get isExternal => _tokens.first.isIdentifier('external');

  bool get hasBody =>
      _end + 1 < _tokens.length && !_tokens[_end + 1].isPunctuation(';');

  String get result => _text(_tokens.sublist(0, _nameAt));

  /// The tokens before the body.
  String get signature => _text(_tokens.sublist(0, _end + 1));

  static String _text(List<Token> tokens) =>
      [for (final token in tokens) token.text].join(' ');

  List<_Parameter> get parameters => [
    for (final parameter in _split(
      _tokens.sublist(_open + 1, _end),
      types: true,
    ).where((p) => p.isNotEmpty))
      if (parameter.first.isPunctuation('[') ||
          parameter.first.isPunctuation('{'))
        for (final inner in _split(
          parameter.sublist(1, parameter.length - 1),
          types: true,
        ).where((p) => p.isNotEmpty))
          _parameter(inner, parameter.first.text == '[' ? 'optional' : 'named')
      else
        _parameter(parameter, 'positional'),
  ];

  static _Parameter _parameter(List<Token> tokens, String kind) {
    final read = _declarations(tokens).first;
    var type = read.tokens;
    final value = type.indexWhere((t) => t.isPunctuation('='));
    if (value >= 0) type = type.sublist(0, value);
    while (type.length > 1 &&
        const {'required', 'final', 'covariant'}.contains(type.first.text)) {
      type = type.sublist(1);
    }
    return _Parameter(
      type.isEmpty ? '' : type.last.text,
      type.isEmpty ? '' : _text(type.sublist(0, type.length - 1)),
      kind,
      read.annotations.any((a) => a.name == 'leanNat'),
    );
  }
}

/// The functions with a contract.
final class _Functions {
  _Functions(this._files, this._blocks, this._generated, this._language);

  final List<_File> _files;
  final Map<String, _Block> _blocks;

  /// The generated libraries, which a file with marked functions can import.
  final Set<String> _generated;
  final String _language;

  /// The parameters with the annotation `@leanNat` and the type `int`.
  final List<(String, String, int)> _narrow = [];

  /// These parameters as `<library>#<function>:<index>`. The generated code calls the Lean definition for a
  /// natural number that `int` does not hold.
  List<String> narrow(String? package) => [
    for (final (path, function, i) in _narrow)
      '${functionUri(package, path, function)}:$i',
  ];

  List<Object?> rows() {
    final ids = <String>{};
    return [
      for (final file in _files)
        if (file.hasModels)
          for (final declaration in file.declarations)
            ?_row(file, declaration, ids),
    ];
  }

  static bool _marks(_Annotation annotation) =>
      annotation.name == 'LeanModel' || annotation.name == 'LeanEnsure';

  Map<String, Object?>? _row(
    _File file,
    _Declaration declaration,
    Set<String> ids,
  ) {
    _rejectNested(declaration.tokens);
    final marks = declaration.annotations.where(_marks).toList();
    if (marks.isEmpty) return null;
    final function = declaration.function;
    if (function == null ||
        function.isExternal ||
        !function.hasBody ||
        declaration.names.single != function.name.text) {
      throw marks.first.at.error(
        'a function to verify must be a top-level function with a body',
      );
    }
    final name = function.name;
    if (file.isPart) {
      throw name.error(
        'a function to verify cannot be in a part of a library; move it to a library',
      );
    }
    final id = '${file.path}:${name.text}';
    if (!ids.add(id)) throw name.error('duplicate function ${name.text}');
    final contract = _Contract(marks, _blocks);
    final (line, column) = file.source.locate(name.start);
    for (final (i, parameter) in function.parameters.indexed) {
      if (parameter.isNat && parameter.type == 'int') {
        _narrow.add((file.path, name.text, i));
      }
    }
    return {
      'id': id,
      'labels': contract.error == null ? contract.labels : const ['model'],
      'hash': _hash(file, declaration, contract),
      'origin': {'file': file.path, 'line': line, 'column': column},
      'data': {
        'file': file.path,
        'name': name.text,
        'signature': function.signature,
        'parameters': [for (final p in function.parameters) p.toJson()],
        'result': function.result,
        'result_nat': declaration.annotations.any((a) => a.name == 'leanNat'),
        'contract': contract.toJson(),
        'error': ?contract.error,
      },
    };
  }

  /// An annotation inside a declaration has no effect, so it is an error.
  static void _rejectNested(List<Token> tokens) {
    for (var i = 0; i + 1 < tokens.length; i++) {
      if (!tokens[i].isPunctuation('@')) continue;
      var name = i + 1;
      while (name + 2 < tokens.length && tokens[name + 1].isPunctuation('.')) {
        name += 2;
      }
      if (const {'LeanModel', 'LeanEnsure'}.contains(tokens[name].text)) {
        throw tokens[i].error(
          'a function to verify must be a top-level function with a body',
        );
      }
    }
  }

  /// The hash covers the declarations of the file that the function can reach by name, what gives the
  /// names of the file their meaning, and the blocks of the contract. A local name can add a
  /// declaration, which only makes the hash change more often.
  String _hash(_File file, _Declaration root, _Contract contract) {
    final seen = <_Declaration>{root};
    final pending = [root];
    void visit(List<Token> tokens) {
      for (final token in tokens) {
        if (token is StringToken) {
          visit(token.inner);
        } else if (token.kind == TokenKind.identifier) {
          for (final next
              in file.byName[token.text] ?? const <_Declaration>[]) {
            if (seen.add(next)) pending.add(next);
          }
        }
      }
    }

    while (pending.isNotEmpty) {
      visit(pending.removeLast().tokens);
    }
    final used = <String>{};
    final names = [...contract.blocks];
    while (names.isNotEmpty) {
      final name = names.removeLast();
      if (used.add(name)) names.addAll(_blocks[name]?.used ?? const {});
    }
    return sha256Hex(
      encodeUtf8Strict(
        writeJson([
          translatorVersion,
          _language,
          file.path,
          file.fingerprint(_generated),
          root.row,
          [for (final d in seen.skip(1)) writeJson(d.row)]..sort(),
          [
            for (final name in used.toList()..sort())
              [name, _blocks[name]?.hash],
          ],
        ]),
      ),
    );
  }
}

/// The contract of a function. The translation reports the [error] of an invalid one.
final class _Contract {
  _Contract(List<_Annotation> marks, this._known) {
    for (final mark in marks) {
      final owner = '@${mark.name}';
      final arguments = mark.arguments;
      if (arguments == null) throw mark.at.error('$owner needs arguments');
      final (positional, named) = _arguments(arguments, owner);
      if (mark.name == 'LeanModel') {
        if (_hasModel) throw mark.at.error('a function has one $owner');
        _hasModel = true;
        if (positional.isNotEmpty) {
          throw positional.first.first.error(
            '$owner has the arguments refines and requires',
          );
        }
        for (final key in named.keys) {
          final value = named[key]!;
          final reference = _literal(mark.at, value, owner).value;
          switch (key) {
            case 'refines':
              refines = _reference(reference);
            case 'requires':
              requires = _reference(reference);
            default:
              throw value.first.error('$owner has no argument $key');
          }
        }
      } else {
        if (positional.length != 2 || named.isNotEmpty) {
          throw mark.at.error('$owner needs a label and a predicate');
        }
        final label = _literal(mark.at, positional[0], owner).value;
        final predicate = _literal(mark.at, positional[1], owner).value;
        if (!RegExp(r'^[a-z][A-Za-z0-9_]*$').hasMatch(label) ||
            label == 'refines' ||
            ensures.any((e) => e.$1 == label)) {
          error ??= "invalid or repeated label '$label'";
        }
        ensures.add((label, _reference(predicate)));
      }
    }
    if (refines == null && ensures.isEmpty) {
      error ??= 'the contract needs refines or @LeanEnsure';
    }
  }

  final Map<String, _Block> _known;
  bool _hasModel = false;
  String? refines;
  String? requires;
  final List<(String, String)> ensures = [];
  String? error;

  String _reference(String reference) {
    final match = RegExp(r"^([a-z][a-z0-9_]*)(?:\.[A-Za-z_][A-Za-z0-9_']*)+$")
        .firstMatch(reference);
    if (match == null) {
      error ??= "expected <block>.<definition>, found '$reference'";
    } else if (!_known.containsKey(match[1])) {
      error ??= 'unknown Lean block ${match[1]}';
    }
    return reference;
  }

  List<String> get labels => [
    if (refines != null) 'refines',
    for (final (label, _) in ensures) label,
  ];

  Set<String> get blocks => {
    for (final reference in [?refines, ?requires, ...ensures.map((e) => e.$2)])
      reference.split('.').first,
  };

  Map<String, Object?> toJson() => {
    'refines': ?refines,
    'requires': ?requires,
    'ensures': [
      for (final (label, predicate) in ensures)
        {'label': label, 'predicate': predicate},
    ],
  };
}
