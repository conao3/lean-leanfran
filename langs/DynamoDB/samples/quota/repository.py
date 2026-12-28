"""Atomic writes to a table with quotas and versioned records."""

from __future__ import annotations

from pathlib import Path
from typing import Any

from client import Denied, condition_arguments, load

GENERATED = Path(__file__).parent / "generated/quota.json"


class Repository:
    """The table has the string partition key `pk`."""

    def __init__(self, service: Any, table: str, generated: Path = GENERATED) -> None:
        self.service = service
        self.table = table
        self.conditions = load(generated)

    def add_operations(self, pk: str, delta: int, maximum: int) -> int | None:
        """Adds `delta` to the counter of an owner and returns the new count, or None above the quota.

        DynamoDB checks the condition and adds the number in one step, so concurrent calls stay within the quota.
        """
        try:
            condition = condition_arguments(
                self.conditions["allowQuotaAdd"], delta=delta, maximum=maximum
            )
            condition["ExpressionAttributeValues"][":delta"] = {"N": str(delta)}
            answer = self.service.update_item(
                TableName=self.table,
                Key={"pk": {"S": pk}},
                UpdateExpression="ADD #ops_count :delta",
                ReturnValues="ALL_NEW",
                **condition,
            )
        except (Denied, self.service.exceptions.ConditionalCheckFailedException):
            return None
        return int(answer["Attributes"]["ops_count"]["N"])

    def write(self, pk: str, data: str, expected: int | None) -> bool:
        """Creates a record if `expected` is None, or replaces the version `expected` with the next one."""
        item = {
            "pk": {"S": pk},
            "data": {"S": data},
            "version": {"N": str(0 if expected is None else expected + 1)},
        }
        try:
            condition = condition_arguments(
                self.conditions["writeCondition"], expected=expected
            )
            self.service.put_item(TableName=self.table, Item=item, **condition)
        except (Denied, self.service.exceptions.ConditionalCheckFailedException):
            return False
        return True
