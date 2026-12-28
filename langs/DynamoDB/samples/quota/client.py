"""Evaluate the generated conditions for a request and pass them to boto3."""

from __future__ import annotations

import json
import re
from collections.abc import Callable, Mapping
from pathlib import Path
from typing import Any

FORMAT = "leanfran.dynamodb.v1"


class Denied(Exception):
    """The request alone decides that the write is not allowed."""


def _tdiv(a: int, b: int) -> int:
    return 0 if b == 0 else abs(a) // abs(b) * (1 if (a < 0) == (b < 0) else -1)


def _ediv(a: int, b: int) -> int:
    return 0 if b == 0 else (a // b if b > 0 else -(a // -b))


def _wrap(value: int, bits: int, signed: bool) -> int:
    value %= 1 << bits
    return value - (1 << bits) if signed and value >> (bits - 1) else value


# The operations on evaluated arguments. Strings compare by code points, as in Lean.
OPERATIONS: dict[str, Callable[..., Any]] = {
    "not": lambda a: not a,
    "eq": lambda a, b: a == b,
    "ne": lambda a, b: a != b,
    "lt": lambda a, b: a < b,
    "le": lambda a, b: a <= b,
    "add": lambda a, b: a + b,
    "sub": lambda a, b: a - b,
    "mul": lambda a, b: a * b,
    "neg": lambda a: -a,
    "min": min,
    "max": max,
    "tdiv": _tdiv,
    "tmod": lambda a, b: a - b * _tdiv(a, b),
    "ediv": _ediv,
    "emod": lambda a, b: a - b * _ediv(a, b),
    "concat": lambda a, b: a + b,
    "length": len,
    "utf8_byte_size": lambda a: len(a.encode()),
    "starts_with": lambda a, b: a.startswith(b),
}


def evaluate(node: Mapping[str, Any], request: Mapping[str, Any]) -> Any:
    """The value of a `when` or `expr` node. `None` is an absent optional parameter."""
    if "const" in node:
        ((kind, value),) = node["const"].items()
        return int(value) if kind == "N" else value
    if "param" in node:
        return request[node["param"]]
    op, args = node["op"], node["args"]
    if op == "and":
        return all(evaluate(arg, request) for arg in args)
    if op == "or":
        return any(evaluate(arg, request) for arg in args)
    if op == "ite":
        return evaluate(args[1] if evaluate(args[0], request) else args[2], request)
    if op == "isSome":
        return evaluate(args[0], request) is not None
    if op == "getD":
        value = evaluate(args[0], request)
        return evaluate(args[1], request) if value is None else value
    values = [evaluate(arg, request) for arg in args]
    if op == "wrap":
        return _wrap(values[0], node["bits"], node["signed"])
    return OPERATIONS[op](*values)


def attribute_value(kind: str, value: Any) -> dict[str, Any]:
    """The form of a value in the low-level client of boto3."""
    return {kind: str(value) if kind == "N" else value}


def check(parameter: Mapping[str, Any], value: Any) -> None:
    """Raises ValueError for a value outside the Lean type. The names of an enumeration are not in the file."""
    name = parameter["name"]
    if value is None:
        if not parameter["optional"]:
            raise ValueError(f"{name} is required")
        return
    kind = {"N": int, "S": str, "BOOL": bool}[parameter["ddbType"]]
    if type(value) is not kind:
        raise ValueError(f"{name} is not of the type {kind.__name__}: {value!r}")
    lean = parameter["leanType"].removeprefix("Option ")
    if lean == "Nat" and value < 0:
        raise ValueError(f"{name} is negative: {value}")
    fixed = re.fullmatch(r"(U?)Int(\d+)", lean)
    if fixed and value != _wrap(value, int(fixed[2]), not fixed[1]):
        raise ValueError(f"{name} is not a value of the type {lean}: {value}")


def load(path: str | Path) -> dict[str, dict[str, Any]]:
    """The conditions of a generated file by their names."""
    document = json.loads(Path(path).read_text(encoding="utf-8"))
    if document["format"] != FORMAT:
        raise ValueError(f"{path}: unknown format {document['format']!r}")
    return {condition["name"]: condition for condition in document["conditions"]}


def condition_arguments(condition: Mapping[str, Any], **request: Any) -> dict[str, Any]:
    """The arguments of the condition for `put_item`, `update_item` and `delete_item` of the low-level client.

    Raises Denied if no item allows the write, and ValueError for a value outside the type of its parameter.
    """
    names = {param["name"] for param in condition["requestParams"]}
    if names != request.keys():
        raise TypeError(f"{condition['name']} takes the values {sorted(names)}")
    for param in condition["requestParams"]:
        check(param, request[param["name"]])
    for branch in condition["branches"]:
        if not evaluate(branch["when"], request):
            continue
        if not branch["allow"]:
            break
        if branch["conditionExpression"] is None:
            return {}
        arguments = {
            "ConditionExpression": branch["conditionExpression"],
            "ExpressionAttributeNames": branch["expressionAttributeNames"],
        }
        values = {
            slot: attribute_value(value["ddbType"], evaluate(value["expr"], request))
            for slot, value in branch["expressionAttributeValues"].items()
        }
        # DynamoDB rejects an empty map.
        return arguments | ({"ExpressionAttributeValues": values} if values else {})
    raise Denied(condition["name"])
