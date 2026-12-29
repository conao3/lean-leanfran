#!/usr/bin/env bash
# Generate twice from the command line, from a batch and from [[generate]] tables, and compare the bytes.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
CLI="${CLI:-$ROOT/.lake/build/bin/leanfran}"
PACKAGE="$ROOT/langs/DynamoDB"
SCHEMA="$ROOT/maint/DynamoDB/schema.json"

tmp=$(mktemp -d "${TMPDIR:-/tmp}/lfddb-det.XXXXXX")
trap 'rm -rf "$tmp"' EXIT

module() { lake -d "$PACKAGE" env "$CLI" --lang dynamodb module generate "$@"; }
OPERATIONS=(--module-name LeanDynamoTest.Operations --namespace Operations)

for run in 1 2; do
    mkdir -p "$tmp/$run"
    (
        cd "$tmp/$run"
        module "${OPERATIONS[@]}" --roots Operations.natAddLe Operations.enumMatch Operations.optionGetD \
            --attrs a,status,count --output-file cli.json > cli.summary
        module "${OPERATIONS[@]}" --roots Operations.quoted --attrs row_id,data-type,naïve > stdout.json
        cat > batch.json <<'JSON'
[
  {"module": "LeanDynamoTest.Operations", "namespace": "Operations", "attrs": ["a", "status", "count"],
   "roots": ["Operations.natAddLe", "Operations.enumMatch", "Operations.optionGetD"], "output_file": "batch-a.json"},
  {"module": "LeanDynamoTest.Operations", "namespace": "Operations", "attrs": ["row_id", "data-type", "naïve"],
   "roots": ["Operations.quoted"], "output_file": "batch-b.json"}
]
JSON
        module --batch batch.json > batch.summary
        cmp cli.json batch-a.json
        cmp stdout.json batch-b.json
    )
done
diff -r "$tmp/1" "$tmp/2"
python3 - "$tmp/1" <<'PYTHON'
import json
import re
import sys
from pathlib import Path

def nodes(value):
    if isinstance(value, dict):
        return bool(value.keys() & {"op", "const", "param"}) + sum(map(nodes, value.values()))
    if isinstance(value, list):
        return sum(map(nodes, value))
    return 0

root = Path(sys.argv[1])
data = json.loads((root / "cli.summary").read_text())[0]["data"]
conditions = json.loads((root / "cli.json").read_text())["conditions"]
for condition, count, metrics in zip(conditions, data["branches"], data["metrics"], strict=True):
    branches = condition["branches"]
    assert count == len(branches)
    texts = [b["conditionExpression"] or "" for b in branches]
    sizes = [len(t.encode()) for t in texts]
    operators = [len(re.findall(r"attribute_\w+|AND|OR|NOT|IN|<>|<=|>=|[<>=]", t)) for t in texts]
    assert metrics == {
        "maxExpressionBytes": max(sizes),
        "maxExpressionBytesBranch": sizes.index(max(sizes)),
        "maxOperators": max(operators),
        "maxOperatorsBranch": operators.index(max(operators)),
        "requestNodes": nodes(branches),
    }, (condition["name"], metrics)
PYTHON

# The tables of leanfran.toml give the same files, and `attrs` of a module replaces that of its table.
project="$tmp/project"
mkdir -p "$project"
cp "$ROOT/lean-toolchain" "$project/"
cat > "$project/lakefile.toml" <<'EOF'
name = "stock"
[[lean_lib]]
name = "Stock"
globs = ["Stock.+"]
EOF
mkdir "$project/Stock"
cat > "$project/Stock/Add.lean" <<'EOF'
def Stock.Add.canAdd (stock : Option Nat) (qty limit : Nat) : Bool := stock.getD 0 + qty ≤ limit
def Stock.Add.total (stock qty : Nat) : Nat := stock + qty
EOF
cat > "$project/Stock/Version.lean" <<'EOF'
def Stock.Version.matches (version : Option Nat) (expected : Option Nat) : Bool := version == expected
def Stock.Version.isNew (version : Option Nat) : Bool := version.isNone
EOF
table='[[generate]]
lang = "dynamodb"
lake-dir = "."
output-dir = "conditions"
attrs = ["stock"]
'
cat > "$project/leanfran.toml" <<EOF
${table}modules = ["Stock.Add", { name = "Stock.Version", as = "is-new", attrs = ["version"], roots = ["Stock.Version.isNew"] }]
EOF
(cd "$project" && "$CLI" config check && "$CLI" generate)
(cd "$project" && lake env "$CLI" --lang dynamodb module generate --module-name Stock.Add --attrs stock > add.json &&
    lake env "$CLI" --lang dynamodb module generate --module-name Stock.Version --attrs version \
        --roots Stock.Version.isNew > version.json)
cmp "$project/conditions/stock_add.json" "$project/add.json"
cmp "$project/conditions/is-new.json" "$project/version.json"

python3 - "$SCHEMA" "$tmp"/1/{cli,stdout}.json "$project"/conditions/*.json <<'PY'
import json, sys
import jsonschema

schema, *files = [json.load(open(path, encoding="utf-8")) for path in sys.argv[1:]]
for document in files:
    jsonschema.validate(document, schema)
PY

# Invalid tables, which `config check` finds without a build.
invalid() {
    local reason=$1 status=0
    printf '%b\n' "$2" > "$project/leanfran.toml"
    for command in 'config check' generate; do
        status=0
        # shellcheck disable=SC2086
        (cd "$project" && "$CLI" $command) > "$tmp/out" 2>&1 || status=$?
        if [[ $status != 254 ]] || ! grep -qF -- "$reason" "$tmp/out"; then
            echo "test-determinism: $command: expected status 254 with '$reason', got $status: $(cat "$tmp/out")" >&2
            exit 1
        fi
    done
}
modules='modules = ["Stock.Add"]'
invalid "'path' is not supported for dynamodb" "$table$modules\npath = \"demo\""
invalid "'bind' is not supported for dynamodb" "$table$modules\nbind = { Test = \"other\" }"
invalid "'bind' is not supported for dynamodb" "${table}modules = [{ name = \"Stock.Add\", bind = {} }]"
invalid "'tag-key' is not supported for dynamodb" "$table$modules\ntag-key = \"kind\""
invalid "'attrs' is required" "${table/'attrs = ["stock"]'/}$modules"
invalid "no item attributes" "${table/\"stock\"/}$modules"
invalid "'attrs' must be an array of strings" "${table/'["stock"]'/\"stock\"}$modules"
invalid "duplicate item attribute 'stock'" "${table/\"stock\"/\"stock\", \"stock\"}$modules"
invalid "the name of an item attribute is empty" "${table/\"stock\"/\"\"}$modules"
invalid "duplicate item attribute 'a'" "${table}modules = [{ name = \"Stock.Add\", attrs = [\"a\", \"a\"] }]"

# These need the package.
missing() {
    local reason=$1 status=0
    printf '%b\n' "$2" > "$project/leanfran.toml"
    (cd "$project" && "$CLI" generate) > "$tmp/out" 2>&1 || status=$?
    if [[ $status != 254 ]] || ! grep -qF -- "$reason" "$tmp/out"; then
        echo "test-determinism: expected status 254 with '$reason', got $status: $(cat "$tmp/out")" >&2
        exit 1
    fi
}
missing "invalid dynamodb output name 'a.b'" "${table}modules = [{ name = \"Stock.Add\", as = \"a.b\" }]"
missing "two modules are generated as" \
    "${table}modules = [\"Stock.Add\", { name = \"Stock.Version\", as = \"Stock_Add\", attrs = [\"version\"] }]"
missing "no definition has a parameter 'price' for the item attribute" "${table/\"stock\"/\"stock\", \"price\"}$modules"

echo "test-determinism.sh: OK"
