"""Check the values and the JSON Schemas of generated Dart types: schema.py <output of main.dart>"""

import json
import sys

from jsonschema import Draft7Validator, Draft202012Validator

TARGETS = ("draft-2020-12", "draft-07", "openapi-3.0")
DIALECTS = {
    "draft-2020-12": "https://json-schema.org/draft/2020-12/schema",
    "draft-07": "http://json-schema.org/draft-07/schema#",
}

# Fields of a valid value that the schema has to reject.
CHANGES = {
    "Packet": [
        *({"data": data} for data in ["/w", "/x==", "AP9=", "_w==", "/w==\n", [255]]),
        {"nested": [{"value": None}]},
        {"nested": [None]},
        {"tree": {"ctor": "Branch", "fields": {"children": [None]}}},
        {"tree": {"ctor": "Twig", "fields": {}}},
        {"color": "Blue"},
        {"unit": None},
        {"unit": {"value": {}}},
        {"pair": {"fst": "", "snd": {"error": "", "value": ""}}},
        {"small": {"value": 3}},
    ],
    "Limits": [
        *({"jsonSchema": n} for n in [2, 256]),
        *({"toJson": text} for text in ["", "abcd"]),
        {"fromJson": [1, 2, 3]},
        {"xs": []},
        {"big": 2**64 + 1},
        {"inlineValue": {"value": 4}},
    ],
    "Mixed": [
        {"obj": -1},
        *({"size": n} for n in [-1, 2**64]),
        *({"idx": n} for n in [-(2**63) - 1, 2**63]),
        *({"cp": text} for text in ["", "ab", 97]),
        {"flag": 1},
        *({"f": x} for x in ["1", "NaN", None]),
        *({"f32": x} for x in ["-Infinity", 1e39]),
    ],
    "Widths": [
        *({f"u{bits}": n} for bits in (8, 16, 32, 64) for n in (-1, 2**bits)),
        *(
            {f"i{bits}": n}
            for bits in (8, 16, 32, 64)
            for n in (-(2 ** (bits - 1)) - 1, 2 ** (bits - 1))
        ),
        *({"bound": n} for n in [-1, 5]),
        {"signed": "1"},
    ],
    "Forest": [{"ctor": "Unknown"}, {"fields": {"jsonSchema": None}}],
    "Color": ["Blue", "green", 0, None],
}

RECURSIVE = {"Packet": "Tree", "Forest": "Forest"}


def normalize(node):
    """Map the nullable and exclusive flags of OpenAPI 3.0 to Draft 7."""
    if isinstance(node, list):
        return [normalize(item) for item in node]
    if not isinstance(node, dict):
        return node
    result = {key: normalize(item) for key, item in node.items()}
    for bound in ("minimum", "maximum"):
        key = "exclusive" + bound.title()
        if key in result:
            assert result[key] is True
            result[key] = result.pop(bound)
    if result.pop("nullable", False):
        result["type"] = [result["type"], "null"]
    return result


def invalid_values(name, value):
    if not isinstance(value, dict):
        return CHANGES[name]
    missing = [{k: v for k, v in value.items() if k != key} for key in value]
    return missing + [value | change for change in [{"unexpected": 0}, *CHANGES[name]]]


def check(name, target, schema, value):
    latest = target == "draft-2020-12"
    assert schema.get("$schema") == DIALECTS.get(target)
    if target == "openapi-3.0":
        definitions = schema.get("components", {}).get("schemas", {})
    else:
        definitions = schema.get("$defs" if latest else "definitions", {})
    recursive = RECURSIVE.get(name)
    assert set(definitions) == ({f"Boundaries.{recursive}"} if recursive else set())
    if name == "Forest":
        assert "$ref" in (schema if latest else schema["allOf"][0])
    if name == "Packet":
        data = schema["properties"]["data"]
        if target == "openapi-3.0":
            assert data["format"] == "byte"
        else:
            assert data["contentEncoding"] == "base64"
    if name == "Mixed":
        for field, limit in (("f", sys.float_info.max), ("f32", 2.0**128 - 2.0**104)):
            expected = {"type": "number", "minimum": -limit, "maximum": limit}
            assert schema["properties"][field] == expected
    if target == "openapi-3.0":
        schema = normalize(schema)
    validator = Draft202012Validator if latest else Draft7Validator
    validator.check_schema(schema)
    rules = validator(schema)
    rules.validate(value)
    for invalid in invalid_values(name, value):
        assert not rules.is_valid(invalid), (name, target, invalid)


seen = []
with open(sys.argv[1], encoding="utf-8") as source:
    assert next(source) == "dart-io\n"
    for line in source:
        name, target, schema, value = line.split("\t")
        check(name, target, json.loads(schema), json.loads(value))
        seen.append((name, target))
assert seen == [(name, target) for target in TARGETS for name in CHANGES]
