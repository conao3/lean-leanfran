"""Evaluate a ConditionExpression on typed attribute values, with the errors that DynamoDB reports for a request.

This evaluator shares no code with the generator, the sample client or moto. A comparison of two types is false, `<>` of
two types is true, and an operand that does not exist makes every comparison except `<>` false.
"""

from __future__ import annotations

import re
from decimal import Decimal
from typing import Any

Value = tuple[str, Any]
TOKEN = re.compile(r"\s*(<>|<=|>=|[=<>(),.]|[#:][A-Za-z0-9_]+|[A-Za-z_]+)")
COMPARATORS = {"=", "<>", "<", "<=", ">", ">="}
FUNCTIONS = {
    "attribute_exists": 1,
    "attribute_not_exists": 1,
    "attribute_type": 2,
    "begins_with": 2,
    "contains": 2,
}
TYPES = {"S", "N", "B", "BOOL", "NULL", "SS", "NS", "BS", "L", "M"}
ORDERED = {"S", "N", "B"}
MAX_BYTES = 4096
MAX_OPERATORS = 300


class Invalid(Exception):
    """DynamoDB answers the request with a ValidationException."""


def read(value: dict[str, Any]) -> Value:
    """An attribute value as its type and a comparable value."""
    ((kind, data),) = value.items()
    if kind not in TYPES:
        raise Invalid(f"unknown type {kind}")
    if kind == "N":
        number = Decimal(data)
        if len(number.normalize().as_tuple().digits) > 38:
            raise Invalid(f"more than 38 significant digits: {data}")
        return kind, number
    if kind == "M":
        return kind, {key: read(child) for key, child in data.items()}
    if kind == "S":
        return kind, data.encode()
    if kind in ("SS", "NS", "BS"):
        return kind, frozenset(data)
    return kind, data


class Condition:
    """A parsed expression. The nodes are functions from an item to a Boolean."""

    def __init__(self, arguments: dict[str, Any]) -> None:
        self.text: str = arguments["ConditionExpression"]
        self.names: dict[str, str] = arguments.get("ExpressionAttributeNames", {})
        self.values = {
            slot: read(value)
            for slot, value in arguments.get("ExpressionAttributeValues", {}).items()
        }
        for key in ("ExpressionAttributeNames", "ExpressionAttributeValues"):
            if key in arguments and not arguments[key]:
                raise Invalid(f"{key} must not be empty")
        if len(self.text.encode()) > MAX_BYTES:
            raise Invalid("the expression is too long")
        self.used: set[str] = set()
        self.operators = 0
        self.tokens = self.tokenize()
        self.position = 0
        self.node = self.disjunction()
        if self.position != len(self.tokens):
            raise Invalid(f"unexpected {self.tokens[self.position]!r}")
        unused = (self.names.keys() | self.values.keys()) - self.used
        if unused:
            raise Invalid(f"unused placeholders {sorted(unused)}")
        if self.operators > MAX_OPERATORS:
            raise Invalid("too many operators")

    def tokenize(self) -> list[str]:
        tokens, position = [], 0
        while position < len(self.text):
            found = TOKEN.match(self.text, position)
            if not found:
                raise Invalid(f"cannot read {self.text[position:]!r}")
            tokens.append(found[1])
            position = found.end()
        return tokens

    def peek(self) -> str:
        return self.tokens[self.position] if self.position < len(self.tokens) else ""

    def take(self, expected: str | None = None) -> str:
        token = self.peek()
        if not token or (expected is not None and token != expected):
            raise Invalid(f"expected {expected or 'a token'}, found {token!r}")
        self.position += 1
        return token

    def closing(self, start: int) -> int:
        """The position of the parenthesis that closes the one at `start`."""
        depth = 0
        for position in range(start, len(self.tokens)):
            depth += {"(": 1, ")": -1}.get(self.tokens[position], 0)
            if depth == 0:
                return position
        raise Invalid("a parenthesis is not closed")

    def disjunction(self):
        parts = [self.conjunction()]
        while self.peek() == "OR":
            self.take()
            self.operators += 1
            parts.append(self.conjunction())
        return parts[0] if len(parts) == 1 else lambda item: any(p(item) for p in parts)

    def conjunction(self):
        parts = [self.negation()]
        while self.peek() == "AND":
            self.take()
            self.operators += 1
            parts.append(self.negation())
        return parts[0] if len(parts) == 1 else lambda item: all(p(item) for p in parts)

    def negation(self):
        if self.peek() == "NOT":
            self.take()
            self.operators += 1
            inner = self.negation()
            return lambda item: not inner(item)
        if self.peek() == "(":
            self.take()
            if self.peek() == "(" and self.closing(self.position) + 1 == self.closing(
                self.position - 1
            ):
                raise Invalid("the expression has redundant parentheses")
            inner = self.disjunction()
            self.take(")")
            return inner
        return self.test()

    def operand(self):
        """A function from an item to a value or None, and whether it is a value of the request."""
        token = self.take()
        if token.startswith("#"):
            if token not in self.names:
                raise Invalid(f"undefined name {token}")
            self.used.add(token)
            path = [self.names[token]]
            while self.peek() == ".":
                self.take()
                child = self.take()
                if child not in self.names:
                    raise Invalid(f"undefined name {child}")
                self.used.add(child)
                path.append(self.names[child])

            def lookup(item):
                current = ("M", item)
                for key in path:
                    if current is None or current[0] != "M":
                        return None
                    current = current[1].get(key)
                return current

            return lookup, None
        if token.startswith(":"):
            if token not in self.values:
                raise Invalid(f"undefined value {token}")
            self.used.add(token)
            value = self.values[token]
            return lambda item: value, value
        if token == "size":
            self.take("(")
            inner, constant = self.operand()
            if constant is not None:
                raise Invalid("size takes a path here")
            self.take(")")
            self.operators += 1
            return lambda item: size(inner(item)), None
        raise Invalid(f"{token!r} is no operand; a name needs a placeholder")

    def test(self):
        name = self.peek()
        if name in FUNCTIONS:
            return self.function(self.take())
        self.operators += 1
        left, constant = self.operand()
        operator = self.take()
        if operator == "BETWEEN":
            low, low_value = self.operand()
            self.take("AND")
            high, high_value = self.operand()
            for value in (low_value, high_value):
                if value is not None and value[0] not in ORDERED:
                    raise Invalid("BETWEEN needs numbers, strings or binaries")
            if (
                low_value
                and high_value
                and (low_value[0] != high_value[0] or low_value[1] > high_value[1])
            ):
                raise Invalid("the bounds of BETWEEN are not in order")
            return lambda item: (
                compare(">=", left(item), low(item))
                and compare("<=", left(item), high(item))
            )
        if operator == "IN":
            self.take("(")
            options = [self.operand()[0]]
            while self.peek() == ",":
                self.take()
                options.append(self.operand()[0])
            self.take(")")
            if len(options) > 100:
                raise Invalid("IN has more than 100 values")
            return lambda item: any(compare("=", left(item), o(item)) for o in options)
        if operator not in COMPARATORS:
            raise Invalid(f"unknown operator {operator!r}")
        right, value = self.operand()
        for side in (constant, value):
            if (
                side is not None
                and operator not in ("=", "<>")
                and side[0] not in ORDERED
            ):
                raise Invalid(f"{operator} does not take the type {side[0]}")
        return lambda item: compare(operator, left(item), right(item))

    def function(self, name: str):
        self.operators += 1
        self.take("(")
        arguments = [self.operand()]
        while self.peek() == ",":
            self.take()
            arguments.append(self.operand())
        self.take(")")
        if len(arguments) != FUNCTIONS[name] or arguments[0][1] is not None:
            raise Invalid(f"wrong arguments of {name}")
        path = arguments[0][0]
        if name == "attribute_exists":
            return lambda item: path(item) is not None
        if name == "attribute_not_exists":
            return lambda item: path(item) is None
        value = arguments[1][1]
        if name == "attribute_type":
            if value is None or value[0] != "S" or value[1].decode() not in TYPES:
                raise Invalid("attribute_type needs the name of a type as a value")
            return lambda item: (
                path(item) is not None and path(item)[0] == value[1].decode()
            )
        if name == "begins_with":
            if value is None or value[0] not in ("S", "B"):
                raise Invalid("begins_with needs a string")
            return lambda item: (
                path(item) is not None
                and path(item)[0] == value[0]
                and path(item)[1].startswith(value[1])
            )
        raise Invalid(f"{name} is not expected")

    def evaluate(self, item: dict[str, dict[str, Any]]) -> bool:
        return self.node({name: read(value) for name, value in item.items()})


def size(value: Value | None) -> Value | None:
    """The UTF-16 code units of a string, the bytes of a binary, or the elements of a collection."""
    if value is None or value[0] in ("N", "BOOL", "NULL"):
        return None
    if value[0] == "S":
        return "N", Decimal(len(value[1].decode().encode("utf-16-le")) // 2)
    return "N", Decimal(len(value[1]))


def compare(operator: str, left: Value | None, right: Value | None) -> bool:
    same = left is not None and right is not None and left[0] == right[0]
    if operator == "<>":
        return not (same and left[1] == right[1])
    if not same:
        return False
    if operator == "=":
        return left[1] == right[1]
    if left[0] not in ORDERED:
        return False
    return {
        "<": left[1] < right[1],
        "<=": left[1] <= right[1],
        ">": left[1] > right[1],
        ">=": left[1] >= right[1],
    }[operator]
