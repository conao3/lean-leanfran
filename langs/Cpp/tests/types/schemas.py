"""Checks the output of `main schemas` with the jsonschema package."""

import json
import sys

from jsonschema import Draft4Validator, Draft7Validator, Draft202012Validator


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


def references(schema):
    """The targets of the `$ref`s below a schema."""
    if isinstance(schema, list):
        return {target for item in schema for target in references(item)}
    if not isinstance(schema, dict):
        return set()
    own = {schema["$ref"]} if isinstance(schema.get("$ref"), str) else set()
    return own | references(list(schema.values()))


def definitions(name, dialect, schema, key):
    """Every `$ref` has a target. Returns the definitions and those in a cycle."""
    found = schema.get(key, {})
    check(found or key not in schema, name, dialect, "has empty", key)
    prefix = f"#/{key}/"
    edges = {}
    for definition, body in found.items():
        edges[prefix + definition] = references(body)
    for target in references(schema):
        check(target in edges, name, dialect, "unresolved", target)
    recursive = set()
    for start, targets in edges.items():
        seen, todo = set(), list(targets)
        while todo:
            target = todo.pop()
            if target not in seen:
                seen.add(target)
                todo.extend(edges[target])
        if start in seen:
            recursive.add(start)
    return set(edges), recursive


def draft4(schema):
    """The base of OpenAPI 3.0, without its `nullable`."""
    if isinstance(schema, list):
        return [draft4(item) for item in schema]
    if not isinstance(schema, dict):
        return schema
    if schema.get("nullable") is True:
        return {"type": "null"}
    return {key: draft4(value) for key, value in schema.items()}


count = 0
# The types whose OpenAPI schema has definitions, and those that only the others share.
recursive_names = set()
inlined_names = set()
for case in json.load(sys.stdin):
    name = case["name"]
    openapi(name, case["openapi"])
    shared, recursive = definitions(name, "openapi", case["openapi"], "definitions")
    check(shared == recursive, name, "OpenAPI defines", shared - recursive)
    if recursive:
        recursive_names.add(name)
    elif "definitions" in case["draft07"]:
        inlined_names.add(name)
    for dialect, validator, uri in (
        (
            "draft2020",
            Draft202012Validator,
            "https://json-schema.org/draft/2020-12/schema",
        ),
        ("draft07", Draft7Validator, "http://json-schema.org/draft-07/schema#"),
        ("openapi", Draft4Validator, None),
    ):
        schema = case[dialect]
        check(schema.get("$schema") == uri, name, dialect, "$schema")
        key = "$defs" if dialect == "draft2020" else "definitions"
        definitions(name, dialect, schema, key)
        if dialect == "openapi":
            schema = draft4(schema)
        validator.check_schema(schema)
        for kind, expected in (
            ("valid", True),
            ("invalid", False),
            ("unchecked", True),
        ):
            # An integer has no fraction in Draft 4, so `255.0` is invalid there.
            if dialect == "openapi" and kind == "unchecked":
                continue
            for document in case[kind]:
                count += 1
                check(
                    validator(schema).is_valid(document) == expected,
                    name,
                    dialect,
                    kind,
                    json.dumps(document),
                )
check(
    recursive_names == {"Tree", "Rose", "Ping", "Deep", "Node"},
    "recursive types:",
    sorted(recursive_names),
)
check(
    {"Holder", "Derived"} <= inlined_names,
    "types that OpenAPI repeats:",
    sorted(inlined_names),
)
print(f"schemas.py: {count} documents agree with the schemas")
