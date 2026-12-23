import 'package:leanfran/leanfran.dart';

import 'contract.dart';

const String threeScalars = 'é猫🌱';

BigInt n(int value) => BigInt.from(value);

void equal(Object? found, Object? expected) {
  if (!Lean.deepEquals(found, expected)) {
    throw StateError('expected $expected, found $found');
  }
  if (Lean.deepHash(found) != Lean.deepHash(expected)) {
    throw StateError('the hash codes of $expected differ');
  }
}

void invalid(String path, Object? Function() call) {
  final Object? result;
  try {
    result = call();
  } on ValidationException catch (e) {
    if (e.path != path || e.message.isEmpty) {
      throw StateError('expected an error at $path, found $e');
    }
    return;
  }
  throw StateError('expected an error at $path, found $result');
}

void main() {
  final huge = BigInt.from(10).pow(400);
  final row = Row(label: '🍎\u0000', active: true, count: huge, delta: -huge);
  equal(Contract.record(row), row);
  equal(Row.fromJson(row.toJson()), row);
  invalid(
    r'$.count',
    () => Row(label: '', active: false, count: n(-1), delta: n(0)),
  );

  final Choice choice = ChoiceRow(row);
  equal(Contract.variant(choice), choice);
  equal(Choice.fromJson(choice.toJson()), choice);
  equal(Contract.variant(ChoiceEmpty()), ChoiceEmpty());
  equal(ChoiceEmpty().toJson(), '{"ctor":"Empty","fields":{}}');
  equal(choice.toJson(), '{"ctor":"Row","fields":{"value":${row.toJson()}}}');
  // The switch needs no default, since the type is sealed.
  final size = switch (choice) {
    ChoiceEmpty() => 0,
    ChoiceRow(:final value) => value.label.runes.length,
  };
  equal(size, 2);

  final inner = <int?>[null, 255];
  final outer = <List<int?>>[inner, []];
  final containers = Contract.containers(outer);
  inner.clear();
  outer.clear();
  equal(containers, [
    [null, 255],
    <int?>[],
  ]);
  invalid(
    r'$.x[0][1].value',
    () => Contract.containers([
      [0, 256],
    ]),
  );

  equal(Contract.finite(n(255)), n(255));
  invalid(r'$.x', () => Contract.finite(n(256)));
  invalid(r'$.x', () => Contract.finite(n(-1)));
  final maximum = (BigInt.one << 64) - BigInt.one;
  const minimum = -1 << 63;
  equal(
    Contract.widths(255, -128, maximum, minimum),
    LeanPair(255, LeanPair(-128, LeanPair(maximum, minimum))),
  );
  invalid(r'$.x', () => Contract.widths(256, 0, maximum, 0));
  invalid(r'$.y', () => Contract.widths(0, 128, maximum, 0));
  invalid(r'$.z', () => Contract.widths(0, 0, maximum + BigInt.one, 0));
  equal(Contract.aliasResult(n(3)), LeanSome<BigInt?>(n(3)));
  equal(Contract.optionalUnit(LeanUnit.unit), LeanUnit.unit);
  equal(Contract.optionalUnit(null), null);
  final nested = <(LeanSome<BigInt?>?, String)>[
    (null, '{}'),
    (const LeanSome(null), '{"value":{}}'),
    (LeanSome(n(0)), '{"value":{"value":0}}'),
  ];
  for (final (value, json) in nested) {
    final patch = Patch(value: value);
    equal(Contract.nested(value), value);
    equal(Contract.patchValue(patch), patch);
    equal(patch.toJson(), '{"value":$json}');
    equal(Patch.fromJson(patch.toJson()), patch);
  }
  invalid(r'$.value', () => Patch.fromJson('{}'));
  invalid(r'$.value', () => Patch.fromJson('{"value":null}'));

  equal(Contract.refined(n(4)), n(4));
  invalid(r'$.x', () => Contract.refined(n(5)));
  final ticket = Ticket(count: n(2), label: threeScalars);
  equal(Contract.checked(ticket), ticket);
  equal(Ticket.fromJson(ticket.toJson()), ticket);
  equal(ticket.copyWith(count: n(7)).count, n(7));
  equal(ticket.copyWith(count: n(7)).label, threeScalars);
  invalid(r'$.positive', () => Ticket(count: n(0), label: ''));
  invalid(r'$.limited', () => Ticket(count: n(8), label: ''));
  invalid(r'$.allowed', () => ticket.copyWith(count: n(4)));
  invalid(r'$.short', () => Ticket(count: n(2), label: '$threeScalars𐐷'));
  invalid(r'$.label', () => Ticket(count: n(2), label: 'a\udc00'));
  final documents = <String, String>{
    '{"count":4,"label":"ok"}': r'$.allowed',
    r'{"count":1,"co\u0075nt":2,"label":""}': r'$.count',
    r'{"count":1,"label":"\ud800"}': r'$.label',
    '{"count":1e0,"label":""}': r'$.count',
    '{"count":1,"label":"","extra":0}': r'$.extra',
    '{"count":1}': r'$.label',
  };
  for (final MapEntry(key: document, value: path) in documents.entries) {
    invalid(path, () => Ticket.fromJson(document));
  }

  final bytes = LeanBytes.fromList([0, 255]);
  equal(Contract.binary(bytes), bytes);
  equal(Contract.basic(huge), huge);
  print(Ticket.jsonSchema());
}
