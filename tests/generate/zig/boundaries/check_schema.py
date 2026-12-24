"""Checks generated values and invalid ones against the schemas of generated types in each dialect."""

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
        if result.get(key) is True:
            result[key] = result.pop(bound)
    if result.pop("nullable", False):
        result["type"] = [result["type"], "null"]
    return result


def ctor(name, /, **fields):
    return {"ctor": name, "fields": fields}


# Whole values, or changes of a valid record, that the schema must reject.
INVALID = {
    "Expr": [None, ctor("neg", e=None), ctor("call", name="", args=[0]), ctor("other")],
    "Forest": [ctor("empty", x=0), ctor("more", grove=ctor("mk", trees=-1))],
    "Tree": [ctor("leaf", data="/x=="), ctor("branch", children=[None])],
    "Chain": [{"next": None}, {"color": -1}, {"extra": 0}],
    "Mixed": [
        {"size": 2**64},
        {"idx": -(2**63) - 1},
        {"cp": "ab"},
        {"signed": 32768},
        {"color": "dark_green"},
        {"single": 0},
    ],
    "Limits": [
        {"low": 2},
        {"low": 200},
        {"xs": []},
        {"big": 2**64 + 1},
        {"inline": {"value": 4}},
    ],
    "Keywords": [{"two_words": 1}, {"camelCase": None}],
    "Pairs": [{"fst": [-1]}, {"snd": {"fst": True}}],
    "Word": ["camel_case", "", None],
    "Small": [{"value": 3}, 2],
}
WHOLE = {"Expr", "Forest", "Tree", "Word"}

values = {}
schemas = rejected = 0
with open(sys.argv[1], encoding="utf-8") as source:
    for line in source:
        name, kind, text = line.rstrip("\n").split("\t")
        if kind == "value":
            values[name] = json.loads(text)
            continue
        schema = json.loads(text)
        if kind == "openapi_3_0":
            schema = normalize(schema)
        validator = Draft202012Validator if kind == "draft_2020_12" else Draft7Validator
        validator.check_schema(schema)
        rules = validator(schema)
        rules.validate(values[name])
        for change in INVALID[name]:
            whole = name in WHOLE or not isinstance(change, dict)
            invalid = change if whole else values[name] | change
            assert not rules.is_valid(invalid), (name, kind, change)
            rejected += 1
        schemas += 1
assert set(values) == set(INVALID)
assert schemas == 3 * len(values)
print(f"{schemas} schemas of {len(values)} types: {rejected} invalid values rejected")
