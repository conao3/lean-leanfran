import 'writer.dart';

/// A schema whose keys keep their order.
typedef Schema = Map<String, Object?>;

/// Builds the JSON Schema of one document. A recursive type becomes a definition under its name.
final class JsonSchema {
  /// [target] is `draft-2020-12`, `draft-07` or `openapi-3.0`.
  factory JsonSchema(String target) => switch (target) {
    'draft-2020-12' => JsonSchema._(const [
      r'$defs',
    ], 'https://json-schema.org/draft/2020-12/schema'),
    'draft-07' => JsonSchema._(const [
      'definitions',
    ], 'http://json-schema.org/draft-07/schema#'),
    'openapi-3.0' => JsonSchema._(const ['components', 'schemas'], null),
    _ => throw ArgumentError(
      "unknown schema target '$target'; expected draft-2020-12, draft-07 or openapi-3.0",
    ),
  };

  JsonSchema._(this._location, this._dialect);

  final List<String> _location;
  final String? _dialect;
  final Set<String> _open = {};
  final Map<String, Schema?> _definitions = {};

  bool get _openApi => _dialect == null;

  /// The document of [root], with the definitions that it needs.
  String render(Schema root) {
    // Before Draft 2019-09, the keys next to a $ref have no effect.
    final wrapped = root.containsKey(r'$ref') && _location.first != r'$defs';
    Object? definitions = {
      for (final name in _definitions.keys.toList()..sort())
        name: _definitions[name],
    };
    for (final key in _location.skip(1).toList().reversed) {
      definitions = {key: definitions};
    }
    return writeJson({
      r'$schema': ?_dialect,
      if (wrapped) 'allOf': [root] else ...root,
      if (_definitions.isNotEmpty) _location.first: definitions,
    });
  }

  /// The schema of a type with a name. [describe] can refer to the type itself.
  Schema named(String name, Schema Function() describe) {
    final reference = {r'$ref': '#/${_location.join('/')}/$name'};
    if (_open.contains(name) || _definitions.containsKey(name)) {
      // The outer call for the same type fills in the definition.
      _definitions.putIfAbsent(name, () => null);
      return reference;
    }
    _open.add(name);
    final schema = describe();
    _open.remove(name);
    if (!_definitions.containsKey(name)) return schema;
    _definitions[name] = schema;
    return reference;
  }

  Schema type(String name) => {'type': name};

  Schema boolean() => type('boolean');

  Schema string() => type('string');

  /// A string of one character.
  Schema char() => {'type': 'string', 'minLength': 1, 'maxLength': 1};

  Schema unit() => _openApi
      ? {
          'type': 'string',
          'nullable': true,
          'enum': [null],
        }
      : type('null');

  /// Base64. The padding constrains the unused bits of the last digit.
  Schema bytes() => {
    'type': 'string',
    'pattern': r'^(?:[A-Za-z0-9+/]{4})*(?:[A-Za-z0-9+/][AQgw]==|[A-Za-z0-9+/]{2}[AEIMQUYcgkosw048]=)?(?![\s\S])',
    if (_openApi) 'format': 'byte' else 'contentEncoding': 'base64',
  };

  Schema integer({BigInt? min, BigInt? max}) => {
    'type': 'integer',
    'minimum': ?min,
    'maximum': ?max,
  };

  /// An integer of a fixed width.
  Schema word(int bits, {required bool signed}) {
    final min = signed ? -(BigInt.one << (bits - 1)) : BigInt.zero;
    return integer(min: min, max: min + (BigInt.one << bits) - BigInt.one);
  }

  /// A finite floating-point number of 32 or 64 bits.
  Schema floating(int bits) {
    final max = bits == 32 ? 3.4028234663852886e38 : double.maxFinite;
    return {'type': 'number', 'minimum': -max, 'maximum': max};
  }

  Schema array(Schema items) => {'type': 'array', 'items': items};

  Schema enumeration(List<String> names) => {'type': 'string', 'enum': names};

  Schema object(Map<String, Schema> fields) => {
    'type': 'object',
    'properties': fields,
    // Draft 4, the base of OpenAPI 3.0, has no empty "required".
    if (fields.isNotEmpty) 'required': [...fields.keys],
    'additionalProperties': false,
  };

  Schema oneOf(List<Schema> choices) => {'oneOf': choices};

  Schema pair(Schema fst, Schema snd) => object({'fst': fst, 'snd': snd});

  Schema option(Schema item) => oneOf([
    object({}),
    object({'value': item}),
  ]);

  Schema except(Schema error, Schema value) => oneOf([
    object({'error': error}),
    object({'value': value}),
  ]);

  /// A constructor of a type whose constructors have fields.
  Schema variant(String name, Map<String, Schema> fields) => object({
    'ctor': enumeration([name]),
    'fields': object(fields),
  });

  /// Adds a bound such as `exclusiveMinimum` or `maxItems`, and keeps the tighter one when a key repeats.
  Schema bounded(Schema schema, String name, BigInt value) {
    final result = {...schema};
    if (value.isNegative &&
        (name.endsWith('Length') || name.endsWith('Items'))) {
      // A length is never negative, so the bound allows each value or none.
      if (name.startsWith('max')) result['not'] = <String, Object?>{};
      return result;
    }
    // OpenAPI 3.0 marks an exclusive bound with a boolean next to "minimum" or "maximum".
    final flagged = _openApi && name.startsWith('exclusive');
    final key = flagged ? name.substring(9).toLowerCase() : name;
    final flag = switch (key) {
      'minimum' => 'exclusiveMinimum',
      'maximum' => 'exclusiveMaximum',
      _ => null,
    };
    if (result[key] case final old?) {
      final order = BigInt.parse('$old').compareTo(value);
      if (key.toLowerCase().contains('max') ? order < 0 : order > 0) {
        return result;
      }
      if (_openApi && order != 0) result.remove(flag);
    }
    result[key] = value;
    if (flagged) result[flag!] = true;
    return result;
  }
}
