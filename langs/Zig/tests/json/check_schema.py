"""Checks generated values and constraint violations against the generated schemas of each dialect."""

import json
import sys

from jsonschema import Draft7Validator, Draft202012Validator


def normalize(value):
    """Map the OpenAPI 3.0 nullable and exclusive flags to Draft 7."""
    if isinstance(value, list):
        return [normalize(item) for item in value]
    if not isinstance(value, dict):
        return value
    result = {key: normalize(item) for key, item in value.items()}
    for bound in ("minimum", "maximum"):
        key = "exclusive" + bound.title()
        if key in result:
            assert result[key] is True
            result[key] = result.pop(bound)
    if result.pop("nullable", False):
        result["type"] = [result["type"], "null"]
    return result


def expr(ctor, /, **fields):
    return {"ctor": ctor, "fields": fields}


LIT = expr("lit", n=1)
LONE = object()  # replaces the whole value

# Changes of a valid record, or whole values, that the schema must reject.
INVALID = {
    "Packet": [
        *({"data": x} for x in ["/w", "/x==", "AP9=", "_w==", "/w==\n", [255]]),
        {"nested": [{"value": None}]},
        {"tree": expr("branch", children=[None])},
        {"tree": expr("branch", children=[], extra=0)},
        {"unit": None},
        {"small": {"value": 3}},
        {"color": "blue"},
        {"pair": {"fst": ""}},
        {"pair": {"fst": "", "snd": {"error": "", "value": ""}}},
        {"unexpected": 0},
    ],
    "Limits": [
        {"jsonSchema": 2},
        {"jsonSchema": 256},
        {"toJson": ""},
        {"toJson": "abcd"},
        {"fromJson": [1, 2, 3]},
        {"xs": []},
        {"big": 2**64 + 1},
        {"inlineValue": {"value": 4}},
    ],
    "Row": [
        {"count": -1},
        {"count": 1.5},
        {"active": 1},
        {"label": None},
        {"delta": "1"},
    ],
    "Choice": [{"ctor": "empty"}, {"ctor": "other"}, {"fields": {}}],
    "Ticket": [{"count": 0}, {"count": 8}, {"label": "abcd"}, {"extra": 0}],
    "Patch": [
        {"value": None},
        {"value": {"value": 0}},
        {"value": {"value": {"value": 2**64}}},
    ],
    "Expr": [
        {LONE: x}
        for x in [
            expr("neg", e=None),
            expr("add", l=LIT),
            expr("call", name="", args=[0]),
            LIT["fields"],
        ]
    ],
    "Forest": [
        {LONE: expr("more", grove={"trees": 1})},
        {LONE: expr("more", grove={"trees": -1, "next": expr("empty")})},
    ],
    "Mixed": [
        {"size": 2**64},
        {"idx": -(2**63) - 1},
        {"f32": 3.5e38},
        {"cp": ""},
        {"cp": "ab"},
        {"signed": 32768},
        {"f": None},
    ],
    "Floats": [{LONE: [x]} for x in [3.4028234663852890e38, -3.4028234663852890e38]],
    "Doubles": [{LONE: ["1"]}],
    "Fin": [{LONE: x} for x in [256, -1, "1", 0.5]],
    "Pair": [{"fst": 256}, {"snd": {"fst": 1}}],
}
VALID = {
    "Packet": [
        {"nested": []},
        {"unit": {}},
        {"pair": {"fst": "/w==", "snd": {"error": ""}}},
    ],
    "Limits": [{"jsonSchema": 255}, {"big": 0}, {"inlineValue": {}}, {"fromJson": []}],
    "Choice": [{LONE: expr("empty")}],
    "Ticket": [{"count": 1}, {"count": 7}, {"label": ""}],
    "Patch": [{"value": {}}, {"value": {"value": {"value": 2**64 - 1}}}],
    "Expr": [{LONE: LIT}, {LONE: expr("neg", e=expr("neg", e=LIT))}],
    "Forest": [{LONE: expr("empty")}],
    "Mixed": [{"cp": "\u732b"}, {"f": 1e308}],
    "Fin": [{LONE: 0}],
}
DEFINITIONS = {
    "Packet": {"Boundaries.Tree"},
    "Expr": {"Contract.Expr"},
    "Forest": {"Boundaries.Forest"},
}


def changed(value, change):
    return change[LONE] if LONE in change else value | change


def check(name, target, schema, value):
    latest = target == "draft_2020_12"
    openapi = target == "openapi_3_0"
    assert set(schema.get("$defs" if latest else "definitions", {})) == DEFINITIONS.get(
        name, set()
    )
    if openapi:
        assert "$schema" not in schema
    else:
        assert schema["$schema"].endswith("/schema" if latest else "/schema#")
    if name == "Packet":
        data = schema["properties"]["data"]
        assert (
            data["format"] == "byte" if openapi else data["contentEncoding"] == "base64"
        )
    if name == "Ticket":
        count = {
            "type": "integer",
            "minimum": 0,
            "maximum": 7,
            "exclusiveMinimum": True if openapi else 0,
        }
        assert schema["properties"]["count"] == count
        assert schema["properties"]["label"]["maxLength"] == 3
    if openapi:
        schema = normalize(schema)
    validator = Draft202012Validator if latest else Draft7Validator
    validator.check_schema(schema)
    rules = validator(schema)
    rules.validate(value)
    for change in VALID.get(name, []):
        rules.validate(changed(value, change))
    for change in INVALID[name]:
        assert not rules.is_valid(changed(value, change)), (name, target, change)
    return 1 + len(VALID.get(name, [])), len(INVALID[name])


values = {}
schemas = 0
accepted = rejected = 0
with open(sys.argv[1], encoding="utf-8") as source:
    for line in source:
        name, kind, text = line.rstrip("\n").split("\t")
        if kind == "value":
            values[name] = json.loads(text)
            continue
        valid, invalid = check(name, kind, json.loads(text), values[name])
        schemas += 1
        accepted += valid
        rejected += invalid
assert set(values) == set(INVALID)
assert schemas == 3 * len(values)
print(f"{schemas} schemas: {accepted} valid and {rejected} invalid values")
