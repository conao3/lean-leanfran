"""Check generated Swift values and constraint violations for each dialect."""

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


with open(sys.argv[1]) as source:
    assert next(source).strip() == "swift-io"
    packet = json.loads(next(source))
    for target in ("draft-2020-12", "draft-07", "openapi-3.0"):
        schema, limits = json.loads(next(source)), json.loads(next(source))
        latest = target == "draft-2020-12"
        defs = schema["$defs" if latest else "definitions"]
        assert set(defs) == {"Generated.Boundaries.Tree"}
        if target == "openapi-3.0":
            assert "$schema" not in schema
            assert schema["properties"]["data"]["format"] == "byte"
            schema, limits = normalize(schema), normalize(limits)
        else:
            assert schema["$schema"].endswith("schema" if latest else "schema#")
            assert schema["properties"]["data"]["contentEncoding"] == "base64"
        validator = Draft202012Validator if latest else Draft7Validator
        validator.check_schema(schema)
        validator.check_schema(limits)
        rules = validator(schema)
        rules.validate(packet)
        for data in ["/w", "/x==", "AP9=", "_w==", "/w==\n", [255]]:
            assert not rules.is_valid(packet | {"data": data})
        for change in [
            {"nested": [{"value": None}]},
            {"tree": {"ctor": "Branch", "fields": {"children": [None]}}},
            {"unit": None},
            {"small": {"value": 3}},
            {"unexpected": 0},
        ]:
            assert not rules.is_valid(packet | change)
        rules = validator(limits)
        sample = {
            "jsonSchema": 3,
            "toJson": "猫",
            "fromJson": [1, 2],
            "xs": [True],
            "big": 2**64,
            "inlineValue": {"value": 3},
        }
        rules.validate(sample)
        for change in [
            {"jsonSchema": 2},
            {"jsonSchema": 256},
            {"toJson": ""},
            {"toJson": "abcd"},
            {"fromJson": [1, 2, 3]},
            {"xs": []},
            {"big": 2**64 + 1},
            {"inlineValue": {"value": 4}},
        ]:
            assert not rules.is_valid(sample | change), change
