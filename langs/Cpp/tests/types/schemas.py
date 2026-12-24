"""Checks the output of `main schemas` with the jsonschema package."""

import json
import sys

from jsonschema import Draft7Validator, Draft202012Validator


def check(ok, *what):
    if not ok:
        sys.exit(f"schemas.py: {' '.join(map(str, what))}")


def openapi(name, schema, root=True):
    """The dialect of OpenAPI 3.0 lacks keys and types of JSON Schema."""
    if isinstance(schema, list):
        for item in schema:
            openapi(name, item, False)
    elif isinstance(schema, dict):
        for key in (
            "$schema",
            "$defs",
            "const",
            "examples",
            "patternProperties",
            "contentEncoding",
        ):
            check(key not in schema, name, "OpenAPI 3.0 does not have", key)
        check(
            isinstance(schema.get("type", ""), str) and schema.get("type") != "null",
            name,
            "invalid type",
            schema,
        )
        check(
            isinstance(schema.get("exclusiveMinimum", True), bool),
            name,
            "exclusiveMinimum must be a flag",
        )
        check(
            isinstance(schema.get("exclusiveMaximum", True), bool),
            name,
            "exclusiveMaximum must be a flag",
        )
        for key, value in schema.items():
            if key in ("properties", "definitions"):
                for item in value.values():
                    openapi(name, item, False)
            elif key not in ("enum", "required"):
                openapi(name, value, False)


count = 0
for case in json.load(sys.stdin):
    name = case["name"]
    openapi(name, case["openapi"])
    for dialect, validator, uri in (
        (
            "draft2020",
            Draft202012Validator,
            "https://json-schema.org/draft/2020-12/schema",
        ),
        ("draft07", Draft7Validator, "http://json-schema.org/draft-07/schema#"),
    ):
        schema = case[dialect]
        check(schema["$schema"] == uri, name, dialect, "$schema")
        validator.check_schema(schema)
        for kind, expected in (
            ("valid", True),
            ("invalid", False),
            ("unchecked", True),
        ):
            for document in case[kind]:
                count += 1
                check(
                    validator(schema).is_valid(document) == expected,
                    name,
                    dialect,
                    kind,
                    json.dumps(document),
                )
print(f"schemas.py: {count} documents agree with the schemas")
