import 'dart:io';

import 'lexer.dart';
import 'parser.dart';
import 'protocol.dart';
import 'translate.dart';
import 'types.dart';

const String _root = 'LeanDartModel';
const String _aggregate = 'LeanDartModels';

/// Translates the functions with a contract and those that they call to Lean, without running the code
/// of the project. A function without a model has an error, and the others keep their models.
Map<String, Object?> translate(Request request) {
  final scan = request.fields['scan'];
  final functions = [
    if (scan case {'functions': final List<Object?> functions})
      for (final function in functions) _Marked(function),
  ];
  final blocks = <String, String>{};
  final generated = <String>{};
  final outputs = <String, String>{};
  if (scan case {'blocks': final List<Object?> found}) {
    for (final block in found) {
      if (block case {
        'name': final String name,
        'module': final String module,
        'output': {'file': final String output},
      }) {
        blocks[name] = module;
        generated.add(output);
        outputs[name] = output;
      }
    }
  }
  final paths = {for (final function in functions) function.file}.toList()
    ..sort();
  final names = <String>{};
  final modules = [
    for (final path in paths)
      _Module(_read(request, path, generated), names, [
        for (final function in functions)
          if (function.file == path) function,
      ]),
  ];
  final package = packageName(request);
  final rows = {for (final module in modules) ...module.rows(package, outputs)};
  return {
    'format': 1,
    'modules': [for (final module in modules) module.toJson(blocks)],
    'aggregates': [
      if (modules.isNotEmpty)
        {
          'module': _aggregate,
          'path': '$_aggregate.lean',
          'text': [for (final m in modules) 'import ${m.name}\n'].join(),
        },
    ],
    'functions': [for (final function in functions) rows[function.id]],
  };
}

Library _read(Request request, String path, Set<String> generated) {
  try {
    final bytes = File('${request.root.path}/$path').readAsBytesSync();
    return Library(SourceFile.decode(path, bytes), generated);
  } on FileSystemException catch (e) {
    throw CliException(exitContent, 'leanfran: could not read $path: $e');
  }
}

/// A function with a contract, as the scan found it.
final class _Marked {
  factory _Marked(Object? row) {
    if (row case {
      'id': final String id,
      'origin': final Map<String, Object?> origin,
      'data':
          {
            'file': final String file,
            'name': final String name,
            'result_nat': final bool isNat,
            'contract': final Map<String, Object?> contract,
          } &&
          final Map<String, Object?> data,
    }) {
      return _Marked._(
        id,
        origin,
        file,
        name,
        isNat,
        contract['refines'] as String?,
        contract['requires'] as String?,
        [
          if (contract['ensures'] case final List<Object?> ensures)
            for (final ensure in ensures)
              if (ensure case {
                'label': final String label,
                'predicate': final String predicate,
              })
                (label, predicate),
        ],
        data['error'] as String?,
      );
    }
    const problem = 'the input of translate has a function without its data';
    if (row case {
      'origin': {
        'file': final String file,
        'line': final Object line,
        'column': final Object column,
      },
    }) {
      throw CliException(exitContent, '$file:$line:$column: error: $problem');
    }
    throw const CliException(exitUsage, 'leanfran: $problem');
  }

  const _Marked._(
    this.id,
    this.origin,
    this.file,
    this.name,
    this.isNat,
    this.refines,
    this.requires,
    this.ensures,
    this.error,
  );

  final String id;
  final Map<String, Object?> origin;
  final String file;
  final String name;

  /// Whether the result has `@leanNat`.
  final bool isNat;
  final String? refines;
  final String? requires;
  final List<(String, String)> ensures;
  final String? error;

  Set<String> get blocks => {
    for (final reference in [
      ?refines,
      ?requires,
      for (final (_, predicate) in ensures) predicate,
    ])
      reference.split('.').first,
  };
}

/// The name of a definition without the block that has it.
String _definition(String reference) =>
    reference.substring(reference.indexOf('.') + 1);

/// The model of the functions of one file.
final class _Module {
  _Module(this._library, this._names, List<_Marked> marked)
    : _marked = {for (final function in marked) function.name: function} {
    for (final name in _marked.keys) {
      _translate(name);
    }
  }

  static final RegExp _identifier = RegExp(r'^[A-Za-z_][A-Za-z0-9_]*$');

  final Library _library;

  /// The definitions of all modules, which Lean loads together.
  final Set<String> _names;
  final Map<String, _Marked> _marked;

  /// A definition follows those that it uses.
  final Map<String, Definition> _definitions = {};
  final Map<String, String> _texts = {};
  final Map<String, String> _errors = {};
  final Map<String, Set<String>> _calls = {};
  final Set<String> _active = {};

  String get path => _library.source.path;

  late final List<String> _segments = path
      .substring(0, path.length - '.dart'.length)
      .split('/');

  late final bool _hasName = _segments.every(_identifier.hasMatch);

  /// A path that is not a Lean name has a module without definitions.
  late final String name = [
    _root,
    for (final segment in _segments)
      segment.replaceAllMapped(
        RegExp('[^A-Za-z0-9_]'),
        (m) => '_u${m[0]!.codeUnitAt(0).toRadixString(16)}_',
      ),
  ].join('.');

  String _model(String function) => '$name.$function';

  bool _translate(String function) {
    if (_definitions.containsKey(function)) return true;
    if (_errors.containsKey(function)) return false;
    if (!_active.add(function)) {
      throw const Unsupported('mutually recursive functions');
    }
    try {
      _define(function);
      return true;
    } on Unsupported catch (e) {
      _errors[function] = e.message;
    } on StackOverflowError {
      _errors[function] = tooDeep.message;
    } finally {
      _active.remove(function);
    }
    return false;
  }

  void _define(String function) {
    final marked = _marked[function];
    if (marked?.error case final error?) throw Unsupported(error);
    if (_library.error case final error?) throw Unsupported(error);
    final declaration = _library.functions[function]?.single;
    if (declaration == null) {
      throw const Unsupported('the file has no such function');
    }
    if (!_hasName) {
      throw const Unsupported(
        'the path of the file has other characters than ASCII letters, digits and underscores',
      );
    }
    if (!_identifier.hasMatch(function)) {
      throw const Unsupported(
        'the name has other characters than ASCII letters, digits and underscores',
      );
    }
    final body = declaration.read();
    final definition = FunctionTranslator(function, _model(function), body, (
      callee,
    ) {
      (_calls[function] ??= {}).add(callee);
      if (!_translate(callee)) {
        throw Unsupported('calls $path:$callee, which is unextracted');
      }
      return _definitions[callee]!.callee;
    }).translate();
    final obligations = marked == null ? '' : _obligations(marked, definition);
    final text = '${definition.text}$obligations';
    final names = [
      for (final match in RegExp(
        r'^def (\S+)',
        multiLine: true,
      ).allMatches(text))
        match[1]!,
    ];
    for (final name in names) {
      if (_names.contains(name)) {
        throw Unsupported('another function has the model $name');
      }
    }
    _names.addAll(names);
    _definitions[function] = definition;
    _texts[function] = text;
  }

  /// The statements to prove. A model that cannot throw is a value, and the others are computations.
  static String _obligations(_Marked marked, Definition definition) {
    final callee = definition.callee;
    final arguments = definition.arguments;
    final isChecked = callee.isChecked;
    final type = callee.result;
    if (marked.isNat && type != DartType.big) {
      throw Unsupported('@leanNat result of type $type');
    }
    var head = definition.signature.isEmpty ? '' : '∀${definition.signature}, ';
    if (marked.requires case final requires?) {
      head +=
          '(_root_.${_definition(requires)}$arguments) = _root_.Bool.true → ';
    }
    final call = '(_root_.${callee.model}$arguments)';
    final text = StringBuffer();
    void obligation(String label, String statement) => text.write(
      'def ${callee.model}.obligation.$label : Prop :=\n  $head$statement\n\n',
    );
    if (marked.refines case final refines?) {
      var spec = '(_root_.${_definition(refines)}$arguments)';
      if (marked.isNat) spec = '(_root_.Int.ofNat $spec)';
      obligation(
        'refines',
        isChecked
            ? '$call = (_root_.Except.ok ($spec : ${type.lean}))'
            : '$call = $spec',
      );
    }
    for (final (label, predicate) in marked.ensures) {
      var post = '(_root_.${_definition(predicate)}$arguments)';
      if (marked.isNat) {
        post =
            '(fun (_r : _root_.Int) => (_root_.LeanDartLib.Dart.bigLe 0 _r) && $post _r.toNat)';
      }
      obligation(
        label,
        isChecked
            ? '_root_.LeanDartLib.Dart.Ensures $call $post'
            : '$post $call = _root_.Bool.true',
      );
    }
    return '$text';
  }

  /// The functions that [function] calls, also through others, and itself.
  Set<String> _reach(String function) {
    final found = {function};
    final pending = [function];
    while (pending.isNotEmpty) {
      for (final next in _calls[pending.removeLast()] ?? const <String>{}) {
        if (found.add(next)) pending.add(next);
      }
    }
    return found;
  }

  Map<String, Map<String, Object?>> rows(
    String? package,
    Map<String, String> outputs,
  ) => {
    for (final marked in _marked.values)
      marked.id: {
        'id': marked.id,
        'model': _model(marked.name),
        'dependencies': [
          for (final callee in _reach(marked.name))
            if (callee != marked.name) ?_marked[callee]?.id,
        ]..sort(),
        if (_errors[marked.name] case final error?)
          'error': {...marked.origin, 'message': error}
        else ...{
          if (_replaces(marked, outputs))
            'csimp': [
              {
                'label': 'refines',
                'spec': _definition(marked.refines!),
                'extern': 'dart:${functionUri(package, path, marked.name)}',
              },
            ],
          'data': {'parameters': _parameters(marked.name)},
        },
      },
  };

  /// Whether the function can replace its spec in the generated code. A library in `lib` cannot import one
  /// outside of it.
  bool _replaces(_Marked marked, Map<String, String> outputs) =>
      marked.refines != null &&
      marked.requires == null &&
      (path.startsWith('lib/') ||
          !(outputs[marked.refines!.split('.').first]?.startsWith('lib/') ??
              true)) &&
      !marked.name.startsWith('_') &&
      _isBridged(_definitions[marked.name]!.callee);

  /// Whether compiled code passes every argument to the spec and reads its result.
  static bool _isBridged(Callee callee) =>
      callee.parameters.isNotEmpty &&
      !callee.result.hasUnit &&
      !callee.parameters.any((parameter) => parameter.type.hasUnit);

  /// The generated code must evaluate the spec itself for an argument with a `fallback`: a natural number
  /// outside of the range of `int`.
  List<Object?> _parameters(String function) => [
    for (final p in _definitions[function]!.callee.parameters)
      {
        'name': p.variable.name,
        'type': '${p.type}',
        'nat': p.isNat,
        if (p.isNat && p.type == DartType.integer)
          'fallback': {'max': '9223372036854775807'},
      },
  ];

  Map<String, Object?> toJson(Map<String, String> blocks) {
    final imports = {
      for (final marked in _marked.values)
        if (!_errors.containsKey(marked.name))
          for (final block in marked.blocks) ?blocks[block],
    }.toList()..sort();
    final users = <String, List<String>>{};
    for (final marked in _marked.values) {
      if (_errors.containsKey(marked.name)) continue;
      for (final function in _reach(marked.name)) {
        (users[function] ??= []).add(marked.id);
      }
    }
    return {
      'module': name,
      'path': '${name.replaceAll('.', '/')}.lean',
      'text':
          'import LeanDartLib.Dart\n'
          '${[for (final module in imports) 'import $module\n'].join()}\n'
          'set_option linter.unusedVariables false\n'
          'set_option maxRecDepth 4096\n\n',
      'parts': [
        for (final function in _definitions.keys)
          if (users[function] case final users?)
            {'text': _texts[function], 'functions': users},
      ],
      'functions': [for (final marked in _marked.values) marked.id],
    };
  }
}
