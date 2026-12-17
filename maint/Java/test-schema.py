"""Validate generated Java JSON and boundary counterexamples against each schema."""

import json
import sys
from decimal import Decimal

from jsonschema import Draft7Validator, Draft202012Validator


def openapi_to_draft7(node):
    if isinstance(node, list):
        return [openapi_to_draft7(item) for item in node]
    if not isinstance(node, dict):
        return node
    result = {key: openapi_to_draft7(item) for key, item in node.items()}
    for bound in ("minimum", "maximum"):
        key = "exclusive" + bound.title()
        if key in result:
            assert result[key] is True
            result[key] = result.pop(bound)
    if result.pop("nullable", False):
        result["type"] = [result["type"], "null"]
    return result


def check(name, target, schema, value):
    latest = target == "draft-2020-12"
    if target == "openapi-3.0":
        assert "$schema" not in schema
        schema = openapi_to_draft7(schema)
    else:
        assert schema["$schema"] == (
            "https://json-schema.org/draft/2020-12/schema"
            if latest
            else "http://json-schema.org/draft-07/schema#"
        )
    if name in ("More", "ToJson", "Packet", "Branch"):
        assert ("$defs" if latest else "definitions") in schema
    if name in ("More", "ToJson"):
        assert "$ref" in (schema if latest else schema["allOf"][0])

    validator = Draft202012Validator if latest else Draft7Validator
    validator.check_schema(schema)
    rules = validator(schema)
    rules.validate(value)

    def reject(**changes):
        for field, candidates in changes.items():
            for candidate in candidates:
                assert not rules.is_valid(value | {field: candidate}), (
                    name,
                    target,
                    field,
                    candidate,
                )

    if isinstance(value, dict):
        reject(unexpected=[0])
        for field in value:
            assert not rules.is_valid({k: v for k, v in value.items() if k != field})
    if name == "Packet":
        encoding = schema["properties"]["data"]
        if target == "openapi-3.0":
            assert encoding["format"] == "byte"
        else:
            assert encoding["contentEncoding"] == "base64"
        reject(
            data=["/w", "/x==", "AP9=", "_w==", "/w==\n", [255]],
            nested=[[None], [{"value": None}], [{"value": "/w=="}]],
            unit=[None, {"value": {}}, {"value": False}],
            pair=[
                [],
                {"fst": "", "snd": {}},
                {"fst": "", "snd": {"error": "", "value": ""}},
            ],
            small=[{"value": 3}],
            color=["red"],
            tree=[{"ctor": "Branch", "fields": {"children": [None]}}],
        )
    elif name == "Widths":
        for bits in (8, 16, 32, 64):
            limit = 1 << (bits - 1)
            reject(**{f"u{bits}": [-1, 2 * limit], f"i{bits}": [-limit - 1, limit]})
        reject(bound=[-1, 5], signed=["1"])
    elif name == "Mixed":
        reject(
            obj=[-1],
            size=[-1, 2**64],
            idx=[-(2**63) - 1, 2**63],
            cp=[-1, 0xD800, 0xDFFF, 0x110000, "a"],
            flag=[1],
            f=["nan", 10**309],
            f32=["1", 10**39],
        )
    elif name == "Limits":
        reject(
            jsonSchema=[2, 256],
            toJson=["", "abcd"],
            fromJson=[[1, 2, 3]],
            xs=[[]],
            big=[-1, 2**64 + 1],
            inlineValue=[{"value": 4}],
        )
    elif name in ("Leaf", "Branch", "More", "ToJson"):
        reject(ctor=["unknown"], fields=[None])
    elif isinstance(value, str):
        assert not rules.is_valid("unknown")


targets = set()
for line in sys.stdin:
    name, target, schema, value = line.split("\t")
    targets.add(target)
    check(name, target, json.loads(schema), json.loads(value, parse_float=Decimal))
assert targets == {"draft-2020-12", "draft-07", "openapi-3.0"}
