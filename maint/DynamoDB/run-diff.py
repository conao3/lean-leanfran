#!/usr/bin/env python3
"""Compare the generated conditions with Lean's C backend: run-diff.py <cli> <package> <oracle.json>

Every vector runs in the strict evaluator. A subset also runs in conditional writes and read filters in moto.
"""

from __future__ import annotations

import json
import os
import shlex
import sys
import tempfile
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import boto3
import moto
import strict_eval
from vectors import (
    KEY,
    Vector,
    arguments,
    client,
    conditional_writes,
    generate,
    spread,
    vectors,
)

# The writes to moto, spread over the definitions.
WRITES = 4000
MINIMUM = 500


def matching(vector: Vector) -> int:
    """The number of the branches whose `when` holds."""
    return sum(
        client.evaluate(branch["when"], vector.request)
        for branch in vector.condition["branches"]
    )


def strict(vector: Vector) -> tuple[str, str | None]:
    """The kind of the result in the strict evaluator, and its failure."""
    branches = matching(vector)
    if branches > 1 or (branches == 0 and not vector.wide):
        return "failed", f"{vector}: {branches} branches hold"
    condition = arguments(vector)
    try:
        allowed = condition is not None and (
            not condition or strict_eval.Condition(condition).evaluate(vector.item)
        )
    except strict_eval.Invalid as error:
        return "failed", f"{vector}: {error} in {condition}"
    if branches == 0:
        return "beyond 38 digits", None
    if allowed != vector.expected:
        return (
            "failed",
            f"{vector}: strict evaluator {allowed}, Lean {vector.expected}: {condition}",
        )
    return "allowed" if allowed else "denied", None


def filters(service, batch: list[Vector]) -> list[str]:
    """Compare both read filters on a table containing exactly one candidate."""
    failures = []
    key = {"S": "only"}
    for vector in batch:
        condition = arguments(vector)
        if not condition:
            continue
        service.put_item(TableName="t", Item={KEY: key} | vector.item)
        names = condition["ExpressionAttributeNames"]
        values = condition.get("ExpressionAttributeValues", {})
        options = {
            "TableName": "t",
            "FilterExpression": condition["ConditionExpression"],
        }
        scan = service.scan(
            **options,
            ExpressionAttributeNames=names,
            **({"ExpressionAttributeValues": values} if values else {}),
        )
        query = service.query(
            **options,
            KeyConditionExpression="#partition = :partition",
            ExpressionAttributeNames=names | {"#partition": KEY},
            ExpressionAttributeValues=values | {":partition": key},
        )
        for operation, result in (("Scan", scan), ("Query", query)):
            if result["Count"] != int(vector.expected):
                failures.append(
                    f"{vector}: {operation} returned {result['Count']}, Lean {vector.expected}"
                )
    return failures


def write(batch: list[Vector], reads: list[Vector]) -> list[str]:
    """Runs conditional writes in a table of moto and returns the failures."""
    with moto.mock_aws():
        service = boto3.client(
            "dynamodb",
            region_name="us-east-1",
            aws_access_key_id="test",
            aws_secret_access_key="test",
        )
        service.create_table(
            TableName="t",
            KeySchema=[{"AttributeName": KEY, "KeyType": "HASH"}],
            AttributeDefinitions=[{"AttributeName": KEY, "AttributeType": "S"}],
            BillingMode="PAY_PER_REQUEST",
        )
        return filters(service, reads) + conditional_writes(
            service, "t", KEY, "", batch
        )


def main() -> int:
    cli, package, oracle_file = sys.argv[1:]
    oracle = json.loads(Path(oracle_file).read_text(encoding="utf-8"))
    with tempfile.TemporaryDirectory() as directory:
        output = Path(directory) / "conditions.json"
        conditions = generate(
            shlex.split(cli), Path(package), oracle["module"], oracle["attrs"], output
        )
    everything = list(vectors(oracle, conditions))
    jobs = min(int(os.environ.get("JOBS", "2")), 4)
    with ProcessPoolExecutor(jobs) as pool:
        results = list(pool.map(strict, everything, chunksize=200))
        failures = [failure for _, failure in results if failure]
        writable = [vector for vector in everything if arguments(vector)]
        nested = [v for v in writable if v.function == "Operations.withinLimit"]
        others = [v for v in writable if v.function != "Operations.withinLimit"]
        written = spread(others, WRITES) + nested
        reads = spread(others, 160) + nested
        if "Operations.withinLimit" in conditions:
            assert {v.expected for v in nested} == {True, False}
            for branch in conditions["Operations.withinLimit"]["branches"]:
                text = branch["conditionExpression"]
                assert text.startswith(
                    "attribute_type(#profile, :v0) AND attribute_type(#profile.#limits, :v0) AND "
                )
                assert branch["expressionAttributeValues"][":v0"]["expr"] == {
                    "const": {"S": "M"}
                }
                assert "#profile.#limits.#remaining" in text
                assert (
                    "profile.limits.remaining"
                    in branch["expressionAttributeNames"].values()
                )
        batches = [written[i::jobs] for i in range(jobs)]
        filters_by_job = [reads[i::jobs] for i in range(jobs)]
        for found in pool.map(write, batches, filters_by_job):
            failures += found
    for failure in failures[:20]:
        print(f"run-diff: {failure}", file=sys.stderr)
    kinds = Counter(kind for kind, _ in results)
    print(
        f"run-diff: {len(conditions)} definitions, {len(everything)} vectors in the strict evaluator "
        f"({', '.join(f'{count} {kind}' for kind, count in sorted(kinds.items()))}), "
        f"{len(written)} conditional writes to moto for {len({v.function for v in written})} definitions, "
        f"{len(reads)} Query and Scan filter pairs, {len(failures)} failures"
    )
    if min(kinds["allowed"], kinds["denied"], len(written)) < min(
        MINIMUM, len(everything) // 10
    ):
        print("run-diff: too few vectors", file=sys.stderr)
        return 1
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
