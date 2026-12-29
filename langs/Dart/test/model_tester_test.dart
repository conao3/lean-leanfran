import '../lib/leanfran.dart';
import '../lib/testing.dart';

int _failures = 0;

void check(String name, Object? actual, Object? expected) {
  if ('$actual' == '$expected') return;
  _failures++;
  print('FAILED $name:\n  found    $actual\n  expected $expected');
}

typedef Log = ({bool passed, List<String> lines});

Log run(
  bool Function(ModelTester) test, {
  Map<String, String> environment = const {},
}) {
  final lines = <String>[];
  final tester = ModelTester(environment: environment, output: lines.add);
  return (passed: test(tester), lines: lines);
}

final List<ModelInput<Object?>> ints = [ModelInput('x', Samplers.integer)];

int next(int x) => x > 100 ? 103 : x + 1;
bool isEven(List<Object?> v) => (v[0]! as int).isEven;

/// An exception with the message of a panic of a generated program.
final class Panic implements Exception {
  @override
  String toString() =>
      'LeanPanic: PANIC at fails LeanDartEmbed.Facts:3:45: bad\nspecification';
}

/// The functions of maint/test-property-parity.sh.
bool parity(ModelTester tester) => tester.all([
  (t) => t.check(
    'wrong',
    ints,
    (v) => v[0]! as int > 100 ? 102 : (v[0]! as int) + 1,
    requires: isEven,
    refines: (v) => next(v[0]! as int),
  ),
  (t) => t.check(
    'hostPanic',
    ints,
    (v) => v[0]! as int > 100
        ? throw StateError('bad function')
        : (v[0]! as int) + 1,
    requires: isEven,
    refines: (v) => next(v[0]! as int),
  ),
  (t) => t.check(
    'specPanic',
    ints,
    (v) => next(v[0]! as int),
    requires: isEven,
    refines: (v) => v[0]! as int > 100 ? throw Panic() : next(v[0]! as int),
  ),
  (t) => t.check(
    'ordered',
    ints,
    (v) => v[0],
    ensures: [
      ModelEnsure('z_last', 'zLast', (_) => false),
      ModelEnsure('a_first', 'aFirst', (_) => false),
    ],
  ),
]);

void main() {
  final first = run(parity);
  check('the result of a failure', first.passed, false);
  check('the counterexamples', first.lines.join('\n'), '''
wrong [refines]: mismatch (seed 1, run 2)
  input: x=102
  expected: 103, got: 102
hostPanic [refines]: mismatch (seed 1, run 2)
  input: x=102
  expected: 103, got: failed: Bad state: bad function
specPanic [refines]: the spec failed (seed 1, run 2)
  input: x=102
  error: panic: bad specification
ordered [z_last]: zLast does not hold (seed 1, run 0)
  input: x=0
  got: 0''');
  check('a second run', run(parity).lines, first.lines);

  // The inputs of a run.
  List<Object?> sampled(
    List<ModelInput<Object?>> inputs, [
    Map<String, String> environment = const {},
  ]) {
    final values = <Object?>[];
    final log = run(
      (t) => t.check('f', inputs, (v) {
        values.add(v.length == 1 ? v.single : [...v]);
        return true;
      }, refines: (_) => true),
      environment: environment,
    );
    check('a function without a failure', log, (
      passed: true,
      lines: <String>[],
    ));
    return values;
  }

  final values = sampled(ints);
  check('the number of runs', values.length, 200);
  check(
    'the boundary values',
    values.take(13).toList(),
    '[0, 1, -1, -9223372036854775808, 9223372036854775807, '
        '-9223372036854775807, 9223372036854775806, 2147483648, -2147483648, 2, 255, 256, ${values[12]}]',
  );
  check('the same seed', sampled(ints), values);
  check(
    'the seed 1',
    sampled(ints, {'LEANFRAN_SEED': '1', 'LEANFRAN_RUNS': ''}),
    values,
  );
  final other = sampled(ints, {'LEANFRAN_SEED': '18446744073709551615'});
  check('another seed', '$other' == '$values', false);
  check(
    'the setting of the runs',
    sampled(ints, {'LEANFRAN_RUNS': '7'}),
    values.take(7).toList(),
  );
  final bigs = sampled([ModelInput('x', Samplers.bigInt)]).cast<BigInt>();
  final max = (BigInt.one << 63) - BigInt.one;
  for (final edge in [max, -max - BigInt.one, BigInt.one << 64]) {
    check('the BigInt $edge', bigs.contains(edge), true);
  }
  for (final (name, sampler) in [
    ('BigInt', Samplers.natural.map((n) => n.isNegative, (_) => BigInt.zero)),
    ('int', Samplers.naturalInteger.map((n) => n.isNegative, (_) => 0)),
  ]) {
    final negative = sampled([ModelInput('x', sampler)]).contains(true);
    check('a negative natural number of $name', negative, false);
  }
  // Parameter `i` starts with the boundary value `i`, so that not all of them are 0 at once.
  check(
    'the kinds of values',
    sampled(
      [
        ModelInput('b', Samplers.boolean),
        ModelInput('s', Samplers.string),
        ModelInput('l', Samplers.list(Samplers.integer)),
        ModelInput('n', Samplers.nullable(Samplers.boolean)),
      ],
      {'LEANFRAN_RUNS': '1'},
    ),
    '[[false, a, [-1, -9223372036854775808, 9223372036854775807, '
        '-9223372036854775807, 9223372036854775806, 2147483648, -2147483648, 2], true]]',
  );

  for (final (name, text) in [
    ('LEANFRAN_RUNS', '0'),
    ('LEANFRAN_RUNS', 'x'),
    ('LEANFRAN_SEED', '-1'),
    ('LEANFRAN_SEED', '18446744073709551616'),
  ]) {
    Object? found;
    try {
      ModelTester(environment: {name: text});
    } on FormatException catch (e) {
      found = e.message;
    }
    check('$name=$text', found, 'leanfran: $name is not a valid number: $text');
  }

  check('empty suite', run((t) => t.all([])).passed, false);
  check(
    'missing comparison',
    run((t) => t.check('f', ints, (_) => 0)).passed,
    false,
  );
  var attempts = 0;
  final boundary = run(
    (t) => t.check(
      'boundary',
      ints,
      (v) => v.first,
      requires: (_) => ++attempts == 1 || attempts > 201,
      refines: (v) => v.first,
    ),
    environment: {'LEANFRAN_RUNS': '2'},
  );
  check('exact discard limit', boundary.passed, true);
  check('accepted inputs do not consume the limit', attempts, 202);

  var calls = 0;
  final large = run(
    (t) => t.check(
      'large',
      ints,
      (v) => 0,
      requires: (_) => ++calls > 1,
      refines: (_) => 1,
    ),
    environment: {'LEANFRAN_RUNS': '2147483647', 'LEANFRAN_SEED': '9'},
  );
  check(
    'wide discard limit',
    large.lines.first,
    'large [refines]: mismatch (seed 9, run 0)',
  );
  check('shrinking keeps the original run', large.lines[1], '  input: x=0');

  var evaluations = 0;
  final discarded = run(
    (t) => t.check(
      'never',
      ints,
      (v) => 0,
      requires: (_) {
        evaluations++;
        return false;
      },
      refines: (_) => 0,
    ),
    environment: {'LEANFRAN_RUNS': '3', 'LEANFRAN_SEED': '9'},
  );
  check('the limit of discarded inputs', evaluations, 301);
  check('discarded inputs', discarded, (
    passed: false,
    lines: ['never [requires]: too many discarded inputs (seed 9, run 0)'],
  ));

  Log failing(
    List<ModelInput<Object?>> inputs,
    bool Function(List<Object?>) holds,
  ) => run(
    (t) => t.check(
      'f',
      inputs,
      (_) => null,
      ensures: [ModelEnsure('holds', 'p', holds)],
    ),
  );
  void shrinks(
    String name,
    Sampler<Object?> sampler,
    bool Function(Object?) holds,
    String expected,
  ) => check(
    'the shrinking of $name',
    failing([ModelInput('x', sampler)], (v) => holds(v[0])).lines[1],
    '  input: x=$expected',
  );
  shrinks('int', Samplers.integer, (x) => x! as int > -1000, '-1000');
  shrinks(
    'BigInt',
    Samplers.bigInt,
    (x) => x! as BigInt < BigInt.from(5000),
    '5000',
  );
  shrinks('bool', Samplers.boolean, (x) => !(x! as bool), 'true');
  shrinks('String', Samplers.string, (x) => (x! as String).length < 3, '"aaa"');
  shrinks(
    'List',
    Samplers.list(Samplers.integer),
    (x) => (x! as List<int>).every((n) => n < 10),
    '[10]',
  );
  shrinks(
    'null',
    Samplers.nullable(Samplers.integer),
    (x) => x != null,
    'null',
  );
  shrinks(
    'a present value',
    Samplers.nullable(Samplers.integer),
    (x) => x == null,
    '0',
  );
  shrinks(
    'a pair',
    Samplers.pair<int, bool, (int, bool)>(
      Samplers.integer,
      Samplers.boolean,
      (a, b) => (a, b),
      (p) => p,
    ),
    (x) => (x! as (int, bool)).$1 < 7,
    '(7, false)',
  );
  check(
    'a failure of another postcondition does not replace the first one',
    run(
      (t) => t.check(
        'f',
        ints,
        (v) => v[0],
        ensures: [
          ModelEnsure('second', 'p', (v) => v[0]! as int < 200),
          ModelEnsure('first', 'q', (v) => v[0]! as int == 0),
        ],
      ),
    ).lines.first,
    'f [first]: q does not hold (seed 1, run 1)',
  );
  check(
    'a precondition that fails',
    run(
      (t) => t.check(
        'f',
        ints,
        (v) => 0,
        requires: (_) => throw Panic(),
        refines: (_) => 0,
      ),
    ).lines,
    [
      'f [requires]: the spec failed (seed 1, run 0)',
      '  input: x=0',
      '  error: panic: bad specification',
    ],
  );
  check(
    'a function that fails without a spec',
    run(
      (t) => t.check(
        'f',
        ints,
        (v) => throw ArgumentError('no'),
        ensures: [ModelEnsure('holds', 'p', (_) => true)],
      ),
    ).lines,
    [
      'f [holds]: p does not hold (seed 1, run 0)',
      '  input: x=0',
      '  got: failed: Invalid argument(s): no',
    ],
  );
  check(
    'a function that changes a list',
    run(
      (t) => t.check(
        'f',
        [ModelInput('x', Samplers.list(Samplers.integer))],
        (v) => (v[0]! as List<int>)..add(1),
        refines: (v) => v[0],
      ),
    ).passed,
    false,
  );
  check(
    'a text with an unpaired surrogate',
    run((t) => t.check('f', ints, (_) => '"\uD800', refines: (_) => 'a')).lines,
    [
      'f [refines]: mismatch (seed 1, run 0)',
      '  input: x=0',
      r'  expected: "a", got: "\"\ud800"',
    ],
  );
  // Values whose texts are easy to confuse.
  void compares(String name, Object? expected, Object? got, String? detail) {
    check(
      name,
      run((t) => t.check('f', ints, (_) => got, refines: (_) => expected)),
      detail == null
          ? (passed: true, lines: <String>[])
          : (
              passed: false,
              lines: [
                'f [refines]: mismatch (seed 1, run 0)',
                '  input: x=0',
                '  $detail',
              ],
            ),
    );
  }

  compares(
    'a comma in a component',
    const LeanPair('a, b', 'c'),
    const LeanPair('a', 'b, c'),
    'expected: LeanPair("a, b", "c"), got: LeanPair("a", "b, c")',
  );
  compares(
    'null and its name',
    const LeanPair<String?, int>(null, 1),
    const LeanPair<String?, int>('null', 1),
    'expected: LeanPair(null, 1), got: LeanPair("null", 1)',
  );
  compares(
    'a list of pairs',
    const <LeanPair<String, String>>[LeanPair('a, b', 'c')],
    const <LeanPair<String, String>>[LeanPair('a', 'b, c')],
    'expected: [LeanPair("a, b", "c")], got: [LeanPair("a", "b, c")]',
  );
  compares(
    'a missing item',
    const [1, 2],
    const [1],
    'expected: [1, 2], got: [1]',
  );
  compares('zeros', 0.0, -0.0, 'expected: 0.0, got: -0.0');
  compares('null as a result', null, 1, 'expected: null, got: 1');
  compares(
    'a nested option',
    const LeanSome<int?>(null),
    null,
    'expected: LeanSome(null), got: null',
  );
  compares('NaN', double.nan, double.nan, null);
  compares('the unit', LeanUnit.unit, LeanUnit.unit, null);
  compares(
    'an int and a BigInt',
    [LeanPair(BigInt.two, null)],
    const [LeanPair(2, null)],
    null,
  );
  compares(
    'equal nested values',
    [
      const LeanSome<int?>(null),
      LeanPair([BigInt.one], 'a'),
    ],
    [
      const LeanSome<Object?>(null),
      LeanPair<Object, String>([BigInt.one], 'a'),
    ],
    null,
  );
  check('the values of the unit', sampled([ModelInput('u', Samplers.unit)]), [
    for (var i = 0; i < 200; i++) LeanUnit.unit,
  ]);
  check('a rejected function', run((t) => t.reject('f', 'no codec')), (
    passed: false,
    lines: ['f [model]: no codec'],
  ));

  print('model_tester_test.dart: $_failures failed');
  if (_failures > 0) throw StateError('$_failures checks failed');
}
