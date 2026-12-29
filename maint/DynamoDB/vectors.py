"""The vectors of the differential tests: requests and stored items with the expected results."""

from __future__ import annotations

import json
import math
import subprocess
import sys
from collections.abc import Iterator
from dataclasses import dataclass
from pathlib import Path
from typing import Any

import botocore.exceptions
import jsonschema

ROOT = Path(__file__).resolve().parents[2]
sys.dont_write_bytecode = True
sys.path.insert(0, str(ROOT / "langs/DynamoDB/samples/quota"))

import client

SCHEMA = Path(__file__).with_name("schema.json")
# DynamoDB stores every integer below this absolute value exactly.
BOUND = 10**38
# The key of the test tables, which no definition uses.
KEY = "partition-key"
# One value for each type of DynamoDB, for the attributes with a wrong type.
WRONG = [
    {"S": "1"},
    {"N": "1"},
    {"N": "0"},
    {"BOOL": True},
    {"BOOL": False},
    {"NULL": True},
    {"B": b"1"},
    {"SS": ["1"]},
    {"NS": ["1"]},
    {"L": []},
    {"M": {}},
]
Item = dict[str, dict[str, Any]]


@dataclass
class Vector:
    function: str
    condition: dict[str, Any]
    request: dict[str, Any]
    item: Item
    expected: bool
    # Whether a sum or a product of the numbers can have more than 38 digits, so that the client can deny the request.
    wide: bool

    def __str__(self) -> str:
        return f"{self.function} item={self.item} request={self.request}"


def native(value: dict[str, Any] | None) -> Any:
    """The value of a request parameter in Python."""
    if value is None:
        return None
    ((kind, data),) = value.items()
    return int(data) if kind == "N" else data


def outside(lean_type: str) -> list[dict[str, Any]]:
    """Values with the type descriptor of a parameter that its Lean type does not have."""
    name = lean_type.removeprefix("Option ")
    if name == "Nat":
        return [{"N": "-1"}]
    for prefix, signed in (("UInt", False), ("Int", True)):
        if name.startswith(prefix) and name != prefix:
            bits = int(name.removeprefix(prefix))
            low, high = (
                (-(1 << (bits - 1)), (1 << (bits - 1)) - 1)
                if signed
                else (0, (1 << bits) - 1)
            )
            return [{"N": str(low - 1)}, {"N": str(high + 1)}]
    if "." in name:
        return [{"S": "unknown"}, {"S": ""}]
    return []


def generate(
    cli: list[str], package: Path, module: str, attrs: list[str], output: Path
) -> dict[str, dict[str, Any]]:
    """The generated conditions of a module by their Lean names, after a check against the schema."""
    # Each definition has its own names of attributes, and the names of the module include them all.
    command = [
        "lake",
        "-d",
        str(package),
        "env",
        *cli,
        "module",
        "generate",
        "--module-name",
        module,
    ]
    subprocess.run(
        [
            *command,
            "--attrs",
            ",".join(attrs),
            "--output",
            "text",
            "--output-file",
            str(output),
        ],
        check=True,
    )
    document = json.loads(output.read_text(encoding="utf-8"))
    jsonschema.validate(document, json.loads(SCHEMA.read_text(encoding="utf-8")))
    return {condition["leanName"]: condition for condition in document["conditions"]}


def vectors(
    oracle: dict[str, Any], conditions: dict[str, dict[str, Any]]
) -> Iterator[Vector]:
    """The vectors of the oracle, and those of items that the types of the parameters do not have."""
    attrs = set(oracle["attrs"])
    for function in oracle["functions"]:
        name = function["lean"]
        condition = conditions[name]
        if name == "Operations.withinLimit":
            for row in function["vectors"]:
                profile, literal, asked = row["args"]
                if int(literal["N"]) >= BOUND:
                    continue
                request = {"asked.remaining": native(asked["M"].get("remaining"))}
                item = {"profile.limits.remaining": literal}
                yield Vector(
                    name,
                    condition,
                    request,
                    item | {"profile": profile},
                    row["expected"],
                    False,
                )
                if row["expected"]:
                    yield Vector(name, condition, request, item, False, False)
                    for bad in (
                        {"N": "1"},
                        {"M": {"active": {"BOOL": True}}},
                        {"M": {"active": {"BOOL": True}, "limits": {"S": "x"}}},
                        {
                            "M": {
                                "active": {"BOOL": True},
                                "limits": {"M": {"remaining": {"S": "1"}}},
                            }
                        },
                    ):
                        yield Vector(
                            name,
                            condition,
                            request,
                            item | {"profile": bad},
                            False,
                            False,
                        )
            continue
        items = {
            attribute["name"]: attribute for attribute in condition["itemAttributes"]
        }
        requested = [parameter["name"] for parameter in condition["requestParams"]]
        if [p for p in function["params"] if p in attrs] != list(items):
            raise ValueError(f"{name}: the item attributes are {list(items)}")
        if [p for p in function["params"] if p not in attrs] != requested:
            raise ValueError(f"{name}: the request parameters are {requested}")
        for index, row in enumerate(function["vectors"]):
            values = dict(zip(function["params"], row["args"], strict=True))
            item = {p: values[p] for p in items if values[p] is not None}
            request = {p: native(values[p]) for p in requested}
            if any(
                "N" in value and abs(int(value["N"])) >= BOUND
                for value in item.values()
            ):
                continue
            numbers = [abs(int(v["N"])) for v in values.values() if v and "N" in v]
            wide = 10 * math.prod(max(1, number) for number in numbers) >= BOUND
            yield Vector(name, condition, request, item, row["expected"], wide)
            # A third of the rows has an item outside the types.
            for attribute, declared in items.items() if index % 3 == 0 else ():
                rest = {p: v for p, v in item.items() if p != attribute}
                if not declared["optional"]:
                    yield Vector(name, condition, request, rest, False, wide)
                wrong = [v for v in WRONG if declared["ddbType"] not in v]
                bad = wrong + outside(declared["leanType"])
                yield Vector(
                    name,
                    condition,
                    request,
                    rest | {attribute: bad[index // 3 % len(bad)]},
                    False,
                    wide,
                )


def arguments(vector: Vector) -> dict[str, Any] | None:
    """The arguments of the conditional write, or None if the client denies the request."""
    try:
        return client.condition_arguments(vector.condition, **vector.request)
    except client.Denied:
        return None


def conditional_writes(
    service: Any, table: str, key_name: str, prefix: str, batch: list[Vector]
) -> list[str]:
    """Stores the item of each vector, writes it again under the condition, and returns the unexpected results."""
    failures = []
    for index, vector in enumerate(batch):
        condition = arguments(vector)
        if condition is None:
            continue
        key = {key_name: {"S": f"{prefix}{index}"}}
        if vector.item:
            service.put_item(TableName=table, Item=key | vector.item)
        try:
            service.put_item(TableName=table, Item=key, **condition)
            allowed = True
        except service.exceptions.ConditionalCheckFailedException:
            allowed = False
        except botocore.exceptions.ClientError as error:
            failures.append(f"{vector}: {error} in {condition}")
            continue
        if allowed != vector.expected:
            failures.append(
                f"{vector}: DynamoDB {allowed}, Lean {vector.expected}: {condition}"
            )
    return failures


def spread(everything: list[Vector], count: int) -> list[Vector]:
    """At most about `count` vectors, spread over the definitions."""
    return everything[:: max(1, len(everything) // count)]
