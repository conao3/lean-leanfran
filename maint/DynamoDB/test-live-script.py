#!/usr/bin/env python3
"""Run test-aws-live.py against moto: test-live-script.py <options of test-aws-live.py>

This checks the script, its tables and its cleanup without an AWS account.
"""

from __future__ import annotations

import importlib.util
import os
import sys
from pathlib import Path

import boto3
import moto
import vectors

sys.path.insert(0, str(Path(__file__).parent))
spec = importlib.util.spec_from_file_location(
    "test_aws_live", Path(__file__).with_name("test-aws-live.py")
)
live = importlib.util.module_from_spec(spec)
spec.loader.exec_module(live)


def ascii_vectors(oracle, conditions):
    """moto counts the characters of a string in `size`, and DynamoDB its bytes."""
    for vector in vectors.vectors(oracle, conditions):
        if all(value["S"].isascii() for value in vector.item.values() if "S" in value):
            yield vector


def main() -> int:
    os.environ |= {"AWS_ACCESS_KEY_ID": "test", "AWS_SECRET_ACCESS_KEY": "test"}
    live.vectors = ascii_vectors
    options = [*sys.argv[1:], "--region", "us-east-1", "--vectors", "300"]
    with moto.mock_aws():
        service = boto3.client("dynamodb", region_name="us-east-1")
        status = live.main([*options, "--create-ephemeral-table"])
        if service.list_tables()["TableNames"]:
            sys.exit("test-live-script: the table still exists")
        live.create(service, "existing")
        service.put_item(TableName="existing", Item={vectors.KEY: {"S": "kept"}})
        status |= live.main([*options, "--table", "existing"])
        if service.scan(TableName="existing")["Items"] != [
            {vectors.KEY: {"S": "kept"}}
        ]:
            sys.exit("test-live-script: the items of the existing table changed")
    return status


if __name__ == "__main__":
    sys.exit(main())
