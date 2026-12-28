#!/usr/bin/env python3
"""Compare the generated conditions with Lean's C backend in a real table of Amazon DynamoDB.

    nix develop .#dynamodb -c make -C langs/DynamoDB build
    nix develop .#dynamodb -c maint/DynamoDB/test-aws-live.py --create-ephemeral-table --region us-east-1

The script takes the credentials and the region of boto3. `--create-ephemeral-table` creates a table with on-demand
capacity and deletes it. `--table` uses an existing table whose only key is a string, and deletes the items that the
script wrote. Each vector takes one or two writes.
"""

from __future__ import annotations

import argparse
import json
import subprocess
import sys
import tempfile
import uuid
from collections.abc import Sequence
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from typing import Any

import boto3
from vectors import KEY, ROOT, arguments, conditional_writes, generate, spread, vectors

PACKAGE = ROOT / "langs/DynamoDB"
THREADS = 8


def key_of(service: Any, table: str) -> str:
    """The name of the partition key of a table with a string as its only key."""
    description = service.describe_table(TableName=table)["Table"]
    types = {
        a["AttributeName"]: a["AttributeType"]
        for a in description["AttributeDefinitions"]
    }
    keys = [key["AttributeName"] for key in description["KeySchema"]]
    if len(keys) != 1 or types[keys[0]] != "S":
        sys.exit(
            f"test-aws-live: the table {table} needs a string partition key and no sort key"
        )
    return keys[0]


def create(service: Any, table: str) -> None:
    service.create_table(
        TableName=table,
        KeySchema=[{"AttributeName": KEY, "KeyType": "HASH"}],
        AttributeDefinitions=[{"AttributeName": KEY, "AttributeType": "S"}],
        BillingMode="PAY_PER_REQUEST",
    )


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    target = parser.add_mutually_exclusive_group(required=True)
    target.add_argument("--table", help="an existing table")
    target.add_argument(
        "--create-ephemeral-table",
        action="store_true",
        help="create a table and delete it",
    )
    parser.add_argument(
        "--region", help="the region, instead of that of the AWS configuration"
    )
    parser.add_argument(
        "--vectors",
        type=int,
        default=4000,
        help="about the number of vectors (default: 4000)",
    )
    parser.add_argument(
        "--cli", default=str(ROOT / ".lake/build/bin/leanfran"), help="the compiler"
    )
    parser.add_argument(
        "--oracle",
        default=str(PACKAGE / ".lake/build/bin/dynamodb-oracle"),
        help="the oracle",
    )
    options = parser.parse_args(argv)

    oracle = json.loads(
        subprocess.run([options.oracle], check=True, stdout=subprocess.PIPE).stdout
    )
    with tempfile.TemporaryDirectory() as directory:
        output = Path(directory) / "conditions.json"
        conditions = generate(
            [options.cli, "--lang", "dynamodb"],
            PACKAGE,
            oracle["module"],
            oracle["attrs"],
            output,
        )
    chosen = spread(
        [v for v in vectors(oracle, conditions) if arguments(v)], options.vectors
    )

    service = boto3.client("dynamodb", region_name=options.region)
    run = f"leanfran-{uuid.uuid4().hex}"
    table = options.table or run
    prefixes = [f"{run}-{thread}-" for thread in range(THREADS)]
    batches = [chosen[thread::THREADS] for thread in range(THREADS)]
    key = KEY
    if options.table:
        key = key_of(service, table)
        if key in oracle["attrs"]:
            sys.exit(f"test-aws-live: the key {key!r} is an attribute of the tests")
    else:
        create(service, table)
    try:
        if not options.table:
            service.get_waiter("table_exists").wait(TableName=table)
        with ThreadPoolExecutor(THREADS) as pool:
            jobs = [
                pool.submit(conditional_writes, service, table, key, prefix, batch)
                for prefix, batch in zip(prefixes, batches, strict=True)
            ]
            failures = [failure for job in jobs for failure in job.result()]
    finally:
        if options.table:
            with ThreadPoolExecutor(THREADS) as pool:
                for prefix, batch in zip(prefixes, batches, strict=True):
                    for index in range(len(batch)):
                        pool.submit(
                            service.delete_item,
                            TableName=table,
                            Key={key: {"S": f"{prefix}{index}"}},
                        )
        else:
            service.get_waiter("table_exists").wait(TableName=table)
            service.delete_table(TableName=table)
            print(f"test-aws-live: deleted the table {table}")
    for failure in failures[:20]:
        print(f"test-aws-live: {failure}", file=sys.stderr)
    functions = len({vector.function for vector in chosen})
    print(
        f"test-aws-live: {len(chosen)} conditional writes for {functions} definitions, {len(failures)} failures"
    )
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
