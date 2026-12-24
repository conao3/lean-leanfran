import 'dart:convert';

import 'package:leanfran/leanfran.dart';

import 'external/choice.dart' as other;
import 'external/deep.dart' as deep;
import 'external/inner.dart' as inner;
import 'external/settings.dart';
import 'generated/area.dart' hide LooseWeight;
import 'generated/choice.dart';
import 'generated/nested.dart';
import 'generated/report.dart';
import 'generated/same.dart';
import 'generated/shapes_api.dart';

void equal(Object? found, Object? expected) {
  if (!Lean.deepEquals(found, expected)) {
    throw StateError('expected $expected, found $found');
  }
}

Map<String, Object?> schema(String json) =>
    (jsonDecode(json) as Map<String, Object?>)..remove(r'$schema');

Map<String, Object?> property(Map<String, Object?> schema, String name) {
  final properties = schema['properties']! as Map<String, Object?>;
  return properties[name]! as Map<String, Object?>;
}

void main() {
  final one = BigInt.one;
  final two = BigInt.two;
  final point = Point(x: one, y: two);
  final rect = Area.place(AreaSeed(point: point));
  final line = Line(label: 'sample', origin: point, size: rect);
  equal(Line.fromJson(line.toJson()), line);
  equal(Report.total([line, line]), BigInt.from(24));
  equal(Area.area(rect), BigInt.from(12));
  equal(Report.status(Area.packet(Status.ready)), Status.ready);
  equal(Report.boolean(ShapesPacketBool(payload: true)), true);
  final flag = other.Flag(enabled: true);
  final local = Flag(enabled: false);
  equal(Report.externalFlag(flag), flag);
  equal(Area.mainFlag(local), local);
  // The two tables declare their own type for the same structure.
  if (other.Flag(enabled: false) == Object() || local == flag) {
    throw StateError('the flags of two libraries are equal');
  }
  equal(Report.setting(Level(value: two)).value, two);
  equal(Report.grams(Area.weigh(one)), one);
  equal(Area.shapeCount(Shapes(count: one)), one);
  equal(Area.count(Counter(value: one)), Counter(value: two));
  equal(Nested.into(deep.Point(x: one)), inner.Point(y: two));
  equal(Nested.out(inner.Point(y: one)), deep.Point(x: two));
  equal(Same.twice(BigInt.zero), two);

  for (final target in ['draft-2020-12', 'draft-07', 'openapi-3.0']) {
    final outer = schema(Line.jsonSchema(target));
    final origin = jsonEncode(schema(Point.jsonSchema(target)));
    final size = property(outer, 'size');
    equal(jsonEncode(property(outer, 'origin')), origin);
    equal(jsonEncode(size), jsonEncode(schema(Rect.jsonSchema(target))));
    equal(jsonEncode(property(size, 'origin')), origin);
  }
}
