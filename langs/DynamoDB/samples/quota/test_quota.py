"""Run the sample against moto: test_quota.py <quota.json>"""

from __future__ import annotations

import sys
from pathlib import Path

import boto3
import moto
from repository import Repository


def check_quota(repository: Repository) -> None:
    add = repository.add_operations
    # The attribute does not exist before the first write.
    assert add("alice", 6, 5) is None
    assert add("alice", 3, 5) == 3
    assert add("alice", 3, 5) is None
    assert add("alice", 2, 5) == 5
    assert add("alice", 1, 5) is None
    assert add("alice", 0, 5) == 5
    # A smaller quota than the stored count allows no write.
    assert add("alice", 0, 4) is None
    # DynamoDB does not store numbers of more than 38 digits exactly.
    assert add("bob", 1, 10**38) == 1
    assert add("bob", 1, 10**39) is None
    # The theorems hold for natural numbers only, so the client refuses the others.
    try:
        add("bob", -1, 5)
    except ValueError:
        pass
    else:
        raise AssertionError("a negative delta passed")
    results = [add("carol", 1, 20) for _ in range(50)]
    assert results == [*range(1, 21), *[None] * 30]


def check_versions(repository: Repository) -> None:
    write = repository.write
    assert not write("record", "too early", 0)
    assert write("record", "first", None)
    assert not write("record", "again", None)
    assert not write("record", "wrong version", 1)
    assert write("record", "second", 0)
    # The second of two writers with the same version fails.
    assert write("record", "writer 1", 1)
    assert not write("record", "writer 2", 1)
    stored = repository.service.get_item(
        TableName=repository.table, Key={"pk": {"S": "record"}}
    )["Item"]
    assert (stored["data"], stored["version"]) == ({"S": "writer 1"}, {"N": "2"})


def check_types(repository: Repository) -> None:
    """An item with a value outside the types of Lean allows no write."""
    for value in ({"S": "1"}, {"BOOL": True}, {"NULL": True}, {"N": "-1"}):
        item = {"pk": {"S": "broken"}, "ops_count": value, "version": value}
        repository.service.put_item(TableName=repository.table, Item=item)
        assert repository.add_operations("broken", 1, 10) is None
        assert not repository.write("broken", "data", 1)
        assert not repository.write("broken", "data", None)


def main() -> None:
    with moto.mock_aws():
        service = boto3.client(
            "dynamodb",
            region_name="us-east-1",
            aws_access_key_id="test",
            aws_secret_access_key="test",
        )
        service.create_table(
            TableName="records",
            KeySchema=[{"AttributeName": "pk", "KeyType": "HASH"}],
            AttributeDefinitions=[{"AttributeName": "pk", "AttributeType": "S"}],
            BillingMode="PAY_PER_REQUEST",
        )
        repository = Repository(service, "records", Path(sys.argv[1]))
        check_quota(repository)
        check_versions(repository)
        check_types(repository)
    print("test_quota: ok")


if __name__ == "__main__":
    main()
