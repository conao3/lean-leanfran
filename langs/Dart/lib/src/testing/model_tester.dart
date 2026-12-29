import 'dart:io';

import '../types.dart';

/// A generator whose sequence depends only on the seed.
final class ModelRandom {
  ModelRandom(this._state);

  int _state;

  /// SplitMix64.
  int next() {
    _state += 0x9E3779B97F4A7C15;
    var z = _state;
    z = (z ^ (z >>> 30)) * 0xBF58476D1CE4E5B9;
    z = (z ^ (z >>> 27)) * 0x94D049BB133111EB;
    return z ^ (z >>> 31);
  }

  int below(int bound) => (next() >>> 1) % bound;
}

/// The inputs of one type: the boundary values for the first runs, then random ones.
final class Sampler<T> {
  const Sampler(this._sample, this._shrink);

  final T Function(int run, ModelRandom random) _sample;
  final Iterable<T> Function(T value) _shrink;

  /// The value for a run.
  T sample(int run, ModelRandom random) => _sample(run, random);

  /// The simpler values to try in place of a failing one, in a fixed order.
  Iterable<T> shrink(T value) => _shrink(value);

  /// The values as those of another type.
  Sampler<U> map<U>(U Function(T) to, T Function(U) from) => Sampler(
    (run, random) => to(sample(run, random)),
    (value) => shrink(from(value)).map(to),
  );
}

/// The samplers of the types that a contract can have.
abstract final class Samplers {
  static final BigInt _wide = BigInt.one << 64;
  static final BigInt _max = (BigInt.one << 63) - BigInt.one;
  static final BigInt _min = -(BigInt.one << 63);

  /// `int` of the native VM.
  static final Sampler<int> integer = _integer(
    _min,
    _max,
  ).map((n) => n.toInt(), BigInt.from);

  /// `@leanNat int`.
  static final Sampler<int> naturalInteger = _integer(
    BigInt.zero,
    _max,
  ).map((n) => n.toInt(), BigInt.from);

  static final Sampler<BigInt> bigInt = _integer(-_wide, _wide);

  /// `@leanNat BigInt`.
  static final Sampler<BigInt> natural = _integer(BigInt.zero, _wide);

  static final Sampler<bool> boolean = Sampler(
    (run, random) => run < 2 ? run == 1 : random.next() < 0,
    (value) => [if (value) false],
  );

  /// The only value of `LeanUnit`.
  static final Sampler<LeanUnit> unit = Sampler(
    (_, _) => LeanUnit.unit,
    (_) => const [],
  );

  static const List<int> _runes = [
    0x61, 0, 0x22, 0xE9, 0xFFFF, 0x1F600, 0x10FFFF, //
  ];

  static final Sampler<int> _rune = Sampler((run, random) {
    if (run < _runes.length) return _runes[run];
    final code = random.below(random.next() < 0 ? 0x80 : 0x110000);
    return code >= 0xD800 && code < 0xE000 ? 0x61 : code;
  }, (value) => [if (value != 0x61) 0x61]);

  static const List<String> _texts = [
    '', 'a', '\u{1F600}', 'e\u0301', '\u0000"\\', //
  ];

  /// Strings without unpaired surrogates.
  static final Sampler<String> string = Sampler(
    (run, random) => run < _texts.length
        ? _texts[run]
        : String.fromCharCodes([
            for (var i = random.below(12); i > 0; i--)
              _rune.sample(random.below(20), random),
          ]),
    (value) => _shorter(value.runes.toList(), _rune).map(String.fromCharCodes),
  );

  /// Lists that a function cannot change, since a model has no effects.
  static Sampler<List<T>> list<T>(Sampler<T> item) => Sampler((run, random) {
    final size = run < 2 ? run : random.below(12);
    return List.unmodifiable([
      for (var i = 0; i < size; i++)
        item.sample(run < 20 ? run + i : random.below(40), random),
    ]);
  }, (value) => _shorter(value, item).map(List.unmodifiable));

  static Sampler<T?> nullable<T extends Object>(Sampler<T> item) => Sampler(
    (run, random) => run == 0 || run > 8 && random.below(4) == 0
        ? null
        : item.sample(run - 1, random),
    (value) sync* {
      if (value == null) return;
      yield null;
      yield* item.shrink(value);
    },
  );

  /// The values of a type with two components, such as `LeanPair`.
  static Sampler<P> pair<A, B, P>(
    Sampler<A> first,
    Sampler<B> second,
    P Function(A, B) make,
    (A, B) Function(P) components,
  ) => Sampler(
    (run, random) =>
        make(first.sample(run, random), second.sample(run + 1, random)),
    (value) sync* {
      final (a, b) = components(value);
      yield* first.shrink(a).map((a) => make(a, b));
      yield* second.shrink(b).map((b) => make(a, b));
    },
  );

  static Sampler<BigInt> _integer(BigInt min, BigInt max) {
    bool isAllowed(BigInt n) => n >= min && n <= max;
    final wide = BigInt.one << 31;
    final first = <BigInt>{
      for (final n in [0, 1, -1]) BigInt.from(n),
      ...[min, max, min + BigInt.one, max - BigInt.one],
      ...[wide, -wide, _max, _min],
      for (final n in [2, 255, 256]) BigInt.from(n),
    }.where(isAllowed).toList();
    final size = max - min + BigInt.one;
    return Sampler((run, random) {
      if (run < first.length) return first[run];
      // Half of the numbers are small, so that they meet the usual conditions.
      if (random.next() < 0) {
        return BigInt.from(random.below(401) - (min.isNegative ? 200 : 0));
      }
      final high = BigInt.from(random.next()).toUnsigned(64) << 64;
      return min + (high + BigInt.from(random.next()).toUnsigned(64)) % size;
    }, (value) => _smaller(value).where(isAllowed));
  }

  /// 0, then numbers that come closer to [n] by half of the distance.
  static Iterable<BigInt> _smaller(BigInt n) sync* {
    if (n == BigInt.zero) return;
    yield BigInt.zero;
    for (
      var delta = n ~/ BigInt.two;
      delta != BigInt.zero;
      delta ~/= BigInt.two
    ) {
      yield n - delta;
      // A condition such as an even number can reject every one of the steps above.
      if (delta.abs() > BigInt.one) yield n - delta + BigInt.from(n.sign);
    }
  }

  static Iterable<List<T>> _shorter<T>(List<T> items, Sampler<T> item) sync* {
    if (items.isEmpty) return;
    yield [];
    if (items.length > 3) yield items.sublist(0, items.length ~/ 2);
    for (var i = 0; i < items.length; i++) {
      yield [...items.take(i), ...items.skip(i + 1)];
    }
    for (var i = 0; i < items.length; i++) {
      for (final smaller in item.shrink(items[i])) {
        yield [...items.take(i), smaller, ...items.skip(i + 1)];
      }
    }
  }
}

/// A parameter of a tested function.
final class ModelInput<T> {
  const ModelInput(this.name, this._sampler);

  /// The name in the counterexamples.
  final String name;
  final Sampler<T> _sampler;

  Object? _sample(int run, ModelRandom random) => _sampler.sample(run, random);

  Iterable<Object?> _shrink(Object? value) => _sampler.shrink(value as T);
}

/// A postcondition.
final class ModelEnsure {
  const ModelEnsure(this.label, this.name, this.holds);

  /// The name of the obligation.
  final String label;

  /// The Lean name of the predicate.
  final String name;

  /// The predicate on the arguments followed by the result.
  final bool Function(List<Object?> values) holds;
}

/// Two failures with the same label and reason are the same to the shrinking.
final class _Failure {
  const _Failure(this.label, this.reason, this.detail);

  final String label;
  final String reason;
  final String detail;

  bool isSame(_Failure other) => label == other.label && reason == other.reason;
}

/// Compares Dart functions with Lean definitions for random inputs.
///
/// The environment variable `LEANFRAN_RUNS` has the number of inputs, 200 without it, and
/// `LEANFRAN_SEED` the seed, 1 without it. The counterexamples go to the standard output, since `print`
/// has written them when the program calls `exit`.
final class ModelTester {
  ModelTester({
    Map<String, String>? environment,
    void Function(String line) output = print,
  }) : this._(environment ?? Platform.environment, output);

  ModelTester._(Map<String, String> environment, this._output)
    : _runs = _setting(
        environment,
        'LEANFRAN_RUNS',
        BigInt.from(200),
        BigInt.one,
        BigInt.from(0x7FFFFFFF),
      ).toInt(),
      _seed = _setting(
        environment,
        'LEANFRAN_SEED',
        BigInt.one,
        BigInt.zero,
        (BigInt.one << 64) - BigInt.one,
      );

  static const _Failure _discard = _Failure('', '', '');

  final void Function(String) _output;
  final int _runs;
  final BigInt _seed;

  static BigInt _setting(
    Map<String, String> environment,
    String name,
    BigInt otherwise,
    BigInt min,
    BigInt max,
  ) {
    final text = environment[name] ?? '';
    if (text.isEmpty) return otherwise;
    final value = RegExp(r'^[0-9]+$').hasMatch(text)
        ? BigInt.parse(text)
        : null;
    if (value == null || value < min || value > max) {
      throw FormatException('leanfran: $name is not a valid number: $text');
    }
    return value;
  }

  /// Runs every one of [tests], also after a failure. The result is whether all of them passed.
  bool all(Iterable<bool Function(ModelTester tester)> tests) {
    var passed = true;
    var found = false;
    for (final test in tests) {
      found = true;
      if (!test(this)) passed = false;
    }
    if (!found) return reject('project', 'no model tests found');
    return passed;
  }

  /// Prints that the function [id] cannot be tested. The result is `false`.
  bool reject(String id, String reason) {
    _output('$id [model]: $reason');
    return false;
  }

  /// Prints a counterexample, or returns `true`.
  ///
  /// [host] is the function on the values of [inputs]. [refines] is the Lean definition, not a function
  /// that replaces it. The [ensures] are evaluated in their order.
  bool check(
    String id,
    List<ModelInput<Object?>> inputs,
    Object? Function(List<Object?> values) host, {
    bool Function(List<Object?> values)? requires,
    Object? Function(List<Object?> values)? refines,
    List<ModelEnsure> ensures = const [],
  }) {
    if (refines == null && ensures.isEmpty) {
      return reject(id, 'expected refines or ensures');
    }
    final random = ModelRandom(_seed.toSigned(64).toInt());
    _Failure? evaluate(List<Object?> values) =>
        _test(values, host, requires, refines, ensures);
    var discarded = 0;
    for (var run = 0; run < _runs;) {
      final List<Object?> values;
      try {
        values = [
          for (final (i, input) in inputs.indexed)
            input._sample(run + discarded + i, random),
        ];
      } catch (e) {
        return reject(id, 'no random inputs: ${_reason(e)}');
      }
      final failure = evaluate(values);
      if (failure == null) {
        run++;
      } else if (!identical(failure, _discard)) {
        final last = _shrink(inputs, values, failure, evaluate);
        final input = [
          for (final (i, input) in inputs.indexed)
            '${input.name}=${_text(values[i])}',
        ].join(', ');
        _output('$id [${last.label}]: ${last.reason} (seed $_seed, run $run)');
        _output('  input: $input');
        _output('  ${last.detail}');
        return false;
      } else if (++discarded > 100 * _runs) {
        _output(
          '$id [requires]: too many discarded inputs (seed $_seed, run $run)',
        );
        return false;
      }
    }
    return true;
  }

  /// Replaces [values] by simpler ones with the same failure.
  static _Failure _shrink(
    List<ModelInput<Object?>> inputs,
    List<Object?> values,
    _Failure first,
    _Failure? Function(List<Object?>) evaluate,
  ) {
    var failure = first;
    for (var i = 0; i < inputs.length; i++) {
      var isChanged = true;
      while (isChanged) {
        isChanged = false;
        for (final smaller in inputs[i]._shrink(values[i])) {
          final next = evaluate([...values]..[i] = smaller);
          if (next == null || !next.isSame(failure)) continue;
          failure = next;
          values[i] = smaller;
          isChanged = true;
          break;
        }
      }
    }
    return failure;
  }

  static _Failure? _test(
    List<Object?> values,
    Object? Function(List<Object?>) host,
    bool Function(List<Object?>)? requires,
    Object? Function(List<Object?>)? refines,
    List<ModelEnsure> ensures,
  ) {
    var label = 'requires';
    try {
      if (requires != null && !requires(values)) return _discard;
      Object? expected;
      if (refines != null) {
        label = 'refines';
        expected = refines(values);
      }
      Object? result;
      String? failed;
      try {
        result = host(values);
      } catch (e) {
        failed = 'failed: ${_reason(e)}';
      }
      final got = failed ?? _text(result);
      if (refines != null && (failed != null || !_equal(expected, result))) {
        return _Failure(
          label,
          'mismatch',
          'expected: ${_text(expected)}, got: $got',
        );
      }
      for (final ensure in ensures) {
        label = ensure.label;
        if (failed != null || !ensure.holds([...values, result])) {
          return _Failure(label, '${ensure.name} does not hold', 'got: $got');
        }
      }
      return null;
    } catch (e) {
      return _Failure(label, 'the spec failed', 'error: ${_reason(e)}');
    }
  }

  static final RegExp _panic = RegExp(r'PANIC at .*?:[0-9]+:[0-9]+: ');
  static final RegExp _lines = RegExp(r'\r\n|\r|\n');

  /// The position of a panic is that of the generated Lean file.
  static String _reason(Object error) {
    final message = '$error'.replaceAll(_lines, ' ');
    final panic = _panic.firstMatch(message);
    return panic == null ? message : 'panic: ${message.substring(panic.end)}';
  }

  /// Whether two values have the same structure. An `int` equals a `BigInt` of the same number, and a
  /// NaN each NaN.
  static bool _equal(Object? a, Object? b) {
    final pending = [(a, b)];
    bool addAll(List<Object?> left, List<Object?> right) {
      if (left.length != right.length) return false;
      for (final (i, item) in left.indexed) {
        pending.add((item, right[i]));
      }
      return true;
    }

    while (pending.isNotEmpty) {
      final isEqual = switch (pending.removeLast()) {
        (final int x, final BigInt y) => BigInt.from(x) == y,
        (final BigInt x, final int y) => x == BigInt.from(y),
        (final List<Object?> x, final List<Object?> y) => addAll(x, y),
        // LeanPair, LeanSome and the generated types.
        (final LeanData x, final LeanData y) =>
          x.$shape == y.$shape && addAll(x.$fields, y.$fields),
        (final x, final y) => Lean.deepEquals(x, y),
      };
      if (!isEqual) return false;
    }
    return true;
  }

  /// The form that shows a value. Two values that differ can have the same one.
  static String _text(Object? value) => switch (value) {
    final String text => _quoted(text),
    final List<Object?> items => '[${items.map(_text).join(', ')}]',
    final LeanPair<Object?, Object?> pair =>
      'LeanPair(${_text(pair.fst)}, ${_text(pair.snd)})',
    final LeanSome<Object?> some => 'LeanSome(${_text(some.value)})',
    _ => '$value',
  };

  static String _quoted(String text) {
    final result = StringBuffer('"');
    for (final rune in text.runes) {
      switch (rune) {
        case 0x22 || 0x5C:
          result
            ..write(r'\')
            ..writeCharCode(rune);
        // The control characters and the unpaired surrogates.
        case < 0x20 || 0x7F || >= 0xD800 && < 0xE000:
          result.write('\\u${rune.toRadixString(16).padLeft(4, '0')}');
        default:
          result.writeCharCode(rune);
      }
    }
    return '$result"';
  }
}
