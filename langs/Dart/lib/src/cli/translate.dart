import 'parser.dart';
import 'types.dart';

/// A function that another one calls.
typedef Callee = ({
  String model,
  List<Parameter> parameters,
  DartType result,
  bool isChecked,
});

/// The Lean definition of a function.
final class Definition {
  const Definition(this.text, this.signature, this.arguments, this.callee);

  final String text;

  /// The parameters with a space before each one, and their names in the same form.
  final String signature;
  final String arguments;
  final Callee callee;
}

const String _library = '_root_.LeanDartLib.Dart';

/// A Lean term. A checked one has the type `M`, and the others cannot throw.
final class _Term {
  const _Term(this.text, {this.isChecked = false});

  final String text;
  final bool isChecked;

  String lift(bool isNeeded) =>
      isNeeded && !isChecked ? '(_root_.Except.ok $text)' : text;
}

/// A Lean value that neither throws nor depends on a later assignment.
final class _Value {
  const _Value(this.text, this.type);

  final String text;
  final DartType type;
}

/// The Lean variable that has the value of a Dart one. The [text] is `null` before the first assignment.
final class _Binding {
  const _Binding(this.text, this.type);

  final String? text;
  final DartType type;
}

typedef _Next = _Term Function(_Value value);
typedef _Rest = _Term Function(_Environment environment);

final class _Environment {
  const _Environment(
    this.variables,
    this.result, [
    this.onBreak,
    this.onContinue,
  ]);

  final Map<Variable, _Binding> variables;
  final _Next result;
  final _Rest? onBreak;
  final _Rest? onContinue;

  _Environment bind(Variable variable, _Binding binding) => _Environment(
    {...variables, variable: binding},
    result,
    onBreak,
    onContinue,
  );
}

/// An operator or a member: its Lean function, the types of its operands after the first one, and its
/// result.
final class _Operation {
  const _Operation(
    this.lean,
    this.operands,
    this.result, {
    this.isChecked = false,
  });

  /// The Lean function, or a text with `#` for the first operand.
  final String lean;
  final List<DartType> operands;
  final DartType result;
  final bool isChecked;

  _Term apply(List<_Value> values) {
    if (lean.contains('#')) {
      return _Term(lean.replaceAll('#', values.single.text));
    }
    final name = lean.startsWith('_root_') ? lean : '$_library.$lean';
    return _Term(
      '($name ${values.map((v) => v.text).join(' ')})',
      isChecked: isChecked,
    );
  }
}

const DartType _int = DartType.integer;
const DartType _big = DartType.big;
const DartType _bool = DartType.boolean;
const DartType _string = DartType.string;

const Map<String, _Operation> _intOperators = {
  '+': _Operation('add', [_int], _int),
  '-': _Operation('sub', [_int], _int),
  '*': _Operation('mul', [_int], _int),
  '~/': _Operation('tdiv', [_int], _int, isChecked: true),
  '%': _Operation('emod', [_int], _int, isChecked: true),
  '<<': _Operation('shl', [_int], _int, isChecked: true),
  '>>': _Operation('sshr', [_int], _int, isChecked: true),
  '>>>': _Operation('ushr', [_int], _int, isChecked: true),
  '&': _Operation('band', [_int], _int),
  '|': _Operation('bor', [_int], _int),
  '^': _Operation('bxor', [_int], _int),
  '<': _Operation('lt', [_int], _bool),
  '<=': _Operation('le', [_int], _bool),
  '>': _Operation('gt', [_int], _bool),
  '>=': _Operation('ge', [_int], _bool),
};

const Map<String, _Operation> _bigOperators = {
  '+': _Operation('bigAdd', [_big], _big),
  '-': _Operation('bigSub', [_big], _big),
  '*': _Operation('bigMul', [_big], _big),
  '~/': _Operation('bigTdiv', [_big], _big, isChecked: true),
  '%': _Operation('bigEmod', [_big], _big, isChecked: true),
  '<<': _Operation('bigShl', [_int], _big, isChecked: true),
  '>>': _Operation('bigShr', [_int], _big, isChecked: true),
  '&': _Operation('bigBand', [_big], _big),
  '|': _Operation('bigBor', [_big], _big),
  '^': _Operation('bigBxor', [_big], _big),
  '<': _Operation('bigLt', [_big], _bool),
  '<=': _Operation('bigLe', [_big], _bool),
  '>': _Operation('bigGt', [_big], _bool),
  '>=': _Operation('bigGe', [_big], _bool),
};

const Map<String, _Operation> _boolOperators = {
  '&': _Operation('_root_.Bool.and', [_bool], _bool),
  '|': _Operation('_root_.Bool.or', [_bool], _bool),
  '^': _Operation('_root_.Bool.xor', [_bool], _bool),
};

const Map<String, _Operation> _intMembers = {
  'abs()': _Operation('abs', [], _int),
  'remainder()': _Operation('rem', [_int], _int, isChecked: true),
  'isEven': _Operation('isEven', [], _bool),
  'isOdd': _Operation('isOdd', [], _bool),
  'isNegative': _Operation('isNegative', [], _bool),
  'sign': _Operation('sign', [], _int),
};

const Map<String, _Operation> _bigMembers = {
  'abs()': _Operation('bigAbs', [], _big),
  'remainder()': _Operation('bigRem', [_big], _big, isChecked: true),
  'isEven': _Operation('bigIsEven', [], _bool),
  'isOdd': _Operation('bigIsOdd', [], _bool),
  'isNegative': _Operation('bigIsNegative', [], _bool),
  'sign': _Operation('bigSign', [], _int),
};

const Map<String, _Operation> _stringMembers = {
  'length': _Operation('utf16Length', [], _int),
  'isEmpty': _Operation('isEmpty', [], _bool),
  'isNotEmpty': _Operation('(!($_library.isEmpty #))', [], _bool),
};

const Map<String, _Operation> _listMembers = {
  'length': _Operation('listLength', [], _int),
  'isEmpty': _Operation('listIsEmpty', [], _bool),
  'isNotEmpty': _Operation('(!($_library.listIsEmpty #))', [], _bool),
};

const Map<String, _Operation> _bigStatics = {
  'zero': _Operation('(0 : _root_.Int)', [], _big),
  'one': _Operation('(1 : _root_.Int)', [], _big),
  'two': _Operation('(2 : _root_.Int)', [], _big),
};

Never _unsupported(Expr at, String what) =>
    throw Unsupported('unsupported $what at line ${at.line}');

_Operation _operator(Binary e, DartType left) {
  final operation = switch (left) {
    DartType.integer => _intOperators[e.operator],
    DartType.big => _bigOperators[e.operator],
    DartType.boolean => _boolOperators[e.operator],
    DartType.string when e.operator == '+' => const _Operation('concat', [
      _string,
    ], _string),
    DartType(isList: true) when e.operator == '+' => _Operation('listConcat', [
      left,
    ], left),
    _ => null,
  };
  return operation ??
      _unsupported(e, 'operator ${e.operator} of a value of type $left');
}

_Operation _member(Member e, DartType receiver) {
  final name = e.arguments == null ? e.name : '${e.name}()';
  final operation = switch (receiver) {
    DartType.integer => _intMembers[name],
    DartType.big => _bigMembers[name],
    DartType.string => _stringMembers[name],
    DartType(isList: true) => _listMembers[name],
    DartType(isPair: true) => switch (name) {
      'fst' => _Operation('(#).1', const [], receiver.arguments[0]),
      'snd' => _Operation('(#).2', const [], receiver.arguments[1]),
      _ => null,
    },
    _ => null,
  };
  if (operation == null ||
      operation.operands.length != (e.arguments?.length ?? 0)) {
    _unsupported(e, 'member $name of a value of type $receiver');
  }
  return operation;
}

/// The Lean text of a string literal.
String leanString(String value) {
  final text = StringBuffer('"');
  for (final rune in value.runes) {
    if (rune == 0x22 || rune == 0x5C) {
      text
        ..write(r'\')
        ..writeCharCode(rune);
    } else if (rune < 0x20 || rune == 0x7F) {
      text.write('\\x${rune.toRadixString(16).padLeft(2, '0')}');
    } else {
      text.writeCharCode(rune);
    }
  }
  return '$text"';
}

/// Makes the Lean definition of one function. A term is built from the end of the function to its
/// start: the continuation of an expression makes the rest of the function from its value. Each
/// assignment makes a new Lean variable.
final class FunctionTranslator {
  FunctionTranslator(this.name, this.model, this.function, this.resolve);

  static const int _maxSize = 20000;
  static const _Value _null = _Value('_root_.Option.none', DartType.nothing);

  /// The name in the source, by which the function calls itself.
  final String name;
  final String model;
  final FunctionBody function;

  /// The model of another function of the file, or an [Unsupported].
  final Callee Function(String name) resolve;

  final Map<Hole, _Value> _holes = {};
  int _fresh = 0;
  int _size = 0;
  bool _isRecursive = false;

  Definition translate() {
    final variables = <Variable, _Binding>{};
    final signature = StringBuffer();
    final arguments = StringBuffer();
    final conversions = <(String, String, String)>[];
    for (final parameter in function.parameters) {
      final type = parameter.type;
      final variable = _named(parameter.variable.name);
      variables[parameter.variable] = _Binding(variable, type);
      var argument = variable;
      if (parameter.isNat) {
        // The obligation is for every natural number, and the function computes with its own type.
        argument = _named(parameter.variable.name);
        conversions.add((
          variable,
          type.lean,
          '(${type.lean}.ofNat $argument)',
        ));
      }
      signature.write(
        ' ($argument : ${parameter.isNat ? '_root_.Nat' : type.lean})',
      );
      arguments.write(' $argument');
    }
    final result = function.result;
    var body = _statement(
      function.body,
      _Environment(
        variables,
        (value) => _Term(_coerce(null, value, result).text),
      ),
      // Dart returns `null` at the end of a function with a nullable type, and no other one reaches it.
      (e) => result.isNullable ? e.result(_null) : _throw('exhausted'),
    );
    for (final (variable, type, value) in conversions.reversed) {
      body = _let(variable, type, value, body);
    }
    final isChecked = body.isChecked || _isRecursive;
    final type = isChecked ? '$_library.M ${result.lean}' : result.lean;
    var code = body.lift(isChecked);
    final text = StringBuffer();
    if (_isRecursive) {
      text.write(
        'def $model.fuel (_n : _root_.Nat)$signature : $type :=\n'
        '  match _n with\n'
        '  | 0 => ${_throw('exhausted').text}\n'
        '  | _fuel + 1 => $code\n\n',
      );
      code = '_root_.$model.fuel $_library.fuel$arguments';
    }
    text.write('def $model$signature : $type :=\n  $code\n\n');
    return Definition('$text', '$signature', '$arguments', (
      model: model,
      parameters: function.parameters,
      result: result,
      isChecked: isChecked,
    ));
  }

  // The Lean terms ---------------------------------------------------------------------------

  /// A name that no other variable of the function has, nor a keyword.
  String _named(String name) => '${name.replaceAll(r'$', '')}_${_fresh++}';

  static _Term _throw(String exception) =>
      _Term('(_root_.Except.error $_library.Exc.$exception)', isChecked: true);

  static _Term _let(String name, String type, String value, _Term rest) =>
      _Term(
        '(let $name : $type := $value; ${rest.text})',
        isChecked: rest.isChecked,
      );

  _Term _bind(_Term term, String type, _Term Function(String) next) {
    if (!term.isChecked) return next(term.text);
    final variable = '_v${_fresh++}';
    final rest = next(variable);
    if (!rest.isChecked && rest.text == variable) return term;
    return _Term(
      '(${term.text} >>= fun ($variable : $type) => ${rest.lift(true)})',
      isChecked: true,
    );
  }

  static _Term _choose(String condition, _Term yes, _Term no) {
    final isChecked = yes.isChecked || no.isChecked;
    return _Term(
      '(if $condition then ${yes.lift(isChecked)} else ${no.lift(isChecked)})',
      isChecked: isChecked,
    );
  }

  _Term _match(String option, _Term Function(String) some, _Term none) {
    final variable = '_v${_fresh++}';
    final yes = some(variable);
    final isChecked = yes.isChecked || none.isChecked;
    return _Term(
      '(match $option with | .some $variable => ${yes.lift(isChecked)} '
      '| .none => ${none.lift(isChecked)})',
      isChecked: isChecked,
    );
  }

  static String _tuple(List<String> values) => switch (values) {
    [] => '()',
    [final value] => value,
    _ => '(${values.join(', ')})',
  };

  static String _product(List<String> types) => switch (types) {
    [] => '_root_.Unit',
    [final type] => type,
    _ => '(${types.join(' × ')})',
  };

  static String _component(String value, int i, int count) =>
      count == 1 ? value : '$value${'.2' * i}${i == count - 1 ? '' : '.1'}';

  static _Value _coerce(Expr? at, _Value value, DartType type) {
    if (value.type == type) return value;
    if (type.isNullable) {
      if (value.type == DartType.nothing) {
        return _Value('(_root_.Option.none : ${type.lean})', type);
      }
      if (value.type == type.required) {
        return _Value('(_root_.Option.some ${value.text})', type);
      }
    }
    throw Unsupported(
      'unsupported value of type ${value.type} as $type'
      '${at == null ? '' : ' at line ${at.line}'}',
    );
  }

  // Types --------------------------------------------------------------------------------------

  /// The type that has the values of both branches.
  static DartType _join(Expr at, DartType a, DartType b) {
    if (a == b) return a;
    if (a == DartType.nothing) return b.nullable;
    if (b == DartType.nothing) return a.nullable;
    if (a.nullable == b.nullable) return a.nullable;
    _unsupported(at, 'values of the types $a and $b');
  }

  static DartType _required(Expr at, DartType type) {
    if (type.isNullable || type == DartType.nothing) {
      _unsupported(at, 'use of a value of type $type without ! or ??');
    }
    return type;
  }

  /// The type of an expression from its literals and the declared types. The [context] gives the type of
  /// the items to a literal.
  DartType _type(Expr e, _Environment env, [DartType? context]) {
    final expected = context?.required;
    return switch (e) {
      IntLiteral() => _int,
      BoolLiteral() => _bool,
      StringLiteral() => _string,
      NullLiteral() => DartType.nothing,
      UnitLiteral() => DartType.unit,
      ListLiteral() => DartType.list(_item(e, env, expected)),
      PairLiteral(:final type?) => type,
      PairLiteral() =>
        expected != null && expected.isPair
            ? expected
            : DartType.pair(_type(e.first, env), _type(e.second, env)),
      Local() => env.variables[e.variable]!.type,
      Hole() => _holes[e]!.type,
      Unary() => _type(e.operand, env),
      Binary(operator: '&&' || '||' || '==' || '!=') => _bool,
      Binary(operator: '??') => _ifNull(e, env),
      Binary() => _operator(e, _required(e, _type(e.left, env))).result,
      Conditional() => _join(
        e,
        _type(e.yes, env, context),
        _type(e.no, env, context),
      ),
      Call() => _callee(e).result,
      BigIntMember() => _big,
      Member() => _member(e, _required(e, _type(e.receiver, env))).result,
      Index() => _items(e, _type(e.receiver, env)),
      Bang() => _type(e.operand, env).required,
      NullAware() => _selected(
        e,
        _Value('', _type(e.receiver, env).required),
        env,
      ).nullable,
    };
  }

  DartType _ifNull(Binary e, _Environment env) {
    final left = _type(e.left, env);
    if (left != DartType.nothing && !left.isNullable) return left;
    final right = _type(e.right, env);
    return left == DartType.nothing ? right : _join(e, left.required, right);
  }

  DartType _selected(NullAware e, _Value receiver, _Environment env) {
    if (receiver.type == DartType.nothing) _unsupported(e, '?. of null');
    _holes[e.hole] = receiver;
    return _type(e.selected, env);
  }

  DartType _item(ListLiteral e, _Environment env, DartType? expected) {
    if (e.item case final item?) return item;
    if (expected != null && expected.isList) return expected.arguments.single;
    if (e.items.isEmpty) _unsupported(e, 'empty list without a type');
    return e.items
        .map((item) => _type(item, env))
        .reduce((a, b) => _join(e, a, b));
  }

  static DartType _items(Index e, DartType type) =>
      _required(e, type).isList ? type.arguments.single : _notList(e, type);

  static Never _notList(Expr e, DartType type) =>
      _unsupported(e, 'index of a value of type $type');

  Callee _callee(Call e) {
    if (e.name != name) return resolve(e.name);
    _isRecursive = true;
    return (
      // The function under definition is not in the root namespace yet.
      model: '$model.fuel _fuel',
      parameters: function.parameters,
      result: function.result,
      isChecked: true,
    );
  }

  // Expressions --------------------------------------------------------------------------------

  void _count() {
    if (++_size > _maxSize) throw const Unsupported('function too large');
  }

  /// The values of [expressions], which are evaluated in this order.
  _Term _all(
    List<Expr> expressions,
    List<DartType?> types,
    _Environment env,
    _Term Function(List<_Value>) next, [
    List<_Value> done = const [],
  ]) {
    final i = done.length;
    if (i == expressions.length) return next(done);
    final type = types[i];
    return _expression(expressions[i], env, (value) {
      final converted = type == null
          ? value
          : _coerce(expressions[i], value, type);
      return _all(expressions, types, env, next, [...done, converted]);
    }, type);
  }

  _Term _apply(_Operation operation, List<_Value> values, _Next next) => _bind(
    operation.apply(values),
    operation.result.lean,
    (text) => next(_Value(text, operation.result)),
  );

  /// The rest of the function after an expression with branches, which occurs once.
  _Term _branches(DartType type, _Term term, _Next next) =>
      _bind(term, type.lean, (text) => next(_Value(text, type)));

  /// The value of a branch.
  _Term _branch(Expr e, DartType type, _Environment env) =>
      _expression(e, env, (value) => _Term(_coerce(e, value, type).text), type);

  _Term _expression(Expr e, _Environment env, _Next next, [DartType? context]) {
    _count();
    switch (e) {
      case IntLiteral():
        return next(_Value('(${e.value} : _root_.Int64)', _int));
      case BoolLiteral():
        return next(_Value('_root_.Bool.${e.value}', _bool));
      case StringLiteral():
        return next(_Value(leanString(e.value), _string));
      case NullLiteral():
        return next(_null);
      case UnitLiteral():
        return next(const _Value('_root_.Unit.unit', DartType.unit));
      case Hole():
        return next(_holes[e]!);
      case Local():
        final binding = env.variables[e.variable]!;
        final text = binding.text;
        if (text == null) {
          _unsupported(e, 'variable ${e.variable.name} without a value');
        }
        return next(_Value(text, binding.type));
      case ListLiteral():
        final type = _type(e, env, context);
        final item = type.arguments.single;
        return _all(
          e.items,
          [for (final _ in e.items) item],
          env,
          (values) => next(
            _Value(
              '([${values.map((v) => v.text).join(', ')}] : ${type.lean})',
              type,
            ),
          ),
        );
      case PairLiteral():
        final type = _type(e, env, context);
        return _all(
          [e.first, e.second],
          type.arguments,
          env,
          (values) => next(
            _Value(
              '((${values[0].text}, ${values[1].text}) : ${type.lean})',
              type,
            ),
          ),
        );
      case Unary():
        return _expression(e.operand, env, (value) {
          final lean = switch ((e.operator, value.type)) {
            ('-', _int) => 'neg',
            ('-', _big) => 'bigNeg',
            ('~', _int) => 'bnot',
            ('~', _big) => 'bigBnot',
            ('!', _bool) => '_root_.Bool.not',
            _ => _unsupported(
              e,
              'operator ${e.operator} of a value of type ${value.type}',
            ),
          };
          return _apply(_Operation(lean, const [], value.type), [value], next);
        });
      case Binary(operator: '&&' || '||'):
        return _logic(e, env, next);
      case Binary(operator: '==' || '!='):
        return _all(
          [e.left, e.right],
          const [null, null],
          env,
          (values) => next(_equality(e, values[0], values[1])),
        );
      case Binary(operator: '??'):
        return _expression(e.left, env, (value) {
          if (value.type == DartType.nothing) {
            return _expression(e.right, env, next);
          }
          if (!value.type.isNullable) return next(value);
          final type = _ifNull(e, env);
          final otherwise = _branch(e.right, type, env);
          if (!otherwise.isChecked && !type.isNullable) {
            return next(
              _Value(
                '($_library.ifNull ${value.text} ${otherwise.text})',
                type,
              ),
            );
          }
          final term = _match(
            value.text,
            (x) => _Term(_coerce(e, _Value(x, value.type.required), type).text),
            otherwise,
          );
          return _branches(type, term, next);
        });
      case Binary():
        return _expression(e.left, env, (left) {
          final operation = _operator(e, _required(e, left.type));
          return _expression(
            e.right,
            env,
            (right) => _apply(operation, [
              left,
              _coerce(e, right, operation.operands.single),
            ], next),
            operation.operands.single,
          );
        });
      case Conditional():
        final type = _type(e, env, context);
        if (type == DartType.nothing) _unsupported(e, 'value of type Null');
        return _expression(
          e.condition,
          env,
          (condition) => _branches(
            type,
            _choose(
              _coerce(e, condition, _bool).text,
              _branch(e.yes, type, env),
              _branch(e.no, type, env),
            ),
            next,
          ),
        );
      case Call():
        return _call(e, env, next);
      case BigIntMember():
        final arguments = e.arguments;
        if (e.name == 'from' && arguments != null && arguments.length == 1) {
          return _all(
            arguments,
            const [_int],
            env,
            (values) =>
                next(_Value('(_root_.Int64.toInt ${values[0].text})', _big)),
          );
        }
        final constant = arguments == null ? _bigStatics[e.name] : null;
        if (constant == null) _unsupported(e, 'member BigInt.${e.name}');
        return next(_Value(constant.lean, constant.result));
      case Member():
        return _expression(e.receiver, env, (receiver) {
          final operation = _member(e, _required(e, receiver.type));
          return _all(
            e.arguments ?? const [],
            operation.operands,
            env,
            (values) => _apply(operation, [receiver, ...values], next),
          );
        });
      case Index():
        return _expression(e.receiver, env, (receiver) {
          final item = _items(e, receiver.type);
          return _expression(
            e.index,
            env,
            (index) => _apply(
              _Operation('listGet', const [_int], item, isChecked: true),
              [receiver, _coerce(e, index, _int)],
              next,
            ),
          );
        });
      case Bang():
        return _expression(e.operand, env, (value) {
          if (value.type == DartType.nothing) return _throw('nullCheck');
          if (!value.type.isNullable) return next(value);
          return _apply(
            _Operation(
              'nullBang',
              const [],
              value.type.required,
              isChecked: true,
            ),
            [value],
            next,
          );
        });
      case NullAware():
        return _expression(e.receiver, env, (receiver) {
          final type = _selected(
            e,
            _Value('', receiver.type.required),
            env,
          ).nullable;
          _Term select(String text) {
            _holes[e.hole] = _Value(text, receiver.type.required);
            return _branch(e.selected, type, env);
          }

          if (!receiver.type.isNullable) {
            return _branches(type, select(receiver.text), next);
          }
          final none = _Term('(_root_.Option.none : ${type.lean})');
          return _branches(type, _match(receiver.text, select, none), next);
        });
    }
  }

  /// `&&` and `||`, which evaluate the right side only when it decides the result.
  _Term _logic(Binary e, _Environment env, _Next next) => _expression(
    e.left,
    env,
    (value) {
      final left = _coerce(e, value, _bool).text;
      final right = _branch(e.right, _bool, env);
      final isAnd = e.operator == '&&';
      if (!right.isChecked) {
        return next(_Value('($left ${e.operator} ${right.text})', _bool));
      }
      final constant = _Term('_root_.Bool.${!isAnd}');
      return _branches(
        _bool,
        isAnd ? _choose(left, right, constant) : _choose(left, constant, right),
        next,
      );
    },
  );

  static _Value _equality(Binary e, _Value a, _Value b) {
    final String text;
    final isNegated = e.operator == '!=';
    if (a.type == DartType.nothing || b.type == DartType.nothing) {
      final other = a.type == DartType.nothing ? b : a;
      text = other.type == DartType.nothing
          ? '_root_.Bool.true'
          : other.type.isNullable
          ? '(_root_.Option.isNone ${other.text})'
          : '_root_.Bool.false';
      return _Value(isNegated ? '(!$text)' : text, _bool);
    }
    final type = _join(e, a.type, b.type);
    if (!type.required.hasEquality) {
      _unsupported(e, 'equality of values of type $type');
    }
    final name = isNegated ? 'ne' : 'eq';
    return _Value(
      '($_library.$name ${_coerce(e, a, type).text} ${_coerce(e, b, type).text})',
      _bool,
    );
  }

  _Term _call(Call e, _Environment env, _Next next) {
    final callee = _callee(e);
    final parameters = callee.parameters;
    if (parameters.any((p) => p.isNat)) {
      _unsupported(e, 'call of ${e.name}, which has a @leanNat parameter');
    }
    if (parameters.length != e.arguments.length) {
      _unsupported(e, 'number of arguments of ${e.name}');
    }
    return _all(e.arguments, [for (final p in parameters) p.type], env, (
      values,
    ) {
      final root = e.name == name ? '' : '_root_.';
      final arguments = values.map((v) => ' ${v.text}').join();
      return _bind(
        _Term('($root${callee.model}$arguments)', isChecked: callee.isChecked),
        callee.result.lean,
        (text) => next(_Value(text, callee.result)),
      );
    });
  }

  // Statements ---------------------------------------------------------------------------------

  Never _at(Statement at, String what) =>
      throw Unsupported('unsupported $what at line ${at.line}');

  _Term _statements(
    List<Statement> statements,
    _Environment env,
    _Rest next, [
    int from = 0,
  ]) => from == statements.length
      ? next(env)
      : _statement(
          statements[from],
          env,
          (e) => _statements(statements, e, next, from + 1),
        );

  _Term _store(Variable variable, _Value value, _Environment env, _Rest next) {
    if (value.type == DartType.nothing) {
      throw const Unsupported('unsupported variable of type Null');
    }
    final name = _named(variable.name);
    return _let(
      name,
      value.type.lean,
      value.text,
      next(env.bind(variable, _Binding(name, value.type))),
    );
  }

  _Term _statement(Statement s, _Environment env, _Rest next) {
    _count();
    switch (s) {
      case Block():
        return _statements(s.statements, env, next);
      case Declare():
        final type = s.variable.type;
        final value = s.value;
        if (value != null) {
          return _expression(
            value,
            env,
            (v) => _store(
              s.variable,
              type == null ? v : _coerce(value, v, type),
              env,
              next,
            ),
            type,
          );
        }
        // The variable has a type without a value.
        if (type!.isNullable) {
          return _store(s.variable, _coerce(null, _null, type), env, next);
        }
        return next(env.bind(s.variable, _Binding(null, type)));
      case Assign():
        final type = env.variables[s.variable]!.type;
        return _expression(
          s.value,
          env,
          (v) => _store(s.variable, _coerce(s.value, v, type), env, next),
          type,
        );
      case Evaluate():
        return _expression(s.value, env, (_) => next(env));
      case Return():
        return _expression(s.value, env, env.result, function.result);
      case Throw():
        return _expression(s.value, env, (value) {
          if (value.type.isNullable || value.type == DartType.nothing) {
            _at(s, 'exception of type ${value.type}');
          }
          return _throw('thrown');
        });
      case Jump():
        final target = s.isBreak ? env.onBreak : env.onContinue;
        if (target == null) _at(s, 'jump outside of a loop');
        return target(env);
      case If():
        return _joined(s, env, next, (rest) => _if(s, env, rest));
      case Loop():
        return _while(s, env, next);
      case ForIn():
        return _forIn(s, env, next);
    }
  }

  _Term _if(If s, _Environment env, _Rest next) {
    _Term no(_Environment e) =>
        s.no == null ? next(e) : _statement(s.no!, e, next);
    if (s.condition
        case Binary(
          operator: '==' || '!=',
          left: Local(:final variable),
          right: NullLiteral(),
        )
        when !variable.isAssigned) {
      final binding = env.variables[variable]!;
      if (binding.text case final text? when binding.type.isNullable) {
        final isNull = (s.condition as Binary).operator == '==';
        return _match(text, (value) {
          final promoted = env.bind(
            variable,
            _Binding(value, binding.type.required),
          );
          return isNull ? no(promoted) : _statement(s.yes, promoted, next);
        }, isNull ? _statement(s.yes, env, next) : no(env));
      }
    }
    return _expression(
      s.condition,
      env,
      (condition) => _choose(
        _coerce(s.condition, condition, _bool).text,
        _statement(s.yes, env, next),
        no(env),
      ),
    );
  }

  /// The values that a statement leaves in the variables from outside of it.
  List<String> _values(
    Statement at,
    List<Variable> variables,
    _Environment env,
  ) => [
    for (final variable in variables)
      env.variables[variable]!.text ??
          _at(at, 'variable ${variable.name} without a value on every path'),
  ];

  static List<Variable> _written(Statement s, _Environment env) =>
      s.effects.writes.where(env.variables.containsKey).toList();

  static String _state(List<Variable> variables, _Environment env) =>
      _product([for (final v in variables) env.variables[v]!.type.lean]);

  /// Assigns the variables from the components of [value].
  _Term _open(
    List<Variable> variables,
    String value,
    _Environment env,
    _Rest next,
  ) {
    var inner = env;
    final names = <String>[];
    for (final variable in variables) {
      final name = _named(variable.name);
      names.add(name);
      inner = inner.bind(
        variable,
        _Binding(name, env.variables[variable]!.type),
      );
    }
    var term = next(inner);
    for (var i = names.length - 1; i >= 0; i--) {
      term = _let(
        names[i],
        env.variables[variables[i]]!.type.lean,
        _component(value, i, names.length),
        term,
      );
    }
    return term;
  }

  /// A statement with branches, whose rest occurs once. The branches return the assigned variables. Only
  /// the rest of a branch beside a jump is copied into the branch.
  _Term _joined(
    Statement s,
    _Environment env,
    _Rest next,
    _Term Function(_Rest) build,
  ) {
    if (s.effects.jumps) return build(next);
    final variables = _written(s, env);
    final term = build((e) => _Term(_tuple(_values(s, variables, e))));
    if (variables.isEmpty && !term.isChecked) return next(env);
    final type = _state(variables, env);
    if (variables.isEmpty) return _bind(term, type, (_) => next(env));
    return _bind(term, type, (value) {
      if (variables.length == 1) return _open(variables, value, env, next);
      final all = '_v${_fresh++}';
      return _let(all, type, value, _open(variables, all, env, next));
    });
  }

  /// A loop. Its result is the assigned variables, or the result of the function when the body returns
  /// one. [step] makes a step from the state, and [call] the loop from the parts of its text.
  _Term _loop(
    Statement s,
    _Environment env,
    _Rest next, {
    required _Rest Function(_Rest again, _Rest exit) advance,
    required _Term Function(_Environment, _Rest again, _Rest exit) step,
    required String Function(
      String state,
      String type,
      String step,
      String done,
      String initial,
    )
    call,
  }) {
    final variables = _written(s, env);
    final initial = _tuple(_values(s, variables, env));
    final type = _state(variables, env);
    final returned = function.result;
    final returns = s.effects.returns;
    final result = returns ? '(_root_.Sum $type ${returned.lean})' : type;
    String done(String text) => returns ? '(_root_.Sum.inl $text)' : text;
    String pack(_Environment e) => _tuple(_values(s, variables, e));
    _Term exit(_Environment e) => _Term('(_root_.Sum.inr ${done(pack(e))})');
    _Term again(_Environment e) => _Term('(_root_.Sum.inl ${pack(e)})');

    final state = '_v${_fresh++}';
    final body = _open(
      variables,
      state,
      _Environment(
        env.variables,
        (value) => _Term(
          '(_root_.Sum.inr (_root_.Sum.inr ${_coerce(null, value, returned).text}))',
        ),
        exit,
        advance(again, exit),
      ),
      (e) => step(e, again, exit),
    );
    final text = call(
      state,
      type,
      body.lift(true),
      '(fun ($state : $type) => ${done(state)})',
      initial,
    );
    return _bind(
      _Term('($text : $_library.M $result)', isChecked: true),
      result,
      (value) {
        if (!returns) return _open(variables, value, env, next);
        final left = '_v${_fresh++}';
        final right = '_v${_fresh++}';
        final rest = _open(variables, left, env, next);
        final end = env.result(_Value(right, returned));
        final isChecked = rest.isChecked || end.isChecked;
        return _Term(
          '(match $value with | .inl $left => ${rest.lift(isChecked)} '
          '| .inr $right => ${end.lift(isChecked)})',
          isChecked: isChecked,
        );
      },
    );
  }

  _Term _while(Loop s, _Environment env, _Rest next) {
    _Term test(_Environment e, _Rest yes, _Rest no) => _expression(
      s.condition,
      e,
      (condition) =>
          _choose(_coerce(s.condition, condition, _bool).text, yes(e), no(e)),
    );
    return _loop(
      s,
      env,
      next,
      advance: (again, exit) => s.testsFirst
          ? (e) => _statements(s.update, e, again)
          : (e) => test(e, again, exit),
      step: (e, again, exit) => s.testsFirst
          ? test(e, (e) => _statement(s.body, e, e.onContinue!), exit)
          : _statement(s.body, e, e.onContinue!),
      call: (state, type, step, done, initial) =>
          '$_library.loop (fun ($state : $type) => $step) $initial',
    );
  }

  _Term _forIn(
    ForIn s,
    _Environment env,
    _Rest next,
  ) => _expression(s.list, env, (list) {
    if (!list.type.isList) _at(s, 'loop over a value of type ${list.type}');
    final item = list.type.arguments.single;
    final element = '_v${_fresh++}';
    return _loop(
      s,
      env,
      next,
      advance: (again, exit) => again,
      step: (e, again, exit) => _store(
        s.variable,
        _coerce(s.list, _Value(element, item), s.variable.type ?? item),
        e,
        (e) => _statement(s.body, e, again),
      ),
      call: (state, type, step, done, initial) =>
          '$_library.forList (fun ($element : ${item.lean}) ($state : $type) => $step) '
          '$done ${list.text} $initial',
    );
  }, s.variable.type == null ? null : DartType.list(s.variable.type!));
}
